# Changelog

All notable changes to The BlackHAT Roadmap will be documented in this file.

The format loosely follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Added
- **Phase -1 Diagram Suite (`assets/diagrams/PHASE_-1/`)**: Replaced all 27 legacy PNGs with 36 newly rendered, unified architectural diagrams (`Diagram_1_...` through `Diagram_36_...`), including 9 new diagrams:
  - `Diagram_6_Secure_Communications_Threat_&_Metadata_Spectrum_(2026-2027).png`
  - `Diagram_7_SimpleX_Zero-ID_Unidirectional_Message_Queues_(No_Social_Graph).png`
  - `Diagram_8_Mobile_Attack_Surface_(IMSI_Catchers_&_Dual-Phone_Colocation).png`
  - `Diagram_12_Tor_v3_6-Hop_Rendezvous_&_x25519_Client_Authorization_Protocol.png`
  - `Diagram_15_VPN-Tor_Chaining,_Proxychains_Bypass_Traps_&_DNS_Leak_Controls.png`
  - `Diagram_16_Browser_Fingerprinting_Surface_&_The_Crowd-Blending_Paradox.png`
  - `Diagram_20_Qubes_OS_4.3_(Xen_4.19)_Research_Compartment_Architecture.png`
  - `Diagram_28_Cold_Boot_DRAM_Master-Key_Residency_&_Shutdown_State_Transitions.png`
  - `Diagram_36_Phase_-1_Five-Week_Execution_&_Verification_Gate.png`
- **Phase 0 Diagram Suite (`assets/diagrams/PHASE_0/`)**: Replaced all 6 legacy PNGs with 17 newly rendered, unified architectural diagrams (`Diagram_1_...` through `Diagram_17_...`), including 11 new diagrams:
  - `Diagram_3_MMU_Virtual-to-Physical_Translation_&_Page_Permission_Enforcement.png`
  - `Diagram_4_System_Call_Transition_and_Unix_Process_Creation.png`
  - `Diagram_5_C_Pointers,_Stack_vs_Heap_Lifetimes,_and_Memory_Error_Primitives.png`
  - `Diagram_6_ELF_Dynamic_Linking_&_Lazy_.plt_-_.got.plt_Resolution.png`
  - `Diagram_10_x86-64_System_V_Stack_Frame_&_Buffer_Overflow_Mechanics.png`
  - `Diagram_12_Reverse_Engineering_Triage_Workflow_(Static_+_Dynamic_Loop).png`
  - `Diagram_13_TLS_Certificate_Chain_of_Trust.png`
  - `Diagram_14_TLS_1.3_1-RTT_Handshake_&_Hybrid_X25519MLKEM768_Key_Exchange.png`
  - `Diagram_15_x86-64_vs_ARM64_Architecture_&_Calling_Convention_Map.png`
  - `Diagram_16_ptmalloc2_Heap_Chunk_Structure_and_Allocation_Bins.png`
  - `Diagram_17_GDB_+_GEF-Pwndbg_Dynamic_Analysis_&_Segfault_Triage_Loop.png`
- **Community Support & Funding**: Added Polar.sh sponsorship links, `.github/FUNDING.yml` configuration, and expanded discovery navigation in `README.md`.

### Changed
- **Phase -1 Major Overhaul (`phases/PHASE_-1.md`)**: Expanded from 4,361 to 4,921 lines (+560 lines, 100 code blocks across 24 modules) with 2026-2027 tradecraft updates, explicit `<a id="...">` section anchors, companion manual cross-links, and removal of stale legacy version markers:
  - **Legal, Regulatory & Counter-OSINT (Sections 2-4, 11, 14):** Added US CLOUD Act, EU e-Evidence Regulation (2023/1543), CFAA *Van Buren* / UK CMA s.1-3ZA / statutes of limitations, EU TFR (2023/1113) & AMLR (2024/1624), US FinCEN GTO/structuring rules, CBP Directive 3340-049B (*United States v. Alisigwe*), UK Schedule 7 / RIPA Part III penalties, Scattered Spider (2022-2025) and Joshua Schulte (2024) updates, `pipx` PEP 668 OSINT workflows, and AI reverse face-search self-audits.
  - **Communications & Mobile OPSEC (Sections 6-7):** Added Signal PQXDH + SPQR post-quantum ratchet, Usernames, and Registration Lock; elevated SimpleX Chat zero-ID unidirectional queues; noted Session Protocol v2 forward-secrecy rollout tradeoffs; modernized GPG generation to Ed25519/Curve25519 with anti-keyserver warnings; updated GrapheneOS guidance for Pixel 8/9/10 hardware MTE, Accrescent/Obtainium app sourcing, USB-C port protection, eSIM EID/IMEI linkage risks, and multi-radio Faraday bag verification.
  - **Infrastructure, Network Stack & Fingerprinting (Sections 8-10):** Updated XMR-accepting VPS guidance (Njalla, FlokiNET, Alexhost, Kyun/`kyun.sh`, SporeStack, and Nov 2026 1984 Hosting incident note) and Certificate Transparency (`crt.sh`) risks; rewrote VPS hardening for Ubuntu 24.04/26.04 LTS (`99-hardening.conf` drop-in, `ssh.socket` port override, `mlkem768x25519-sha256` / `sntrup761` KEX, `fail2ban` systemd journald backend); upgraded Apache/Nginx redirectors to proxy over encrypted WireGuard tunnels (`10.10.0.2:8443`) with realistic `200 OK` decoys; added Tor v3 `x25519` Client Authorization (`authorized_clients`), `X25519MLKEM768` link TLS, Conflux, `lyrebird` (`obfs4`/`webtunnel`) bridges, self-hosted WireGuard server with dual-stack IPv4/IPv6 kill switches, and `proxychains4` static Go/Rust/UDP leak warnings; updated browser fingerprinting coverage (WebGPU in Firefox 141+, DNT removal in Firefox 135, `user.js` dFPI `cookieBehavior = 5` and `clearOnShutdown_v2`).
  - **Monero, Stylometry & Research OS (Sections 11-13):** Added Monero ring size 16 CLSAG, FCMP++ / Carrot context, TRM Labs / Mempool.space / KYCP.org references, Haveno/RetoSwap v2.0.0+ multisig fix, `eigenwallet` atomic swaps, and Trezor Safe / Coldcard self-custody guidance; replaced unmaintained `Anonymouth` with manual calibration, Code Stylometry defenses, and a safe Python-JSON Ollama script; updated OS baselines for Tails 7.x, Whonix 18 (`upgrade-nonroot`), Qubes OS 4.3 (Xen 4.19), open-firmware hardware (Coreboot/Libreboot/Dasharo), global NetworkManager MAC randomization, `/etc/sysctl.d/`, and LUKS2 `luksConvertKey --pbkdf argon2id`.
  - **Metadata, Deletion, Forensics & Hardware Defense (Sections 16-23):** Added **Dangerzone** inbound document sanitization; aligned erasure guidance with **NIST SP 800-88 Rev. 2**, CoW filesystem caveats, `cryptsetup erase`, and `nvme sanitize`; documented kernel eBPF telemetry (Falco), Debian 13 `wtmpdb`, CAPE Sandbox (replacing Cuckoo), and cloud LLM logging; expanded local artifact cleanup (`LESSHISTFILE=-`, `SQLITE_HISTORY=/dev/null`, `~/.viminfo`, Neovim `shada`, Snap Firefox profiles, `git-filter-repo`); expanded Section 20 with Intel TME, mandatory `--tpm2-with-pin=yes` + `dracut` requirements, `ram-wipe.service` (`sdmem`), `cryptsetup luksSuspend`, offline Live USB `/boot` verification, and new **Section 20.3** (Thunderbolt/USB4/PCIe DMA, strict kernel IOMMU `iommu.strict=1`, `usbguard`); added pre-subpoena spoliation guards to Burn Protocol, OnionShare/Vaultwarden dead drops, and a hardened Section 23 self-test script.
- **Phase 0 Major Overhaul (`phases/PHASE_0.md`)**: Expanded from 3,781 to 4,097 lines (+316 lines, 98 code blocks across 23 modules, including new subsections `1B.7b` and `2.8`) with 2026-2027 systems baselines, explicit `<a id="...">` section anchors, Lab Setup Guide companion callout, Curated Ecosystem links, and `v1.2.2 · 2027 Edition` metadata:
  - **OS, Linux Primitives & Lab Tooling (Sections 1, 1B, 3, 17-18):** Updated recommended base system from Ubuntu 22.04 LTS to Ubuntu 24.04 LTS (with Ubuntu 26.04 LTS, Debian 12/13, Kali, and WSL2 `Ubuntu-24.04` guidance); added Linux capabilities (`getcap`), namespaces/`cgroups`, and Seccomp-BPF; added **Section 1B.7b** (CMake, Ninja `compile_commands.json`, and Git N-day patch diffing); updated lab installs for PEP 668 virtual environments (`~/phase0-venv`), `gdb-multiarch`, `valgrind`, `bsdextrautils`, Ghidra 12.2+ (`openjdk-25-jdk`), standalone `pwndbg-gdb` alongside GEF, `tmux` split-pane debugging, Windows 11 Enterprise Evaluation ISO, and System Informer (replacing Process Hacker 2).
  - **C Compilation Pipeline, Memory Safety & Python (Sections 2-3, 16):** Added **Section 2.8** covering the 4-stage `gcc` compilation pipeline (`-E`, `-S`, `-c`, `ld`), static vs. dynamic linking, and `LD_PRELOAD` hooking; hardened C snippets (`int main(void)`, `_exit(1)` in forked children, temporary `realloc` pointer, overflow-safe comparator, `SYS_exit_group`, `int32_t` signed overflow UB, `mmap`-backed Milestone Project 2 allocator replacing deprecated `sbrk()`, and GCC 14/15 prototypes); updated Python baseline to 3.12+/3.14 with PEP 668 venvs, 64-bit ELF guards, `TimeoutError` handling, deadlock-safe `subprocess.Popen` (`stderr=subprocess.STDOUT`), and exact TCP SYN+ACK flag masking.
  - **Networking, x86-64/ARM64 Assembly & RE (Sections 4-6, 8):** Added `SSLKEYLOGFILE` TLS 1.3 decryption (`tshark`), `ping -6` (replacing deprecated `ping6`), RFC 1918 vs. host-local range separation, and 7 core DNS record types; modernized NASM examples with `default rel` / `lea [rel msg]` PIE safety and `.note.GNU-stack` non-executable stack markers; added Intel CET `endbr64` in compiler disassembly; expanded Section 6 with Mach-O comparison, binary exploit mitigations table (`checksec`: NX, Stack Canary, PIE/ASLR, Partial vs. Full RELRO, Intel CET), Rizin/Cutter and Iaito guidance, and GDB `start` + `break *strcmp@plt` IFUNC notes; updated ARM64 coverage (`b.eq` dotted syntax, `adr` PC-relative addressing, `qemu-aarch64-static` cross-testing, `syscall.sh/arm64`, and *Blue Fox* reference).
  - **Cryptography & Modern glibc Internals (Sections 7, 9):** Added Curve25519 (X25519/Ed25519), HMAC vs. length-extension, Argon2id/HKDF KDFs, NIST post-quantum standards (FIPS 203 ML-KEM, FIPS 204 ML-DSA, FIPS 205 SLH-DSA) and hybrid `X25519MLKEM768`, and SAN-compliant OpenSSL self-signed certs; updated `ptmalloc2` coverage for Ubuntu 24.04 (`glibc 2.39`) and Ubuntu 26.04 (`glibc 2.42`/`2.43`: `tcache` expanded to 4 MiB / 16 entries per bin and fastbins removed).
- **Lab 01 Dynamic API Resolver (`payloads/01_dynamic_api_resolver/`)**: Re-architected into a modular cross-architecture C library (`resolver.h`, `resolver.c`) supporting x64 (`GS`), x86 (`FS`), and ARM64 (`x18`) TEB/PEB traversal, recursive forwarded export resolution (including ordinal forwarders and optional `RES_FLAG_LOAD_FORWARDERS` fallback), seeded DJB2 hash generation and `--verify` pipeline (`hash_gen.py`, `hashes.h`), zero-CRT `-nostdlib` entry (`ResolverEntry` in `main.c`), expanded `Makefile` targets (`nocrt`, `test`, `verify`, `inspect`), native unit tests (`tests/test_resolver.c`), and Windows NT internals documentation.
- **Lab 02 Offensive Rust Loader (`payloads/02_offensive_rust_loader/`)**: Refactored into a modular RAII `StagedMemory` library (`src/lib.rs`) enforcing strict W^X progression (`PAGE_READWRITE` -> write -> `FlushInstructionCache` -> `VirtualQuery` verification -> `PAGE_EXECUTE_READ` -> inline/`CreateThread` dispatch -> `VirtualFree` on `Drop`), structured `LoaderError` diagnostics, `windows-sys` 0.60 upgrade, 8-stage interactive demonstration (`src/main.rs`), integration test suite (`tests/loader_test.rs`), and defensive telemetry documentation.
- **Repository Navigation & Metrics (`README.md`, `TRACKER.md`, `assets/README.md`)**: Relocated `TRACKER.md` from `.github/TRACKER.md` to the repository root; aligned Phase -1 (`3-5 weeks`) and Phase 0 (`5-8 months`) timelines and syllabus formatting in `README.md`; synchronized verified metrics across 17 master modules (44,900+ lines, ~1.90 MB, 1,060+ code blocks, 185+ diagrams across 188 PNGs, 2,600+ payload code lines) and updated `assets/README.md` diagram totals.

### Fixed
- **Phase -1 Command & Hardening Accuracy (`phases/PHASE_-1.md`)**: Corrected `maigret` clearnet Tor proxy usage (`--proxy`), `mat2 --show` flags, Ubuntu 24.04/26.04 `ssh.socket` and `fail2ban` systemd journald handling, valid AMD IOMMU kernel flags (`amd_iommu=force_isolation iommu.strict=1`), LUKS2 Argon2id keyslot conversion steps, and mandatory TPM2 PIN enrollment warnings.
- **Phase 0 Technical Accuracy & Code Fixes (`phases/PHASE_0.md`)**: Corrected x86-64 4-level virtual address space size (256 TB total: ~128 TB userspace + ~128 TB kernel), System V ABI 16-byte stack alignment (`rsp % 16 == 0` before `call`), `r11`/`rdx` register descriptions, `movsxd`/`cqo` usage, `int8_t` integer-promotion UB note, double-dereference comment (`100`), `wait4` syscall #61 and `openat` `strace` filtering, ARM64 `h0`/`b0` SIMD vs. GP register distinction and lack of arbitrary predication, `glibc` spelling (`glib` -> `glibc`), GDB `info proc mappings` (replacing `shell cat /proc/self/maps`), and stale documentation links (`arm64.syscall.sh` -> `syscall.sh/arm64`, OpenSSL `man1` docs, glibc `2.39` source, Windows 11 Enterprise Evaluation ISO).
- **Broken Link Cleanup (`README.md`)**: Removed stale `*(New in v5.5)*` / `*(Expanded in v5.5)*` labels on Phase -1 sections 19-22 and removed the broken `#author-and-version` TOC link under Final Word.

---

## [1.2.2] - 2026-10-30

### Added
- **Maximum Anonymity Workflow (`black-bag/Max_Anonymity_Workflow.md`)**: The quick-reference architectural blueprint for the complete anonymity stack. Synthesizes Phase -1 and the Survival Tactics manual into a clear, end-to-end guide:
  - Complete traffic chain (Local Machine -> WireGuard on XMR-paid VPS -> Tor network -> Target).
  - Multi-adversary exposure analysis (what your ISP, VPN provider, Tor nodes, and destination see).
  - The OPSEC Failure Pyramid (Human, Network, Physical, and Forensic layers).
  - The Seven Layers of Maximum Anonymity (Layers 0 through 7).
  - Three-Identity compartmentalization doctrine (Real, Research, and Operational).
  - Whonix architectural leak-proof isolation mechanics.
  - Threat model tier calibration (Tiers 1 through 4).
  - 7-step pre-operational verification checklist.
  - Forensic failure post-mortem matrix detailing single points of failure.
- **Architectural Diagrams (`assets/diagrams/Max_Anonymity_Workflow/`)**:
  - `1._The_Complete_Anonymity_Chain.png`: 9-node execution flowchart from physical location through Tor exit.
  - `2._The_Seven_Layers_of_Maximum_Anonymity.png`: Comprehensive defense-in-depth layer stack.
  - `3._Verification_Flow.png`: Pre-operational go/no-go verification decision tree.
- **Curriculum Integration**: Synchronized companion references across `README.md`, `PHASE_-1.md`, `BlackHat_Long-Term_Survival_Tactics.md`, `FAQ.md`, `Final_Word.md`, `assets/README.md`, and `TRACKER.md`.

---

## [1.2.1] - 2026-10-16

### Added
- **Dual-License Framework**: Formal dual-licensing architecture separating curriculum documentation and executable engineering codebases:
  - `CC BY-SA 4.0` in `LICENSE-DOCS` covering all 45,000+ lines of written curriculum across Volume I, Volume II, field guides, trackers, and 150+ architectural diagrams.
  - Pure `MIT` in root `LICENSE` covering source code, lab harnesses, C/Rust payloads, and build automation.
- **SPDX Source Headers**: Standardized 3-line author and `SPDX-License-Identifier: MIT` metadata across weaponized payloads (`main.c`, `main.rs`, `Makefile`, and `Cargo.toml`).
- **Attribution & Anti-Theft Anchors**: Embedded canonical repository references and cross-links to the curated offensive security ecosystem across master companion guides.

---

## [1.2.0] - 2026-09-26

### Initial Public Release

The complete zero-to-elite offensive security engineering curriculum.

**Core Curriculum**
- 8 progression phases (Phase -1: OPSEC through Phase 6: Special Operations)
- 44,900+ lines of dense offensive engineering documentation
- 440+ major sections, 1,120+ subsections across 15 master modules
- 1,080+ verified code blocks across 13+ languages

**Technical Coverage**
- 300+ offensive tools cataloged across 18 operational categories
- 200+ MITRE ATT&CK techniques mapped (Enterprise v15, ICS, ATLAS)
- 150+ original high-resolution diagrams and architecture visuals
- 5 recommended learning tracks (Exploit Researcher, Red Team, Implant Dev, Hardware, Special Ops)

**Compilable Payloads**
- `01_dynamic_api_resolver`: In-memory PEB traversal and DJB2 export hashing in C
- `02_offensive_rust_loader`: RW to RX memory state flipping and binary hardening in Rust

**Field Guides**
- Comprehensive FAQ (career realities, hardware kits, quantum transition)
- Lab Setup Guide (multi-tier AD, hypervisor blueprints, malware sandbox)
- Philosophy: The BlackHat Mindset (cognitive doctrine, adversarial thinking)
- MITRE ATT&CK Quick Reference (Enterprise v15, ICS, ATLAS tactical matrix)
- Tools Inventory (300+ tools indexed by phase and category)
- Resources Aggregated (canonical literature, whitepapers, lab archives)
- Final Word (verification statistics, researcher attributions, 2027-2028 horizon)

**Black-Bag Volume**
- BlackHat Long-Term Survival Tactics: 3,000+ line counter-surveillance and lifecycle OPSEC manual

**Community Infrastructure**
- Contributing guidelines with quality thresholds
- Issue templates (curriculum fix, resource suggestion)
- Pull request template with technical validation checklist
- Operator Journey Tracker (`TRACKER.md`): comprehensive progress dashboard with date tracking, parallel learning companions, 9 specialized Phase 4 tracks, and mastery gate checkpoints
- Security policy and responsible disclosure process
- CITATION.cff for academic attribution
