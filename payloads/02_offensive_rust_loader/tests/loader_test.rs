// Author: Sagar Biswas (@SagarBiswas-MultiHAT)
// Repository: https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap
// SPDX-License-Identifier: MIT

//! Integration tests for the controlled Rust in-memory execution lab.
//!
//! These tests exercise the full W^X lifecycle on the host system,
//! verifying allocation, protection transitions, execution, and cleanup.

#![cfg(all(windows, target_arch = "x86_64"))]

use offensive_rust_loader::{
    LoaderError, StagedMemory, CONTROLLED_PAYLOAD, PAGE_EXECUTE_READ, PAGE_READWRITE,
};

/// x86-64 test payload: XOR EAX, EAX; RET (returns 0)
const TEST_PAYLOAD: [u8; 3] = [0x31, 0xC0, 0xC3];

/// x86-64 NOP + RET payload for inline execution
const NOP_RET_PAYLOAD: [u8; 2] = [0x90, 0xC3];

#[test]
fn test_controlled_payload_is_the_documented_sample() {
    assert_eq!(
        CONTROLLED_PAYLOAD,
        [0x90, 0x90, 0x90, 0x90, 0x90, 0x31, 0xC0, 0xC3]
    );
}

// =========================================================================
// Suite 1: Allocation and Release
// =========================================================================

#[test]
fn test_allocate_returns_non_null() {
    let staged = StagedMemory::allocate(64).expect("allocation failed");
    assert!(!staged.base_ptr().is_null(), "base pointer must be non-null");
    assert_eq!(staged.region_size(), 64);
    staged.release().expect("release failed");
}

#[test]
fn test_allocate_single_byte() {
    let staged = StagedMemory::allocate(1).expect("allocation failed");
    assert!(!staged.base_ptr().is_null());
    staged.release().expect("release failed");
}

#[test]
fn test_zero_sized_allocation_is_rejected() {
    assert!(matches!(
        StagedMemory::allocate(0),
        Err(LoaderError::InvalidSize)
    ));
}

#[test]
fn test_drop_releases_without_panic() {
    // Verifies that Drop does not panic when release() is not called.
    let staged = StagedMemory::allocate(64).expect("allocation failed");
    assert!(!staged.base_ptr().is_null());
    drop(staged);
    // If we reach here, Drop succeeded silently.
}

// =========================================================================
// Suite 2: Memory Protection Verification
// =========================================================================

#[test]
fn test_initial_protection_is_rw() {
    let staged = StagedMemory::allocate(64).expect("allocation failed");
    staged
        .verify_protection(PAGE_READWRITE)
        .expect("initial protection must be PAGE_READWRITE");
    staged.release().expect("release failed");
}

#[test]
fn test_protect_rx_transitions_correctly() {
    let staged = StagedMemory::allocate(64).expect("allocation failed");
    staged.write(&TEST_PAYLOAD).expect("write failed");
    staged.flush_icache().expect("flush failed");

    let old_protect = staged.protect_rx().expect("protect_rx failed");
    assert_eq!(old_protect, PAGE_READWRITE, "old protection must be RW");

    staged
        .verify_protection(PAGE_EXECUTE_READ)
        .expect("protection must be PAGE_EXECUTE_READ after transition");
    staged.release().expect("release failed");
}

#[test]
fn test_write_after_rx_is_rejected() {
    let staged = StagedMemory::allocate(64).expect("allocation failed");
    staged.write(&TEST_PAYLOAD).expect("initial write failed");
    staged.protect_rx().expect("protect_rx failed");

    assert!(matches!(
        staged.write(&TEST_PAYLOAD),
        Err(LoaderError::InvalidState { .. })
    ));
    staged.release().expect("release failed");
}

#[test]
fn test_execute_before_rx_is_rejected() {
    let staged = StagedMemory::allocate(TEST_PAYLOAD.len()).expect("allocation failed");
    let result = unsafe { staged.execute_thread() };

    assert!(matches!(
        result,
        Err(LoaderError::InvalidState { .. })
    ));
    staged.release().expect("release failed");
}

#[test]
fn test_verify_protection_detects_mismatch() {
    let staged = StagedMemory::allocate(64).expect("allocation failed");

    // Region is RW; verifying against RX should fail
    let result = staged.verify_protection(PAGE_EXECUTE_READ);
    assert!(result.is_err(), "must detect protection mismatch");

    if let Err(LoaderError::VerifyFailed { expected, actual }) = result {
        assert_eq!(expected, PAGE_EXECUTE_READ);
        assert_eq!(actual, PAGE_READWRITE);
    } else {
        panic!("expected LoaderError::VerifyFailed");
    }

    staged.release().expect("release failed");
}

// =========================================================================
// Suite 3: Payload Write Validation
// =========================================================================

#[test]
fn test_write_payload_succeeds() {
    let staged = StagedMemory::allocate(64).expect("allocation failed");
    staged.write(&TEST_PAYLOAD).expect("write must succeed");
    staged.release().expect("release failed");
}

#[test]
fn test_write_oversized_payload_fails() {
    let staged = StagedMemory::allocate(2).expect("allocation failed");
    let result = staged.write(&TEST_PAYLOAD); // 3 bytes into 2-byte region
    assert!(result.is_err(), "oversized write must fail");

    if let Err(LoaderError::PayloadTooLarge { payload_len, region_size }) = result {
        assert_eq!(payload_len, 3);
        assert_eq!(region_size, 2);
    } else {
        panic!("expected LoaderError::PayloadTooLarge");
    }

    staged.release().expect("release failed");
}

// =========================================================================
// Suite 4: Full Lifecycle Execution
// =========================================================================

#[test]
fn test_full_lifecycle_inline() {
    let staged = StagedMemory::allocate(NOP_RET_PAYLOAD.len()).expect("alloc");
    staged.write(&NOP_RET_PAYLOAD).expect("write");
    staged.flush_icache().expect("flush");
    staged.protect_rx().expect("protect");
    staged.verify_protection(PAGE_EXECUTE_READ).expect("verify");
    unsafe {
        staged.execute_inline().expect("inline execution");
    }
    staged.release().expect("release");
}

#[test]
fn test_full_lifecycle_thread() {
    let staged = StagedMemory::allocate(TEST_PAYLOAD.len()).expect("alloc");
    staged.write(&TEST_PAYLOAD).expect("write");
    staged.flush_icache().expect("flush");
    staged.protect_rx().expect("protect");
    staged.verify_protection(PAGE_EXECUTE_READ).expect("verify");

    let exit_code = unsafe {
        staged.execute_thread().expect("thread execution")
    };
    assert_eq!(exit_code, 0, "payload must return 0 via XOR EAX,EAX");
    staged.release().expect("release");
}

#[test]
fn test_query_protection_returns_valid_flags() {
    let staged = StagedMemory::allocate(64).expect("alloc");

    let prot_rw = staged.query_protection().expect("query RW");
    assert_eq!(prot_rw, PAGE_READWRITE);

    staged.write(&TEST_PAYLOAD).expect("write");
    staged.flush_icache().expect("flush");
    staged.protect_rx().expect("protect");

    let prot_rx = staged.query_protection().expect("query RX");
    assert_eq!(prot_rx, PAGE_EXECUTE_READ);

    staged.release().expect("release");
}
