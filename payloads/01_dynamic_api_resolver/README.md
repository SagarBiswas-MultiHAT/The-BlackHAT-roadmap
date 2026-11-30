# Lab 01: Dynamic API Resolution via PEB Traversal & Export Hashing

## 1. Architectural Overview

Standard Windows executables declare their external dependencies in the Import Address Table (IAT). Security software, static signature engines, and Endpoint Detection and Response (EDR) sensors inspect the IAT during file ingestion to calculate threat heuristics based on suspicious capability indicators (such as `VirtualAlloc`, `WriteProcessMemory`, and `CreateRemoteThread`).

This lab demonstrates how an operator decouples execution from the static IAT:

1. **Process Environment Block (PEB) Traversal**: Direct access to the Thread Environment Block (TEB) register to locate loaded modules in `InMemoryOrderModuleList` without invoking `GetModuleHandle`.
2. **Export Address Table (EAT) Parsing**: Parsing the target DLL's DOS header, NT headers, and Optional Header Data Directory to inspect export symbol Relative Virtual Addresses (RVAs) directly.
3. **Forwarded Export Chaining**: Resolving forwarded export strings (such as `NTDLL.RtlAllocateHeap`, `api-ms-win-core-libraryloader-l1-1-0.AddDllDirectory`, and ordinal forwarders like `SHCORE.#200`) recursively across module boundaries.
4. **Precomputed Seeded DJB2 Hashing**: Comparing precomputed 32-bit hash constants against module and symbol names to ensure zero cleartext target strings reside in `.rdata`.

```mermaid
flowchart TD
    A["CPU TEB Register (x64 GS:0x00 / x86 FS:0x00 / ARM64 x18)"] -->|"Offset 0x60 (64-bit) or 0x30 (32-bit)"| B["PEB (Process Environment Block)"]
    B -->|"PEB->Ldr (offset 0x18 / 0x0C)"| C["PEB_LDR_DATA"]
    C -->|"InMemoryOrderModuleList.Flink"| D["Walk Doubly Linked List"]
    D -->|"CONTAINING_RECORD(..., InMemoryOrderLinks)"| E["RES_LDR_DATA_TABLE_ENTRY"]
    E -->|"Hash BaseDllName (Length / 2 WCHARs, lowercase)"| F{"Hash == moduleHash?"}
    F -->|"No"| D
    F -->|"Yes"| G["DllBase (HMODULE)"]
    G -->|"e_lfanew -> OptionalHeader.DataDirectory[0]"| H["IMAGE_EXPORT_DIRECTORY"]
    H -->|"Scan AddressOfNames[i] with DJB2A"| I{"Hash == functionHash?"}
    I -->|"Yes: idx = AddressOfNameOrdinals[i]"| J["funcRva = AddressOfFunctions[idx]"]
    J --> K{"funcRva inside [exportRva, exportRva + exportSize)?"}
    K -->|"No (Direct Export)"| L["Return DllBase + funcRva"]
    K -->|"Yes (Forwarded: MOD.Sym or MOD.#Ord)"| M{"Target Module in PEB?"}
    M -->|"Yes"| N["Recurse on Target Module (depth + 1)"]
    M -->|"No & RES_FLAG_LOAD_FORWARDERS"| O["Resolve LoadLibraryA via Hash -> Load Target -> Recurse"]
```

---

## 2. Windows NT Internals & Structures

### 2.1 TEB and PEB Segment Registers

On Windows, the Thread Environment Block (TEB) contains thread execution context and a pointer to the process-wide Process Environment Block (PEB). The CPU maintains a dedicated segment or register pointing to the current TEB:

| Architecture | TEB Register | PEB Pointer Offset in TEB | C Intrinsic / Assembly |
|:---|:---|:---|:---|
| **x64 (AMD64)** | `GS` segment | `0x60` (`GS:[0x60]`) | `(PPEB)__readgsqword(0x60)` |
| **x86 (IA-32)** | `FS` segment | `0x30` (`FS:[0x30]`) | `(PPEB)__readfsdword(0x30)` |
| **ARM64 (AArch64)** | `x18` register | `0x60` (`TEB + 0x60`) | `*(PPEB const *)((const unsigned char*)NtCurrentTeb() + 0x60)` (MSVC) or direct `mov %0, x18` inline assembly (GCC/Clang) |

### 2.2 PEB Loader Lists & Memory Layout

The PEB contains a pointer to `PEB_LDR_DATA` at offset `0x18` (64-bit) or `0x0C` (32-bit). Inside `PEB_LDR_DATA`, Windows maintains three doubly linked circular lists (`LIST_ENTRY` heads):
- `InLoadOrderModuleList`
- `InMemoryOrderModuleList`
- `InInitializationOrderModuleList`

Each node contains `LIST_ENTRY` structures embedded inside `LDR_DATA_TABLE_ENTRY`. To obtain the base of the enclosing record from an `InMemoryOrderLinks` pointer, the resolver uses the standard `CONTAINING_RECORD` macro:

```c
#define CONTAINING_RECORD(address, type, field) \
    ((type*)((char*)(address) - offsetof(type, field)))
```

In standard C code, accessing `DllBase` from `InMemoryOrderLinks` via `CONTAINING_RECORD(curr, RES_LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks)->DllBase` computes:
`((char*)curr - offsetof(RES_LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks)) + offsetof(RES_LDR_DATA_TABLE_ENTRY, DllBase)`

- On 64-bit Windows: `(curr - 0x10) + 0x30 = curr + 0x20`.
- On 32-bit Windows: `(curr - 0x08) + 0x18 = curr + 0x10`.

Low-level assembly loaders (such as those discussed in `phases/PHASE_3.md`) frequently exploit this fixed offset as a shortcut (`mov rax, [rcx + 0x20]`). In production C libraries, utilizing `CONTAINING_RECORD` with `offsetof` preserves structural safety, readability, and compatibility across toolchains.

### 2.3 `BaseDllName` vs `FullDllName`

In `LDR_DATA_TABLE_ENTRY`:
- `FullDllName` contains the absolute path on disk (e.g. `C:\Windows\System32\KERNEL32.DLL`).
- `BaseDllName` contains only the file name (e.g. `KERNEL32.DLL`).

Hashing `FullDllName` against a target hash like `"kernel32.dll"` will always fail because the path prefix alters the hash. Therefore, the resolver targets `BaseDllName`.

Furthermore, `UNICODE_STRING` is a counted structure:
```c
typedef struct _RES_UNICODE_STRING {
    USHORT Length;        /* Size in bytes, excluding any trailing NUL */
    USHORT MaximumLength;
    PWSTR  Buffer;
} RES_UNICODE_STRING;
```
Treating `Buffer` as a NUL-terminated wide string can read past the end of the buffer or encounter unexpected characters. The resolver calculates `charCount = Length / sizeof(WCHAR)` and processes exactly that number of characters.

---

## 3. Export Address Table (EAT) Parsing

Once the target module's `DllBase` is located, the resolver parses the Portable Executable (PE) headers:

1. Validate `IMAGE_DOS_HEADER.e_magic == IMAGE_DOS_SIGNATURE` (`0x5A4D`, "MZ").
2. Validate `e_lfanew` bounds (`>= sizeof(IMAGE_DOS_HEADER)` and `<= 0x10000`).
3. Validate `IMAGE_NT_HEADERS.Signature == IMAGE_NT_SIGNATURE` (`0x00004550`, "PE\0\0").
4. Validate `OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR_MAGIC` and `NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_EXPORT`.
5. Extract `VirtualAddress` (`exportRva`) and `Size` (`exportSize`) from `OptionalHeader.DataDirectory[0]`.

### 3.1 The Three EAT Arrays

`IMAGE_EXPORT_DIRECTORY` manages three parallel arrays:

| Array Pointer in EAT | Element Type | Length | Description |
|:---|:---|:---|:---|
| `AddressOfNames` | `DWORD` (RVA) | `NumberOfNames` | RVAs to ASCII symbol name strings |
| `AddressOfNameOrdinals`| `WORD` (index)| `NumberOfNames` | Indices into the `AddressOfFunctions` array |
| `AddressOfFunctions` | `DWORD` (RVA) | `NumberOfFunctions` | RVAs of code routines or forwarder strings |

```
AddressOfNames:        [ RVA("AddDllDirectory") ]  [ RVA("GetTickCount64") ]
                              |                           |
AddressOfNameOrdinals: [        Index 9         ]  [       Index 835        ]
                                  |                           |
AddressOfFunctions:    [ ... | RVA(ForwarderStr) | ... | RVA(CodeBytes) | ... ]
```

The values stored in `AddressOfNameOrdinals` are zero-based function array indices, not export ordinals. The actual export ordinal is calculated as:
$$\text{Ordinal} = \text{Index} + \text{Base}$$

For example, on Windows 11 `kernel32.dll` (`Base = 1`):
- `AddDllDirectory`: The value in `AddressOfNameOrdinals` is `9`. It indexes `AddressOfFunctions[9]` (which holds the forwarder RVA), corresponding to export ordinal `10` (`9 + 1`).
- `GetTickCount64`: The value in `AddressOfNameOrdinals` is `835`. It indexes `AddressOfFunctions[835]` (which holds the function code RVA), corresponding to export ordinal `836` (`835 + 1`).

Similarly, in libraries with non-unity base ordinals like `advapi32.dll` (`Base = 1000`):
- `A_SHAFinal`: Name ordinal index is `2`, indexing `AddressOfFunctions[2]`, corresponding to export ordinal `1002` (`2 + 1000`).

When resolving an export directly by ordinal $O$, the lookup index into `AddressOfFunctions` is calculated by subtracting `IMAGE_EXPORT_DIRECTORY.Base`:
$$\text{Index} = O - \text{Base}$$

### 3.2 Forwarded Exports

If `funcRva` falls within the export directory's virtual address span:
$$\text{exportRva} \le \text{funcRva} < \text{exportRva} + \text{exportSize}$$

The RVA does **not** point to executable code. Instead, it points to an ASCII forwarder string inside `.rdata`/`.edata`. Calling this address directly triggers an Access Violation (`0xC0000005`).

On Windows 11 `kernel32.dll`, **211 of 1,698 named exports** are forwarded:
- `HeapAlloc` -> `NTDLL.RtlAllocateHeap`
- `HeapReAlloc` -> `NTDLL.RtlReAllocateHeap`
- `AddDllDirectory` -> `api-ms-win-core-libraryloader-l1-1-0.AddDllDirectory`
- `shlwapi!GUIDFromStringW` -> `SHCORE.#200` (ordinal forwarder)

The resolver recursively parses forwarders:
1. Splits `<TargetModule>.<TargetSymbolOrOrdinal>`.
2. Appends `.dll` if the module token lacks an extension dot.
3. Checks the PEB to see if the target module is already loaded.
4. If not loaded and `RES_FLAG_LOAD_FORWARDERS` is enabled, resolves `kernel32!LoadLibraryA` dynamically via hash and loads the target.
5. If the target starts with `'#'`, parses the decimal ordinal and resolves via ordinal lookup. Otherwise, hashes the target symbol and resolves via name hash.
6. Caps recursion at `RES_MAX_FORWARDER_DEPTH` (8) to eliminate cyclic forwarder loops.

---

## 4. DJB2 Hashing & OPSEC Analysis

### 4.1 Algorithm Mechanics

The DJB2 hashing algorithm provides low collision rates, fast execution, and compact representation:
$$\text{hash}_{i} = (\text{hash}_{i-1} \times 33) + c = ((\text{hash}_{i-1} \ll 5) + \text{hash}_{i-1}) + c$$

- **ASCII Strings (API names)**: Evaluated byte-by-byte as `unsigned char` to prevent negative sign extension when reading bytes `>= 0x80`.
- **Wide Strings (Module names)**: Evaluated character-by-character, converting ASCII `A-Z` to `a-z` to ensure case insensitivity.

### 4.2 Seed Customization & Anti-Signature Design

The canonical DJB2 seed is `5381` (`0x1505`). Static YARA rules and signature scanners often search for the constants `5381` and `33`:

```yara
rule Detect_DJB2_Hasher {
    strings:
        $djb2_seed = { 05 15 00 00 }  // 5381 in little-endian
        $djb2_mul  = { 6B ?? 21 }     // imul reg, reg, 0x21
    condition:
        all of them
}
```

To defeat static signatures:
1. The seed is configurable across the resolver library. When customizing the seed, regenerate `hashes.h` using `hash_gen.py` so the precomputed constants and the compile-time `#error` mismatch guard (`#if RES_DJB2_SEED != <custom_seed>`) remain in synchronization:
   ```bash
   python hash_gen.py --seed 0x12345678 --header > hashes.h
   ```
2. All internal fallbacks inside `resolver.c` (`RES_INTERNAL_SEED`, `RES_INTERNAL_HASH_KERNEL32_DLL`, `RES_INTERNAL_HASH_LOADLIBRARYA`) adapt to the generated header automatically.
3. Verify header integrity against the custom seed at any time:
   ```bash
   python hash_gen.py --seed 0x12345678 --verify hashes.h
   ```

### 4.3 EDR Detection Boundaries

Dynamic API resolution via PEB traversal evades naive static IAT inspections. However, it does **not** bypass modern host defenses:

1. **User-Mode Inline API Hooks**: Once resolved, executing an API like `NtAllocateVirtualMemory` will still jump to the EDR's injected hook trampoline if the target function bytes have been patched.
2. **Kernel ETW Threat Intelligence (ETW-TI)**: Kernel telemetry providers log events (such as `EtwTiLogAllocExecVm` and `EtwTiLogSetContextThread`) from ring 0, irrespective of how user space resolved the function pointer.
3. **Call-Stack Telemetry**: EDR drivers capture thread call stacks during sensitive events. A call originating from an unbacked memory region (e.g. reflective payload) rather than a legitimate DLL triggers high-confidence alerts.

---

## 5. Repository Layout

```
payloads/01_dynamic_api_resolver/
|-- Makefile               # Cross-toolchain build system (GCC, Clang, MSVC)
|-- README.md              # Architectural reference and verification guide
|-- hash_gen.py            # DJB2 hash generator and header verifier
|-- hashes.h               # Precomputed module and API hash definitions
|-- main.c                 # Educational demonstration harness (Standard & Zero-CRT)
|-- resolver.c             # Freestanding dynamic resolver implementation
|-- resolver.h             # Public C interface and data structures
`-- tests/
    `-- test_resolver.c    # Unit, integration, and synthetic PE test suite
```

---

## 6. Build Instructions

### 6.1 Using MinGW-w64 (Cross-Compilation / Linux / MSYS2)

**64-bit x86_64 Targets**:
```bash
# Standard demonstration
make all
./resolver.exe

# Zero-CRT standalone binary (empty IAT)
make nocrt
./resolver_nocrt.exe

# Native test suite and header verification
make test

# Import table and cleartext string audit
make inspect
```

**32-bit x86 Targets**:
```bash
# Standard demonstration
make CC=i686-w64-mingw32-gcc all

# Zero-CRT standalone binary (note -Wl,-e,_ResolverEntry due to __cdecl leading-underscore COFF decoration)
make CC=i686-w64-mingw32-gcc nocrt

# Native test suite and audit across all targets
make CC=i686-w64-mingw32-gcc test inspect

# Direct invocation example
i686-w64-mingw32-gcc -std=c11 -Wall -Wextra -Wstrict-prototypes -Werror -O2 -s -DRESOLVER_NO_CRT -nostdlib -ffreestanding -fno-stack-protector -fno-ident -fno-unwind-tables -fno-asynchronous-unwind-tables -Wl,-e,_ResolverEntry -Wl,--subsystem,console -o resolver_nocrt_x86.exe main.c resolver.c
```

### 6.2 Using Clang

**Clang with MinGW-w64 Target**:
```bash
# Standard demonstration
clang --target=x86_64-w64-mingw32 -std=c11 -Wall -Wextra -Wstrict-prototypes -Werror -O2 -s -o resolver.exe main.c resolver.c

# Zero-CRT standalone binary
clang --target=x86_64-w64-mingw32 -std=c11 -Wall -Wextra -Wstrict-prototypes -Werror -O2 -s -DRESOLVER_NO_CRT -nostdlib -ffreestanding -fno-stack-protector -fno-ident -fno-unwind-tables -fno-asynchronous-unwind-tables -Wl,-e,ResolverEntry -Wl,--subsystem,console -o resolver_nocrt.exe main.c resolver.c
```

**Clang with MSVC ABI (`clang-cl`)**:
```cmd
:: Standard demonstration
clang-cl /nologo /TC /std:c11 /W4 /WX /O2 main.c resolver.c /Fe:resolver.exe

:: Zero-CRT standalone binary
clang-cl /nologo /TC /std:c11 /W4 /WX /O2 /GS- /DRESOLVER_NO_CRT main.c resolver.c /Fe:resolver_nocrt.exe /link /NODEFAULTLIB /ENTRY:ResolverEntry /SUBSYSTEM:CONSOLE
```

### 6.3 Using Microsoft Visual C++ (`cl.exe`)

Open the appropriate Native Tools Command Prompt for Visual Studio:

**x64 Native Tools**:
```cmd
:: Build standard demonstration
cl.exe /nologo /TC /std:c11 /W4 /WX /O2 main.c resolver.c /Fe:resolver.exe

:: Build zero-CRT standalone binary
cl.exe /nologo /TC /std:c11 /W4 /WX /O2 /GS- /DRESOLVER_NO_CRT main.c resolver.c /Fe:resolver_nocrt.exe /link /NODEFAULTLIB /ENTRY:ResolverEntry /SUBSYSTEM:CONSOLE

:: Build unit test harness
cl.exe /nologo /TC /std:c11 /W4 /WX /O2 tests\test_resolver.c resolver.c /Fe:test_resolver.exe

:: Execute
resolver.exe
resolver_nocrt.exe
test_resolver.exe
```

**x86 Native Tools (32-bit)**:
```cmd
:: Build standard demonstration
cl.exe /nologo /TC /std:c11 /W4 /WX /O2 main.c resolver.c /Fe:resolver_x86.exe

:: Build zero-CRT standalone binary
cl.exe /nologo /TC /std:c11 /W4 /WX /O2 /GS- /DRESOLVER_NO_CRT main.c resolver.c /Fe:resolver_nocrt_x86.exe /link /NODEFAULTLIB /ENTRY:ResolverEntry /SUBSYSTEM:CONSOLE
```

**ARM64 Native / Cross Tools**:
```cmd
:: Build standard demonstration
cl.exe /nologo /TC /std:c11 /W4 /WX /O2 main.c resolver.c /Fe:resolver_arm64.exe

:: Build zero-CRT standalone binary
cl.exe /nologo /TC /std:c11 /W4 /WX /O2 /GS- /DRESOLVER_NO_CRT main.c resolver.c /Fe:resolver_nocrt_arm64.exe /link /NODEFAULTLIB /ENTRY:ResolverEntry /SUBSYSTEM:CONSOLE
```

---

## 7. Verification & Inspection

### 7.1 Automated Hash Verification

Verify that all precomputed `#define` constants in `hashes.h` match the deterministic DJB2 output:
```bash
python hash_gen.py --verify hashes.h
```

### 7.2 Import Address Table Audit

Verify that neither `resolver.exe` nor `resolver_nocrt.exe` imports sensitive target APIs statically:

```cmd
dumpbin /imports resolver.exe
```
Confirm that `GetTickCount64`, `HeapAlloc`, `HeapFree`, `AddDllDirectory`, and `LoadLibraryA` do not appear in the output.

For `resolver_nocrt.exe`:
```cmd
dumpbin /imports resolver_nocrt.exe
```
Confirm that `dumpbin` reports `File does not have any imports` or prints only summary headers with zero DLL imports.

Additionally, verify headers:
```cmd
dumpbin /headers resolver_nocrt.exe
```
Confirm that the Import Table Directory RVA and Size are zero, verifying an empty static import table.

### 7.3 String Extraction Audit

Confirm that no cleartext target symbol names are embedded in the executable's `.rdata` section:
```cmd
strings resolver.exe | findstr /I "GetTickCount HeapAlloc AddDllDirectory"
```
The command should return empty output.
