/*
 * Unit and Integration Test Suite for Dynamic API Resolver
 * Author: Sagar Biswas (@SagarBiswas-MultiHAT)
 * Repository: https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap
 * SPDX-License-Identifier: MIT
 */

#include "../resolver.h"
#include "../hashes.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>

static int g_testsRun = 0;
static int g_testsPassed = 0;

#define TEST_ASSERT(cond, msg) do { \
    g_testsRun++; \
    if (cond) { \
        g_testsPassed++; \
        printf("  [PASS] %s\n", msg); \
    } else { \
        printf("  [FAIL] %s (Line %d)\n", msg, __LINE__); \
    } \
} while (0)

/* Safe string copy helper avoiding MSVC C4996 warnings under /W4 /WX */
static void TestCopyAscii(char* dest, size_t destSize, const char* src) {
    if (!dest || destSize == 0 || !src) {
        return;
    }
    size_t i = 0;
    while (i + 1 < destSize && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

/* ========================================================================= */
/* Suite 1: Hash Algorithm Primitives & Precomputed Constants                */
/* ========================================================================= */
static void TestHashPrimitives(void) {
    printf("[*] Running Suite 1: Hash Primitives & Constants...\n");

    /* Empty string check */
    TEST_ASSERT(ResHashDjb2A("", RES_DJB2_SEED) == RES_DJB2_SEED, "HashDjb2A empty string returns seed");
    TEST_ASSERT(ResHashDjb2W(L"", RES_DJB2_SEED) == RES_DJB2_SEED, "HashDjb2W empty string returns seed");
    TEST_ASSERT(ResHashDjb2WLen(L"anything", 0, RES_DJB2_SEED) == RES_DJB2_SEED, "HashDjb2WLen count 0 returns seed");

    /* Null string defensive checks */
    TEST_ASSERT(ResHashDjb2A(NULL, RES_DJB2_SEED) == 0, "HashDjb2A NULL returns 0");
    TEST_ASSERT(ResHashDjb2W(NULL, RES_DJB2_SEED) == 0, "HashDjb2W NULL returns 0");
    TEST_ASSERT(ResHashDjb2WLen(NULL, 10, RES_DJB2_SEED) == 0, "HashDjb2WLen NULL returns 0");

    /* Unsigned byte high-bit (>= 0x80) sign extension test */
    const char highBytes[] = {(char)0x80, (char)0xFF, (char)0xAA, '\0'};
    uint32_t expectedHigh = RES_DJB2_SEED;
    expectedHigh = ((expectedHigh << 5) + expectedHigh) + 0x80U;
    expectedHigh = ((expectedHigh << 5) + expectedHigh) + 0xFFU;
    expectedHigh = ((expectedHigh << 5) + expectedHigh) + 0xAAU;
    TEST_ASSERT(ResHashDjb2A(highBytes, RES_DJB2_SEED) == expectedHigh, "HashDjb2A handles high-bit bytes as unsigned");

    /* Wide string case-insensitivity */
    uint32_t hModLower = ResHashDjb2W(L"kernel32.dll", RES_DJB2_SEED);
    uint32_t hModUpper = ResHashDjb2W(L"KERNEL32.DLL", RES_DJB2_SEED);
    uint32_t hModMixed = ResHashDjb2W(L"Kernel32.Dll", RES_DJB2_SEED);
    TEST_ASSERT(hModLower == hModUpper && hModLower == hModMixed, "HashDjb2W is case-insensitive for module names");
    TEST_ASSERT(hModLower == RES_HASH_MOD_KERNEL32_DLL, "HashDjb2W matches RES_HASH_MOD_KERNEL32_DLL");

    /* Counted UNICODE_STRING length-bounded test */
    const WCHAR paddedBuffer[] = L"kernel32.dllTRAILING_GARBAGE";
    uint32_t hLenBounded = ResHashDjb2WLen(paddedBuffer, 12, RES_DJB2_SEED);
    TEST_ASSERT(hLenBounded == RES_HASH_MOD_KERNEL32_DLL, "HashDjb2WLen hashes exact charCount without relying on NUL terminator");

    /* Precomputed header hashes verification against RES_DJB2_SEED */
    TEST_ASSERT(ResHashDjb2W(L"ntdll.dll", RES_DJB2_SEED) == RES_HASH_MOD_NTDLL_DLL, "Verify RES_HASH_MOD_NTDLL_DLL");
    TEST_ASSERT(ResHashDjb2W(L"kernelbase.dll", RES_DJB2_SEED) == RES_HASH_MOD_KERNELBASE_DLL, "Verify RES_HASH_MOD_KERNELBASE_DLL");

    TEST_ASSERT(ResHashDjb2A("LoadLibraryA", RES_DJB2_SEED) == RES_HASH_API_LOADLIBRARYA, "Verify RES_HASH_API_LOADLIBRARYA");
    TEST_ASSERT(ResHashDjb2A("GetProcAddress", RES_DJB2_SEED) == RES_HASH_API_GETPROCADDRESS, "Verify RES_HASH_API_GETPROCADDRESS");
    TEST_ASSERT(ResHashDjb2A("ExitProcess", RES_DJB2_SEED) == RES_HASH_API_EXITPROCESS, "Verify RES_HASH_API_EXITPROCESS");
    TEST_ASSERT(ResHashDjb2A("GetTickCount", RES_DJB2_SEED) == RES_HASH_API_GETTICKCOUNT, "Verify RES_HASH_API_GETTICKCOUNT");
    TEST_ASSERT(ResHashDjb2A("GetTickCount64", RES_DJB2_SEED) == RES_HASH_API_GETTICKCOUNT64, "Verify RES_HASH_API_GETTICKCOUNT64");
    TEST_ASSERT(ResHashDjb2A("GetProcessHeap", RES_DJB2_SEED) == RES_HASH_API_GETPROCESSHEAP, "Verify RES_HASH_API_GETPROCESSHEAP");
    TEST_ASSERT(ResHashDjb2A("HeapAlloc", RES_DJB2_SEED) == RES_HASH_API_HEAPALLOC, "Verify RES_HASH_API_HEAPALLOC");
    TEST_ASSERT(ResHashDjb2A("HeapFree", RES_DJB2_SEED) == RES_HASH_API_HEAPFREE, "Verify RES_HASH_API_HEAPFREE");
    TEST_ASSERT(ResHashDjb2A("AddDllDirectory", RES_DJB2_SEED) == RES_HASH_API_ADDDLLDIRECTORY, "Verify RES_HASH_API_ADDDLLDIRECTORY");
    TEST_ASSERT(ResHashDjb2A("GetStdHandle", RES_DJB2_SEED) == RES_HASH_API_GETSTDHANDLE, "Verify RES_HASH_API_GETSTDHANDLE");
    TEST_ASSERT(ResHashDjb2A("WriteFile", RES_DJB2_SEED) == RES_HASH_API_WRITEFILE, "Verify RES_HASH_API_WRITEFILE");
    TEST_ASSERT(ResHashDjb2A("GUIDFromStringW", RES_DJB2_SEED) == RES_HASH_API_GUIDFROMSTRINGW, "Verify RES_HASH_API_GUIDFROMSTRINGW");

    /* Custom seed independence */
    uint32_t customSeed = (RES_DJB2_SEED == 0x12345678U) ? 0x87654321U : 0x12345678U;
    uint32_t hCustom = ResHashDjb2A("GetTickCount64", customSeed);
    TEST_ASSERT(hCustom != RES_HASH_API_GETTICKCOUNT64, "Custom seed produces distinct hash value");
}

/* ========================================================================= */
/* Suite 2: Live PEB Traversal Cross-Checks                                  */
/* ========================================================================= */
static void TestLivePebTraversal(void) {
    printf("[*] Running Suite 2: Live PEB Traversal Cross-Checks...\n");

    PPEB peb = ResGetCurrentPeb();
    TEST_ASSERT(peb != NULL, "ResGetCurrentPeb returns non-NULL PEB pointer");
    if (peb) {
        TEST_ASSERT(peb->Ldr != NULL, "PEB->Ldr pointer is valid");
    }

    HMODULE hK32Expected = GetModuleHandleW(L"kernel32.dll");
    HMODULE hK32Resolved = ResGetModuleByHash(RES_HASH_MOD_KERNEL32_DLL, RES_DJB2_SEED);
    TEST_ASSERT(hK32Resolved != NULL && hK32Resolved == hK32Expected, "ResGetModuleByHash matches GetModuleHandleW(kernel32.dll)");

    HMODULE hNtdllExpected = GetModuleHandleW(L"ntdll.dll");
    HMODULE hNtdllResolved = ResGetModuleByHash(RES_HASH_MOD_NTDLL_DLL, RES_DJB2_SEED);
    TEST_ASSERT(hNtdllResolved != NULL && hNtdllResolved == hNtdllExpected, "ResGetModuleByHash matches GetModuleHandleW(ntdll.dll)");

    HMODULE hKbExpected = GetModuleHandleW(L"kernelbase.dll");
    HMODULE hKbResolved = ResGetModuleByHash(RES_HASH_MOD_KERNELBASE_DLL, RES_DJB2_SEED);
    TEST_ASSERT(hKbResolved != NULL && hKbResolved == hKbExpected, "ResGetModuleByHash matches GetModuleHandleW(kernelbase.dll)");

    /* Non-existent module */
    HMODULE hMissing = ResGetModuleByHash(0xDEADBEEFU, RES_DJB2_SEED);
    TEST_ASSERT(hMissing == NULL, "ResGetModuleByHash returns NULL for unknown module hash");
}

/* ========================================================================= */
/* Suite 3: Live EAT & Forwarded Export Cross-Checks                         */
/* ========================================================================= */
static void TestLiveEatAndForwarders(void) {
    printf("[*] Running Suite 3: Live EAT & Forwarded Export Cross-Checks...\n");

    HMODULE hK32 = ResGetModuleByHash(RES_HASH_MOD_KERNEL32_DLL, RES_DJB2_SEED);
    HMODULE hNtdll = ResGetModuleByHash(RES_HASH_MOD_NTDLL_DLL, RES_DJB2_SEED);

    /* 1. Direct Export: GetTickCount64 */
    FARPROC pExpectedTick = GetProcAddress(hK32, "GetTickCount64");
    FARPROC pResolvedTick = ResGetProcAddressByHash(hK32, RES_HASH_API_GETTICKCOUNT64, RES_DJB2_SEED);
    TEST_ASSERT(pResolvedTick != NULL && pResolvedTick == pExpectedTick, "Direct export GetTickCount64 matches GetProcAddress");

    /* 2. Direct Export: GetProcessHeap */
    FARPROC pExpectedHeap = GetProcAddress(hK32, "GetProcessHeap");
    FARPROC pResolvedHeap = ResGetProcAddressByHash(hK32, RES_HASH_API_GETPROCESSHEAP, RES_DJB2_SEED);
    TEST_ASSERT(pResolvedHeap != NULL && pResolvedHeap == pExpectedHeap, "Direct export GetProcessHeap matches GetProcAddress");

    /* 3. PEB-Only Forwarded Export: HeapAlloc (kernel32 -> NTDLL.RtlAllocateHeap) */
    FARPROC pExpectedAlloc = GetProcAddress(hK32, "HeapAlloc");
    FARPROC pExpectedRtlAlloc = GetProcAddress(hNtdll, "RtlAllocateHeap");
    FARPROC pResolvedAlloc = ResGetProcAddressByHashEx(hK32, RES_HASH_API_HEAPALLOC, RES_DJB2_SEED, RES_FLAG_NONE);
    TEST_ASSERT(pResolvedAlloc != NULL && pResolvedAlloc == pExpectedAlloc, "Forwarded export HeapAlloc matches GetProcAddress(kernel32, HeapAlloc)");
    TEST_ASSERT(pResolvedAlloc == pExpectedRtlAlloc, "Forwarded export HeapAlloc resolves directly to RtlAllocateHeap");

    /* 4. Direct Export: HeapFree (kernel32) */
    FARPROC pExpectedFree = GetProcAddress(hK32, "HeapFree");
    FARPROC pResolvedFree = ResGetProcAddressByHashEx(hK32, RES_HASH_API_HEAPFREE, RES_DJB2_SEED, RES_FLAG_NONE);
    TEST_ASSERT(pResolvedFree != NULL && pResolvedFree == pExpectedFree, "Export HeapFree matches GetProcAddress(kernel32, HeapFree)");

    /* 5. API-Set Forwarded Export: AddDllDirectory */
    FARPROC pAddDllNone = ResGetProcAddressByHashEx(hK32, RES_HASH_API_ADDDLLDIRECTORY, RES_DJB2_SEED, RES_FLAG_NONE);
    FARPROC pResolvedAddDllLoaded = ResGetProcAddressByHashEx(hK32, RES_HASH_API_ADDDLLDIRECTORY, RES_DJB2_SEED, RES_FLAG_LOAD_FORWARDERS);
    FARPROC pExpectedAddDll = GetProcAddress(hK32, "AddDllDirectory");
    TEST_ASSERT(pAddDllNone == NULL || pAddDllNone == pExpectedAddDll, "API-set forwarder AddDllDirectory handled safely under RES_FLAG_NONE");
    TEST_ASSERT(pResolvedAddDllLoaded != NULL && pResolvedAddDllLoaded == pExpectedAddDll, "API-set forwarder AddDllDirectory matches GetProcAddress under RES_FLAG_LOAD_FORWARDERS");

    /* 6. Real Windows Ordinal Forwarder: shlwapi!GUIDFromStringW -> SHCORE.#200 */
    HMODULE hShlwapi = LoadLibraryA("shlwapi.dll");
    TEST_ASSERT(hShlwapi != NULL, "Loaded shlwapi.dll for real forwarder test");
    if (hShlwapi) {
        /* Resolve via forwarder BEFORE GetProcAddress to verify dynamic loading of SHCORE.DLL */
        FARPROC pResolvedGuid = ResGetProcAddressByHashEx(hShlwapi, RES_HASH_API_GUIDFROMSTRINGW, RES_DJB2_SEED, RES_FLAG_LOAD_FORWARDERS);
        FARPROC pExpectedGuid = GetProcAddress(hShlwapi, "GUIDFromStringW");
        TEST_ASSERT(pResolvedGuid != NULL && pResolvedGuid == pExpectedGuid, "Real ordinal forwarder shlwapi!GUIDFromStringW -> SHCORE.#200 matches GetProcAddress");

        /* Direct ordinal lookup on SHCORE.#200 via ResGetProcAddressByOrdinal / ResGetProcAddressByOrdinalEx */
        HMODULE hShcore = GetModuleHandleA("SHCORE.DLL");
        TEST_ASSERT(hShcore != NULL, "SHCORE.DLL is loaded after forwarder resolution");
        if (hShcore) {
            FARPROC pShcore200Ex = ResGetProcAddressByOrdinalEx(hShcore, 200, RES_DJB2_SEED, RES_FLAG_LOAD_FORWARDERS);
            TEST_ASSERT(pShcore200Ex != NULL && pShcore200Ex == pExpectedGuid, "Direct ordinal lookup on SHCORE.#200 matches GUIDFromStringW");

            FARPROC pShcore200 = ResGetProcAddressByOrdinal(hShcore, 200, RES_DJB2_SEED);
            TEST_ASSERT(pShcore200 != NULL && pShcore200 == pExpectedGuid, "ResGetProcAddressByOrdinal convenience wrapper matches GUIDFromStringW");
        }
        FreeLibrary(hShlwapi);
    }
}

/* ========================================================================= */
/* Suite 4: Defensive Parsing & Synthetic In-Memory PE Edge Cases           */
/* ========================================================================= */

typedef union _SYNTH_PE_BUFFER {
    uint64_t alignDummy;
    unsigned char bytes[4096];
} SYNTH_PE_BUFFER;

static SYNTH_PE_BUFFER g_synthPe;
#define peBuf (g_synthPe.bytes)

static void TestDefensiveAndSyntheticPe(void) {
    printf("[*] Running Suite 4: Defensive & Synthetic PE Edge Cases...\n");

    /* Null base checks */
    TEST_ASSERT(ResGetProcAddressByHash(NULL, 0x1234, RES_DJB2_SEED) == NULL, "ResGetProcAddressByHash returns NULL for NULL base");
    TEST_ASSERT(ResGetProcAddressByOrdinal(NULL, 1, RES_DJB2_SEED) == NULL, "ResGetProcAddressByOrdinal returns NULL for NULL base");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(NULL, 1, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "ResGetProcAddressByOrdinalEx returns NULL for NULL base");

    /* Corrupted DOS header */
    IMAGE_DOS_HEADER badDos;
    memset(&badDos, 0, sizeof(badDos));
    badDos.e_magic = 0x1111; /* Corrupted magic */
    badDos.e_lfanew = 0x80;
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)&badDos, 0x1234, RES_DJB2_SEED) == NULL, "Rejects invalid DOS signature");

    /* Out-of-bounds e_lfanew */
    badDos.e_magic = IMAGE_DOS_SIGNATURE;
    badDos.e_lfanew = 0x04; /* Smaller than sizeof(IMAGE_DOS_HEADER) */
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)&badDos, 0x1234, RES_DJB2_SEED) == NULL, "Rejects e_lfanew smaller than DOS header");

    badDos.e_lfanew = 0x20000; /* Excessively large e_lfanew */
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)&badDos, 0x1234, RES_DJB2_SEED) == NULL, "Rejects excessively large e_lfanew");

    /* Malformed NT Headers defensive checks */
    SYNTH_PE_BUFFER badNtBuf;
    memset(&badNtBuf, 0, sizeof(badNtBuf));
    IMAGE_DOS_HEADER* pBadNtDos = (IMAGE_DOS_HEADER*)badNtBuf.bytes;
    pBadNtDos->e_magic = IMAGE_DOS_SIGNATURE;
    pBadNtDos->e_lfanew = 0x80;

    IMAGE_NT_HEADERS* pBadNt = (IMAGE_NT_HEADERS*)(badNtBuf.bytes + 0x80);
    pBadNt->Signature = 0x1234; /* Invalid signature */
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)badNtBuf.bytes, 0x1234, RES_DJB2_SEED) == NULL, "Rejects invalid NT signature");

    pBadNt->Signature = IMAGE_NT_SIGNATURE;
    pBadNt->OptionalHeader.Magic = 0x9999; /* Invalid Magic */
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)badNtBuf.bytes, 0x1234, RES_DJB2_SEED) == NULL, "Rejects invalid OptionalHeader.Magic");

    pBadNt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR_MAGIC;
    pBadNt->OptionalHeader.NumberOfRvaAndSizes = 0; /* Zero data directories */
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)badNtBuf.bytes, 0x1234, RES_DJB2_SEED) == NULL, "Rejects NumberOfRvaAndSizes == 0");

    pBadNt->OptionalHeader.NumberOfRvaAndSizes = 16;
    pBadNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress = 0;
    pBadNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size = 0;
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)badNtBuf.bytes, 0x1234, RES_DJB2_SEED) == NULL, "Rejects zero Export RVA and Size");

    /* Zero NumberOfFunctions or AddressOfFunctions */
    SYNTH_PE_BUFFER zeroFuncPe;
    memset(&zeroFuncPe, 0, sizeof(zeroFuncPe));
    IMAGE_DOS_HEADER* pZfDos = (IMAGE_DOS_HEADER*)zeroFuncPe.bytes;
    pZfDos->e_magic = IMAGE_DOS_SIGNATURE;
    pZfDos->e_lfanew = 0x80;
    IMAGE_NT_HEADERS* pZfNt = (IMAGE_NT_HEADERS*)(zeroFuncPe.bytes + 0x80);
    pZfNt->Signature = IMAGE_NT_SIGNATURE;
    pZfNt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR_MAGIC;
    pZfNt->OptionalHeader.NumberOfRvaAndSizes = 16;
    pZfNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress = 0x200;
    pZfNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size = 0x100;
    IMAGE_EXPORT_DIRECTORY* pZfExp = (IMAGE_EXPORT_DIRECTORY*)(zeroFuncPe.bytes + 0x200);
    pZfExp->NumberOfFunctions = 0;
    pZfExp->AddressOfFunctions = 0x240;
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)zeroFuncPe.bytes, 0x1234, RES_DJB2_SEED) == NULL, "Rejects expDir->NumberOfFunctions == 0");

    pZfExp->NumberOfFunctions = 1;
    pZfExp->AddressOfFunctions = 0;
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)zeroFuncPe.bytes, 0x1234, RES_DJB2_SEED) == NULL, "Rejects expDir->AddressOfFunctions == 0");

    /* Ordinal-only export table: NumberOfNames == 0 */
    pZfExp->NumberOfFunctions = 1;
    pZfExp->AddressOfFunctions = 0x240;
    pZfExp->Base = 1;
    pZfExp->NumberOfNames = 0;
    DWORD* zfFuncs = (DWORD*)(zeroFuncPe.bytes + 0x240);
    zfFuncs[0] = 0x300;
    zeroFuncPe.bytes[0x300] = 0xC3;
    TEST_ASSERT(ResGetProcAddressByHash((HMODULE)zeroFuncPe.bytes, 0x1234, RES_DJB2_SEED) == NULL, "Ordinal-only EAT returns NULL for named lookup");
    TEST_ASSERT(ResGetProcAddressByOrdinal((HMODULE)zeroFuncPe.bytes, 1, RES_DJB2_SEED) == (FARPROC)(zeroFuncPe.bytes + 0x300), "Ordinal-only EAT resolves valid ordinal lookup");

    /*
     * Build an in-memory synthetic PE image with custom characteristics:
     * - 8-byte aligned buffer via SYNTH_PE_BUFFER union
     * - Base ordinal = 1000 (validates ordinal index arithmetic: ord - Base)
     * - Direct function export at ordinal 1000 (RVA 0x800)
     * - Sparse zero function slot at ordinal 1001 (must return NULL)
     * - Forwarder export at ordinal 1002 pointing to missing module
     * - Multi-hop forwarder export at ordinal 1003 (KERNEL32.HeapAlloc -> NTDLL.RtlAllocateHeap)
     * - Malformed forwarders at ordinals 1004-1011 (syntax edge cases)
     * - Explicit extension dot forwarder at ordinal 1012 (KERNEL32.DLL.HeapAlloc)
     * - Overlong forwarder module name at ordinal 1013 (>= 240 bytes)
     * - Unterminated forwarder string at ordinal 1014 (>= 512 bytes)
     */
    memset(&g_synthPe, 0, sizeof(g_synthPe));

    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)peBuf;
    dos->e_magic = IMAGE_DOS_SIGNATURE;
    dos->e_lfanew = 0x80;

    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(peBuf + 0x80);
    nt->Signature = IMAGE_NT_SIGNATURE;
    nt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR_MAGIC;
    nt->OptionalHeader.NumberOfRvaAndSizes = 16;
    nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress = 0x200;
    nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size = 0x600; /* Forwarders range: [0x200, 0x800) */

    IMAGE_EXPORT_DIRECTORY* exp = (IMAGE_EXPORT_DIRECTORY*)(peBuf + 0x200);
    exp->Base = 1000;
    exp->NumberOfFunctions = 15;
    exp->NumberOfNames = 5;
    exp->AddressOfFunctions = 0x240;
    exp->AddressOfNames = 0x280;
    exp->AddressOfNameOrdinals = 0x2A0;

    DWORD* funcs = (DWORD*)(peBuf + 0x240);
    funcs[0] = 0x800; /* Slot 0: Direct export RVA (outside export range) */
    funcs[1] = 0x000; /* Slot 1: Sparse zero slot */
    funcs[2] = 0x2C0; /* Slot 2: Forwarder to missing module */
    funcs[3] = 0x2E0; /* Slot 3: Multi-hop forwarder (KERNEL32.HeapAlloc) */
    funcs[4] = 0x300; /* Slot 4: "NO_DOT" */
    funcs[5] = 0x310; /* Slot 5: ".Bad" */
    funcs[6] = 0x320; /* Slot 6: "Bad." */
    funcs[7] = 0x330; /* Slot 7: "KERNEL32.#0" */
    funcs[8] = 0x350; /* Slot 8: "KERNEL32.#70000" */
    funcs[9] = 0x370; /* Slot 9: "KERNEL32.#200bad" */
    funcs[10] = 0x390; /* Slot 10: "KERNEL32.#" */
    funcs[11] = 0x3B0; /* Slot 11: "KERNEL32.#200xyz" */
    funcs[12] = 0x3D0; /* Slot 12: "KERNEL32.DLL.HeapAlloc" (explicit extension dot) */
    funcs[13] = 0x400; /* Slot 13: Overlong module forwarder */
    funcs[14] = 0x500; /* Slot 14: Unterminated forwarder */

    /* Place forwarder strings inside export directory range [0x200, 0x800) */
    TestCopyAscii((char*)(peBuf + 0x2C0), 32, "NONEXISTENT_MOD.FakeFunc");
    TestCopyAscii((char*)(peBuf + 0x2E0), 32, "KERNEL32.HeapAlloc");
    TestCopyAscii((char*)(peBuf + 0x300), 16, "NO_DOT");
    TestCopyAscii((char*)(peBuf + 0x310), 16, ".Bad");
    TestCopyAscii((char*)(peBuf + 0x320), 16, "Bad.");
    TestCopyAscii((char*)(peBuf + 0x330), 24, "KERNEL32.#0");
    TestCopyAscii((char*)(peBuf + 0x350), 24, "KERNEL32.#70000");
    TestCopyAscii((char*)(peBuf + 0x370), 24, "KERNEL32.#200bad");
    TestCopyAscii((char*)(peBuf + 0x390), 24, "KERNEL32.#");
    TestCopyAscii((char*)(peBuf + 0x3B0), 24, "KERNEL32.#200xyz");
    TestCopyAscii((char*)(peBuf + 0x3D0), 32, "KERNEL32.DLL.HeapAlloc");

    /* Overlong module name forwarder at 0x400: 240 'A's + ".Func\0" */
    memset(peBuf + 0x400, 'A', 240);
    TestCopyAscii((char*)(peBuf + 0x400 + 240), 16, ".Func");

    /* Unterminated forwarder at 0x500: 512 non-zero bytes with a dot and no NUL */
    memset(peBuf + 0x500, 'B', 512);
    peBuf[0x500 + 10] = '.';

    /* Export name strings */
    DWORD* names = (DWORD*)(peBuf + 0x280);
    names[0] = 0x720;
    names[1] = 0x740;
    names[2] = 0x760;
    names[3] = 0x780;
    names[4] = 0x7A0;

    TestCopyAscii((char*)(peBuf + 0x720), 32, "SyntheticDirectFunc");
    TestCopyAscii((char*)(peBuf + 0x740), 32, "SyntheticForwardedFunc");
    TestCopyAscii((char*)(peBuf + 0x760), 32, "SyntheticMultiHopFunc");
    TestCopyAscii((char*)(peBuf + 0x780), 32, "SyntheticExplicitDotFunc");
    TestCopyAscii((char*)(peBuf + 0x7A0), 32, "SyntheticBadOrdIndexFunc");

    WORD* ords = (WORD*)(peBuf + 0x2A0);
    ords[0] = 0;   /* maps to funcs[0] */
    ords[1] = 2;   /* maps to funcs[2] */
    ords[2] = 3;   /* maps to funcs[3] */
    ords[3] = 12;  /* maps to funcs[12] (explicit dot) */
    ords[4] = 999; /* out of bounds: 999 >= NumberOfFunctions */

    /* Code byte for direct export at RVA 0x800 (ret = 0xC3) */
    peBuf[0x800] = 0xC3;

    HMODULE hSynth = (HMODULE)peBuf;

    /* Direct ordinal resolution with Base = 1000 */
    FARPROC pOrd1000 = ResGetProcAddressByOrdinalEx(hSynth, 1000, RES_DJB2_SEED, RES_FLAG_NONE);
    TEST_ASSERT(pOrd1000 == (FARPROC)(peBuf + 0x800), "Synthetic PE resolves ordinal with Base = 1000");

    /* ResGetProcAddressByOrdinal convenience wrapper */
    FARPROC pOrd1000Wrapper = ResGetProcAddressByOrdinal(hSynth, 1000, RES_DJB2_SEED);
    TEST_ASSERT(pOrd1000Wrapper == (FARPROC)(peBuf + 0x800), "ResGetProcAddressByOrdinal wrapper resolves synthetic ordinal 1000");

    /* Sparse zero slot returns NULL */
    FARPROC pOrd1001 = ResGetProcAddressByOrdinalEx(hSynth, 1001, RES_DJB2_SEED, RES_FLAG_NONE);
    TEST_ASSERT(pOrd1001 == NULL, "Synthetic PE returns NULL for sparse zero function slot");

    /* Out of bounds ordinals return NULL */
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 999, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Synthetic PE returns NULL for ordinal < Base");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1015, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Synthetic PE returns NULL for ordinal >= Base + NumberOfFunctions");

    /* Named lookup for direct synthetic function */
    uint32_t hDirect = ResHashDjb2A("SyntheticDirectFunc", RES_DJB2_SEED);
    FARPROC pNameDirect = ResGetProcAddressByHash(hSynth, hDirect, RES_DJB2_SEED);
    TEST_ASSERT(pNameDirect == (FARPROC)(peBuf + 0x800), "Synthetic PE resolves function name by DJB2 hash");

    /* Non-existent function name hash returns NULL */
    uint32_t hNonExistent = ResHashDjb2A("NonExistentSymbol", RES_DJB2_SEED);
    TEST_ASSERT(ResGetProcAddressByHash(hSynth, hNonExistent, RES_DJB2_SEED) == NULL, "Synthetic PE returns NULL for non-existent function name hash");

    /* Out-of-bounds name ordinal index (ords[4] = 999 >= NumberOfFunctions) */
    uint32_t hBadOrdIndex = ResHashDjb2A("SyntheticBadOrdIndexFunc", RES_DJB2_SEED);
    TEST_ASSERT(ResGetProcAddressByHash(hSynth, hBadOrdIndex, RES_DJB2_SEED) == NULL, "Synthetic PE returns NULL when name ordinal index exceeds NumberOfFunctions");

    /* Forwarder resolution to non-existent module terminates gracefully returning NULL */
    uint32_t hFwd = ResHashDjb2A("SyntheticForwardedFunc", RES_DJB2_SEED);
    FARPROC pNameFwd = ResGetProcAddressByHashEx(hSynth, hFwd, RES_DJB2_SEED, RES_FLAG_NONE);
    TEST_ASSERT(pNameFwd == NULL, "Synthetic PE forwarder to missing module terminates safely returning NULL");

    /* Multi-hop forwarder chaining: Synthetic -> KERNEL32.HeapAlloc -> NTDLL.RtlAllocateHeap */
    uint32_t hMultiHop = ResHashDjb2A("SyntheticMultiHopFunc", RES_DJB2_SEED);
    FARPROC pNameMultiHop = ResGetProcAddressByHashEx(hSynth, hMultiHop, RES_DJB2_SEED, RES_FLAG_NONE);
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    FARPROC pExpectedRtlAlloc = hNtdll ? GetProcAddress(hNtdll, "RtlAllocateHeap") : NULL;
    TEST_ASSERT(pNameMultiHop != NULL && pNameMultiHop == pExpectedRtlAlloc, "Multi-hop forwarder chain resolves Synthetic -> KERNEL32.HeapAlloc -> NTDLL.RtlAllocateHeap");

    /* Explicit extension dot forwarder: Synthetic -> KERNEL32.DLL.HeapAlloc -> NTDLL.RtlAllocateHeap */
    uint32_t hExplicitDot = ResHashDjb2A("SyntheticExplicitDotFunc", RES_DJB2_SEED);
    FARPROC pNameExplicitDot = ResGetProcAddressByHashEx(hSynth, hExplicitDot, RES_DJB2_SEED, RES_FLAG_NONE);
    TEST_ASSERT(pNameExplicitDot != NULL && pNameExplicitDot == pExpectedRtlAlloc, "Explicit .DLL forwarder (KERNEL32.DLL.HeapAlloc) resolves to NTDLL.RtlAllocateHeap");

    /* Overlong module name forwarder (>= 240 bytes) returns NULL */
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1013, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Synthetic PE rejects overlong forwarder module name (>= 240 bytes)");

    /* Unterminated forwarder string (>= 512 bytes without NUL) returns NULL */
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1014, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Synthetic PE rejects unterminated forwarder string (>= 512 bytes without NUL)");

    /* Malformed forwarder syntax checks */
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1004, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects forwarder without dot (NO_DOT)");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1005, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects forwarder starting with dot (.Bad)");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1006, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects forwarder ending with dot (Bad.)");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1007, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects ordinal 0 forwarder (KERNEL32.#0)");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1008, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects overflow ordinal forwarder (KERNEL32.#70000)");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1009, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects trailing non-digits in ordinal forwarder (KERNEL32.#200bad)");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1010, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects empty ordinal forwarder (KERNEL32.#)");
    TEST_ASSERT(ResGetProcAddressByOrdinalEx(hSynth, 1011, RES_DJB2_SEED, RES_FLAG_NONE) == NULL, "Rejects malformed trailing digits (KERNEL32.#200xyz)");
}

int main(void) {
    printf("=================================================================\n");
    printf("  Dynamic API Resolver Verification Test Suite                   \n");
    printf("=================================================================\n\n");

    TestHashPrimitives();
    printf("\n");
    TestLivePebTraversal();
    printf("\n");
    TestLiveEatAndForwarders();
    printf("\n");
    TestDefensiveAndSyntheticPe();
    printf("\n");

    printf("=================================================================\n");
    printf("  Results: %d of %d tests passed (%s)\n",
           g_testsPassed, g_testsRun,
           (g_testsPassed == g_testsRun) ? "SUCCESS" : "FAILURE");
    printf("=================================================================\n");

    return (g_testsPassed == g_testsRun) ? 0 : 1;
}
