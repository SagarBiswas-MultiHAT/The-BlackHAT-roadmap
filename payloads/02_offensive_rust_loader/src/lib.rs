// Author: Sagar Biswas (@SagarBiswas-MultiHAT)
// Repository: https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap
// SPDX-License-Identifier: MIT

//! # Controlled Rust In-Memory Execution Lab
//!
//! Staged W^X (Write XOR Execute) memory lifecycle for position-independent
//! code execution on Windows x64. Demonstrates memory protection state
//! flipping, instruction cache coherency, and thread-based dispatch without a
//! persistent RWX allocation. The sample payload used by the binary is fixed
//! and benign; this crate is intended for an isolated local lab.
//!
//! ## Lifecycle
//!
//! 1. **Allocate**: `VirtualAlloc` with `PAGE_READWRITE` (writable, not executable)
//! 2. **Write**: `ptr::copy_nonoverlapping` to stage payload bytes
//! 3. **Flush**: `FlushInstructionCache` to ensure CPU cache coherency
//! 4. **Protect**: `VirtualProtect` to transition RW to RX (executable, not writable)
//! 5. **Execute**: Dispatch via function pointer or `CreateThread`
//! 6. **Release**: `VirtualFree` with `MEM_RELEASE` (or automatic via `Drop`)

#[cfg(not(windows))]
compile_error!("offensive-rust-loader requires Windows (Win32 virtual memory APIs)");

#[cfg(all(windows, not(target_arch = "x86_64")))]
compile_error!("the lab payload currently requires the Windows x86_64 target");

#[cfg(windows)]
mod platform {
    use std::ffi::c_void;
    use std::cell::Cell;
    use std::fmt;
    use std::mem;
    use std::ptr;

    use windows_sys::Win32::Foundation::{
        CloseHandle, GetLastError, BOOL, HANDLE, WAIT_FAILED, WAIT_OBJECT_0,
    };
    use windows_sys::Win32::System::Diagnostics::Debug::FlushInstructionCache;
    use windows_sys::Win32::System::Memory::{
        VirtualAlloc, VirtualFree, VirtualProtect, VirtualQuery,
        MEMORY_BASIC_INFORMATION, MEM_COMMIT, MEM_RELEASE, MEM_RESERVE,
        PAGE_EXECUTE_READ, PAGE_READWRITE,
    };
    use windows_sys::Win32::System::Threading::{
        CreateThread, GetCurrentProcess, GetExitCodeThread, WaitForSingleObject, INFINITE,
    };

    /// Fixed x86-64 sample used by the executable and integration tests.
    ///
    /// It performs five no-ops, clears EAX, and returns. It has no imports,
    /// data references, or side effects beyond returning zero.
    pub const CONTROLLED_PAYLOAD: [u8; 8] =
        [0x90, 0x90, 0x90, 0x90, 0x90, 0x31, 0xC0, 0xC3];

    /// Errors produced during the W^X memory lifecycle.
    ///
    /// Each variant captures the Win32 `GetLastError()` code at the point of
    /// failure, enabling precise diagnosis without ambient error state races.
    #[derive(Debug)]
    pub enum LoaderError {
        /// `VirtualAlloc` returned NULL.
        AllocationFailed { last_error: u32 },
        /// Payload exceeds the allocated region size.
        PayloadTooLarge { payload_len: usize, region_size: usize },
        /// The requested allocation size is zero.
        InvalidSize,
        /// `FlushInstructionCache` returned FALSE.
        CacheFlushFailed { last_error: u32 },
        /// `VirtualProtect` returned FALSE.
        ProtectFailed { last_error: u32 },
        /// `VirtualQuery` returned zero bytes.
        QueryFailed { last_error: u32 },
        /// `VirtualQuery` reported a protection value that does not match
        /// the expected flags.
        VerifyFailed { expected: u32, actual: u32 },
        /// The requested operation does not match the region's lifecycle
        /// state (for example, writing after the RW-to-RX transition).
        InvalidState { operation: &'static str },
        /// `CreateThread` returned a null handle.
        ThreadCreationFailed { last_error: u32 },
        /// `WaitForSingleObject` did not return `WAIT_OBJECT_0`.
        ThreadWaitFailed { wait_result: u32, last_error: u32 },
        /// `GetExitCodeThread` returned FALSE.
        ThreadExitCodeFailed { last_error: u32 },
        /// `CloseHandle` returned FALSE for a completed thread.
        ThreadHandleCloseFailed { last_error: u32 },
        /// `VirtualFree` returned FALSE.
        FreeFailed { last_error: u32 },
    }

    impl fmt::Display for LoaderError {
        fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
            match self {
                Self::AllocationFailed { last_error } => {
                    write!(f, "VirtualAlloc failed (GetLastError: 0x{last_error:08X})")
                }
                Self::PayloadTooLarge { payload_len, region_size } => {
                    write!(f, "payload ({payload_len} bytes) exceeds region ({region_size} bytes)")
                }
                Self::InvalidSize => write!(f, "allocation size must be greater than zero"),
                Self::CacheFlushFailed { last_error } => {
                    write!(f, "FlushInstructionCache failed (GetLastError: 0x{last_error:08X})")
                }
                Self::ProtectFailed { last_error } => {
                    write!(f, "VirtualProtect failed (GetLastError: 0x{last_error:08X})")
                }
                Self::QueryFailed { last_error } => {
                    write!(f, "VirtualQuery failed (GetLastError: 0x{last_error:08X})")
                }
                Self::VerifyFailed { expected, actual } => {
                    write!(f, "protection mismatch: expected 0x{expected:02X}, got 0x{actual:02X}")
                }
                Self::InvalidState { operation } => {
                    write!(f, "cannot {operation} in the current memory state")
                }
                Self::ThreadCreationFailed { last_error } => {
                    write!(f, "CreateThread failed (GetLastError: 0x{last_error:08X})")
                }
                Self::ThreadWaitFailed { wait_result, last_error } => {
                    write!(f, "WaitForSingleObject returned 0x{wait_result:08X} (GetLastError: 0x{last_error:08X})")
                }
                Self::ThreadExitCodeFailed { last_error } => {
                    write!(f, "GetExitCodeThread failed (GetLastError: 0x{last_error:08X})")
                }
                Self::ThreadHandleCloseFailed { last_error } => {
                    write!(f, "CloseHandle failed (GetLastError: 0x{last_error:08X})")
                }
                Self::FreeFailed { last_error } => {
                    write!(f, "VirtualFree failed (GetLastError: 0x{last_error:08X})")
                }
            }
        }
    }

    impl std::error::Error for LoaderError {}

    /// A staged virtual memory region progressing through the W^X lifecycle.
    ///
    /// Owns a `VirtualAlloc`-committed region and releases it via `VirtualFree`
    /// on drop. The `release()` method provides explicit cleanup with error
    /// reporting; `Drop` serves as a silent safety net if `release()` is not
    /// called.
    pub struct StagedMemory {
        base: *mut c_void,
        size: usize,
        executable: Cell<bool>,
        pending_thread: Cell<HANDLE>,
    }

    impl StagedMemory {
        /// Allocate a committed virtual memory region with `PAGE_READWRITE`
        /// protection.
        ///
        /// The system rounds `size` up to the next page boundary (typically
        /// 4096 bytes on x86-64). The returned region is zero-initialized by
        /// the kernel.
        ///
        /// # Errors
        ///
        /// Returns [`LoaderError::AllocationFailed`] if `VirtualAlloc` fails.
        pub fn allocate(size: usize) -> Result<Self, LoaderError> {
            if size == 0 {
                return Err(LoaderError::InvalidSize);
            }

            let base = unsafe {
                VirtualAlloc(
                    ptr::null(),
                    size,
                    MEM_COMMIT | MEM_RESERVE,
                    PAGE_READWRITE,
                )
            };

            if base.is_null() {
                return Err(LoaderError::AllocationFailed {
                    last_error: unsafe { GetLastError() },
                });
            }

            Ok(Self {
                base,
                size,
                executable: Cell::new(false),
                pending_thread: Cell::new(ptr::null_mut()),
            })
        }

        /// Copy payload bytes into the staged region.
        ///
        /// The region must still have `PAGE_READWRITE` protection. Writing
        /// after a `protect_rx()` call will trigger an access violation.
        ///
        /// # Errors
        ///
        /// Returns [`LoaderError::PayloadTooLarge`] if `payload.len()` exceeds
        /// the region size.
        pub fn write(&self, payload: &[u8]) -> Result<(), LoaderError> {
            if self.executable.get() {
                return Err(LoaderError::InvalidState {
                    operation: "write after protection changed to RX",
                });
            }

            if payload.len() > self.size {
                return Err(LoaderError::PayloadTooLarge {
                    payload_len: payload.len(),
                    region_size: self.size,
                });
            }

            unsafe {
                ptr::copy_nonoverlapping(
                    payload.as_ptr(),
                    self.base as *mut u8,
                    payload.len(),
                );
            }

            Ok(())
        }

        /// Flush the CPU instruction cache for this memory region.
        ///
        /// Windows requires callers to ensure instruction-cache coherency
        /// before executing bytes written to a data page. The lab calls this
        /// API even though the current sample targets x86-64.
        ///
        /// # Errors
        ///
        /// Returns [`LoaderError::CacheFlushFailed`] if the kernel call fails.
        pub fn flush_icache(&self) -> Result<(), LoaderError> {
            let result: BOOL = unsafe {
                FlushInstructionCache(
                    GetCurrentProcess(),
                    self.base,
                    self.size,
                )
            };

            if result == 0 {
                return Err(LoaderError::CacheFlushFailed {
                    last_error: unsafe { GetLastError() },
                });
            }

            Ok(())
        }

        /// Transition memory protection from `PAGE_READWRITE` to
        /// `PAGE_EXECUTE_READ`.
        ///
        /// After this call, the region is executable but no longer writable,
        /// enforcing the W^X invariant. Returns the previous protection flags.
        ///
        /// # Errors
        ///
        /// Returns [`LoaderError::ProtectFailed`] if `VirtualProtect` fails.
        pub fn protect_rx(&self) -> Result<u32, LoaderError> {
            if self.executable.get() {
                return Err(LoaderError::InvalidState {
                    operation: "protect an already executable region",
                });
            }

            let mut old_protect: u32 = 0;

            let result: BOOL = unsafe {
                VirtualProtect(
                    self.base,
                    self.size,
                    PAGE_EXECUTE_READ,
                    &mut old_protect,
                )
            };

            if result == 0 {
                return Err(LoaderError::ProtectFailed {
                    last_error: unsafe { GetLastError() },
                });
            }

            // The API call succeeded, so subsequent writes are rejected by
            // the wrapper before they can fault in native code.
            self.executable.set(true);

            Ok(old_protect)
        }

        /// Query the current memory protection flags for this region via
        /// `VirtualQuery` and return the `Protect` field from
        /// `MEMORY_BASIC_INFORMATION`.
        ///
        /// # Errors
        ///
        /// Returns [`LoaderError::QueryFailed`] if `VirtualQuery` fails.
        pub fn query_protection(&self) -> Result<u32, LoaderError> {
            let mut mbi: MEMORY_BASIC_INFORMATION = unsafe { mem::zeroed() };

            let bytes_returned = unsafe {
                VirtualQuery(
                    self.base,
                    &mut mbi,
                    mem::size_of::<MEMORY_BASIC_INFORMATION>(),
                )
            };

            if bytes_returned == 0 {
                return Err(LoaderError::QueryFailed {
                    last_error: unsafe { GetLastError() },
                });
            }

            Ok(mbi.Protect)
        }

        /// Assert that the current memory protection matches `expected`.
        ///
        /// Combines `query_protection()` with an equality check, returning
        /// a clear error if the protection flags do not match.
        ///
        /// # Errors
        ///
        /// Returns [`LoaderError::QueryFailed`] or
        /// [`LoaderError::VerifyFailed`].
        pub fn verify_protection(&self, expected: u32) -> Result<(), LoaderError> {
            let actual = self.query_protection()?;

            if actual != expected {
                return Err(LoaderError::VerifyFailed { expected, actual });
            }

            Ok(())
        }

        /// Execute the staged code as a direct function pointer call on the
        /// current thread.
        ///
        /// # Safety
        ///
        /// The staged memory must contain valid position-independent machine
        /// code for the current architecture ending with a `RET` instruction.
        /// Memory protection must have been transitioned to `PAGE_EXECUTE_READ`
        /// before calling this method. The state check is also enforced at
        /// runtime and returns [`LoaderError::InvalidState`] when omitted.
        pub unsafe fn execute_inline(&self) -> Result<(), LoaderError> {
            if !self.executable.get() {
                return Err(LoaderError::InvalidState {
                    operation: "execute before protection changed to RX",
                });
            }
            if !self.pending_thread.get().is_null() {
                return Err(LoaderError::InvalidState {
                    operation: "execute while a previous thread is pending",
                });
            }
            let f = mem::transmute::<*mut c_void, fn()>(self.base);
            f();
            Ok(())
        }

        /// Execute the staged code in a new OS thread and wait for completion.
        ///
        /// The staged code is dispatched through `CreateThread` using the
        /// `LPTHREAD_START_ROUTINE` calling convention (`extern "system"`).
        /// The thread handle is closed after the wait completes.
        ///
        /// Returns the thread exit code (the value returned by the payload in
        /// `EAX`/`RAX`).
        ///
        /// # Safety
        ///
        /// Same requirements as [`execute_inline`], plus the payload must
        /// conform to the `extern "system" fn(*mut c_void) -> u32` ABI
        /// (first argument in RCX on x64, return value in EAX).
        pub unsafe fn execute_thread(&self) -> Result<u32, LoaderError> {
            if !self.executable.get() {
                return Err(LoaderError::InvalidState {
                    operation: "execute before protection changed to RX",
                });
            }
            if !self.pending_thread.get().is_null() {
                return Err(LoaderError::InvalidState {
                    operation: "start another thread while a previous thread is pending",
                });
            }

            let start_routine = mem::transmute::<
                *mut c_void,
                unsafe extern "system" fn(*mut c_void) -> u32,
            >(self.base);

            let handle: HANDLE = CreateThread(
                ptr::null(),
                0,
                Some(start_routine),
                ptr::null_mut(),
                0,
                ptr::null_mut(),
            );

            if handle.is_null() {
                return Err(LoaderError::ThreadCreationFailed {
                    last_error: GetLastError(),
                });
            }

            let wait_result = WaitForSingleObject(handle, INFINITE);

            if wait_result != WAIT_OBJECT_0 {
                let last_error = if wait_result == WAIT_FAILED {
                    GetLastError()
                } else {
                    0
                };
                // Keep ownership of the handle. Drop/release will wait for
                // the thread before freeing the code region.
                self.pending_thread.set(handle);
                return Err(LoaderError::ThreadWaitFailed {
                    wait_result,
                    last_error,
                });
            }

            let mut exit_code: u32 = 0;
            if GetExitCodeThread(handle, &mut exit_code) == 0 {
                let last_error = GetLastError();
                if CloseHandle(handle) == 0 {
                    self.pending_thread.set(handle);
                }
                return Err(LoaderError::ThreadExitCodeFailed { last_error });
            }
            if CloseHandle(handle) == 0 {
                self.pending_thread.set(handle);
                return Err(LoaderError::ThreadHandleCloseFailed {
                    last_error: GetLastError(),
                });
            }

            Ok(exit_code)
        }

        /// Release the virtual memory region explicitly with error reporting.
        ///
        /// Consumes `self` to prevent use-after-free. If you do not call this
        /// method, `Drop` will silently release the memory.
        ///
        /// # Errors
        ///
        /// Returns [`LoaderError::FreeFailed`] if `VirtualFree` fails.
        pub fn release(mut self) -> Result<(), LoaderError> {
            self.finish_pending_thread()?;

            let result: BOOL = unsafe {
                VirtualFree(self.base, 0, MEM_RELEASE)
            };

            if result == 0 {
                let err = unsafe { GetLastError() };
                return Err(LoaderError::FreeFailed { last_error: err });
            }

            // Prevent Drop from attempting a second free
            self.base = ptr::null_mut();
            Ok(())
        }

        fn finish_pending_thread(&self) -> Result<(), LoaderError> {
            let handle = self.pending_thread.get();
            if handle.is_null() {
                return Ok(());
            }

            let wait_result = unsafe { WaitForSingleObject(handle, INFINITE) };
            if wait_result != WAIT_OBJECT_0 {
                return Err(LoaderError::ThreadWaitFailed {
                    wait_result,
                    last_error: if wait_result == WAIT_FAILED {
                        unsafe { GetLastError() }
                    } else {
                        0
                    },
                });
            }

            if unsafe { CloseHandle(handle) } == 0 {
                return Err(LoaderError::ThreadHandleCloseFailed {
                    last_error: unsafe { GetLastError() },
                });
            }
            self.pending_thread.set(ptr::null_mut());
            Ok(())
        }

        /// Returns the base address of the staged memory region.
        pub fn base_ptr(&self) -> *mut c_void {
            self.base
        }

        /// Returns the requested region size (before page-alignment rounding).
        pub fn region_size(&self) -> usize {
            self.size
        }
    }

    impl Drop for StagedMemory {
        fn drop(&mut self) {
            // A failed wait leaves the handle owned by this value. Never
            // release the code page until that thread has stopped.
            if !self.pending_thread.get().is_null() {
                let wait_result = unsafe {
                    WaitForSingleObject(self.pending_thread.get(), INFINITE)
                };
                if wait_result != WAIT_OBJECT_0 {
                    return;
                }
                unsafe {
                    CloseHandle(self.pending_thread.get());
                }
                self.pending_thread.set(ptr::null_mut());
            }

            if !self.base.is_null() {
                unsafe {
                    VirtualFree(self.base, 0, MEM_RELEASE);
                }
            }
        }
    }

    // Re-export protection constants for callers
    pub use windows_sys::Win32::System::Memory::{PAGE_EXECUTE_READ, PAGE_READWRITE};
}

#[cfg(windows)]
pub use platform::*;
