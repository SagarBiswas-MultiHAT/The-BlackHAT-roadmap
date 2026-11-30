# Lab 02: Controlled Rust In-Memory Execution

This is a Windows x64 lab for observing a real W^X memory lifecycle with a
fixed, side-effect-free sample. It allocates private memory, copies eight
known bytes, flushes the instruction cache, changes the page from RW to RX,
and executes the sample locally. It is designed for an isolated test machine;
it is not a general-purpose loader and does not bypass endpoint security.

## 1. Architectural Overview

Modern Endpoint Detection and Response (EDR) agents actively inspect memory regions allocated with `PAGE_EXECUTE_READWRITE` (RWX). Creating an RWX allocation is an observable event. W^X is a software security policy that keeps writable and executable permissions separate; DEP contributes execution protection but does not by itself enforce every W^X policy.

This lab demonstrates six core mechanics of in-memory code execution in Rust:

1. **W^X State Flipping (RW to RX)**: Allocating with `PAGE_READWRITE`, writing payload bytes, and transitioning to `PAGE_EXECUTE_READ` before dispatching execution. At no point does the memory hold both write and execute permissions simultaneously.
2. **Instruction Cache Coherency**: Invoking `FlushInstructionCache` after writing code bytes and before transitioning to executable, satisfying the Windows API contract for generated code.
3. **Memory State Verification**: Querying virtual memory attributes via `VirtualQuery` to programmatically confirm that protection transitions succeeded.
4. **Thread-Based Dispatch**: Executing staged code through `CreateThread` with proper handle lifecycle management (`WaitForSingleObject`, `GetExitCodeThread`, `CloseHandle`).
5. **RAII Resource Cleanup**: Ensuring `VirtualFree` is always called through Rust's `Drop` trait, preventing virtual memory leaks even on early error exits.
6. **Binary Hardening**: Utilizing Cargo profile configurations to strip symbols, enable link-time optimization, and minimize binary size.

```mermaid
flowchart TD
    A["VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)"] --> B["Staged Region: RW"]
    B -->|"ptr::copy_nonoverlapping(payload, base, len)"| C["Payload Written"]
    C -->|"FlushInstructionCache(GetCurrentProcess(), base, size)"| D["Cache Coherent"]
    D -->|"VirtualProtect(base, size, PAGE_EXECUTE_READ, &old)"| E["Staged Region: RX"]
    E --> F{"Dispatch Model"}
    F -->|"transmute to fn() + call"| G["Inline Execution"]
    F -->|"CreateThread + WaitForSingleObject"| H["Thread Execution"]
    G --> I["VirtualFree(base, 0, MEM_RELEASE)"]
    H -->|"GetExitCodeThread + CloseHandle"| I
```

---

## 2. Windows Virtual Memory Model

### 2.1 Pages and Allocation Granularity

Windows manages virtual memory in two granularity layers:

| Granularity | Typical Size | Governs |
|:---|:---|:---|
| **Page** | 4,096 bytes (4 KB) | Protection attributes, commit/decommit |
| **Allocation** | 65,536 bytes (64 KB) | Base address alignment for `VirtualAlloc` |

When `VirtualAlloc` is called with `size = 8` bytes (the controlled sample size in this lab), the kernel:

1. Rounds the starting address up to a 64 KB allocation boundary.
2. Rounds the committed size up to a 4 KB page boundary.
3. Allocates one full 4,096-byte page, zero-initialized by the kernel.

The 8 payload bytes therefore occupy the beginning of a 4,096-byte committed page. The remaining 4,088 bytes are zero-filled, which on x86-64 decodes as `ADD [RAX], AL` (opcode `0x00 0x00`). Execution must not fall through past the `RET` instruction.

### 2.2 Memory Protection Constants

The core protection flags used in this lab:

| Constant | Value | Readable | Writable | Executable | Usage |
|:---|:---:|:---:|:---:|:---:|:---|
| `PAGE_READWRITE` | `0x04` | Yes | Yes | No | Initial allocation for payload staging |
| `PAGE_EXECUTE_READ` | `0x20` | Yes | No | Yes | Post-staging execution permission |
| `PAGE_EXECUTE_READWRITE` | `0x40` | Yes | Yes | Yes | Avoided (triggers EDR heuristics) |

The W^X principle requires that memory never simultaneously holds write (`W`) and execute (`X`) permissions. This lab allocates as `0x04` (RW), writes the payload, then transitions to `0x20` (RX) before execution.

### 2.3 `VirtualAlloc` Flags

| Flag | Value | Meaning |
|:---|:---:|:---|
| `MEM_RESERVE` | `0x2000` | Reserves address space without committing physical storage |
| `MEM_COMMIT` | `0x1000` | Commits physical storage (backed by pagefile or RAM) |
| `MEM_RELEASE` | `0x8000` | Releases both reservation and commitment (`VirtualFree`) |

Combining `MEM_COMMIT | MEM_RESERVE` in a single call atomically reserves and commits the region. Using `MEM_RELEASE` with `VirtualFree` requires passing `size = 0` to release the entire reserved range.

---

## 3. Instruction Cache Coherency

### 3.1 Why FlushInstructionCache Matters

After writing machine code bytes via `ptr::copy_nonoverlapping`, the program
must use the Windows instruction-cache API before executing the bytes. The
loader makes that ordering explicit rather than relying on target-specific
cache behavior.

The Windows API requires callers to ensure cache coherency when they make a
region executable. This lab calls `FlushInstructionCache` on x86-64 so the
ordering is visible and portable in principle; the crate currently rejects
other architectures because the fixed sample is x86-64 machine code.

### 3.2 API Mechanics

```rust
FlushInstructionCache(
    GetCurrentProcess(),  // Pseudo-handle to current process (-1)
    base,                 // Base address of the modified region
    size,                 // Size of the modified region in bytes
)
```

Passing the process pseudo-handle (`GetCurrentProcess()` returns `(HANDLE)-1`) avoids needing `PROCESS_VM_OPERATION` access rights. The kernel iterates over the specified range and invalidates instruction cache lines on all processors in the system.

---

## 4. Execution Dispatch Models

### 4.1 Inline Function Pointer

```rust
let f = mem::transmute::<*mut c_void, fn()>(base);
f();
```

This model executes the fixed sample synchronously on the current thread. The
`transmute` reinterprets the raw memory address as a Rust function pointer.
This remains an explicitly `unsafe` boundary: the bytes must match the target
ABI, return convention, and architecture, and the region must already be RX.

### 4.2 Thread-Based Dispatch

```rust
let start = mem::transmute::<*mut c_void, unsafe extern "system" fn(*mut c_void) -> u32>(base);
let handle = CreateThread(null(), 0, Some(start), null_mut(), 0, null_mut());
WaitForSingleObject(handle, INFINITE);
if GetExitCodeThread(handle, &mut exit_code) == 0 {
    // capture GetLastError, then close/reap the handle before cleanup
}
CloseHandle(handle);
```

This model dispatches the fixed sample on a new OS thread using the `LPTHREAD_START_ROUTINE` calling convention:
- **Parameter**: First argument in `RCX` (x64 Microsoft ABI), passed as `lpParameter` to `CreateThread`
- **Return value**: `EAX`/`RAX` becomes the thread exit code, retrievable via `GetExitCodeThread`
- **Cleanup**: The thread handle must be closed with `CloseHandle` to prevent handle leaks

The test payload uses `XOR EAX, EAX; RET` (`0x31, 0xC0, 0xC3`) which zeroes the return register and returns, producing thread exit code `0`.

---

## 5. Test Payload Disassembly

The controlled sample is 8 bytes of x86-64 position-independent code:

```
Offset  Bytes       Mnemonic          Description
------  ----------  ----------------  --------------------------------
0x00    90          NOP               No operation (debugging landmark)
0x01    90          NOP               No operation
0x02    90          NOP               No operation
0x03    90          NOP               No operation
0x04    90          NOP               No operation
0x05    31 C0       XOR EAX, EAX      Zero EAX (thread exit code = 0)
0x07    C3          RET               Return to caller
```

**Design constraints:**
- **Position-independent**: No absolute addresses. The code functions correctly regardless of where in virtual memory it is loaded.
- **Valid return**: `XOR EAX, EAX` zero-extends to `RAX` on x86-64 (any 32-bit register operation clears the upper 32 bits). The thread sees exit code `0`.
- **Observable pattern**: The five NOPs make the sample easy to identify in a debugger while explaining why instruction boundaries matter.

---

## 6. Binary Hardening Profile

The `[profile.release]` section in `Cargo.toml` configures the Rust compiler and linker to minimize binary artifacts:

| Setting | Value | Effect |
|:---|:---|:---|
| `opt-level` | `"z"` | Optimize aggressively for binary size (smallest code) |
| `lto` | `true` | Link-Time Optimization across all crates (eliminates dead code) |
| `codegen-units` | `1` | Single codegen unit (maximizes cross-function optimization) |
| `panic` | `"abort"` | Removes unwinding tables and `catch_unwind` machinery |
| `strip` | `true` | Strips symbol tables and debug sections from the final binary |

On the MSVC toolchain (`x86_64-pc-windows-msvc`), `strip = true` additionally suppresses `.pdb` file generation when `debug = false` (the release profile default). This eliminates both embedded debug directories and external symbol databases.

---

## 7. EDR Detection Boundaries

W^X prevents this lab from leaving the allocation writable and executable at
the same time. It is a memory-safety property, not an evasion technique. The
allocation and protection transition remain observable to host defenses:

1. **ETW Threat Intelligence (ETW-TI)**: Kernel telemetry providers log `EtwTiLogAllocExecVm` events when memory transitions to executable state, regardless of whether RWX was used directly or staged through RW-to-RX flipping.

2. **Private Unbacked Memory Detection**: Tools like Moneta and Hunt-Sleeping-Beacons scan for executable private memory regions (`MEM_PRIVATE` + `PAGE_EXECUTE_READ`) that are not backed by any on-disk image file. The staged region in this lab is an unbacked private allocation and will be flagged.

3. **User-Mode API Hooks**: Sensors may observe `VirtualAlloc`, `VirtualProtect`, `CreateThread`, and related APIs. This lab intentionally uses the documented imports so the events are easy to correlate.

4. **Call-Stack Telemetry**: EDR kernel drivers capture thread call stacks during sensitive events. A call originating from an unbacked memory region (rather than a legitimate mapped DLL) triggers high-confidence alerts.

5. **Thread Creation Monitoring**: `PsSetCreateThreadNotifyRoutine` kernel callbacks fire whenever a new thread is created, allowing EDR drivers to inspect the start address. If the start address falls within an unbacked private allocation, the thread is flagged.

---

## 8. Repository Layout

```
payloads/02_offensive_rust_loader/
|-- Cargo.toml               # Build manifest with windows-sys 0.60 and hardening profile
|-- README.md                 # Architectural reference and verification guide
|-- src/
|   |-- lib.rs                # Core W^X loader library (StagedMemory lifecycle)
|   `-- main.rs               # Educational demonstration harness
`-- tests/
    `-- loader_test.rs        # Integration test suite
```

---

## 9. Compilation

Build in release mode using the MSVC toolchain:

```bash
cargo build --release --target x86_64-pc-windows-msvc
```

Output binary:
`target/x86_64-pc-windows-msvc/release/offensive-rust-loader.exe`

Run the demonstration:
```bash
cargo run --release --target x86_64-pc-windows-msvc
```

Expected output:
```
[*] The BlackHAT Roadmap - Lab 02: Offensive Rust Loader

[+] Stage 1: Allocated RW region at 0x... (8 bytes requested)
[+] Stage 2: Verified PAGE_READWRITE (0x04)
[+] Stage 3: Payload written (8 bytes)
[+] Stage 4: Instruction cache flushed
[+] Stage 5: Protection flipped: 0x04 (RW) -> 0x20 (RX)
[+] Stage 6: Verified PAGE_EXECUTE_READ (0x20)

[*] Stage 7a: Dispatching via inline function pointer...
[+] Inline execution returned cleanly
[*] Stage 7b: Dispatching via CreateThread...
[+] Thread exited with code: 0
[+] Stage 8: Virtual memory released

[+] Full W^X lifecycle completed without exceptions.
```

Run the test suite:
```bash
cargo test --target x86_64-pc-windows-msvc
```

The suite also checks invalid lifecycle operations: zero-sized allocation,
writing after the RX transition, and attempting thread execution before RX.

---

## 10. Verification and Inspection

### 10.1 Memory Protection Audit

Verify the protection transition using `VirtualQuery` from within the test suite:
```bash
cargo test test_query_protection_returns_valid_flags -- --nocapture
```

### 10.2 Import Table Audit

After building in release mode, inspect the binary's static import table:
```cmd
dumpbin /imports target\x86_64-pc-windows-msvc\release\offensive-rust-loader.exe
```

Expected imports include `KERNEL32.DLL` entries for `VirtualAlloc`, `VirtualProtect`, `VirtualFree`, `VirtualQuery`, `FlushInstructionCache`, `CreateThread`, `WaitForSingleObject`, `CloseHandle`, and other runtime functions. Unlike Lab 01, this lab deliberately uses standard IAT imports for educational clarity rather than dynamic PEB resolution.

### 10.3 Binary Size Audit

Compare release binary sizes with and without hardening:
```bash
# With hardening (default profile.release)
cargo build --release
dir target\release\offensive-rust-loader.exe

# Without hardening (override to defaults)
cargo build --release --config "profile.release.opt-level=3" --config "profile.release.lto=false" --config "profile.release.strip=false"
dir target\release\offensive-rust-loader.exe
```

The hardened binary should be significantly smaller due to LTO, size optimization, and symbol stripping.
