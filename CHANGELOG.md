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
- **Community Support & Funding**: Added Polar.sh sponsorship links, `.github/FUNDING.yml` configuration, and expanded discovery navigation in `README.md`.

### Changed
- **Phase -1 Major Overhaul (`phases/PHASE_-1.md`)**: Expanded from 4,361 to 4,921 lines (+560 lines, 100 code blocks across 24 modules) with 2026-2027 tradecraft updates, explicit `<a id="...">` section anchors, companion manual cross-links, and removal of stale legacy version markers:
  - **Legal, Regulatory & Counter-OSINT (Sections 2-4, 11, 14):** Added US CLOUD Act, EU e-Evidence Regulation (2023/1543), CFAA *Van Buren* / UK CMA s.1-3ZA / statutes of limitations, EU TFR (2023/1113) & AMLR (2024/1624), US FinCEN GTO/structuring rules, CBP Directive 3340-049B (*United States v. Alisigwe*), UK Schedule 7 / RIPA Part III penalties, Scattered Spider (2022-2025) and Joshua Schulte (2024) updates, `pipx` PEP 668 OSINT workflows, and AI reverse face-search self-audits.
  - **Communications & Mobile OPSEC (Sections 6-7):** Added Signal PQXDH + SPQR post-quantum ratchet, Usernames, and Registration Lock; elevated SimpleX Chat zero-ID unidirectional queues; noted Session Protocol v2 forward-secrecy rollout tradeoffs; modernized GPG generation to Ed25519/Curve25519 with anti-keyserver warnings; updated GrapheneOS guidance for Pixel 8/9/10 hardware MTE, Accrescent/Obtainium app sourcing, USB-C port protection, eSIM EID/IMEI linkage risks, and multi-radio Faraday bag verification.
  - **Infrastructure, Network Stack & Fingerprinting (Sections 8-10):** Updated XMR-accepting VPS guidance (Njalla, FlokiNET, Alexhost, Kyun/`kyun.sh`, SporeStack, and Nov 2026 1984 Hosting incident note) and Certificate Transparency (`crt.sh`) risks; rewrote VPS hardening for Ubuntu 24.04/26.04 LTS (`99-hardening.conf` drop-in, `ssh.socket` port override, `mlkem768x25519-sha256` / `sntrup761` KEX, `fail2ban` systemd journald backend); upgraded Apache/Nginx redirectors to proxy over encrypted WireGuard tunnels (`10.10.0.2:8443`) with realistic `200 OK` decoys; added Tor v3 `x25519` Client Authorization (`authorized_clients`), `X25519MLKEM768` link TLS, Conflux, `lyrebird` (`obfs4`/`webtunnel`) bridges, self-hosted WireGuard server with dual-stack IPv4/IPv6 kill switches, and `proxychains4` static Go/Rust/UDP leak warnings; updated browser fingerprinting coverage (WebGPU in Firefox 141+, DNT removal in Firefox 135, `user.js` dFPI `cookieBehavior = 5` and `clearOnShutdown_v2`).
  - **Monero, Stylometry & Research OS (Sections 11-13):** Added Monero ring size 16 CLSAG, FCMP++ / Carrot context, TRM Labs / Mempool.space / KYCP.org references, Haveno/RetoSwap v2.0.0+ multisig fix, `eigenwallet` atomic swaps, and Trezor Safe / Coldcard self-custody guidance; replaced unmaintained `Anonymouth` with manual calibration, Code Stylometry defenses, and a safe Python-JSON Ollama script; updated OS baselines for Tails 7.x, Whonix 18 (`upgrade-nonroot`), Qubes OS 4.3 (Xen 4.19), open-firmware hardware (Coreboot/Libreboot/Dasharo), global NetworkManager MAC randomization, `/etc/sysctl.d/`, and LUKS2 `luksConvertKey --pbkdf argon2id`.
  - **Metadata, Deletion, Forensics & Hardware Defense (Sections 16-23):** Added **Dangerzone** inbound document sanitization; aligned erasure guidance with **NIST SP 800-88 Rev. 2**, CoW filesystem caveats, `cryptsetup erase`, and `nvme sanitize`; documented kernel eBPF telemetry (Falco), Debian 13 `wtmpdb`, CAPE Sandbox (replacing Cuckoo), and cloud LLM logging; expanded local artifact cleanup (`LESSHISTFILE=-`, `SQLITE_HISTORY=/dev/null`, `~/.viminfo`, Neovim `shada`, Snap Firefox profiles, `git-filter-repo`); expanded Section 20 with Intel TME, mandatory `--tpm2-with-pin=yes` + `dracut` requirements, `ram-wipe.service` (`sdmem`), `cryptsetup luksSuspend`, offline Live USB `/boot` verification, and new **Section 20.3** (Thunderbolt/USB4/PCIe DMA, strict kernel IOMMU `iommu.strict=1`, `usbguard`); added pre-subpoena spoliation guards to Burn Protocol, OnionShare/Vaultwarden dead drops, and a hardened Section 23 self-test script.
- **Lab 01 Dynamic API Resolver (`payloads/01_dynamic_api_resolver/`)**: Re-architected into a modular cross-architecture C library (`resolver.h`, `resolver.c`) supporting x64 (`GS`), x86 (`FS`), and ARM64 (`x18`) TEB/PEB traversal, recursive forwarded export resolution (including ordinal forwarders and optional `RES_FLAG_LOAD_FORWARDERS` fallback), seeded DJB2 hash generation and `--verify` pipeline (`hash_gen.py`, `hashes.h`), zero-CRT `-nostdlib` entry (`ResolverEntry` in `main.c`), expanded `Makefile` targets (`nocrt`, `test`, `verify`, `inspect`), native unit tests (`tests/test_resolver.c`), and Windows NT internals documentation.
- **Lab 02 Offensive Rust Loader (`payloads/02_offensive_rust_loader/`)**: Refactored into a modular RAII `StagedMemory` library (`src/lib.rs`) enforcing strict W^X progression (`PAGE_READWRITE` -> write -> `FlushInstructionCache` -> `VirtualQuery` verification -> `PAGE_EXECUTE_READ` -> inline/`CreateThread` dispatch -> `VirtualFree` on `Drop`), structured `LoaderError` diagnostics, `windows-sys` 0.60 upgrade, 8-stage interactive demonstration (`src/main.rs`), integration test suite (`tests/loader_test.rs`), and defensive telemetry documentation.
- **Repository Navigation & Metrics (`README.md`, `TRACKER.md`)**: Relocated `TRACKER.md` from `.github/TRACKER.md` to the repository root; aligned Phase -1 duration (`3-5 weeks`) and syllabus formatting in `README.md`; synchronized verified metrics across 17 master modules (44,600+ lines, ~1.88 MB, 1,060+ code blocks, 175+ diagrams, 2,600+ payload code lines).

### Fixed
- **Phase -1 Command & Hardening Accuracy (`phases/PHASE_-1.md`)**: Corrected `maigret` clearnet Tor proxy usage (`--proxy`), `mat2 --show` flags, Ubuntu 24.04/26.04 `ssh.socket` and `fail2ban` systemd journald handling, valid AMD IOMMU kernel flags (`amd_iommu=force_isolation iommu.strict=1`), LUKS2 Argon2id keyslot conversion steps, and mandatory TPM2 PIN enrollment warnings.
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
