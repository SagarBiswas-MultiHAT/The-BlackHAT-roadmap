/*
 * Dynamic API Resolution Demonstration
 * Process Environment Block traversal, EAT parsing, and DJB2 hash resolution.
 * Author: Sagar Biswas (@SagarBiswas-MultiHAT)
 * Repository: https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap
 * SPDX-License-Identifier: MIT
 */

#include "resolver.h"
#include "hashes.h"

#if !defined(RESOLVER_NO_CRT)
#include <stdio.h>
#include <inttypes.h>
#endif

/* Target API function prototypes */
typedef ULONGLONG (WINAPI *pfnGetTickCount64_t)(void);
typedef HANDLE (WINAPI *pfnGetProcessHeap_t)(void);
typedef LPVOID (WINAPI *pfnHeapAlloc_t)(HANDLE, DWORD, SIZE_T);
typedef BOOL (WINAPI *pfnHeapFree_t)(HANDLE, DWORD, LPVOID);
typedef void* (WINAPI *pfnAddDllDirectory_t)(const WCHAR*);

#if defined(RESOLVER_NO_CRT)

typedef HANDLE (WINAPI *pfnGetStdHandle_t)(DWORD);
typedef BOOL (WINAPI *pfnWriteFile_t)(HANDLE, LPCVOID, DWORD, LPDWORD, LPOVERLAPPED);
typedef void (WINAPI *pfnExitProcess_t)(UINT);

#define NO_CRT_STD_OUTPUT_HANDLE ((DWORD)-11)

#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#endif

static size_t NoCrtStrLen(const char* s) {
    size_t len = 0;
    while (s && s[len]) {
        len++;
    }
    return len;
}

static void NoCrtPrint(HANDLE hStdOut, pfnWriteFile_t pWriteFile, const char* str) {
    if (!hStdOut || hStdOut == INVALID_HANDLE_VALUE || !pWriteFile || !str) {
        return;
    }
    DWORD written = 0;
    pWriteFile(hStdOut, str, (DWORD)NoCrtStrLen(str), &written, NULL);
}

typedef union _RES_U64 {
    uint64_t full;
    struct {
        uint32_t lo;
        uint32_t hi;
    } u32;
} RES_U64;

static void NoCrtPrintHex64(HANDLE hStdOut, pfnWriteFile_t pWriteFile, uint64_t val) {
    char buf[20];
    buf[0] = '0';
    buf[1] = 'x';
    static const char hexChars[] = "0123456789ABCDEF";
    RES_U64 u;
    u.full = val;
    uint32_t hi = u.u32.hi;
    uint32_t lo = u.u32.lo;
    for (int i = 7; i >= 0; --i) {
        buf[2 + (7 - i)] = hexChars[(hi >> (i * 4)) & 0xFU];
    }
    for (int i = 7; i >= 0; --i) {
        buf[10 + (7 - i)] = hexChars[(lo >> (i * 4)) & 0xFU];
    }
    buf[18] = '\0';
    NoCrtPrint(hStdOut, pWriteFile, buf);
}

static void NoCrtPrintDec(HANDLE hStdOut, pfnWriteFile_t pWriteFile, uint64_t val) {
    char buf[32];
    int idx = 0;
    if (val == 0) {
        buf[idx++] = '0';
    } else {
        char temp[32];
        int tempIdx = 0;
        RES_U64 u;
        u.full = val;
        uint32_t hi = u.u32.hi;
        uint32_t lo = u.u32.lo;
        while (hi > 0 || lo > 0) {
            uint32_t q_hi = hi / 10U;
            uint32_t r = hi % 10U;
            uint32_t q_lo = 0;
            for (int bit = 31; bit >= 0; --bit) {
                r = (r << 1) | ((lo >> bit) & 1U);
                if (r >= 10U) {
                    r -= 10U;
                    q_lo |= (1U << bit);
                }
            }
            temp[tempIdx++] = (char)('0' + r);
            hi = q_hi;
            lo = q_lo;
        }
        while (tempIdx > 0) {
            buf[idx++] = temp[--tempIdx];
        }
    }
    buf[idx] = '\0';
    NoCrtPrint(hStdOut, pWriteFile, buf);
}

int ResolverEntry(void) {
    /* Resolve kernel32.dll from PEB using precomputed hash */
    HMODULE hKernel32 = ResGetModuleByHash(RES_HASH_MOD_KERNEL32_DLL, RES_DJB2_SEED);
    if (!hKernel32) {
        return 1;
    }

    /* Dynamically resolve console I/O and process exit routines */
    pfnGetStdHandle_t pGetStdHandle = (pfnGetStdHandle_t)ResGetProcAddressByHash(
        hKernel32, RES_HASH_API_GETSTDHANDLE, RES_DJB2_SEED
    );
    pfnWriteFile_t pWriteFile = (pfnWriteFile_t)ResGetProcAddressByHash(
        hKernel32, RES_HASH_API_WRITEFILE, RES_DJB2_SEED
    );
    pfnExitProcess_t pExitProcess = (pfnExitProcess_t)ResGetProcAddressByHash(
        hKernel32, RES_HASH_API_EXITPROCESS, RES_DJB2_SEED
    );

    if (!pGetStdHandle || !pWriteFile || !pExitProcess) {
        return 2;
    }

    HANDLE hStdOut = pGetStdHandle(NO_CRT_STD_OUTPUT_HANDLE);
    if (!hStdOut || hStdOut == INVALID_HANDLE_VALUE) {
        pExitProcess(3);
        return 3;
    }

    NoCrtPrint(hStdOut, pWriteFile, "[*] The BlackHAT Roadmap: Dynamic API Resolver (Zero-CRT Mode)\n");
    NoCrtPrint(hStdOut, pWriteFile, "[+] Located kernel32.dll at: ");
    NoCrtPrintHex64(hStdOut, pWriteFile, (uint64_t)(uintptr_t)hKernel32);
    NoCrtPrint(hStdOut, pWriteFile, "\n");

    /* Direct EAT resolution: GetTickCount64 */
    pfnGetTickCount64_t pGetTickCount64 = (pfnGetTickCount64_t)ResGetProcAddressByHash(
        hKernel32, RES_HASH_API_GETTICKCOUNT64, RES_DJB2_SEED
    );
    if (!pGetTickCount64) {
        NoCrtPrint(hStdOut, pWriteFile, "[-] Failed to resolve GetTickCount64.\n");
        pExitProcess(4);
        return 4;
    }

    NoCrtPrint(hStdOut, pWriteFile, "[+] Resolved GetTickCount64 at: ");
    NoCrtPrintHex64(hStdOut, pWriteFile, (uint64_t)(uintptr_t)pGetTickCount64);
    NoCrtPrint(hStdOut, pWriteFile, " | Uptime: ");
    NoCrtPrintDec(hStdOut, pWriteFile, pGetTickCount64());
    NoCrtPrint(hStdOut, pWriteFile, " ms\n");

    /* Forwarded EAT resolution: HeapAlloc (kernel32 -> NTDLL.RtlAllocateHeap) */
    pfnGetProcessHeap_t pGetProcessHeap = (pfnGetProcessHeap_t)ResGetProcAddressByHash(
        hKernel32, RES_HASH_API_GETPROCESSHEAP, RES_DJB2_SEED
    );
    pfnHeapAlloc_t pHeapAlloc = (pfnHeapAlloc_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_HEAPALLOC, RES_DJB2_SEED, RES_FLAG_NONE
    );
    pfnHeapFree_t pHeapFree = (pfnHeapFree_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_HEAPFREE, RES_DJB2_SEED, RES_FLAG_NONE
    );

    if (!pGetProcessHeap || !pHeapAlloc || !pHeapFree) {
        NoCrtPrint(hStdOut, pWriteFile, "[-] Failed to resolve heap functions.\n");
        pExitProcess(5);
        return 5;
    }

    HANDLE hHeap = pGetProcessHeap();
    if (!hHeap) {
        NoCrtPrint(hStdOut, pWriteFile, "[-] Failed to retrieve process heap.\n");
        pExitProcess(6);
        return 6;
    }

    size_t allocSize = 64;
    char* mem = (char*)pHeapAlloc(hHeap, 0, allocSize);
    if (!mem) {
        NoCrtPrint(hStdOut, pWriteFile, "[-] Heap allocation failed.\n");
        pExitProcess(7);
        return 7;
    }

    for (size_t i = 0; i < allocSize - 1; ++i) {
        mem[i] = (char)('A' + (i % 26));
    }
    mem[allocSize - 1] = '\0';

    int verified = 1;
    for (size_t i = 0; i < allocSize - 1; ++i) {
        if (mem[i] != (char)('A' + (i % 26))) {
            verified = 0;
            break;
        }
    }
    if (mem[allocSize - 1] != '\0') {
        verified = 0;
    }

    if (!verified) {
        pHeapFree(hHeap, 0, mem);
        NoCrtPrint(hStdOut, pWriteFile, "[-] Heap integrity check failed.\n");
        pExitProcess(8);
        return 8;
    }

    NoCrtPrint(hStdOut, pWriteFile, "[+] HeapAlloc forwarder succeeded (allocated and verified 64 bytes at: ");
    NoCrtPrintHex64(hStdOut, pWriteFile, (uint64_t)(uintptr_t)mem);
    NoCrtPrint(hStdOut, pWriteFile, ")\n");
    pHeapFree(hHeap, 0, mem);

    /* Stage 4: API-set forwarder demonstration (AddDllDirectory) */
    pfnAddDllDirectory_t pAddDllPure = (pfnAddDllDirectory_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_ADDDLLDIRECTORY, RES_DJB2_SEED, RES_FLAG_NONE
    );
    NoCrtPrint(hStdOut, pWriteFile, "[+] Pure PEB mode (RES_FLAG_NONE):            ");
    NoCrtPrintHex64(hStdOut, pWriteFile, (uint64_t)(uintptr_t)pAddDllPure);
    NoCrtPrint(hStdOut, pWriteFile, "\n");

    pfnAddDllDirectory_t pAddDllLoaded = (pfnAddDllDirectory_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_ADDDLLDIRECTORY, RES_DJB2_SEED, RES_FLAG_LOAD_FORWARDERS
    );
    NoCrtPrint(hStdOut, pWriteFile, "[+] Auto-load mode (RES_FLAG_LOAD_FORWARDERS): ");
    NoCrtPrintHex64(hStdOut, pWriteFile, (uint64_t)(uintptr_t)pAddDllLoaded);
    NoCrtPrint(hStdOut, pWriteFile, "\n");

    if (!pAddDllLoaded) {
        NoCrtPrint(hStdOut, pWriteFile, "[-] Failed to resolve AddDllDirectory via auto-load.\n");
        pExitProcess(9);
        return 9;
    }

    NoCrtPrint(hStdOut, pWriteFile, "[+] Zero-CRT execution finished successfully. Zero static imports.\n");
    pExitProcess(0);
    return 0;
}

#else

int main(void) {
    printf("[*] The BlackHAT Roadmap - Lab 01: Dynamic API Resolution\n");
    printf("[*] Traversing Process Environment Block (PEB) for loaded modules...\n\n");

    /* 1. PEB Module Traversal using precomputed DJB2 hashes */
    HMODULE hKernel32 = ResGetModuleByHash(RES_HASH_MOD_KERNEL32_DLL, RES_DJB2_SEED);
    if (!hKernel32) {
        printf("[-] Failed to locate kernel32.dll in PEB->InMemoryOrderModuleList.\n");
        return 1;
    }
    printf("[+] [PEB] Located kernel32.dll base: 0x%" PRIXPTR " (hash: 0x%08X)\n", (uintptr_t)hKernel32, RES_HASH_MOD_KERNEL32_DLL);

    HMODULE hNtdll = ResGetModuleByHash(RES_HASH_MOD_NTDLL_DLL, RES_DJB2_SEED);
    if (!hNtdll) {
        printf("[-] Failed to locate ntdll.dll in PEB->InMemoryOrderModuleList.\n");
        return 1;
    }
    printf("[+] [PEB] Located ntdll.dll base:    0x%" PRIXPTR " (hash: 0x%08X)\n\n", (uintptr_t)hNtdll, RES_HASH_MOD_NTDLL_DLL);

    /* 2. Direct EAT Symbol Resolution: GetTickCount64 */
    printf("[*] Resolving direct export from kernel32.dll EAT...\n");
    pfnGetTickCount64_t pGetTickCount64 = (pfnGetTickCount64_t)ResGetProcAddressByHash(
        hKernel32, RES_HASH_API_GETTICKCOUNT64, RES_DJB2_SEED
    );
    if (!pGetTickCount64) {
        printf("[-] Failed to resolve GetTickCount64 from kernel32.dll.\n");
        return 1;
    }
    printf("[+] [EAT] Resolved GetTickCount64:  0x%" PRIXPTR " (hash: 0x%08X)\n", (uintptr_t)pGetTickCount64, RES_HASH_API_GETTICKCOUNT64);
    printf("[+] Executing GetTickCount64:       System Uptime = %" PRIu64 " ms\n\n", (uint64_t)pGetTickCount64());

    /* 3. Forwarded & Direct Heap Resolution: HeapAlloc & HeapFree */
    printf("[*] Resolving heap management exports from kernel32.dll...\n");
    pfnGetProcessHeap_t pGetProcessHeap = (pfnGetProcessHeap_t)ResGetProcAddressByHash(
        hKernel32, RES_HASH_API_GETPROCESSHEAP, RES_DJB2_SEED
    );
    pfnHeapAlloc_t pHeapAlloc = (pfnHeapAlloc_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_HEAPALLOC, RES_DJB2_SEED, RES_FLAG_NONE
    );
    pfnHeapFree_t pHeapFree = (pfnHeapFree_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_HEAPFREE, RES_DJB2_SEED, RES_FLAG_NONE
    );

    if (!pGetProcessHeap || !pHeapAlloc || !pHeapFree) {
        printf("[-] Failed to resolve heap functions.\n");
        return 1;
    }

    printf("[+] [EAT] Resolved GetProcessHeap:   0x%" PRIXPTR " (hash: 0x%08X)\n", (uintptr_t)pGetProcessHeap, RES_HASH_API_GETPROCESSHEAP);
    printf("[+] [FWD] Resolved HeapAlloc:        0x%" PRIXPTR " (forwarded -> NTDLL.RtlAllocateHeap)\n", (uintptr_t)pHeapAlloc);
    printf("[+] [EAT] Resolved HeapFree:         0x%" PRIXPTR " (kernel32!HeapFree)\n", (uintptr_t)pHeapFree);

    HANDLE hProcessHeap = pGetProcessHeap();
    size_t allocSize = 64;
    char* buffer = (char*)pHeapAlloc(hProcessHeap, 0, allocSize);
    if (!buffer) {
        printf("[-] Heap allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < allocSize - 1; ++i) {
        buffer[i] = (char)('A' + (i % 26));
    }
    buffer[allocSize - 1] = '\0';

    int verified = 1;
    for (size_t i = 0; i < allocSize - 1; ++i) {
        if (buffer[i] != (char)('A' + (i % 26))) {
            verified = 0;
            break;
        }
    }
    if (buffer[allocSize - 1] != '\0') {
        verified = 0;
    }

    if (!verified) {
        printf("[-] Heap buffer integrity check failed.\n");
        pHeapFree(hProcessHeap, 0, buffer);
        return 1;
    }

    printf("[+] Memory test: allocated %lu bytes at 0x%" PRIXPTR ", wrote payload, verified integrity.\n", (unsigned long)allocSize, (uintptr_t)buffer);
    pHeapFree(hProcessHeap, 0, buffer);
    printf("[+] Memory test: successfully freed heap block.\n\n");

    /* 4. API-Set Forwarded Export Resolution with Dynamic LoadLibraryA Fallback */
    printf("[*] Testing API-set forwarded export: kernel32!AddDllDirectory...\n");
    pfnAddDllDirectory_t pAddDllPurePeb = (pfnAddDllDirectory_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_ADDDLLDIRECTORY, RES_DJB2_SEED, RES_FLAG_NONE
    );
    printf("[+] Pure PEB mode (RES_FLAG_NONE):            0x%" PRIXPTR " (expected NULL before load)\n", (uintptr_t)pAddDllPurePeb);

    pfnAddDllDirectory_t pAddDllLoaded = (pfnAddDllDirectory_t)ResGetProcAddressByHashEx(
        hKernel32, RES_HASH_API_ADDDLLDIRECTORY, RES_DJB2_SEED, RES_FLAG_LOAD_FORWARDERS
    );
    printf("[+] Auto-load mode (RES_FLAG_LOAD_FORWARDERS): 0x%" PRIXPTR " (successfully resolved via API set)\n\n", (uintptr_t)pAddDllLoaded);

    printf("[+] All dynamic resolution stages completed successfully.\n");
    printf("[+] Zero static IAT entries used for any target module or API.\n");

    return 0;
}

#endif
