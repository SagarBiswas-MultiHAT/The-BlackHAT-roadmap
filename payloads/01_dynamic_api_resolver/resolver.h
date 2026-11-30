/*
 * Dynamic API Resolver Interface
 * Cross-toolchain PEB traversal and Export Address Table resolution.
 * Author: Sagar Biswas (@SagarBiswas-MultiHAT)
 * Repository: https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap
 * SPDX-License-Identifier: MIT
 */

#ifndef RES_RESOLVER_H
#define RES_RESOLVER_H

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32) || defined(_WIN64)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winternl.h>
#else
typedef void* HMODULE;
typedef void (*FARPROC)(void);
typedef wchar_t WCHAR;
typedef uint16_t WORD;
typedef uint32_t DWORD;
typedef struct _PEB* PPEB;
#endif

#ifndef IMAGE_DOS_SIGNATURE
#define IMAGE_DOS_SIGNATURE 0x5A4D
#endif

#ifndef IMAGE_NT_SIGNATURE
#define IMAGE_NT_SIGNATURE 0x00004550
#endif

#ifndef IMAGE_DIRECTORY_ENTRY_EXPORT
#define IMAGE_DIRECTORY_ENTRY_EXPORT 0
#endif

#ifndef IMAGE_NT_OPTIONAL_HDR_MAGIC
#if defined(_WIN64) || defined(__x86_64__) || defined(_M_AMD64) || defined(_M_ARM64) || defined(__aarch64__)
#define IMAGE_NT_OPTIONAL_HDR_MAGIC 0x020B
#else
#define IMAGE_NT_OPTIONAL_HDR_MAGIC 0x010B
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Default DJB2 seed used across the resolver library */
#define RES_DJB2_DEFAULT_SEED 5381U

/* Maximum recursion depth allowed during forwarded export traversal */
#define RES_MAX_FORWARDER_DEPTH 8

/*
 * Resolution flags:
 * - RES_FLAG_NONE: Pure PEB resolution. Forwarders resolve only if the target
 *   module is already loaded in PEB->Ldr.
 * - RES_FLAG_LOAD_FORWARDERS: If a forwarder target (or API set) is not mapped,
 *   dynamically resolve kernel32!LoadLibraryA via hash and load it.
 */
#define RES_FLAG_NONE            0x00000000U
#define RES_FLAG_LOAD_FORWARDERS 0x00000001U

/*
 * Hashing Primitives:
 * - ResHashDjb2A: DJB2 hash for ASCII string (case-sensitive).
 *   Bytes are treated as unsigned chars to prevent negative sign extension.
 * - ResHashDjb2W: Case-insensitive DJB2 hash for NUL-terminated wide string.
 * - ResHashDjb2WLen: Case-insensitive DJB2 hash for a length-bounded wide buffer.
 *   This is essential for counted UNICODE_STRING structures in the PEB.
 */
uint32_t ResHashDjb2A(const char* str, uint32_t seed);
uint32_t ResHashDjb2W(const WCHAR* str, uint32_t seed);
uint32_t ResHashDjb2WLen(const WCHAR* str, size_t charCount, uint32_t seed);

/*
 * Process Environment Block (PEB) Retrieval:
 * Reads architecture-specific TEB register to retrieve the PEB pointer:
 * - x64: GS:[0x60] (__readgsqword / inline assembly)
 * - x86: FS:[0x30] (__readfsdword / inline assembly)
 * - ARM64: TEB register x18 (MSVC NtCurrentTeb() or GCC/Clang direct x18 read, offset 0x60)
 */
PPEB ResGetCurrentPeb(void);

/*
 * Module Resolution:
 * Traverses PEB->Ldr->InMemoryOrderModuleList and compares the hash of each
 * module's BaseDllName against moduleHash.
 */
HMODULE ResGetModuleByHash(uint32_t moduleHash, uint32_t seed);

/*
 * Export Procedure Resolution by Name Hash:
 * Resolves an exported symbol by scanning the module's Export Address Table (EAT)
 * for a matching function name hash. Defaults to RES_FLAG_LOAD_FORWARDERS to permit
 * resolving unloaded forwarder targets and API sets.
 */
FARPROC ResGetProcAddressByHash(HMODULE moduleBase, uint32_t functionHash, uint32_t seed);

/*
 * Extended Export Procedure Resolution by Name Hash:
 * Resolves an exported symbol with explicit flag control (e.g. RES_FLAG_NONE for pure
 * in-memory PEB resolution, or RES_FLAG_LOAD_FORWARDERS to enable dynamic LoadLibraryA).
 * Handles forwarded exports recursively up to RES_MAX_FORWARDER_DEPTH.
 */
FARPROC ResGetProcAddressByHashEx(HMODULE moduleBase, uint32_t functionHash, uint32_t seed, uint32_t flags);

/*
 * Ordinal Export Procedure Resolution:
 * Resolves an exported symbol by ordinal index (calculating AddressOfFunctions index
 * as ordinal - exportDir->Base). Defaults to RES_FLAG_LOAD_FORWARDERS to permit
 * resolving unloaded forwarder targets and API sets.
 */
FARPROC ResGetProcAddressByOrdinal(HMODULE moduleBase, WORD ordinal, uint32_t seed);

/*
 * Extended Ordinal Export Procedure Resolution:
 * Resolves an exported symbol by ordinal index with explicit flag control (e.g. RES_FLAG_NONE
 * for pure in-memory PEB resolution, or RES_FLAG_LOAD_FORWARDERS to enable dynamic LoadLibraryA).
 * Handles forwarded exports (such as SHCORE.#200) recursively up to RES_MAX_FORWARDER_DEPTH.
 */
FARPROC ResGetProcAddressByOrdinalEx(HMODULE moduleBase, WORD ordinal, uint32_t seed, uint32_t flags);

#ifdef __cplusplus
}
#endif

#endif /* RES_RESOLVER_H */
