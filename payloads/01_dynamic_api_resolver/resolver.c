/*
 * Dynamic API Resolver Implementation
 * Cross-toolchain PEB traversal and Export Address Table resolution.
 * Author: Sagar Biswas (@SagarBiswas-MultiHAT)
 * Repository: https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap
 * SPDX-License-Identifier: MIT
 */

#include "resolver.h"

#if defined(_MSC_VER)
#include <intrin.h>
#endif

#include "hashes.h"

/*
 * Compile-time constants for internal forwarder resolution.
 * Derived from hashes.h to adapt automatically if an operator
 * regenerates hashes with a custom seed via hash_gen.py.
 */
#ifndef RES_DJB2_SEED
#define RES_INTERNAL_SEED 5381U
#else
#define RES_INTERNAL_SEED RES_DJB2_SEED
#endif

#ifndef RES_HASH_MOD_KERNEL32_DLL
#define RES_INTERNAL_HASH_KERNEL32_DLL 0x7040EE75U
#else
#define RES_INTERNAL_HASH_KERNEL32_DLL RES_HASH_MOD_KERNEL32_DLL
#endif

#ifndef RES_HASH_API_LOADLIBRARYA
#define RES_INTERNAL_HASH_LOADLIBRARYA 0x5FBFF0FBU
#else
#define RES_INTERNAL_HASH_LOADLIBRARYA RES_HASH_API_LOADLIBRARYA
#endif

/* Portable compile-time assertion macro */
#define RES_CONCAT_INNER(a, b) a##b
#define RES_CONCAT(a, b) RES_CONCAT_INNER(a, b)
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define RES_STATIC_ASSERT(cond) _Static_assert((cond), #cond)
#else
#define RES_STATIC_ASSERT(cond) \
    typedef char RES_CONCAT(res_static_assert_, __LINE__)[(cond) ? 1 : -1]
#endif

#ifndef CONTAINING_RECORD
#define CONTAINING_RECORD(address, type, field) \
    ((type*)((char*)(address) - offsetof(type, field)))
#endif

/* Native loader structures matching Windows NT internal ABI */
typedef struct _RES_UNICODE_STRING {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR  Buffer;
} RES_UNICODE_STRING, *PRES_UNICODE_STRING;

typedef struct _RES_PEB_LDR_DATA {
    ULONG       Length;
    BOOLEAN     Initialized;
    PVOID       SsHandle;
    LIST_ENTRY  InLoadOrderModuleList;
    LIST_ENTRY  InMemoryOrderModuleList;
    LIST_ENTRY  InInitializationOrderModuleList;
} RES_PEB_LDR_DATA, *PRES_PEB_LDR_DATA;

typedef struct _RES_LDR_DATA_TABLE_ENTRY {
    LIST_ENTRY          InLoadOrderLinks;
    LIST_ENTRY          InMemoryOrderLinks;
    LIST_ENTRY          InInitializationOrderLinks;
    PVOID               DllBase;
    PVOID               EntryPoint;
    ULONG               SizeOfImage;
    RES_UNICODE_STRING  FullDllName;
    RES_UNICODE_STRING  BaseDllName;
} RES_LDR_DATA_TABLE_ENTRY, *PRES_LDR_DATA_TABLE_ENTRY;

/* Validate structural offsets at compile time */
#if defined(_WIN32) || defined(_WIN64)
#if defined(_WIN64) || defined(__x86_64__) || defined(_M_AMD64) || defined(_M_ARM64) || defined(__aarch64__)
RES_STATIC_ASSERT(offsetof(PEB, Ldr) == 0x18);
#else
RES_STATIC_ASSERT(offsetof(PEB, Ldr) == 0x0C);
#endif
#endif

#if defined(_WIN64) || defined(__x86_64__) || defined(_M_AMD64) || defined(_M_ARM64) || defined(__aarch64__)
RES_STATIC_ASSERT(offsetof(RES_PEB_LDR_DATA, InMemoryOrderModuleList) == 0x20);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks) == 0x10);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, DllBase) == 0x30);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, FullDllName) == 0x48);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, BaseDllName) == 0x58);
#else
RES_STATIC_ASSERT(offsetof(RES_PEB_LDR_DATA, InMemoryOrderModuleList) == 0x14);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks) == 0x08);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, DllBase) == 0x18);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, FullDllName) == 0x24);
RES_STATIC_ASSERT(offsetof(RES_LDR_DATA_TABLE_ENTRY, BaseDllName) == 0x2C);
#endif

/*
 * ResZeroMem: Freestanding memory wiper using a volatile pointer
 * to prevent compiler optimization and avoid linking libc memset.
 */
static void ResZeroMem(void* dest, size_t count) {
    volatile unsigned char* p = (volatile unsigned char*)dest;
    while (count--) {
        *p++ = 0;
    }
}

uint32_t ResHashDjb2A(const char* str, uint32_t seed) {
    if (!str) {
        return 0;
    }
    uint32_t hash = seed;
    const unsigned char* p = (const unsigned char*)str;
    while (*p) {
        hash = ((hash << 5) + hash) + (uint32_t)(*p++);
    }
    return hash;
}

uint32_t ResHashDjb2WLen(const WCHAR* str, size_t charCount, uint32_t seed) {
    if (!str) {
        return 0;
    }
    uint32_t hash = seed;
    for (size_t i = 0; i < charCount; ++i) {
        WCHAR c = str[i];
        if (c >= L'A' && c <= L'Z') {
            c = (WCHAR)(c + 32);
        }
        hash = ((hash << 5) + hash) + (uint32_t)c;
    }
    return hash;
}

uint32_t ResHashDjb2W(const WCHAR* str, uint32_t seed) {
    if (!str) {
        return 0;
    }
    uint32_t hash = seed;
    while (*str) {
        WCHAR c = *str++;
        if (c >= L'A' && c <= L'Z') {
            c = (WCHAR)(c + 32);
        }
        hash = ((hash << 5) + hash) + (uint32_t)c;
    }
    return hash;
}

PPEB ResGetCurrentPeb(void) {
#if defined(_M_AMD64)
    return (PPEB)__readgsqword(0x60);
#elif defined(__x86_64__)
    PPEB peb;
    __asm__ __volatile__("movq %%gs:0x60, %0" : "=r"(peb));
    return peb;
#elif defined(_M_IX86)
    return (PPEB)__readfsdword(0x30);
#elif defined(__i386__)
    PPEB peb;
    __asm__ __volatile__("movl %%fs:0x30, %0" : "=r"(peb));
    return peb;
#elif defined(_M_ARM64)
    return *(PPEB const *)((const unsigned char*)NtCurrentTeb() + 0x60);
#elif defined(__aarch64__)
    void* teb;
    __asm__ __volatile__("mov %0, x18" : "=r"(teb));
    return *(PPEB const *)((const unsigned char*)teb + 0x60);
#else
    #error "Unsupported target architecture for Windows PEB access"
#endif
}

HMODULE ResGetModuleByHash(uint32_t moduleHash, uint32_t seed) {
    PPEB peb = ResGetCurrentPeb();
    if (!peb || !peb->Ldr) {
        return NULL;
    }

    PRES_PEB_LDR_DATA ldr = (PRES_PEB_LDR_DATA)peb->Ldr;
    PLIST_ENTRY head = &ldr->InMemoryOrderModuleList;
    PLIST_ENTRY curr = head->Flink;
    size_t safetyCounter = 0;

    while (curr && curr != head && ++safetyCounter < 2048) {
        PRES_LDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(curr, RES_LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);

        if (entry->DllBase != NULL) {
            if (entry->BaseDllName.Buffer != NULL && entry->BaseDllName.Length > 0) {
                size_t charCount = (size_t)(entry->BaseDllName.Length / sizeof(WCHAR));
                if (ResHashDjb2WLen(entry->BaseDllName.Buffer, charCount, seed) == moduleHash) {
                    return (HMODULE)entry->DllBase;
                }
            } else if (entry->FullDllName.Buffer != NULL && entry->FullDllName.Length > 0) {
                size_t charCount = (size_t)(entry->FullDllName.Length / sizeof(WCHAR));
                const WCHAR* buf = entry->FullDllName.Buffer;
                size_t lastSlash = (size_t)-1;
                for (size_t i = 0; i < charCount; ++i) {
                    if (buf[i] == L'\\' || buf[i] == L'/') {
                        lastSlash = i;
                    }
                }
                const WCHAR* basePtr = (lastSlash != (size_t)-1) ? (buf + lastSlash + 1) : buf;
                size_t baseLen = (lastSlash != (size_t)-1) ? (charCount - lastSlash - 1) : charCount;
                if (baseLen > 0 && ResHashDjb2WLen(basePtr, baseLen, seed) == moduleHash) {
                    return (HMODULE)entry->DllBase;
                }
            }
        }
        curr = curr->Flink;
    }

    return NULL;
}

/* Forward declarations of internal recursive resolvers */
static FARPROC ResGetProcAddressByHashInternal(
    HMODULE moduleBase,
    uint32_t functionHash,
    uint32_t seed,
    uint32_t flags,
    int depth
);

static FARPROC ResGetProcAddressByOrdinalInternal(
    HMODULE moduleBase,
    WORD ordinal,
    uint32_t seed,
    uint32_t flags,
    int depth
);

/*
 * Validates DOS, NT, and Optional headers and extracts export directory pointers.
 * Returns 1 on success and 0 on validation failure.
 */
static int ResValidateAndGetExportDir(
    HMODULE moduleBase,
    const unsigned char** outBase,
    const IMAGE_EXPORT_DIRECTORY** outExportDir,
    DWORD* outExportRva,
    DWORD* outExportSize
) {
    if (!moduleBase || !outBase || !outExportDir || !outExportRva || !outExportSize) {
        return 0;
    }

    const unsigned char* base = (const unsigned char*)moduleBase;
    const IMAGE_DOS_HEADER* dosHeader = (const IMAGE_DOS_HEADER*)base;

    if (dosHeader->e_magic != IMAGE_DOS_SIGNATURE) {
        return 0;
    }

    if (dosHeader->e_lfanew < (LONG)sizeof(IMAGE_DOS_HEADER) || dosHeader->e_lfanew > 0x10000) {
        return 0;
    }

    const IMAGE_NT_HEADERS* ntHeaders = (const IMAGE_NT_HEADERS*)(base + dosHeader->e_lfanew);
    if (ntHeaders->Signature != IMAGE_NT_SIGNATURE) {
        return 0;
    }

    if (ntHeaders->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR_MAGIC) {
        return 0;
    }

    if (ntHeaders->OptionalHeader.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_EXPORT) {
        return 0;
    }

    DWORD expRva = ntHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
    DWORD expSize = ntHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
    if (expRva == 0 || expSize == 0) {
        return 0;
    }

    const IMAGE_EXPORT_DIRECTORY* expDir = (const IMAGE_EXPORT_DIRECTORY*)(base + expRva);
    if (expDir->NumberOfFunctions == 0 || expDir->AddressOfFunctions == 0) {
        return 0;
    }

    *outBase = base;
    *outExportDir = expDir;
    *outExportRva = expRva;
    *outExportSize = expSize;
    return 1;
}

/*
 * Resolves a forwarded export string (e.g. "NTDLL.RtlAllocateHeap",
 * "api-ms-win-core-libraryloader-l1-1-0.AddDllDirectory", or "SHCORE.#200").
 */
static FARPROC ResResolveForwarder(
    const char* forwarderStr,
    uint32_t seed,
    uint32_t flags,
    int depth
) {
    if (!forwarderStr || depth >= RES_MAX_FORWARDER_DEPTH) {
        return NULL;
    }

    /* Locate the separating dot between module name and target symbol (capped at 512 bytes) */
    const char* dot = NULL;
    int sawNul = 0;
    for (size_t i = 0; i < 512; ++i) {
        if (forwarderStr[i] == '\0') {
            sawNul = 1;
            break;
        }
        if (forwarderStr[i] == '.') {
            dot = &forwarderStr[i];
        }
    }

    if (!sawNul || !dot || dot == forwarderStr || *(dot + 1) == '\0') {
        return NULL;
    }

    size_t modLen = (size_t)(dot - forwarderStr);
    if (modLen >= 240) {
        return NULL;
    }

    char modNameA[260];
    WCHAR modNameW[260];
    ResZeroMem(modNameA, sizeof(modNameA));
    ResZeroMem(modNameW, sizeof(modNameW));

    int hasDot = 0;
    for (size_t i = 0; i < modLen; ++i) {
        if (forwarderStr[i] == '.') {
            hasDot = 1;
        }
        modNameA[i] = forwarderStr[i];
        modNameW[i] = (WCHAR)(unsigned char)forwarderStr[i];
    }
    modNameA[modLen] = '\0';
    modNameW[modLen] = L'\0';

    size_t fullModLen = modLen;
    if (!hasDot) {
        modNameA[fullModLen] = '.';
        modNameW[fullModLen] = L'.';
        fullModLen++;
        modNameA[fullModLen] = 'd';
        modNameW[fullModLen] = L'd';
        fullModLen++;
        modNameA[fullModLen] = 'l';
        modNameW[fullModLen] = L'l';
        fullModLen++;
        modNameA[fullModLen] = 'l';
        modNameW[fullModLen] = L'l';
        fullModLen++;
        modNameA[fullModLen] = '\0';
        modNameW[fullModLen] = L'\0';
    }

    /* Attempt resolution from already-loaded modules in PEB first */
    uint32_t targetModHash = ResHashDjb2WLen(modNameW, fullModLen, seed);
    HMODULE hTarget = ResGetModuleByHash(targetModHash, seed);
    if (!hTarget && !hasDot) {
        targetModHash = ResHashDjb2WLen(modNameW, modLen, seed);
        hTarget = ResGetModuleByHash(targetModHash, seed);
    }

    /* If not found in PEB and loading is permitted, resolve LoadLibraryA and load it */
    if (!hTarget && (flags & RES_FLAG_LOAD_FORWARDERS)) {
        HMODULE hKernel32 = ResGetModuleByHash(RES_INTERNAL_HASH_KERNEL32_DLL, RES_INTERNAL_SEED);
        if (hKernel32) {
            typedef HMODULE (WINAPI *pfnLoadLibraryA_t)(const char*);
            pfnLoadLibraryA_t pLoadLibraryA = (pfnLoadLibraryA_t)ResGetProcAddressByHashInternal(
                hKernel32,
                RES_INTERNAL_HASH_LOADLIBRARYA,
                RES_INTERNAL_SEED,
                RES_FLAG_NONE,
                0
            );
            if (pLoadLibraryA) {
                hTarget = pLoadLibraryA(modNameA);
                if (!hTarget && !hasDot) {
                    modNameA[modLen] = '\0';
                    hTarget = pLoadLibraryA(modNameA);
                }
            }
        }
    }

    if (!hTarget) {
        return NULL;
    }

    const char* sym = dot + 1;

    /* Handle ordinal forwarders formatted strictly as #Ordinal (e.g. #200) */
    if (*sym == '#') {
        uint32_t ordAcc = 0;
        const char* p = sym + 1;
        if (*p < '0' || *p > '9') {
            return NULL;
        }
        while (*p >= '0' && *p <= '9') {
            ordAcc = (ordAcc * 10U) + (uint32_t)(*p - '0');
            if (ordAcc > 0xFFFFU) {
                return NULL;
            }
            p++;
        }
        if (*p != '\0' || ordAcc == 0U) {
            return NULL;
        }
        return ResGetProcAddressByOrdinalInternal(hTarget, (WORD)ordAcc, seed, flags, depth + 1);
    }

    /* Handle named forwarders */
    uint32_t funcHash = ResHashDjb2A(sym, seed);
    return ResGetProcAddressByHashInternal(hTarget, funcHash, seed, flags, depth + 1);
}

static FARPROC ResGetProcAddressByHashInternal(
    HMODULE moduleBase,
    uint32_t functionHash,
    uint32_t seed,
    uint32_t flags,
    int depth
) {
    if (depth >= RES_MAX_FORWARDER_DEPTH) {
        return NULL;
    }

    const unsigned char* base = NULL;
    const IMAGE_EXPORT_DIRECTORY* expDir = NULL;
    DWORD expRva = 0;
    DWORD expSize = 0;

    if (!ResValidateAndGetExportDir(moduleBase, &base, &expDir, &expRva, &expSize)) {
        return NULL;
    }

    if (expDir->NumberOfNames == 0 || expDir->AddressOfNames == 0 || expDir->AddressOfNameOrdinals == 0) {
        return NULL;
    }

    const DWORD* functions = (const DWORD*)(base + expDir->AddressOfFunctions);
    const DWORD* nameRvas = (const DWORD*)(base + expDir->AddressOfNames);
    const WORD* ordinals = (const WORD*)(base + expDir->AddressOfNameOrdinals);

    for (DWORD i = 0; i < expDir->NumberOfNames; ++i) {
        if (nameRvas[i] == 0) {
            continue;
        }

        const char* funcName = (const char*)(base + nameRvas[i]);
        if (ResHashDjb2A(funcName, seed) == functionHash) {
            WORD ordIndex = ordinals[i];
            if ((DWORD)ordIndex >= expDir->NumberOfFunctions) {
                return NULL;
            }

            DWORD funcRva = functions[ordIndex];
            if (funcRva == 0) {
                return NULL;
            }

            if (funcRva >= expRva && (funcRva - expRva) < expSize) {
                const char* fwdStr = (const char*)(base + funcRva);
                return ResResolveForwarder(fwdStr, seed, flags, depth);
            }

            return (FARPROC)(uintptr_t)(base + funcRva);
        }
    }

    return NULL;
}

static FARPROC ResGetProcAddressByOrdinalInternal(
    HMODULE moduleBase,
    WORD ordinal,
    uint32_t seed,
    uint32_t flags,
    int depth
) {
    if (depth >= RES_MAX_FORWARDER_DEPTH) {
        return NULL;
    }

    const unsigned char* base = NULL;
    const IMAGE_EXPORT_DIRECTORY* expDir = NULL;
    DWORD expRva = 0;
    DWORD expSize = 0;

    if (!ResValidateAndGetExportDir(moduleBase, &base, &expDir, &expRva, &expSize)) {
        return NULL;
    }

    if (ordinal < expDir->Base) {
        return NULL;
    }

    DWORD ordIndex = (DWORD)ordinal - expDir->Base;
    if (ordIndex >= expDir->NumberOfFunctions) {
        return NULL;
    }

    const DWORD* functions = (const DWORD*)(base + expDir->AddressOfFunctions);
    DWORD funcRva = functions[ordIndex];
    if (funcRva == 0) {
        return NULL;
    }

    if (funcRva >= expRva && (funcRva - expRva) < expSize) {
        const char* fwdStr = (const char*)(base + funcRva);
        return ResResolveForwarder(fwdStr, seed, flags, depth);
    }

    return (FARPROC)(uintptr_t)(base + funcRva);
}

FARPROC ResGetProcAddressByHash(HMODULE moduleBase, uint32_t functionHash, uint32_t seed) {
    return ResGetProcAddressByHashEx(moduleBase, functionHash, seed, RES_FLAG_LOAD_FORWARDERS);
}

FARPROC ResGetProcAddressByHashEx(HMODULE moduleBase, uint32_t functionHash, uint32_t seed, uint32_t flags) {
    return ResGetProcAddressByHashInternal(moduleBase, functionHash, seed, flags, 0);
}

FARPROC ResGetProcAddressByOrdinal(HMODULE moduleBase, WORD ordinal, uint32_t seed) {
    return ResGetProcAddressByOrdinalEx(moduleBase, ordinal, seed, RES_FLAG_LOAD_FORWARDERS);
}

FARPROC ResGetProcAddressByOrdinalEx(HMODULE moduleBase, WORD ordinal, uint32_t seed, uint32_t flags) {
    return ResGetProcAddressByOrdinalInternal(moduleBase, ordinal, seed, flags, 0);
}
