# PHASE -1: OPSEC and Infrastructure

**Author:** Sagar Biswas ([@SagarBiswas-MultiHAT](https://github.com/SagarBiswas-MultiHAT))<br/> 
**Canonical Repository:** [The BlackHAT Roadmap](https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap)<br/>
**Curated Ecosystem:** [Awesome Cybersecurity Paths](https://github.com/SagarBiswas-MultiHAT/awesome-cybersecurity-paths) · [Penetration Testing Roadmap](https://github.com/SagarBiswas-MultiHAT/penetration-testing-roadmap) · [Awesome Cybersecurity Books](https://github.com/SagarBiswas-MultiHAT/awesome-cybersecurity-books)<br/>
**License:** [CC BY-SA 4.0](https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap/blob/main/LICENSE-DOCS)<br/>
**Version:** v1.2.2 · 2027 Edition<br/>
**Status:** Start here. Before Linux. Before Python. Before everything.

> **Companion Manuals:** Read [Maximum Anonymity Workflow](../black-bag/Max_Anonymity_Workflow.md) for the end-to-end 7-layer blueprint and [BlackHat Long-Term Survival Tactics](../black-bag/BlackHat_Long-Term_Survival_Tactics.md) for advanced counter-surveillance and exit tradecraft.

<div align="right">

**Habit before tools. Discipline before code. Survival before shells.**

</div>


> "Every operator who got caught was not caught because their exploit failed. They were caught because a human-layer decision burned them."

---

<a id="table-of-contents"></a>
## TABLE OF CONTENTS

1. [Why This Comes Before Everything Else](#1-why-this-comes-before-everything-else)
2. [Real Operators. Real Failures. Real Lessons.](#2-real-operators-real-failures-real-lessons)
3. [The Legal Framework: Read This First](#3-the-legal-framework-read-this-first)
4. [Counter-OSINT: Know Your Exposure Before You Start](#4-counter-osint-know-your-exposure-before-you-start)
5. [Threat Modeling: Think Before You Act](#5-threat-modeling-think-before-you-act)
6. [Communication Security: The Number One Arrest Vector](#6-communication-security-the-number-one-arrest-vector)
7. [Phone and Mobile OPSEC](#7-phone-and-mobile-opsec)
8. [Anonymous Infrastructure Setup](#8-anonymous-infrastructure-setup)
9. [Anonymization Stack: VPN, Tor, and Chaining](#9-anonymization-stack-vpn-tor-and-chaining)
10. [Browser Fingerprinting: You Are Being Identified](#10-browser-fingerprinting-you-are-being-identified)
11. [Cryptocurrency: Why Monero and How It Actually Works](#11-cryptocurrency-why-monero-and-how-it-actually-works)
12. [Identity Compartmentalization and Stylometry](#12-identity-compartmentalization-and-stylometry)
13. [Secure Research OS](#13-secure-research-os)
14. [Physical OPSEC: The Layer Most Guides Ignore](#14-physical-opsec-the-layer-most-guides-ignore)
15. [Timing and Pattern OPSEC: The Invisible Fingerprint](#15-timing-and-pattern-opsec-the-invisible-fingerprint)
16. [Metadata: The Silent Killer](#16-metadata-the-silent-killer)
17. [Secure Deletion: Leaving Nothing Behind](#17-secure-deletion-leaving-nothing-behind)
18. [What Logs Exist on Every System You Touch](#18-what-logs-exist-on-every-system-you-touch)
19. [Forensic Artifacts on Your Own Machine](#19-forensic-artifacts-on-your-own-machine)
20. [Cold Boot and Evil Maid: Concrete Mitigations](#20-cold-boot-and-evil-maid-concrete-mitigations)
21. [When Things Go Wrong: The Burn Protocol](#21-when-things-go-wrong-the-burn-protocol)
22. [Crew OPSEC and Cell Structure](#22-crew-opsec-and-cell-structure)
23. [Phase -1 Milestones Checklist](#23-phase--1-milestones-checklist)
24. [Resources](#24-resources)

---

**Duration:** 3-5 weeks | **Difficulty:** Beginner | **Hours/Week:** 10-20 | **Prerequisites:** None | **Completion Rate:** 90% (but only 40% do it properly)

---

<a id="1-why-this-comes-before-everything-else"></a>
## 1. WHY THIS COMES BEFORE EVERYTHING ELSE

Most roadmaps bury OPSEC in a later phase or skip it entirely. This is catastrophically wrong.

Here is why: **every operator who got caught was not caught because their exploit failed. They were caught because a human-layer decision burned them.** Reused a username. Emailed from a personal account. Texted about an operation from their real phone. Bought infrastructure with a credit card. Bragged in a chat room. Left their personal phone powered on near a sensitive location. Forgot to clear bash_history.

The technical stack was functional. The human stack collapsed.

OPSEC is not a tool you install after you learn to hack. It is a discipline you engrave into reflex **before** you write your first line of offensive code. Habits built early become automatic. Habits you try to add after the fact stay awkward, get skipped under pressure, and fail exactly when failure is most expensive.

There is a second reason this phase comes first: your past. Before you build new secure infrastructure, you need to know what is already exposed about you. Old usernames. Forum posts. Accounts you forgot about. Images with GPS metadata. The cleanup always happens before the construction.

**The OPSEC failure pyramid:** Most operators think about network anonymity first. Network anonymity is the middle layer. The layers that actually kill careers are above and below it.

**Diagram 1: The OPSEC Failure Pyramid (Why Operators Get Caught)**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_1_The_OPSEC_Failure_Pyramid_(Why_Operators_Get_Caught).png" alt="The OPSEC Failure Pyramid (Why Operators Get Caught)" width="450"/>

</td></tr></table>
</div>

All four layers require attention. Most guides only address the network layer. This phase addresses all four.

Build the habits now. Audit the past now. Everything you build after this phase is safer for it.

---

<a id="2-real-operators-real-failures-real-lessons"></a>
## 2. REAL OPERATORS. REAL FAILURES. REAL LESSONS.

Study these. They are more instructive than any technical tutorial. Every one of these operators had strong technical skills. Every one of them failed at a human layer.

---

### 2.1 Ross Ulbricht: Silk Road

**What he built:** A $1.2 billion darknet marketplace. Technical infrastructure was solid: Tor hidden services, Bitcoin payments, PGP communications.

**How he was caught:** In 2011, before Silk Road launched, he posted on Bitcoin and drug forums under the username `altoid`, first asking for PHP developers and later mentioning "a certain website." Investigators linked both posts, and the `altoid` account carried a Gmail address (`rossulbricht@gmail.com`) containing his real name. The FBI traced him to the Glen Park branch of the San Francisco Public Library in October 2013 and arrested him mid-session with his laptop open and unlocked, bypassing full disk encryption entirely because the machine was running.

**The failures:**
- Username reused across unrelated contexts, separated by years
- Personal email address used for operational activity
- Operated in a public physical space with an unlocked, running machine
- No dead man's switch on operational infrastructure

**The lessons:** Username reuse is fatal even across long time gaps. A running, unlocked machine negates full disk encryption. Public physical spaces with surveillance cameras are not operational environments.

---

### 2.2 Hector Xavier Monsegur (Sabu): LulzSec

**What he did:** Core member of LulzSec, responsible for high-profile attacks against Sony, Fox, the CIA, Stratfor, and others.

**How he was caught:** One night, under personal stress, he logged into an IRC channel without connecting through Tor first. His real IP address was exposed for a few minutes. The FBI had been monitoring the channel. One unprotected connection was all it took. After arrest, he cooperated with the FBI for months as an informant, leading to the arrest of his LulzSec associates. His cooperation produced more arrests than the FBI's original investigation had.

**The failures:**
- OPSEC discipline that required active effort rather than reflex; stress broke that effort once
- Associates' OPSEC was equally his problem: their failures created exposure he could hand to investigators

**The lessons:** OPSEC must be a reflex, not a decision. "Just this once without Tor" ends careers. Your associates' security is your security.

---

### 2.3 Jeremy Hammond: AntiSec

**What he did:** Hacked Stratfor (a geopolitical intelligence firm), exfiltrating 5 million emails and credit card data for 860,000 customers.

**How he was caught:** Sabu, operating as an FBI informant, directed Hammond toward the Stratfor target. Hammond was a skilled operator who kept his personal identity largely separate. He was ultimately identified through: Sabu's direct testimony (identifying Hammond's IRC handles as belonging to a real person he had met), correlation of his IRC activity timing with his real location, and physical surveillance once investigators had a geographic area.

**The failures:**
- Trusted an associate who had been compromised
- Consistent activity timing created a behavioral fingerprint
- No protocol for validating that key collaborators had not been turned

**The lessons:** Trust is an attack surface. Consistent timing is an identity signal. Physical surveillance follows digital leads.

---

### 2.4 The Scattered Spider Crew (2022-2025)

**What they did:** Social engineering and network intrusion campaigns against MGM Resorts, Caesars Entertainment, Transport for London (TfL), and dozens of other major corporations. Techniques included SIM swapping, helpdesk impersonation, MFA fatigue attacks, and AiTM phishing. They caused well over $100 million in documented damages.

**How they were caught:** Their technical and social-engineering tradecraft was genuinely sophisticated. Their operational security was not. Core failures:
- Coordination happened over Discord (never secure for operational use; no E2EE and extensive server logging) and Telegram (standard chats readable server-side, and actively cooperative with law enforcement since late 2024)
- Members bragged in online communities where investigators were monitoring
- Multiple members used consistent online handles across platforms
- Poor compartmentalization meant the identification of one member provided leads to others

International arrests and indictments spanned 2023 through 2025 across the US, UK, and Spain. Several members were under 21, and multiple individuals were identified through social media, forum posts, and communications metadata outside of operational activity.

**The lessons:** Technical sophistication without OPSEC discipline is incomplete. Secure communications are not optional even for a crew with strong technical skills. Handle compartmentalization is as important as network compartmentalization.

---

### 2.5 Joshua Schulte: CIA Vault 7 Leak

**What he did:** A CIA software engineer, Schulte exfiltrated the agency's Vault 7 hacking tools (the largest data leak in CIA history) and provided them to WikiLeaks in 2017. Separately, he was convicted of producing and possessing child sexual abuse material. In February 2024, he was sentenced to 40 years in federal prison.

**How he was caught:** The technical leak itself was only partially attributed to him through log analysis. What made the prosecution airtight was the forensic examination of his own machines. Investigators found:

- Encrypted VeraCrypt containers on his personal devices containing evidence he had attempted to delete
- Extensive browser history and search records despite browser clearing
- File system timestamps that contradicted his stated timeline
- Evidence in unallocated disk space (deleted files not overwritten)
- Metadata embedded in documents linking him to the materials
- His personal laptop contained chat logs that had been "deleted" but recovered

He believed he had covered his tracks. He had not. The most damaging evidence came not from the CIA's systems; it came from his own machines.

**The failures:**
- Trusted that "deleting" files removed them
- Did not use full disk encryption on personal devices
- Browser history was recoverable despite clearing
- Metadata in documents had not been stripped
- Unallocated disk space was not wiped after deletion

**The lessons:** Deletion is not erasure. Clearing browser history is not erasure. Metadata persists in files unless explicitly stripped. Full disk encryption from day one is not optional. Your own machine is often the strongest evidence against you. This case is the foundation of Section 19 of this phase.

---

<a id="3-the-legal-framework-read-this-first"></a>
## 3. THE LEGAL FRAMEWORK: READ THIS FIRST

> This section comes before any technical content. Not because it is the most important (it is not; OPSEC is), but because not understanding it before you start is how people accidentally commit crimes while studying security.

---

### 3.1 Authorization Changes Everything

Every technique in this entire roadmap exists in two legal states depending on a single variable: **written authorization**.

With authorization: penetration testing, security research, red teaming. Legal.  
Without authorization: criminal offense in virtually every jurisdiction, regardless of intent, regardless of harm, regardless of whether you are "just learning."

The line is not about ethics. It is not about how careful you are. It is about permission. Get it in writing. Always.

```
Authorization document minimum elements:

- Names of all parties (client, tester, company)
- Scope: exactly which systems, IP ranges, domains are in scope
- Out-of-scope: explicitly listed systems you may NOT touch
- Time window: start date, end date, testing hours
- Emergency contact: who to call if something breaks
- Signature of someone with legal authority to grant permission
- What data can be collected and how it must be handled
- Rules of engagement: what attack types are permitted

Without all these elements, the document provides no real legal protection.
```

**Diagram 2: Legal Authorization & Bug Bounty Scope Decision Flow**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_2_Legal_Authorization_&_Bug_Bounty_Scope_Decision_Flow.png" alt="Legal Authorization & Bug Bounty Scope Decision Flow" width="650"/>

</td></tr></table>
</div>

---

### 3.2 Key Laws to Know

| Jurisdiction | Primary Law | What It Covers | Max Penalty |
|---|---|---|---|
| United States | Computer Fraud and Abuse Act (CFAA, 18 U.S.C. s. 1030) | Unauthorized access (and narrowly defined "exceeds authorized access" after *Van Buren v. United States*, 2021) | Up to 10-20 years per count (up to life if knowingly/recklessly causing death) |
| United Kingdom | Computer Misuse Act 1990 | Unauthorized access (s.1), intent to commit further offences (s.2), unauthorized acts impairing systems (s.3), serious damage (s.3ZA) | 2 yrs (s.1), 5 yrs (s.2), 10 yrs (s.3), 14 yrs to life (s.3ZA) |
| European Union | Directive 2013/40/EU + member-state criminal law | Illegal access, system interference, data interference, illegal interception (NIS2 governs entity compliance/reporting separately) | Minimum 2-5+ years harmonized baseline; varies by member state |
| Canada | Criminal Code Section 342.1 & Section 430(1.1) | Unauthorized use of computer; mischief in relation to computer data | Up to 10 years (life if danger to life under s.430) |
| Australia | Criminal Code Act 1995 Part 10.7 (Divisions 477-478) | Unauthorized access to restricted data (s.478.1), modification/impairment (ss.477.2-477.3), access with intent (s.477.1) | 2 yrs (s.478.1), 3 yrs (s.478.3), up to 10 yrs (ss.477.2-477.3) |

**The DOJ 2022 CFAA good-faith guidance:** In May 2022, the US Department of Justice announced a policy directing prosecutors not to charge good-faith security research under the CFAA. This is prosecutorial guidance, NOT statutory law. It can be modified or reversed by future administrations and does not bind state prosecutors or civil plaintiffs. Do not rely on it as a legal shield.

**Critical legal counter-intelligence realities:**
- **Statutes of Limitations:** CFAA (`18 U.S.C. s. 1030`) relies on the general 5-year federal criminal statute (`18 U.S.C. s. 3282`), extending to 8 years or no limit for qualifying federal terrorism offenses (`18 U.S.C. s. 3286` / `2332b(g)(5)(B)`) and 2 years for civil claims (`18 U.S.C. s. 1030(g)`). Under UK law, indictable Computer Misuse Act offences carry no general statute of limitations (summary-only offences follow the 6-month limit in Magistrates' Courts Act 1980 s. 127 / s. 136).
- **Compelled Decryption & Evidence Spoliation:** US courts remain split under the Fifth Amendment "foregone conclusion" doctrine for passcodes, whereas UK RIPA Part III (s. 49/53) criminalizes non-disclosure directly. Separately, destroying data *after* learning of an investigation or subpoena is obstruction of justice (`18 U.S.C. s. 1512` / `s. 1519`), often carrying heavier penalties than the underlying intrusion.

---

### 3.3 VDPs and Bug Bounty Scope

A bug bounty program on HackerOne or Bugcrowd with written scope is the closest thing to written authorization a freelance researcher can get without a direct contract.

```
Before touching any external system:

1. Confirm a VDP or bug bounty program exists with written scope
2. Confirm the specific system is explicitly in scope
3. Download and save the current scope document with a timestamp
4. Test only what is explicitly in scope
5. If you find something adjacent to scope: report it, do not exploit it
6. Keep timestamped notes of everything you tested and how
```

---

### 3.4 Infrastructure Jurisdiction

Where your infrastructure is hosted affects how quickly law enforcement can compel the provider to disclose your data.

**Diagram 3: Infrastructure Jurisdiction & Legal Friction Comparison**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_3_Infrastructure_Jurisdiction_&_Legal_Friction_Comparison.png" alt="Infrastructure Jurisdiction & Legal Friction Comparison" width="1150"/>

</td></tr></table>
</div>

Infrastructure jurisdiction is not about finding a "safe" country. It is about creating legal friction that increases the time and cost of compelled disclosure. Note two critical 2026-2027 realities: first, the **US CLOUD Act** compels US-headquartered cloud providers (AWS, GCP, Azure, Cloudflare) to produce data even if stored on servers in Frankfurt or Dublin; second, the **EU e-Evidence Regulation (2023/1543, effective August 2026)** streamlines cross-border production orders inside the EU. Also remember Iceland is an EEA/EFTA country (not an EU member state), while Sweden is an EU member and part of 14 Eyes intelligence sharing.

---

### 3.5 The Researcher's Shield: Documentation

Whether you are doing authorized penetration testing or bug bounty research, maintain records:
- The authorization document or VDP scope, downloaded and timestamped
- Notes on what systems you tested and when
- What you found and what you did with it
- Communication with the client or program about findings
- Evidence you stayed within scope

These records are the difference between "legitimate researcher" and "criminal" in the eyes of a prosecutor who was not there.

---
<a id="4-counter-osint-know-your-exposure-before-you-start"></a>
## 4. COUNTER-OSINT: KNOW YOUR EXPOSURE BEFORE YOU START

> Before you build new secure infrastructure, you need to know what is already exposed about you. Old usernames. Forum posts. Images with GPS metadata. Accounts you created at age fifteen and forgot. The cleanup comes before the construction. Skipping this step means you build perfect new OPSEC on top of an existing exposure that investigators can pull at any time.

---

### 4.1 Counter-OSINT Workflow

**Diagram 4: Counter-OSINT Self-Audit Workflow**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_4_Counter-OSINT_Self-Audit_Workflow.png" alt="Counter-OSINT Self-Audit Workflow" width="830"/>

</td></tr></table>
</div>

---

### 4.2 Username Audit Tools

**Maigret** is the current primary tool for username presence auditing. It searches 3,000+ platforms, generates structured reports (HTML, PDF, JSON, CSV), and has significantly better false-positive filtering than its predecessors.

```bash
# Install Maigret via pipx (avoids PEP 668 externally-managed-environment errors on Ubuntu 24.04 / Debian 12+)
sudo apt update && sudo apt install -y pipx
pipx ensurepath
pipx install maigret

# Basic scan: check a username across all supported sites
maigret your_username

# Generate an HTML report
maigret your_username --html --folderoutput ./maigret_report

# Scan multiple usernames at once
maigret username1 username2 username3

# Route ALL clearnet queries through Tor (use --proxy, not just --tor-proxy!)
# Note: --tor-proxy only routes .onion sites; --proxy routes regular site checks through Tor
maigret your_username --proxy socks5://127.0.0.1:9050 --tor-proxy socks5://127.0.0.1:9050
```

Documentation: https://github.com/soxoj/maigret

**Sherlock** searches hundreds of platforms. Use as a secondary check:
```bash
# Recommended: install via pipx (or on Kali/Debian: sudo apt install -y sherlock)
pipx install sherlock-project
sherlock your_username
```

**WhatsMyName** provides a web interface for quick checks without local installation: https://whatsmyname.app

Run all three tools against every username you have ever used. Document results completely.

---

### 4.3 Email and Identity Exposure Audit

```bash
# Check all email addresses you have used against known breach databases
# Website: https://haveibeenpwned.com
# Do this over Tor Browser (do not reveal your real IP while checking your own emails)

# Check GitHub commit history for exposed personal information
# If you have ever committed code to GitHub, your name and email may be in commit history
git log --all --format="%an <%ae> | %cn <%ce>" | sort -u
# Tip: On any public GitHub commit URL, appending .patch reveals the raw committer email!
# Example: https://github.com/user/repo/commit/<commit_sha>.patch

# Audit archive.org for old accounts
# Search: site:web.archive.org [your username]
# Also search: site:archive.org [your email]

# Check image metadata: if you have posted images online,
# check whether they contained GPS coordinates before you shared them
exiftool your_image.jpg | grep -iE "gps|location|lat|lon"
```

**AI Reverse Face-Search Self-Audit (2026-2027):** Modern face-indexing search engines scrape public photos across the clearnet. Over Tor Browser, check whether public images of your face are already indexed under your real name before assuming physical anonymity in public spaces, and submit opt-out/delisting requests where supported.

---

### 4.4 Data Broker Opt-Out

Data brokers aggregate your personal information and sell it. Law enforcement uses these services. Remove yourself from them.

**Priority opt-out targets (United States):**
- Spokeo: https://www.spokeo.com/optout
- WhitePages: https://www.whitepages.com/suppression-requests
- BeenVerified: https://www.beenverified.com/faq/opt-out
- MyLife: https://www.mylife.com/privacyrequest
- Intelius / PeopleFinder / TruthFinder (PeopleConnect unified portal): https://suppression.peopleconnect.us
- PeopleFinders: https://www.peoplefinders.com/opt-out
- Radaris: https://radaris.com/page/how-to-remove
- FastPeopleSearch: https://www.fastpeoplesearch.com/removal

**Privacy warning during opt-outs:** Never upload a government ID photo to a data broker or third-party removal service without verifying legal necessity; use a dedicated secondary email alias for opt-out confirmation links. If you reside in the EU or UK, exercise **GDPR Article 17 (Right to Erasure)** notices directly against brokers holding your records.

**Time investment:** 4-8 hours for manual opt-out of major brokers.  
**Automated alternatives:** DeleteMe (~$129/year), Optery, or EasyOptOuts automate removal and monitor for re-listing.

**Important:** Data brokers re-list you over time. Set a calendar reminder to repeat this audit every 6 months.

---

### 4.5 Social Media Audit

For each social media account you own:
- Tighten privacy settings to maximum
- Remove location data from all posts
- Remove photos that contain GPS metadata (check with exiftool first)
- Remove posts that reveal your location, employer, or daily patterns
- Consider complete deletion of accounts you no longer use actively
- Download your account data archive before deleting (contains everything the platform knows about you)

---

<a id="5-threat-modeling-think-before-you-act"></a>
## 5. THREAT MODELING: THINK BEFORE YOU ACT

> Threat modeling is the practice of thinking clearly about who might come after you, what they want, what they can do, and how to make their job harder. It prevents both paranoia (doing too much) and negligence (doing too little).

---

### 5.1 The Five Questions

**Question 1: What do I need to protect?**

Be specific. Not "my privacy" (too vague). Name the actual assets:
- Your legal identity (name, address, government ID linkage)
- Your physical location
- The content of your research
- Your operational tools and infrastructure
- Your associations and collaborators
- Your financial activity
- Your communication history
- Your past activity (old accounts, old research)

**Question 2: Who am I protecting it from?**

| Adversary | Capability | Realistic for Most Researchers? |
|---|---|---|
| Platform abuse teams | See your activity on their platform; ban accounts | Yes, most common |
| Corporate security teams (SOC, IR) | Log traffic, detect intrusions, correlate events | Yes, for anyone hitting enterprise targets |
| Law enforcement (local, national) | Subpoena providers, seize hardware, compel testimony | Yes, for unauthorized activity |
| Intelligence agencies (NSA, GCHQ) | Mass surveillance, traffic correlation, classified capabilities | No, unless your work is nation-state-relevant |
| Rival operators | Variable tools and motivations | Situational |
| OSINT researchers / journalists | Open-source tools, social graph analysis | Possible if you are publicly active |

Most security researchers' realistic adversary: **platform abuse teams** and **corporate security teams**. Not NSA. Calibrating to the right adversary determines what protection you actually need. Paranoia about NSA-level adversaries wastes time and creates OPSEC friction that you will skip under pressure.

**Question 3: How likely is it that I need to protect it?**

A bug bounty hunter doing authorized research on HackerOne targets has a very different risk profile than someone testing on unauthorized targets. Be honest about your actual activity level.

**Question 4: How bad are the consequences if protection fails?**

- Platform ban / account suspension: minor, recoverable
- Doxing / public exposure of identity: significant, partially recoverable
- Civil lawsuit from a target organization: serious, expensive
- Criminal charges, arrest, prosecution: severe, life-altering
- Physical danger: context-dependent

**Question 5: How much friction am I willing to accept?**

Every layer of OPSEC adds friction. Tor is slow. Separate devices are inconvenient. Monero transactions take time. The friction you are not willing to accept will be the layer you skip under pressure. Be honest about your limits and design your OPSEC around them. An imperfect system you use consistently beats a perfect system you abandon when inconvenient.

---

### 5.2 The Threat Model Process

**Diagram 5: The Five-Step Threat Modeling Process**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_5_The_Five-Step_Threat_Modeling_Process.png" alt="The Five-Step Threat Modeling Process" width="1600"/>

</td></tr></table>
</div>

---

### 5.3 Adversary Calibration Examples

```
Scenario A: Bug bounty researcher on authorized HackerOne targets

Realistic adversary: Platform abuse team (if you violate scope)
Realistic adversary: Corporate SOC at the target (if you trigger alerts)
NOT realistic adversary: NSA, GCHQ

Appropriate protections:
  - Separate research identity (username, email)
  - VPN on research machine
  - Stay inside program scope
  - Document your testing thoroughly

Overkill for this scenario (save for higher-risk work):
  - Full Qubes + Whonix stack
  - Monero-purchased VPS
  - Air-gapped hardware

---

Scenario B: Testing unauthorized targets, learning advanced tradecraft

Realistic adversary: Law enforcement with subpoena power
Realistic adversary: The organization's IR team correlating logs

Appropriate protections: Full stack. Everything in this phase. No exceptions.
The redirector architecture. The Monero infrastructure. The Qubes setup.
Tor for every connection. Communication security fully implemented.
```

---

<a id="6-communication-security-the-number-one-arrest-vector"></a>
## 6. COMMUNICATION SECURITY: THE NUMBER ONE ARREST VECTOR

> If one section in this phase saves you, it is this one. More operators have been caught through communication records than through any technical failure. The Scattered Spider crew had excellent technical tradecraft. Their communications were their downfall.

---

### 6.1 The Platform Threat Spectrum (2027)

| Platform | Encryption | Server Logs | Law Enforcement Cooperation | Risk Level |
|---|---|---|---|---|
| SMS | None at carrier level | Extensive | Cooperative | Very High |
| WhatsApp | E2E content (Signal protocol) | Metadata logged extensively | Cooperative on metadata | High |
| Telegram (standard chats) | None: server can read content | Logs everything | Actively cooperative post-2024 | Very High |
| Telegram (Secret Chats, 1:1 only) | E2E (MTProto, not Signal) | Minimal for Secret Chats only | Cannot provide Secret Chat content | High (metadata remains) |
| Discord | None | Extensive | Very cooperative | Very High |
| Signal | E2E (PQXDH + SPQR post-quantum) + sealed sender | Account creation date and last connect only | Cannot provide message content | Low |
| SimpleX Chat | E2E + PQ option, no persistent user IDs | Unlinked ephemeral message queues (or self-hosted) | Minimal/no user metadata to provide | Very Low |
| Briar | E2E + Tor routing | No central server | No data to provide | Very Low |
| Session | E2E, no phone number (Protocol v2 rolling out PFS + PQC) | Decentralized swarm storage (~14 days) | No phone/IP registration data | Low-Medium |
| Matrix/Element (self-hosted) | E2E (Megolm) | Depends on your server | Only your server's logs | Very Low (if self-hosted) |
| ProtonMail | E2E between Proton users + PGP external | Metadata (headers/account logs) | Swiss law (compelled metadata orders) | Medium |

**Diagram 6: Secure Communications Threat & Metadata Spectrum (2026-2027)**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_6_Secure_Communications_Threat_&_Metadata_Spectrum_(2026-2027).png" alt="Secure Communications Threat & Metadata Spectrum (2026-2027)" width="720"/>

</td></tr></table>
</div>

---

### 6.2 Telegram: Hard Prohibition (2027)

**Do not use Telegram for anything operational. At any level.**

In August 2024, Pavel Durov was arrested in France. The consequences for Telegram users are permanent:

- Durov publicly stated in September 2024 that Telegram will provide user data (IP addresses, phone numbers) to law enforcement upon valid legal requests in most jurisdictions
- Telegram has since complied with thousands of data requests across EU, UK, and US law enforcement
- Telegram Secret Chats are E2E encrypted for 1:1 conversations only (**no group Secret Chats exist**)
- All standard chats (including all group chats) are stored on Telegram's servers in a form Telegram can read
- Telegram's standard chat encryption uses their own MTProto implementation, not the Signal Protocol

The pre-2024 assumption that Telegram had a policy of non-cooperation is no longer valid. Treat Telegram as equivalent to WhatsApp or Discord for law enforcement cooperation purposes.

**For operational communications:** SimpleX Chat, Signal, Briar, or self-hosted Matrix. Nothing else.

---

### 6.3 Signal: Primary Mainstream Secure Communications Tool

Signal remains the strongest mainstream E2E encrypted messenger, upgraded with **PQXDH** (post-quantum initial handshake) and **SPQR** (Sparse Post-Quantum Ratchet) to defend against Store-Now-Decrypt-Later interception:
- End-to-end encrypted using the Signal Protocol (PQXDH + Triple Ratchet / SPQR)
- **Signal Usernames & Phone Number Privacy:** Hide your phone number from everyone by default and share only a disposable username (`handle.01`)
- Sealed sender: the Signal server does not know who sent a message to whom
- Disappearing messages: configure them; use the shortest timer appropriate to your situation
- Minimal metadata: the only data Signal has provided when served legal process is account creation date and last connection date

Signal's weakness: standard registration still requires a phone number (though Signal has been testing/rolling out cryptographic numberless login methods in select channels). Note that VoIP ranges (including JMP.chat) frequently encounter SMS filtering or registration CAPTCHAs; voice-call verification fallback ("Call me") or a cash-purchased prepaid SIM is often more reliable.

```
Signal configuration for operational use:

Settings > Privacy > Phone Number:
  Who can see my number: Nobody
  Who can find me by my number: Nobody
  Set a Signal Username for sharing contacts

Settings > Privacy:
  Screen lock: ON
  Screen security (prevent screenshots): ON
  Incognito keyboard: ON

Settings > Account:
  Registration Lock: ON (set a strong PIN)

Settings > Privacy > Advanced:
  Always relay calls: ON (prevents IP exposure to call recipients)
  Sealed sender: ON (default; keep it on)

For every conversation:
  Disappearing messages: 1 week maximum; 1 day preferred; 1 hour for sensitive work

Settings > Notifications:
  Show: "No name or message"
```

---

### 6.4 SimpleX Chat, Session, and Briar

**SimpleX Chat (no user IDs at all, preferred for anonymity-critical comms):**
SimpleX has no user IDs, no phone numbers, and no usernames. Each conversation generates unidirectional queue identifiers on relay servers (which you can also self-host and access over Tor/Orbot), preventing servers from correlating your social graph. Includes quantum-resistant encryption support.
Download: https://simplex.chat

**Diagram 7: SimpleX Zero-ID Unidirectional Message Queues (No Social Graph):**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_7_SimpleX_Zero-ID_Unidirectional_Message_Queues_(No_Social_Graph).png" alt="SimpleX Zero-ID Unidirectional Message Queues (No Social Graph)" width="1300"/>

</td></tr></table>
</div>

**Session (no phone number required; note cryptography tradeoffs):**
Session uses an onion-routed decentralized swarm network operated under the Session Technology Foundation (`$SESH`) with no phone number required at registration. **Caveat:** Session removed Per-Message Forward Secrecy in its 2021 redesign; **Protocol v2** is actively rolling out forward secrecy and post-quantum upgrades, but until that migration is universally complete on all endpoints, prefer **SimpleX Chat** or **Signal** when forward secrecy is mandatory.
Download: https://getsession.org

**Briar (Tor-routed, works offline):**
Briar routes all communications through Tor with no central server. Works over Bluetooth and WiFi without internet access if needed (requires both devices online or mailbox setup for asynchronous delivery).
Download: https://briarproject.org

---

### 6.5 GPG for Email

If you must use email for sensitive communication, GPG encryption is required. Not optional. Access Proton Mail via Tor Browser (including its official `.onion` webmail) rather than clearnet, and note that Swiss surveillance ordinance revisions (BÜPF/VÜPF) remain under deferred public consultation toward late 2027: Proton cannot decrypt E2E mail content, but metadata and unencrypted external headers remain subject to Swiss legal orders.

```bash
# Generate a modern Ed25519 / Curve25519 GPG key pair for your research identity
gpg --full-generate-key
# Choose: (9) ECC (sign and encrypt) -> Curve 25519, 1 year expiry
# Use your research identity name and email, NOT your real name

# Export your public key to share with others
gpg --armor --export your_research_email@proton.me > research_pubkey.asc

# Import someone else's public key
gpg --import their_pubkey.asc

# Encrypt and sign a message to a recipient
gpg --encrypt --sign --armor --recipient their_email@domain.com message.txt

# Decrypt a message sent to you
gpg --decrypt message.txt.asc

# Create a readable clearsigned message (proves it came from you)
gpg --clearsign message.txt

# Or create a detached signature for binaries/files
gpg --detach-sign --armor payload.tar.gz

# Verify a signed message or detached signature
gpg --verify message.txt.asc
gpg --verify payload.tar.gz.asc payload.tar.gz
```

**Critical GPG OPSEC rules:**
- **Never upload operational GPG keys to public keyservers** (`keys.openpgp.org`, `keyserver.ubuntu.com`). Submissions are permanent and expose User IDs, creation timestamps, and web-of-trust links forever.
- **Headers are never encrypted by PGP:** Email `Subject`, `From`, `To`, and `Date` lines travel in plaintext metadata. Keep subject lines generic (e.g., `"Update"`).

---

<a id="7-phone-and-mobile-opsec"></a>
## 7. PHONE AND MOBILE OPSEC

> Your phone is the most dangerous device you own for OPSEC purposes. It knows your location 24/7. It has your real identity. It runs operating systems designed for data collection by manufacturers who cooperate with law enforcement.

---

### 7.1 Why Phones Are a Critical OPSEC Vector

- **Location data:** Cell towers triangulate your position continuously. This data is retained by carriers and subject to legal requests. You cannot be near a sensitive operation with your real phone.
- **IMEI tracking:** Your device's IMEI (hardware identifier) is broadcast to every cell tower it connects to and logged. Swapping SIMs does not change your IMEI.
- **IMSI catchers (Stingrays):** Law enforcement and sophisticated adversaries deploy IMSI catchers that impersonate cell towers. They capture the IMEI and IMSI of all phones in range. Stingrays are deployed near targets of interest, at protests, and in court buildings.
- **Probe requests and radio beacons:** Although modern Android/iOS randomize MAC addresses during passive WiFi scanning, directed probe requests for saved networks can still disclose previously visited SSIDs, and Bluetooth/BLE or UWB beacons can reveal device presence to passive sensors in public spaces.
- **Cloud backup:** By default, iOS and Android back up to Apple/Google cloud. Law enforcement can subpoena these backups with a standard court order.
- **Biometric compulsion:** In many jurisdictions, law enforcement can legally compel you to unlock a device with fingerprint or face. A PIN may carry Fifth Amendment protection in the US (actively litigated; varies by jurisdiction). Biometrics generally do not.

---

### 7.2 IMSI Catchers: What You Need to Know

An IMSI catcher is a device that impersonates a cell tower. Your phone connects to it automatically. It captures:
- Your IMEI (hardware identifier: permanent to the device)
- Your IMSI (identifier linked to your SIM)
- Your location relative to the catcher's position
- In some configurations: call content and SMS content

**Defense:**
- GrapheneOS with 2G disabled (`Allow 2G` OFF + `LTE only` mode, which blocks 2G downgrade attacks)
- Faraday bag when not in active use in sensitive locations
- Leave your phone away from sensitive locations entirely when possible

---

### 7.3 GrapheneOS: The Operational Android

GrapheneOS is a hardened Android operating system for Google Pixel devices. It is the current best option for an operational phone.

```
Installation procedure:

1. Buy a factory-unlocked Google Pixel (Pixel 8, 9, or 10 series recommended for
   long-term security updates and hardware Memory Tagging Extension [MTE];
   Pixel 6/6 Pro hit official Google EOL in Oct 2026 [legacy extended support],
   Pixel 6a follows in July 2027 and Pixel 7/7 Pro in Oct 2027; Pixel 11
   required Android 17 QPR2 firmware to re-enable hardware MTE support).
   (Note: CalyxOS resumed HSM-signed releases in July 2026 after its 2025 pause,
   but GrapheneOS remains the top security baseline.)
   CRITICAL: Buy factory-unlocked (cash at retail if possible).
   NEVER buy Verizon, AT&T, or other carrier-locked variants: their bootloaders
   are permanently locked and cannot install GrapheneOS.

2. Enable OEM unlock:
   Settings > Developer Options > OEM Unlocking

3. Use the web installer: https://grapheneos.org/install/web
   The installer handles flashing and relocking verified boot automatically.

4. After installation:
   - Do NOT sign in with any Google account
   - Install Accrescent (https://accrescent.app) for hardened open-source apps
     and Obtainium (direct signed GitHub/release updates).
   - Avoid traditional F-Droid client (GrapheneOS warns against its outdated
     security model, delayed updates, and repository signing architecture).
   - If you need a specific Play app, use an isolated user profile with:
     Settings > Apps > Sandboxed Google Play (minimal permissions + Storage/Contact Scopes)

Key security settings after installation:

   PIN/passphrase instead of fingerprint/face
     (biometric compulsion risk in most jurisdictions)

   Auto reboot: 18 hours (default; lower to 1-4 hours for higher-risk ops)
     (returns the phone to Before First Unlock [BFU] state if unattended)

   Duress PIN / password:
     Settings > Security & privacy > Device unlock > Duress PIN/password
     (silently and instantly wipes all profiles, encryption keys, eSIMs,
      and hardware keystore metadata when entered under coercion)

   Disable 2G + LTE-only mode:
     Settings > Network & internet > SIMs > Allow 2G -> OFF
     Preferred network type -> LTE (ensure carrier supports VoLTE for calls)

   USB-C port protection:
     Settings > Security & privacy > Exploit protection > USB-C port
     Set to "Charging-only when locked" or "Off" (prevents USB forensics/BadUSB)

   Privacy isolation:
     Use Storage Scopes and Contact Scopes instead of broad permissions;
     keep operational apps inside a separate User Profile or Private Space.

   Location services: off by default; per-app permission configured
   Cloud backup: disabled (GrapheneOS does not back up to Google by default)
   Sensors & Exploit protection: revoke unneeded camera/mic; keep hardware MTE/hardening enabled
   Verify device integrity periodically using GrapheneOS Auditor (https://attestation.app)
```

---

### 7.4 SIM Card and VoIP Acquisition Without Identity Linkage

**Prepaid Physical SIMs vs. eSIMs:**
- **Avoid eSIMs for anonymous setups:** Downloading an eSIM embeds your device's hardware EID (linked to IMEI) directly into carrier provisioning logs.
- **Physical prepaid SIMs (jurisdiction-dependent):** In regions where ID is not legally mandated at retail (e.g., certain US prepaid cash refills), buy with cash far from home/work. In EU/UK/India/Australia and many other countries, mandatory SIM registration laws require ID: in those regions, prefer WiFi-only (no SIM) over Tor/VPN or Monero-paid VoIP.

**For Signal / account registration without a personal SIM:**
- **JMP.chat** (https://jmp.chat): Accepts Monero and bridges real US/Canada numbers via XMPP (use Cheogram on Android or a SIP client, configured over Tor). Note that Signal may flag some VoIP ranges; use Signal's voice-call verification fallback if SMS fails.
- **Avoid MySudo on de-Googled GrapheneOS:** MySudo relies on Apple App Store or Google Play Integrity/billing, tying the subscription to Big Tech accounts.

---

### 7.5 Device Compartmentalization Rules

```
Rule 1: Never carry personal phone and operational phone simultaneously
        to a sensitive location.
        Both powered on near each other: cell tower logs associate them
        to the same physical location, linking your operational device
        to your real identity.

Rule 2: Power off your personal phone before powering on your operational
        phone in any sensitive location. Or leave your personal phone at home.

Rule 3: Faraday bags for high-sensitivity situations.
        A Faraday bag blocks all radio signals (cell, WiFi, Bluetooth, GPS, NFC).
        Cost: $20-60 (e.g., Mission Darkness or verified multi-layer shielded pouch).
        TEST properly before trusting (a cell call alone is insufficient):
        1. Enable WiFi hotspot and Bluetooth discoverable mode on the phone.
        2. Seal the phone inside the bag.
        3. Call the number from another phone (must NOT ring and must go to voicemail).
        4. Scan for its WiFi SSID and Bluetooth MAC from a second device (must NOT appear).
        5. Wait 5 minutes, remove it, and confirm it missed the call rather than logging a tower hit.

Rule 4: Disable features you do not need.
        Bluetooth: off when not in use
        WiFi: off when not in use
        Location services: off by default
        AirDrop / Quick Share: off

Rule 5: Physical camera control.
        Camera covers are cheap. Use them.
        On GrapheneOS: revoke camera and microphone permissions
        from apps that do not need them.
```

**Diagram 8: Mobile Attack Surface (IMSI Catchers & Dual-Phone Colocation)**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_8_Mobile_Attack_Surface_(IMSI_Catchers_&_Dual-Phone_Colocation).png" alt="Mobile Attack Surface (IMSI Catchers & Dual-Phone Colocation)" width="450"/>

</td></tr></table>
</div>

---

<a id="8-anonymous-infrastructure-setup"></a>
## 8. ANONYMOUS INFRASTRUCTURE SETUP

> The goal: stand up infrastructure that cannot be trivially attributed to you. "Trivially" is the operative word. The realistic adversary is a corporate security team or law enforcement with standard legal tools, not a classified intelligence program.

---

### 8.1 The Payment Chain

**Diagram 9: Non-KYC Monero & Infrastructure Payment Chain**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_9_Non-KYC_Monero_&_Infrastructure_Payment_Chain.png" alt="Non-KYC Monero & Infrastructure Payment Chain" width="900"/>

</td></tr></table>
</div>

Every step matters. Skipping any step weakens the entire chain.

---

### 8.2 VPS Providers That Accept Monero

**Never use for anonymous operations:** AWS, GCP, Azure, DigitalOcean, Linode/Akamai, Vultr.
Reason: US-headquartered (subject to US CLOUD Act even for overseas servers), fast law enforcement compliance, require verified payment.

| Provider | Jurisdiction | Accepts XMR | Notes |
|---|---|---|---|
| Njalla | Sweden (14 Eyes) | Yes | Privacy-focused; holds domains/servers as proxy; founded by Pirate Bay co-founder Peter Sunde (Sweden sits in 14-Eyes SIGINT sharing) |
| FlokiNET | Iceland / Romania / Finland / NL (9 Eyes) | Yes | Established anti-censorship offshore host; minimal data retention (prefer Iceland/Romania nodes over Netherlands 9-Eyes) |
| Alexhost | Moldova | Yes | Offshore jurisdiction outside EU/Five Eyes; accepts crypto including XMR |
| Kyun (`kyun.sh`) | Romania / EU | Yes (XMR + Stripe; pay XMR) | Minimal-signup VPS (formerly `kyun.host`); no ID checks, Tor `.onion`/I2P mirrors |
| SporeStack | Variable / API-driven | Yes | Ephemeral, account-less API/CLI VPS spun up and destroyed per operation |
| 1984 Hosting | Iceland | Yes | Icelandic privacy laws, but **caution**: suffered a major cyberattack and service suspension in Nov 2026; never trust any single host with unencrypted keys |

*(Note on Privex / BuyVM: **Privex** [`privex.io`] natively accepts XMR with minimal-signup workflows; **BuyVM** [`buyvm.net`] accepts XMR via BTCPay Server subject to automated anti-fraud screening; verify current gateway policy before funding.)*

---

### 8.3 VPS Setup Procedure

```
1. Purchase VPS with Monero only.
   Never use a credit card, PayPal, bank transfer, or Bitcoin directly.

2. Use Tor Browser to access the provider and complete the purchase.
   Do not use your real IP for initial account creation.

3. Connect to your VPS only through Tor or an anonymously-purchased VPN.
   Never from your home IP. Not once. Not even "just to check something quickly."

4. SSH key authentication only. No passwords.
```

```bash
# Generate an Ed25519 SSH key pair
# Ed25519 is preferred over RSA: smaller key, faster, equivalently secure
ssh-keygen -t ed25519 -C "ops_key"
# Keep the private key on an encrypted volume
# Add the public key to VPS authorized_keys
```

---

### 8.4 VPS Hardening Script

> **Ubuntu 24.04 / 26.04 LTS Critical Note:** Modern Ubuntu uses **systemd socket activation (`ssh.socket`)** and **`systemd-journald`** (without `/var/log/auth.log` by default). Simply running `sed` on `/etc/ssh/sshd_config` fails silently against commented defaults and `/etc/ssh/sshd_config.d/50-cloud-init.conf`, leaves port 22 listening on `ssh.socket`, and locks you out once UFW blocks port 22. The script below handles drop-in configs, `ssh.socket` overrides, post-quantum hybrid KEX (`mlkem768x25519-sha256` on OpenSSH 9.9+/Ubuntu 26.04, `sntrup761` on Ubuntu 24.04 OpenSSH 9.6p1), and `fail2ban` systemd journald properly.

```bash
#!/bin/bash
set -euo pipefail
# Run as root after first login to a new VPS
# Context: Ubuntu 24.04 / 26.04 LTS (systemd ssh.socket + journald)

SSH_PORT=54231

# 1. Create non-root operator user, set sudo password, and copy unlocked SSH keys
id -u operator &>/dev/null || useradd -m -s /bin/bash -G sudo operator
echo "[*] Set a strong sudo passphrase for 'operator' (required because PermitRootLogin & SSH PasswordAuth are disabled):"
passwd operator
mkdir -p /home/operator/.ssh
for kfile in /root/.ssh/authorized_keys /home/ubuntu/.ssh/authorized_keys /home/debian/.ssh/authorized_keys; do
    if [ -s "$kfile" ]; then
        # Strip cloud-init command="..." lockouts if copied from a restricted root file
        sed 's/^.*\(ssh-\)/\1/' "$kfile" >> /home/operator/.ssh/authorized_keys
        break
    fi
done
[ -s /home/operator/.ssh/authorized_keys ] || { echo "[-] No authorized_keys found; aborting before lockout"; exit 1; }
chown -R operator:operator /home/operator/.ssh
chmod 700 /home/operator/.ssh
chmod 600 /home/operator/.ssh/authorized_keys

# 2. Drop-in SSH hardening (overrides commented defaults and 50-cloud-init.conf)
# Detect OpenSSH >= 9.9 (Ubuntu 26.04 / Debian 13) for ML-KEM hybrid KEX; Ubuntu 24.04 (9.6p1) rejects mlkem768
KEX_ALGS="sntrup761x25519-sha512@openssh.com,curve25519-sha256,curve25519-sha256@libssh.org"
if ssh -V 2>&1 | grep -Eq 'OpenSSH_(9\.9|1[0-9]\.)'; then
    KEX_ALGS="mlkem768x25519-sha256,${KEX_ALGS}"
fi

cat > /etc/ssh/sshd_config.d/99-hardening.conf << SSHEOF
Port ${SSH_PORT}
PermitRootLogin no
PasswordAuthentication no
KbdInteractiveAuthentication no
PubkeyAuthentication yes
X11Forwarding no
MaxAuthTries 3
LoginGraceTime 30
# Use VERBOSE so fail2ban/auditing sees auth events; switch to QUIET only if fail2ban is omitted behind VPN/fwknop
LogLevel VERBOSE
# DebianBanner is patched into Debian/Ubuntu OpenSSH only (remove on RHEL/Fedora/Arch/Alpine)
DebianBanner no
KexAlgorithms ${KEX_ALGS}
Ciphers chacha20-poly1305@openssh.com,aes256-gcm@openssh.com
MACs hmac-sha2-256-etm@openssh.com,hmac-sha2-512-etm@openssh.com
SSHEOF

# 3. Override Ubuntu 24.04+ systemd ssh.socket so OpenSSH actually moves off port 22
mkdir -p /etc/systemd/system/ssh.socket.d
cat > /etc/systemd/system/ssh.socket.d/override.conf << SOCK_EOF
[Socket]
ListenStream=
ListenStream=${SSH_PORT}
SOCK_EOF

# Validate SSH configuration syntax before touching firewall or restarting SSH
sshd -t

# 4. Firewall + automatic updates + fail2ban
export DEBIAN_FRONTEND=noninteractive
apt update && apt install -y ufw unattended-upgrades fail2ban

ufw default deny incoming
ufw default allow outgoing
ufw allow "${SSH_PORT}/tcp" comment 'SSH non-standard port'
ufw --force enable

# 5. Non-interactive unattended security updates
cat > /etc/apt/apt.conf.d/20auto-upgrades << 'APT_EOF'
APT::Periodic::Update-Package-Lists "1";
APT::Periodic::Unattended-Upgrade "1";
APT_EOF

# 6. Configure fail2ban for Ubuntu 24.04+ systemd journald + custom port
cat > /etc/fail2ban/jail.local << F2B_EOF
[sshd]
enabled = true
backend = systemd
port = ${SSH_PORT}
maxretry = 3
bantime = 1h
F2B_EOF

systemctl enable --now fail2ban
systemctl restart fail2ban

# Stop ssh.service before reloading/restarting ssh.socket to avoid "Address already in use"
systemctl daemon-reload
systemctl stop ssh.service ssh.socket || true
systemctl enable --now ssh.socket

ss -tlnp | grep -E "ssh|systemd|${SSH_PORT}"
echo "Hardening complete. KEEP THIS SESSION OPEN and test operator login on port ${SSH_PORT} in a SECOND terminal first."
```

**Note on port selection and logging:** A high random port (49152-65535) reduces automated scanner noise compared to port 22 or 2222. If you restrict SSH exclusively to a VPN/Tor-onion or `fwknop` port-knocking interface, you can omit `fail2ban` and set `LogLevel QUIET` in `99-hardening.conf` so minimal auth metadata hits the journal.

---

### 8.5 Domain Registration

```
Option 1: Njalla (recommended)
  Njalla registers domains in their own name and acts as privacy proxy.
  Your identity never appears in WHOIS records.
  Accepts Monero.
  https://njal.la/domains/

Option 2: Alternative privacy-oriented registrars
  Check current XMR support and proxy/WHOIS policies carefully (e.g., 1984 / OrangeWebsite / NiceNIC).
  Note on Epik: Epik changed ownership to Epik LLC in 2024 and operates as a standard
  commercial registrar rather than a dedicated privacy-proxy provider like Njalla.
```

**Domain selection strategy for C2:**

```
1. Aged domains blend better. A domain with 1+ year of history has:
   - Existing DNS history matching its claimed category
   - Less suspicious traffic patterns
   - Potentially cached categorization in corporate proxies
   (Caveat: registrar changes, expired-domain drops, or sudden nameserver changes can trigger
    automated "newly observed / re-registered" flags in modern threat intel feeds.)

2. Category-appropriate domains blend into corporate traffic.
   Target categories: IT/Computers, Business/Finance, Technology, SaaS
   Avoid: "Uncategorized" (triggers scrutiny), "Anonymizer/VPN" (blocked)

3. Pre-purchase checks:
   - Web Archive history: https://web.archive.org
   - Blocklist check: https://urlvoid.com
   - DNS reputation: https://mxtoolbox.com/SuperTool.aspx
   - Certificate Transparency history: https://crt.sh

4. Categorization requests to bypass corporate proxy filters:
   - Broadcom / Symantec (BlueCoat) WebPulse: https://sitereview.symantec.com/
   - Cisco Talos: https://talosintelligence.com/reputation
   - Fortinet FortiGuard: https://www.fortiguard.com/webfilter

5. Certificate Transparency (CT) awareness:
   Every public TLS certificate (including Let's Encrypt) is logged immediately in public
   CT logs (monitored in real time via crt.sh / CertStream by defenders). Do not register
   and issue certs for sensitive domains days ahead with revealing subdomains.
```

---

### 8.6 Redirector Architecture

The most important infrastructure principle: **your real teamserver IP must never be exposed to a target network.** Use a sacrificial redirector as the public-facing layer, and **always encrypt the backend hop** between the redirector and teamserver (via WireGuard tunnel + HTTPS/mTLS, never plaintext HTTP across the open internet).

**Diagram 10: Disposable Redirector & Encrypted Teamserver Architecture**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_10_Disposable_Redirector_&_Encrypted_Teamserver_Architecture.png" alt="Disposable Redirector & Encrypted Teamserver Architecture" width="1320"/>

</td></tr></table>
</div>

If the redirector gets burned: rotate it. Spin up a new VPS, new domain. Teamserver stays clean.


**Step 1: Obtain TLS certificate first (so Apache/Nginx SSL virtual hosts validate cleanly):**

```bash
# Install certbot (+ python3-certbot-nginx or python3-certbot-apache) BEFORE referencing certs in vhosts
apt install -y certbot
# Temporarily ensure port 80 is free (or run certbot --nginx / --apache on a minimal HTTP stub first):
certbot certonly --standalone -d your-c2-domain.com

# Modern certbot packages install a randomized systemd timer automatically:
systemctl list-timers | grep certbot
certbot renew --dry-run
```

**Step 2A: Apache `mod_rewrite` redirector (backend via WireGuard IP + HTTPS):**

```bash
apt install -y apache2 python3-certbot-apache
a2enmod rewrite proxy proxy_http ssl headers

# In /etc/apache2/conf-available/security.conf, set: ServerTokens Prod & ServerSignature Off
cat > /etc/apache2/sites-available/redirector.conf << 'EOF'
<VirtualHost *:443>
    ServerName your-c2-domain.com
    SSLEngine on
    SSLProxyEngine on
    # Accept a self-signed teamserver cert inside the encrypted WireGuard tunnel
    # (For strict pinning, remove SSLProxyVerify none and configure SSLProxyCACertificateFile)
    SSLProxyVerify none
    SSLProxyCheckPeerCN off
    SSLProxyCheckPeerName off
    SSLCertificateFile /etc/letsencrypt/live/your-c2-domain.com/fullchain.pem
    SSLCertificateKeyFile /etc/letsencrypt/live/your-c2-domain.com/privkey.pem

    RewriteEngine On
    # Filter on your specific custom C2 URI + expected User-Agent / token header before proxying via WireGuard
    RewriteCond %{HTTP_USER_AGENT} ^Mozilla/5\.0.*$ [NC]
    RewriteCond %{REQUEST_URI} ^/api/v1/update.*$ [NC]
    RewriteRule ^(.*)$ https://10.10.0.2:8443%{REQUEST_URI} [P,L]

    # Serve a realistic local decoy site (200 OK) rather than a bare 302 redirect to microsoft.com
    # (302 redirects to Microsoft/Google are widely signatured as amateur C2 redirectors)
    DocumentRoot /var/www/decoy

    # Strip identifying proxy headers
    RequestHeader unset X-Forwarded-For
    RequestHeader unset X-Forwarded-Host
    RequestHeader unset X-Forwarded-Server
    Header always unset X-Powered-By
</VirtualHost>
EOF

apache2ctl configtest && a2ensite redirector.conf && systemctl reload apache2
```

**Step 2B: Nginx redirector alternative (backend over WireGuard + static decoy):**

```nginx
# /etc/nginx/sites-available/redirector.conf (link to sites-enabled/, test with `nginx -t`)
server {
    listen 443 ssl;
    # Nginx 1.25.1+ (Debian 13 / Ubuntu 26.04): use `http2 on;`
    # Ubuntu 24.04 (Nginx 1.24.0): replace with `listen 443 ssl http2;` above and remove `http2 on;`
    http2 on;
    server_name your-c2-domain.com;

    ssl_certificate /etc/letsencrypt/live/your-c2-domain.com/fullchain.pem;
    ssl_certificate_key /etc/letsencrypt/live/your-c2-domain.com/privkey.pem;
    server_tokens off;

    # C2 traffic: proxy over encrypted WireGuard tunnel to teamserver
    # (proxy_ssl_verify off assumes a self-signed teamserver cert authenticated inside WireGuard;
    #  for strict pinning, export the teamserver cert and enable verification below)
    location ~* ^/(api|sync|update)/ {
        proxy_pass https://10.10.0.2:8443;
        proxy_ssl_verify off;
        # proxy_ssl_trusted_certificate /etc/nginx/certs/teamserver.crt;
        # proxy_ssl_verify on;
        proxy_set_header Host $host;
        proxy_set_header X-Forwarded-For "";
        proxy_set_header X-Real-IP "";
        proxy_hide_header X-Powered-By;
    }

    # Non-C2 traffic: serve realistic static decoy page (200 OK)
    location / {
        root /var/www/decoy;
        index index.html;
        try_files $uri $uri/ =404;
    }
}
```

---

### 8.7 Onion Service C2: The Strongest Infrastructure Option

Running your C2 teamserver or operator SSH access as a Tor v3 onion service (`.onion`) completely eliminates exit-to-entry traffic correlation. There is no exit node, so no observer can watch both entry traffic and a clearnet exit simultaneously.

**Diagram 11: Tor v3 Onion Service C2 & Client Authorization Flow**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_11_Tor_v3_Onion_Service_C2_&_Client_Authorization_Flow.png" alt="Tor v3 Onion Service C2 & Client Authorization Flow" width="650"/>

</td></tr></table>
</div>

**Diagram 12: Tor v3 6-Hop Rendezvous & `x25519` Client Authorization Protocol:**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_12_Tor_v3_6-Hop_Rendezvous_&_x25519_Client_Authorization_Protocol.png" alt="Tor v3 6-Hop Rendezvous & x25519 Client Authorization Protocol" width="1350"/>

</td></tr></table>
</div>

```bash
# Configure a Tor v3 onion service on your teamserver VPS
# Edit /etc/tor/torrc:
nano /etc/tor/torrc

# Add these lines (replace 8080 with your C2 port, or 54231 for operator SSH):
HiddenServiceDir /var/lib/tor/c2_service/
HiddenServicePort 80 127.0.0.1:8080

# Restart Tor
systemctl restart tor

# Get your v3 .onion address (56 base32 characters + .onion)
cat /var/lib/tor/c2_service/hostname

# RECOMMENDED FOR OPERATOR ACCESS: Enable Tor v3 Client Authorization
# Prevents anyone who discovers your .onion address from even reaching your SSH/C2 port.
# Generate an x25519 keypair (using python3-nacl or tor's key tools), put the public key in:
# /var/lib/tor/c2_service/authorized_clients/operator.auth
# Format: descriptor:x25519:<BASE32_PUBLIC_KEY>
# And configure ClientOnionAuthDir on your client machine so only authorized keys can connect.
```

**Tradeoffs:**
- Slower than clearnet redirector (Tor latency: 100-500ms per hop)
- Implant must have Tor bundled or route through Tor
- .onion addresses are long and blocked on restrictive egress networks without bridges
- For Phase 4 C2 work: consider a hybrid setup with clearnet redirector for beacon speed and `.onion` (with Client Authorization) for operator SSH/management

---

### 8.8 Home Network Isolation

**Diagram 13: Home Network & Hypervisor Isolation Topology**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_13_Home_Network_&_Hypervisor_Isolation_Topology.png" alt="Home Network & Hypervisor Isolation Topology" width="700"/>

</td></tr></table>
</div>

**Option A: Dedicated physical research router (recommended, ~$60-130)**

Purchase a modern OpenWrt-supported router with strong WireGuard CPU throughput (such as GL.iNet Flint 2 / GL-MT6000, OpenWrt One, or a compact x86/ARM64 OpenWrt box; older MIPS routers like the TP-Link Archer A7 are EOL and bottleneck WireGuard speeds). Connect it separately from your personal router and configure WireGuard at the router level so all lab traffic exits through the VPN automatically. **Ensure IPv6 is either routed cleanly through the VPN tunnel or disabled on the research LAN/WAN interface** so ISP IPv6 traffic never bypasses IPv4 VPN rules.

Also consider configuring a local recursive DNS resolver (`unbound`) on your research router to avoid third-party DNS leaks:

```bash
# Install unbound on OpenWrt (use 'opkg' on OpenWrt 24.10 and earlier; 'apk' on OpenWrt 25.x+)
opkg update && opkg install unbound-daemon
# On OpenWrt 25.x+: apk update && apk add unbound-daemon

# Tell OpenWrt UCI NOT to overwrite manual /etc/unbound/unbound.conf, and fetch InterNIC root.hints
uci set unbound.ub_main.manual_conf='1'
uci commit unbound
curl -fsSL -o /etc/unbound/root.hints https://www.internic.net/domain/named.cache

# Configure /etc/unbound/unbound.conf for local recursive DNS (queries root servers directly)
cat > /etc/unbound/unbound.conf << 'EOF'
server:
    interface: 127.0.0.1
    port: 5335
    do-ip4: yes
    do-ip6: no
    do-udp: yes
    do-tcp: yes
    root-hints: "/etc/unbound/root.hints"
    harden-dnssec-stripped: yes
    use-caps-for-id: no
    edns-buffer-size: 1232
    prefetch: yes
    num-threads: 1
EOF

# Forward OpenWrt dnsmasq directly to unbound (127.0.0.1#5335) and ignore ISP WAN DNS
uci set dhcp.@dnsmasq[0].noresolv='1'
uci -q delete dhcp.@dnsmasq[0].server || true
uci add_list dhcp.@dnsmasq[0].server='127.0.0.1#5335'
uci set network.wan.peerdns='0'
uci commit dhcp && uci commit network
/etc/init.d/unbound restart && /etc/init.d/dnsmasq restart
```

**Option B: VLAN segmentation**
Supported by enterprise-grade home routers (Ubiquiti UniFi, Netgear Orbi Pro). Create separate VLANs for personal, research, and analysis traffic.

**VM networking rules (non-negotiable):**

```
NAT mode: VM accesses internet through the host's network stack.
  If the host is on a VPN, VM traffic goes through the VPN.
  Use for most research VMs.

Bridged mode: VM appears as a separate device on your home network.
  Your ISP sees the VM's traffic directly.
  NEVER use bridged mode for research VMs.

Host-only mode: VM can only communicate with the host. No internet.
  Use for: malware analysis VMs, sandboxes, isolated test environments.

Internal network mode: VMs communicate with each other only.
  Use for: multi-machine lab scenarios (victim and attacker VMs on same network).
```

---

### 8.9 Infrastructure Hygiene Rules

```
Rule 1: One operation, one VPS, one domain.
  Never reuse infrastructure across operations.
  A burned VPS in one operation does not contaminate another if they are separate.

Rule 2: Keep an encrypted log of all infrastructure you have stood up and torn down.
  Store locally only. Not in any cloud service.
  Include: VPS IP, domain, creation date, teardown date, purpose.

Rule 3: Tear down infrastructure after operations.
  Do not leave live infrastructure running with no active purpose.
  It accumulates log data and provides a pivot point if discovered later.

Rule 4: Never access your teamserver directly. Always through a redirector or jump box.

Rule 5: Document your own infrastructure so you can identify it if you see it in logs.
  Know your own IP ranges. Know your own domains. Know your own certificates.

Rule 6: Monitor warrant canaries for your VPS providers.
  Mullvad, ProtonVPN, and privacy-focused VPS providers maintain warrant canaries
  (public statements that they have received no subpoenas or gag orders).
  If the canary disappears or changes wording, treat it as a signal that the provider
  has been served legal process.
  Check monthly: https://www.eff.org/pages/warrant-canary-faq
```

---
<a id="9-anonymization-stack-vpn-tor-and-chaining"></a>
## 9. ANONYMIZATION STACK: VPN, TOR, AND CHAINING

> Understanding what each layer protects, what each layer does not protect, and how to chain them correctly is the difference between real anonymization and false confidence.

---

### 9.1 Stack Architecture

**Diagram 14: VPN-to-Tor Anonymization Stack & Adversary Visibility**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_14_VPN-to-Tor_Anonymization_Stack_&_Adversary_Visibility.png" alt="VPN-to-Tor Anonymization Stack & Adversary Visibility" width="820"/>

</td></tr></table>
</div>

---

> 📚 **Architectural Blueprint:** For the unified quick-reference guide and 7-layer verification checklist synthesizing this stack, see **[Maximum Anonymity Workflow](../black-bag/Max_Anonymity_Workflow.md)**.

---

### 9.2 VPN Selection (2027)

**What a VPN does:** Hides your traffic from your ISP and replaces your IP with the VPN server's IP in logs. Shifts trust from your ISP to your VPN provider.

**What a VPN does NOT do:** Anonymize you completely. The VPN provider can see your IP and your traffic (if not further encrypted). Choose a provider with no-log policies, independent audits, and a jurisdiction that provides legal friction.

| Provider | Location | Accepts XMR | Audit Status | Key Notes |
|---|---|---|---|---|
| Mullvad | Sweden | Yes | Multiple independent audits | No email required; account number only; **Post-Quantum WireGuard** + **DAITA v2** traffic-analysis defense (note: port forwarding removed in 2023) |
| IVPN | Gibraltar | Yes | Independently audited | Minimal data collection; multi-hop available |
| ProtonVPN | Switzerland | No natively (BTC/cash directly; XMR via 3rd-party vouchers) | Independently audited; open source | Transparent warrant canary; free tier exists but do not rely on free accounts for operational work |
| AirVPN | Italy | Via crypto gateways (verify current availability) | Community-audited | Port forwarding; advanced configuration options |

*(For higher threat models, replace commercial VPNs with a self-hosted WireGuard server on an XMR-paid VPS: see [Maximum Anonymity Workflow](../black-bag/Max_Anonymity_Workflow.md).)*

**Server-side WireGuard VPS setup (self-hosted alternative to commercial VPNs):**

```bash
# On your XMR-paid VPS (run as root or with sudo):
sudo apt update && sudo apt install -y wireguard wireguard-tools
umask 077
wg genkey | tee /etc/wireguard/server_private.key | wg pubkey > /etc/wireguard/server_public.key

# Enable IPv4 forwarding via /etc/sysctl.d/ (Debian 13 / Ubuntu 25.04+ removed /etc/sysctl.conf)
cat << 'EOF' | sudo tee /etc/sysctl.d/99-wireguard.conf
net.ipv4.ip_forward = 1
net.ipv6.conf.all.disable_ipv6 = 1
EOF
sudo sysctl --system

# /etc/wireguard/wg0.conf on VPS (replace eth0 with `ip route show default` NIC):
cat << EOF | sudo tee /etc/wireguard/wg0.conf
[Interface]
Address = 10.10.0.1/24
ListenPort = 51820
PrivateKey = $(sudo cat /etc/wireguard/server_private.key)
PostUp = iptables -t nat -A POSTROUTING -s 10.10.0.0/24 -o eth0 -j MASQUERADE
PostDown = iptables -t nat -D POSTROUTING -s 10.10.0.0/24 -o eth0 -j MASQUERADE

[Peer]
PublicKey = CLIENT_PUBLIC_KEY
AllowedIPs = 10.10.0.2/32
EOF
sudo systemctl enable --now wg-quick@wg0
```

**Client WireGuard configuration (with verified kill switch covering IPv4 and IPv6):**

```bash
# On your research workstation:
sudo apt install -y wireguard wireguard-tools

# Connect to VPN:  sudo wg-quick up wg0
# Disconnect:      sudo wg-quick down wg0
# Autostart boot:  sudo systemctl enable wg-quick@wg0
```

**Kill switch (mandatory: covers BOTH IPv4 and IPv6):**

```text
# Explicitly set FwMark and AllowedIPs so $(wg show %i fwmark) never evaluates to "off",
# and insert rules at the top (-I OUTPUT 1) so earlier ACCEPT rules do not bypass the drop.
```

```ini
[Interface]
PrivateKey = YOUR_PRIVATE_KEY
Address = 10.10.0.2/32
DNS = 10.10.0.1
FwMark = 51820
Table = auto
PostUp = iptables -I OUTPUT 1 ! -o %i -m mark ! --mark $(wg show %i fwmark) -m addrtype ! --dst-type LOCAL -j REJECT; if command -v ip6tables >/dev/null 2>&1; then ip6tables -I OUTPUT 1 ! -o %i -m mark ! --mark $(wg show %i fwmark) -m addrtype ! --dst-type LOCAL -j REJECT; fi
PreDown = iptables -D OUTPUT ! -o %i -m mark ! --mark $(wg show %i fwmark) -m addrtype ! --dst-type LOCAL -j REJECT; if command -v ip6tables >/dev/null 2>&1; then ip6tables -D OUTPUT ! -o %i -m mark ! --mark $(wg show %i fwmark) -m addrtype ! --dst-type LOCAL -j REJECT; fi

[Peer]
PublicKey = SERVER_PUBLIC_KEY
Endpoint = YOUR_VPN_OR_VPS_IP:51820
AllowedIPs = 0.0.0.0/0, ::/0
PersistentKeepalive = 25
```

*(Note: `PostUp` only runs after `wg0` comes up. For boot-time leak immunity even if WireGuard fails to start, enforce a persistent `nftables` or `ufw` default-deny rule permitting only the WireGuard endpoint IP/port and LAN.)*

**Test the kill switch:** Disconnect the VPN manually (`wg-quick down wg0` or drop the interface). Verify all IPv4 and IPv6 internet traffic stops (`curl -4 ifconfig.me` and `curl -6 ifconfig.me` should fail or time out). If either returns your real IP, the kill switch is not working.

---

### 9.3 Tor Installation and Configuration

Tor routes your traffic through at least three relays (entry, middle, exit), encrypting at each hop so no single relay knows both who you are and what you are accessing.

```bash
# Install Tor
sudo apt install -y tor proxychains4 torsocks

# Start Tor and enable on boot
sudo systemctl start tor
sudo systemctl enable tor

# Verify Tor is running
ss -tlnp | grep 9050
# Should show: LISTEN on 127.0.0.1:9050

# Configure proxychains4 to route through Tor
sudo nano /etc/proxychains4.conf
# Set these options:
#   strict_chain
#   proxy_dns
#   [ProxyList]
#   socks5 127.0.0.1 9050

# Test Tor routing (JSON API returns {"IsTor":true,"IP":"..."})
curl --socks5-hostname 127.0.0.1:9050 -s https://check.torproject.org/api/ip
# Or with proxychains4 for dynamically linked CLI apps:
proxychains4 -q curl -s https://check.torproject.org/api/ip

# Verify Tor exit IP / ASN / country via curl --socks5-hostname (remote DNS via Tor SOCKS5)
curl --socks5-hostname 127.0.0.1:9050 -s https://ipleak.net/json/
# Verify no ISP IP or ISP organization appears; also test full browser DNS leaks at https://ipleak.net in Tor Browser
```

**Modern Tor Client Hardening (`/etc/tor/torrc`):**
- **Post-Quantum Link Security:** Tor `0.4.8.17+` with OpenSSL `3.5+` negotiates **`X25519MLKEM768`** hybrid post-quantum TLS for relay links alongside Tor's circuit-layer `ntor` cryptography.
- **Conflux & Stream Isolation:** Enable multi-path **Conflux** (where supported by your package) and enforce strict stream isolation (`SocksPort 9050 IsolateDestAddr IsolateDestPort`) so distinct destinations never share a Tor exit circuit; optionally avoid specific jurisdictions via `ExcludeExitNodes {us},{gb},{ca},{au},{nz} StrictNodes 1` (remembering heavy exclusions reduce anonymity set diversity).

---

### 9.4 Chaining Configurations

**VPN to Tor (recommended for most use cases):**

```
Your machine --> VPN --> Tor network --> Destination

Protects from: ISP knowing you use Tor (in countries where Tor use is suspicious)
               Tor entry node knowing your real IP (they see VPN IP instead)
               VPN provider knowing your final destination

Your ISP sees: Encrypted traffic to VPN
VPN provider sees: Your IP + Tor traffic (if no-log: nothing retained)
Tor entry node sees: VPN IP (not your real IP)
Destination sees: Tor exit node IP
```

**Tor to VPN (specific use cases only):**

- **Use case:** Destinations that block Tor exit relays.
- **Risk & Transport Reality:** The VPN provider sees decrypted egress traffic (though it still cannot see your real IP, since traffic arrives via Tor). **Critical technical constraint:** Tor only transports TCP streams, so standard UDP WireGuard cannot run directly over Tor without a TCP wrapper (`OpenVPN TCP`, `wstunnel`, or `udp2raw`).

**Diagram 15: VPN-Tor Chaining, Proxychains Bypass Traps & DNS Leak Controls**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_15_VPN-Tor_Chaining,_Proxychains_Bypass_Traps_&_DNS_Leak_Controls.png" alt="VPN-Tor Chaining, Proxychains Bypass Traps & DNS Leak Controls" width="1100"/>

</td></tr></table>
</div>

**Proxychains with Tor (CRITICAL LIMITATIONS):**

```bash
proxychains4 nmap -sT -Pn target.example.com
proxychains4 curl https://target.example.com
proxychains4 python3 exploit.py
proxychains4 sqlmap -u "https://target.example.com/?id=1"
```

> **CRITICAL `proxychains4` WARNING:** `proxychains4` (and `torsocks`) relies on `LD_PRELOAD` hooking dynamically linked libc socket calls. It **FAILS OR SILENTLY LEAKS DIRECTLY TO YOUR REAL NETWORK** for:
> - **Statically linked binaries** (including most Go offensive tools like `ffuf`, `gobuster`, `nuclei`, and static Rust binaries)
> - **Setuid binaries** and **raw socket operations** (`nmap -sS` SYN scans)
> - **UDP traffic** (`nmap -sU`, HTTP/3 QUIC): Tor SOCKS5 only transports TCP streams
>
> For Go tools, pass native proxy flags (`--proxy socks5://127.0.0.1:9050`) when supported, or run inside **Whonix Workstation** / a dedicated network namespace where the kernel cannot reach any interface except Tor.

---

### 9.5 Tor Bridges and Obfuscation (For Restricted Environments)

In some environments, Tor is blocked or its use is detectable:
- Countries with deep packet inspection (China, Iran, Russia, Belarus)
- Corporate networks that block Tor exit node IPs
- ISPs that flag Tor traffic signatures

Tor bridges are unlisted relays that are harder to block. Obfuscation protocols transform Tor traffic to look like ordinary HTTPS or other allowed traffic.

```bash
# Get bridges from Tor Project:
# Method 1 (Preferred): https://bridges.torproject.org over Tor or encrypted research email (request webtunnel or obfs4)
# Method 2: Email bridges@torproject.org ONLY from a Tor-isolated research account (e.g., Riseup/Proton Mail, NEVER personal Gmail)
#   Subject line: get transport webtunnel   (or: get transport obfs4)
# Method 3: Within Tor Browser:
#   Settings > Connection > Use bridges > Request bridges from torproject.org

# Install lyrebird (replaces legacy obfs4proxy on Debian 13 / Ubuntu 25.04+ and supports WebTunnel + obfs4):
sudo apt install -y lyrebird
# On older Ubuntu 24.04 systems without lyrebird backports, install obfs4proxy instead:
# sudo apt install -y obfs4proxy

# Configure bridges in /etc/tor/torrc:
sudo nano /etc/tor/torrc
```

```text
# Add these lines to /etc/tor/torrc (replace with your actual bridge line from bridges.torproject.org):
UseBridges 1
ClientTransportPlugin obfs4,webtunnel exec /usr/bin/lyrebird
Bridge obfs4 IP:PORT FINGERPRINT cert=XXXXXX iat-mode=0
# Legacy Ubuntu 24.04 fallback (supports obfs4 only, NOT webtunnel):
# ClientTransportPlugin obfs4 exec /usr/bin/obfs4proxy
```

```bash
sudo systemctl restart tor
```

| Obfuscation Protocol | Evades | Limitation |
|---|---|---|
| obfs4 | Basic DPI that recognizes Tor traffic patterns | Nation-state active probing at scale |
| meek | ISP-level blocking via CDN (looks like Microsoft/Amazon traffic) | Very slow; high-bandwidth scenarios impractical |
| Snowflake | ISP-level blocking using WebRTC (appears as browser-to-browser comms) | Nation-state active probing with large resources |
| WebTunnel | Looks like standard HTTPS to a website (requires `lyrebird`); hardest to block without blocking that site | Active measurement campaigns |

For standard censorship bypass: **`obfs4` or `WebTunnel` via `lyrebird`** is the modern 2026-2027 baseline.

---

### 9.6 DNS Leak Prevention

A DNS leak occurs when DNS queries bypass your VPN or Tor tunnel and go directly to your ISP's DNS servers, revealing what domains you are visiting.

```text
# Test for DNS leaks (run through Tor Browser or curl --socks5-hostname):
# https://dnsleaktest.com | https://ipleak.net
# Note: Only apply host-level DoT below if you are NOT routing 100% DNS through WireGuard (`DNS = 10.x.x.1`)
# or Tor (`DNSPort`). On Debian 13 without systemd-resolved, install `systemd-resolved` or use dnscrypt-proxy alone.
# Edit /etc/systemd/resolved.conf:
```

```ini
[Resolve]
DNS=9.9.9.9#dns.quad9.net 149.112.112.112#dns.quad9.net
# Alternative Mullvad DoT: 194.242.2.2#dns.mullvad.net
DNSOverTLS=yes
DNSSEC=yes
Domains=~.
```

```bash
sudo systemctl restart systemd-resolved

# Alternative: dnscrypt-proxy for DNS-over-HTTPS
# If systemd-resolved is active, set DNSStubListener=no in resolved.conf before starting dnscrypt-proxy so port 53 does not collide
sudo apt install -y dnscrypt-proxy
sudo systemctl enable --now dnscrypt-proxy
```

---

### 9.7 End-to-End Stack Verification

```bash
# Step 1: Verify your base IP (before VPN or Tor)
curl -s https://ifconfig.me
# Record this. This is what you MUST never reveal.

# Step 2: Connect VPN. Verify IPv4/IPv6 changes.
sudo wg-quick up wg0
curl -s https://ifconfig.me
# Should show VPN server IP, not your real IP

# Step 3: Route through Tor
sudo systemctl start tor
curl --socks5-hostname 127.0.0.1:9050 -s https://ifconfig.me
# Should show a Tor exit node IP

# Step 4: Verify exit IP / ASN through Tor + check for clearnet DNS leaks
curl --socks5-hostname 127.0.0.1:9050 -s https://ipleak.net/json/ | python3 -m json.tool
# Should show Tor exit IP and exit ISP/ASN (not your home ISP)
# For full browser DNS resolver leak checks, visit https://ipleak.net or https://dnsleaktest.com in Tor Browser
# (Optional packet check outside Tor: sudo tcpdump -c 5 -ni any port 53 should show zero clearnet ISP DNS queries)

# Step 5: Test for WebRTC leaks (browser-based)
# Open Tor Browser and visit: https://browserleaks.com/webrtc
# Should show no IP leak

# Step 6: Full Tor confirmation (JSON API)
curl --socks5-hostname 127.0.0.1:9050 -s https://check.torproject.org/api/ip
# Expected: {"IsTor":true,"IP":"..."}

# Step 7: Verify VPS access chain (works for both clearnet VPS and .onion SSH services via netcat-openbsd)
# After connecting through VPN + Tor:
ssh -o "ProxyCommand=nc -X 5 -x 127.0.0.1:9050 %h %p" -p YOUR_SSH_PORT operator@your-vps-domain.com
# From the VPS: check full remote IP and port (do not rely on `who`, which truncates hostnames)
echo "$SSH_CONNECTION"   # shows last-hop IP (Tor exit node, not your real IP)
```

---

<a id="10-browser-fingerprinting-you-are-being-identified"></a>
## 10. BROWSER FINGERPRINTING: YOU ARE BEING IDENTIFIED

> Every browser leaves a fingerprint: a combination of characteristics that, taken together, can identify you across sessions even without cookies. Understanding the mechanism, not just the fix, is what makes your countermeasures reliable.

---

### 10.1 How Browser Fingerprinting Works: The Mechanism

When your browser loads a page, JavaScript can query dozens of APIs and compile a profile. The key insight is that **most fingerprinting signals are byproducts of legitimate browser features**: your graphics hardware, audio subsystem, and installed fonts are exposed not because browsers are malicious, but because web applications use them legitimately.

**Canvas Fingerprinting: How It Actually Works**

When JavaScript calls `canvas.toDataURL()` or `canvas.getImageData()`, the browser renders text or shapes using the GPU, font rendering engine, and anti-aliasing algorithms of the specific machine. Tiny variations in GPU firmware, driver version, and OS rendering stack produce pixel-level differences that are consistent for a given machine and highly unique across machines.

```javascript
// What a fingerprinting script does (simplified)
const canvas = document.createElement('canvas');
const ctx = canvas.getContext('2d');

// Draw text that exercises font rendering and GPU anti-aliasing
ctx.textBaseline = 'top';
ctx.font = '14px Arial';
ctx.fillStyle = '#f60';
ctx.fillText('BrowserFingerprint', 2, 2);

// Draw shapes that exercise the GPU rendering pipeline
ctx.fillStyle = 'rgba(102, 204, 0, 0.7)';
ctx.beginPath();
ctx.arc(50, 50, 50, 0, Math.PI * 2, true);
ctx.fill();

// Extract the pixel data as a hash
const fingerprint = canvas.toDataURL();
// This string is consistent for your machine and different from everyone else's
```

**AudioContext Fingerprinting: How It Actually Works**

The Web Audio API creates audio processing graphs. When audio is processed through an `OscillatorNode` and an `AnalyserNode`, the output waveform varies based on the host's audio hardware and OS audio stack.

```javascript
// What an audio fingerprinting script does (simplified)
const audioCtx = new AudioContext();
const oscillator = audioCtx.createOscillator();
const analyser = audioCtx.createAnalyser();
const gainNode = audioCtx.createGain();

gainNode.gain.value = 0; // No actual sound output
oscillator.connect(analyser);
analyser.connect(gainNode);
gainNode.connect(audioCtx.destination);

oscillator.start(0);

// Read the frequency data from the analyser
const frequencyData = new Float32Array(analyser.frequencyBinCount);
analyser.getFloatFrequencyData(frequencyData);

// Sum the values as a fingerprint
const fingerprint = frequencyData.reduce((a, b) => a + b, 0);
// This value is consistent for your machine and different from others
```

**Font Enumeration:**

JavaScript can measure the rendered dimensions of text in various fonts. If a font is installed, text in that font has different dimensions than fallback text. The complete set of installed fonts is unique per system.

```javascript
// What font enumeration looks like
const testFonts = ['Arial', 'Calibri', 'Cambria', 'Comic Sans MS', 'Georgia', 'Impact', 'Palatino'];
const installedFonts = [];
const baselineWidth = measureText('mmmmm', 'monospace');

testFonts.forEach(font => {
    // If the test width differs from baseline, the font is installed
    const testWidth = measureText('mmmmm', `${font}, monospace`);
    if (testWidth !== baselineWidth) installedFonts.push(font);
});
// The list of installed fonts is your font fingerprint
```

---

### 10.2 Complete Fingerprint Surface Table (2027)

| Fingerprint Element | What It Reveals | Uniqueness | Mitigation |
|---|---|---|---|
| User-Agent string | Browser type, version, OS | Medium (shared by others on same browser) | Standardize (Tor Browser handles this) |
| Screen resolution and color depth | Monitor configuration | Medium | Letterboxing (Tor Browser handles this) |
| Viewport size | Browser window dimensions | High (people resize windows) | Never resize Tor Browser |
| Installed fonts | System-level font set | High | Limited to standard set (Tor Browser handles this) |
| Canvas fingerprint | GPU + driver + OS rendering stack | Very High | Blocked by Tor Browser and Mullvad Browser |
| WebGL fingerprint | GPU-based rendering signature | Very High | Blocked by Tor Browser; disable via about:config |
| WebGPU fingerprint | Next-gen GPU API (more precise than WebGL; 2025+ deployment) | Extremely High | Block via about:config (see below) |
| AudioContext fingerprint | Audio subsystem signature | High | Blocked by Tor Browser |
| Time zone | Geographic location hint | Medium | Set to UTC; Tor Browser handles this |
| Language settings | Identity hint | Low alone; combined: higher | Standardize per identity |
| WebRTC IP leak | Real IP even through VPN | Critical | Disable WebRTC in all research browsers |
| Browser plugins and extensions | Each extension is unique | High | Zero extra extensions (Tor: built-in NoScript only; Mullvad: built-in uBlock Origin + NoScript) |
| Battery status API | Removed from web content in Firefox 52+; still restricted in privacy browsers | Low | Use Tor Browser / Mullvad Browser (no action needed in modern Firefox) |
| Media devices | Camera and microphone presence and labels | Medium | Revoke permissions from all sites |
| Global Privacy Control / DNT | Legacy Do Not Track removed in Firefox 135 (2025); rare privacy headers can add entropy | Low | Leave defaults untouched in Tor/Mullvad Browser |
| Keyboard layout | Language and region hint | Low | Set to standard layout per identity |
| Typing dynamics | Behavioral biometric (rhythm and speed) | High (on sites collecting this) | Awareness; hardware randomizer for extreme cases |

**Test your fingerprint right now:** https://coveryourtracks.eff.org

Most browsers with default settings are **uniquely identifiable** through fingerprint alone, regardless of VPN or Tor.

**Diagram 16: Browser Fingerprinting Surface & The Crowd-Blending Paradox**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_16_Browser_Fingerprinting_Surface_&_The_Crowd-Blending_Paradox.png" alt="Browser Fingerprinting Surface & The Crowd-Blending Paradox" width="1000"/>

</td></tr></table>
</div>

---

### 10.3 WebRTC IP Leak: Critical Fix

WebRTC is a browser API for real-time communications. Its ICE protocol queries your real local and public IP addresses and can bypass VPN tunnels entirely.

**Test immediately:** https://browserleaks.com/webrtc

```
Fix per browser:

Firefox:
  about:config > search "media.peerconnection.enabled" > set to false

Chrome/Chromium:
  Stock Chrome has NO GUI toggle to disable WebRTC or non-proxied UDP; keep default
  mDNS hiding enabled and launch via CLI policy flag or switch to Tor/Mullvad Browser:
  chromium --force-webrtc-ip-handling-policy=disable_non_proxied_udp
  (Or enforce Chrome Enterprise policy: WebRtcIPHandling = disable_non_proxied_udp)

Tor Browser: WebRTC disabled by default.
Mullvad Browser: WebRTC disabled by default.
```

---

### 10.4 WebGPU Fingerprinting: The 2026-2027 Threat

WebGPU is the successor to WebGL, providing lower-level GPU access from the browser. It has been widely deployed in Chrome, Safari, and Firefox (enabled on Windows starting in Firefox 141 in 2025 and expanding across platforms). WebGPU fingerprinting provides a surface that is even more detailed than WebGL.

```
Firefox (about:config):
  dom.webgpu.enabled = false

Chrome/Chromium:
  Currently no clean UI toggle.
  Use Mullvad Browser or Tor Browser instead.

Tor Browser: Blocks WebGPU by default.
Mullvad Browser: Blocks WebGPU by default.

Test: https://webgpureport.org (if it shows GPU adapter information, WebGPU is active).
```

---

### 10.5 Hardened Firefox user.js Configuration

> **Important Crowd-Blending Caveat:** Enabling `privacy.resistFingerprinting` inside standard Firefox distinguishes you from ordinary Firefox users *without* matching the exact Tor Browser or Mullvad Browser crowd. Prefer **Tor Browser** or **Mullvad Browser** over a custom `user.js` whenever blending in matters; use a hardened Firefox profile (via [arkenfox/user.js](https://github.com/arkenfox/user.js)) mainly for compartmentalized research tasks that require site compatibility.

```javascript
// Save as: ~/.mozilla/firefox/[profile_dir]/user.js
// Apply to your research Firefox profile only

// Disable WebRTC (critical: prevents IP leak through VPN)
user_pref("media.peerconnection.enabled", false);

// Disable WebGPU (2026-2027 fingerprinting threat)
user_pref("dom.webgpu.enabled", false);

// Canvas and fingerprinting resistance (standardizes many fingerprint elements)
user_pref("privacy.resistFingerprinting", true);

// Letterboxing: standardizes viewport size to prevent viewport fingerprinting
user_pref("privacy.resistFingerprinting.letterboxing", true);

// Disable WebGL (reduces GPU fingerprinting surface; omit if matching RFP baseline directly)
user_pref("webgl.disabled", true);

// Disable AudioContext fingerprinting (optional; note Resist Fingerprinting already randomizes audio readouts)
user_pref("media.webaudio.enabled", false);

// Disable telemetry and health reporting
user_pref("toolkit.telemetry.unified", false);
user_pref("datareporting.healthreport.uploadEnabled", false);
user_pref("datareporting.policy.dataSubmissionEnabled", false);

// Disable geolocation
user_pref("geo.enabled", false);

// DNS over HTTPS (prefer Quad9 or Mullvad over Cloudflare; mode 2 falls back to OS DNS, use mode 3 + network.trr.custom_uri for strict DoH-only)
user_pref("network.trr.mode", 2);
user_pref("network.trr.uri", "https://dns.quad9.net/dns-query");

// Total Cookie Protection / dFPI (modern Firefox default; avoids FPI breakage/conflicts)
user_pref("network.cookie.cookieBehavior", 5);

// Clear sensitive data on close
user_pref("privacy.sanitize.sanitizeOnShutdown", true);
user_pref("privacy.clearOnShutdown_v2.cookiesAndStorage", true);
user_pref("privacy.clearOnShutdown_v2.historyFormDataAndDownloads", true);
user_pref("privacy.clearOnShutdown_v2.cache", true);
```

Comprehensive user.js maintained by the community: https://github.com/arkenfox/user.js

---

### 10.6 Browser Options for Research Work

**Option 1: Tor Browser (best fingerprint anonymity)**

Every Tor Browser instance looks identical to every other Tor Browser instance. Canvas, WebGL, WebGPU, and AudioContext fingerprinting are blocked. Fonts limited to a standard set. Default window size is standardized across all users.

Use when: maximum fingerprint anonymity; browsing through Tor; researching sensitive topics.
Setting: Switch Security Level from Standard to **Safer** or **Safest** (`Settings > Privacy & Security > Security`) to disable JavaScript/JIT on clearnet sites.
Rule: **Never resize the Tor Browser window.** The default size is standardized. Resizing makes your viewport unique.  
Download: https://www.torproject.org/download/

**Option 2: Mullvad Browser (best non-Tor fingerprinting)**

Developed jointly by Mullvad VPN and the Tor Project. Firefox ESR with Tor Browser's fingerprint-resistant patches, designed to run with a VPN (not Tor). All Mullvad Browser instances look identical to each other.

Use when: fingerprint-resistant browsing at normal speed with a VPN.  
Download: https://mullvad.net/en/browser

**Option 3: Hardened Firefox with user.js (per-identity profiles)**

Create separate Firefox profiles for separate research identities. Use the user.js configuration above (or arkenfox). Each profile gets its own cookies, history, and settings. Never log into personal accounts from research profiles.

---

### 10.7 Practical Fingerprinting Rules

```
Rule 1: Test your fingerprint before operating.
  https://coveryourtracks.eff.org
  Know your current exposure level.

Rule 2: Do NOT install extensions in your operational browser.
  Every extension is a fingerprint element. An unusual combination makes you unique.
  Tor Browser ships with NoScript only (do NOT install uBlock Origin or extra add-ons).
  Mullvad Browser ships with uBlock Origin and NoScript pre-configured. That is all you need.

Rule 3: Do NOT resize Tor Browser window.
  The default size is standardized across all users. Resizing breaks the crowd.

Rule 4: Disable WebRTC in every browser you use operationally.
  Test it worked: https://browserleaks.com/webrtc

Rule 5: Disable WebGPU in every browser you use operationally.
  Test it: https://webgpureport.org

Rule 6: Do NOT log into personal accounts from operational browser profiles.
  A single login destroys all fingerprint-based anonymization.

Rule 7: Separate browser profiles for separate identities. Never cross-use.

Rule 8: Leave default tracking headers untouched.
  Do Not Track was removed in Firefox 135 (2025) because non-default headers add
  fingerprint entropy. Standardize with the crowd inside Tor Browser or Mullvad Browser.
```

---

<a id="11-cryptocurrency-why-monero-and-how-it-actually-works"></a>
## 11. CRYPTOCURRENCY: WHY MONERO AND HOW IT ACTUALLY WORKS

> Bitcoin is not anonymous. It is pseudonymous. Every transaction is permanently recorded on a public blockchain. Understanding why Monero is different, and the limits of that difference, is what allows you to use it correctly.

---

### 11.1 Why Bitcoin Is Pseudonymous, Not Anonymous

Every Bitcoin transaction is permanently recorded on a public, globally-replicated blockchain. Anyone can see:
- The sender's address
- The recipient's address
- The amount transferred
- The timestamp
- The full chain of prior transactions

Chain analysis firms (Chainalysis, Elliptic, **TRM Labs**; note CipherTrace was wound down by Mastercard and `oxt.me` shut down) alongside open explorers (**Mempool.space**, **KYCP.org**) can de-anonymize Bitcoin transactions through:
- **Clustering:** Addresses controlled by the same entity tend to be used together (multi-input transactions)
- **Exchange linkage:** When you buy or sell Bitcoin at a KYC exchange, your real identity links to your wallet address
- **Graph analysis:** Tracing the flow of coins forward and backward to find an identifiable origin or destination
- **Dust attacks:** Sending tiny amounts to target wallets, then tracking when the dust is spent alongside other UTXOs

**The exchange on/off ramp is where Bitcoin anonymity collapses.** If you buy Bitcoin with your credit card or bank account, every Bitcoin you ever move from that wallet is traceable back to your real identity through chain analysis.

---

### 11.2 Why Monero Is Different (and Its Limitations in 2027)

Monero uses three cryptographic mechanisms to provide on-chain privacy:

**Diagram 17: Monero Cryptographic Privacy Model & Operational Limits**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_17_Monero_Cryptographic_Privacy_Model_&_Operational_Limits.png" alt="Monero Cryptographic Privacy Model & Operational Limits" width="1200"/>

</td></tr></table>
</div>

**Monero's limitations in 2026-2027 (read the fine print):**

1. **Exchange on/off ramp (primary risk):** The same weakness as Bitcoin. If you buy XMR at a KYC exchange with your real identity, that purchase is a permanent record. **Acquire through Haveno/RetoSwap, Bisq + atomic swaps, or cash P2P.**

2. **Chain analysis claims & decoy heuristics:** A leaked September 2024 Chainalysis presentation claimed heuristic/malicious-node tracing of older pre-2022 Monero transactions (exploiting historical decoy selection bugs and running observer nodes). Monero's **ring size 16 (CLSAG)** closed older weaknesses, and **FCMP++ (Full-Chain Membership Proofs)** plus the **Carrot** address scheme are actively running in Beta stressnets to expand each input's anonymity set to the entire unspent chain (~100M+ outputs). Until FCMP++ activates on mainnet, statistical heuristics remain a theoretical narrowing risk if combined with external timing data.

3. **Output merging & multi-input correlation:** If you receive two separate payments into the same wallet and later spend them together in a single transaction, a chain observer may narrow metadata via output-age heuristics. Spend cleanly using subaddresses and avoid consolidating unrelated operational balances.

4. **Timing correlation:** Monero enforces a 10-block (~20-minute) protocol lock before newly received outputs can be spent. Spending immediately after unlock creates an obvious timing fingerprint against the incoming transaction. Wait several hours (or days for high-sensitivity work) before spending received XMR.

5. **Remote node privacy:** Light wallets that connect to untrusted clearnet remote nodes expose your IP address and wallet scan timing to that node operator. Connect Feather Wallet over Tor, or run your own local Monero node (`monerod`).

**Required viewing (not optional: watch this before using Monero for operations):** "Breaking Monero" YouTube series covers fundamental weaknesses in Monero's privacy model (pre-FCMP++ context, still essential mental models). https://www.youtube.com/playlist?list=PLsSYUeVwrHBnAUre2G_LYDsdo-tD0ov-y

---

### 11.3 Operational Monero Use

```bash
# Install Feather Wallet (best Monero desktop wallet for 2026-2027)
# Download: https://featherwallet.org
# ALWAYS verify the GPG signature before running any wallet software
# Built-in Tor routing: connect to .onion remote nodes or your own local node

# Wallet setup:
# 1. Create a new wallet (Feather uses 16-word Polyseed by default, which embeds restore height;
#    legacy wallets use 25-word seeds)
# 2. Record seed phrase on paper; store offline, never in any digital form
# 3. Create one subaddress per payment purpose

# Why subaddresses matter:
# If you use the same Monero address for multiple purposes (VPS, domain, VoIP),
# an external service or leak linking one payment can match the same address elsewhere.
# Subaddresses are cryptographically unlinkable to each other by an observer.
# All subaddresses deposit to the same wallet. You see all incoming XMR in one place.
# The world cannot see that the payments went to the same person.

# In Feather Wallet:
# Wallet > Receive > Create New Address (Subaddress)
# Label: "Njalla Domains", "FlokiNET VPS", "JMP VoIP"
# Use a fresh labeled subaddress for each vendor or purpose
# Never reuse subaddresses between vendors
```

---

### 11.4 Step-by-Step: First Anonymous Infrastructure Purchase

Execute in order. No shortcuts.

```
Day 1: Acquire Monero

Step 1: Choose a non-KYC acquisition path (2026-2027 reality).
  - IMPORTANT: In the US, UK, EU, Canada, and Australia, virtually all Bitcoin ATMs
    now enforce ID, SMS verification, and high-resolution camera logs (FinCEN/FCA/MiCA).
    Do NOT assume a "No ID" ATM exists locally without verifying on-site rules first.
  - Preferred Option: Direct cash-in-person P2P via Haveno / RetoSwap
    (public location, no personal phone, verify XMR in Feather before handing over cash).
  - Bridge Option: Buy non-KYC BTC via **Bisq 1** (`https://bisq.network`, supports XMR/BTC; note Bisq 2 / Bisq Easy is BTC-fiat only) or RoboSats,
    holding BTC in Sparrow Wallet (`https://sparrowwallet.com`): never leave funds on exchanges.

Step 2: Swap Bitcoin for Monero (if bridging via BTC) using Haveno/RetoSwap, Trocador, or eigenwallet.

  Option A: Haveno / RetoSwap (Monero-native P2P DEX)
    Project: https://haveno.exchange | Active mainnet network: https://retoswap.com
    Runs natively over Tor with no KYC.
    SECURITY NOTE: Keep your client updated (**RetoSwap v2.0.0+** forced minimum
    versions patch the May 2026 2-of-3 multisig escrow ACK exploit); keep trade sizes
    moderate and verify release GPG signatures before installing.

  Option B: eigenwallet (formerly UnstoppableSwap: trustless atomic swap)
    Download: https://eigenwallet.org (verify GPG signature)
    Executes trustless BTC <-> XMR atomic swaps via HTLCs over Tor
    (`swap list-sellers` / `swap buy-xmr`); no custodian and no counterparty trust required.
    Wait for completion (15-60 minutes depending on Bitcoin block congestion).
    (For multi-provider non-KYC swap rate aggregation over Tor, inspect **Trocador**.)

  After receiving Monero:
    - Wait at least 10 confirmations (~20 minutes, protocol minimum lock time)
    - Enforce a multi-day or several-hour cooling period before spending (defeats immediate timing correlation)
    - Avoid consolidating distinct UTXO/output receipts together

**Hardware wallets & 2026-2027 Crypto Compliance Reality:**
  - **Self-custody hardware:** Prefer open, auditable devices with air-gapped/secure-element designs such as **Trezor Safe 3 / 5 / 7** (`TROPIC01` transparent chip) or **Coldcard**; avoid closed seed-backup recovery models (e.g., Ledger Recover) for operational wallets.
  - **EU TFR (`Regulation 2023/1113`) & AMLR (`Regulation 2024/1624 Art. 79`):** EU Crypto-Asset Service Providers (CASPs) enforce zero-threshold Travel Rule origin/beneficiary checks and face a July 2027 prohibition on anonymity-enhancing coins (non-custodial self-custody stays legal, forcing liquidity toward P2P/atomic swaps).
  - **US FinCEN rules (`BOI`, `GTOs`, `31 U.S.C. s. 5324`):** Federal Geographical Targeting Orders (GTOs) lower cash-ATM/MSB reporting thresholds in designated regions (down to $200 in targeted border zones); deliberately breaking cash trades into sub-threshold chunks to evade Currency Transaction Reports is federal structuring (`31 U.S.C. s. 5324`).

Day 2: Purchase VPS and Domain

Step 3: Over Tor Browser, visit your chosen XMR-accepting VPS provider.
  Examples: Njalla (https://njal.la), FlokiNET (https://flokinet.is),
            Alexhost (https://alexhost.com), Kyun (https://kyun.sh, formerly kyun.host),
            or SporeStack (https://sporestack.com)
  (Note: verify provider status & warrant canaries first; e.g., 1984 Hosting suffered a
   cyberattack and service suspension in Nov 2026.)
  Create account using:
    - A research-identity email (ProtonMail created over Tor)
    - No real personal information of any kind
  Complete payment with Monero from a fresh Feather Wallet subaddress.

Step 4: Over Tor Browser, register a domain at Njalla.
  https://njal.la/domains/
  Pay with Monero.
  Njalla registers it in their name. Your name never appears in WHOIS.

Step 5: Point domain DNS to your VPS.
  In Njalla DNS management: add an A record pointing to your VPS IP.
  Wait for propagation (5-30 minutes for Njalla's nameservers).

Step 6: Access your VPS for the first time, only through Tor.
  ssh -o "ProxyCommand=nc -X 5 -x 127.0.0.1:9050 %h %p" -p 22 root@YOUR-VPS-IP
  (Requires `netcat-openbsd`; use port 22 for first login before hardening moves SSH)

  Run the Ubuntu 24.04 / 26.04 VPS hardening script from Section 8.4.

  All future connections use your chosen high port and key auth (works for .onion too):
  ssh -o "ProxyCommand=nc -X 5 -x 127.0.0.1:9050 %h %p" -p YOUR_PORT operator@YOUR-VPS-DOMAIN.COM
```

---

<a id="12-identity-compartmentalization-and-stylometry"></a>
## 12. IDENTITY COMPARTMENTALIZATION AND STYLOMETRY

> Your identities must be completely separate. Not mostly separate. Completely. And your writing style is an identity fingerprint that most operators never think about until it is too late.

---

### 12.1 The Three-Identity Model

**Diagram 18: The Three-Identity Compartmentalization Model**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_18_The_Three-Identity_Compartmentalization_Model.png" alt="The Three-Identity Compartmentalization Model" width="800"/>

</td></tr></table>
</div>

---

### 12.2 What Burns Identity Compartmentalization

| Failure Mode | How It Works | Prevention |
|---|---|---|
| Username reuse | Same username on two platforms: trivially linked via search | Generate unique usernames per identity; Maigret-verify before use |
| Personal email for recovery | Research account uses personal email as backup | Dedicated throwaway email per identity; ProtonMail over Tor |
| Same IP for both identities | Platform logs the IP: links both identities | Separate physical machines or VMs with different network paths |
| File metadata | Documents embed author name, timestamps, software version | Strip all metadata before sharing (mat2, exiftool) |
| EXIF data in images | Photos contain GPS coordinates, camera model, serial number | Strip EXIF before sharing any image |
| Browser fingerprint consistency | Same fingerprint across identities: linked even without cookies | Separate browser profiles; Tor Browser for operational identity |
| Writing style matching | Vocabulary, sentence structure, punctuation habits are consistent across identities | See Stylometry section below |
| Same PGP key | Same GPG key for personal and research: cryptographically linked | Separate GPG keys per identity |
| Payment linkage | Same payment method across identities | Strict financial separation with Monero; separate wallets per identity |
| Timezone metadata | Document timestamps reveal timezone | Set research OS to UTC |
| Activity timing | Always operating at same UTC hours | See Section 15: Timing OPSEC |
| Personal opinions | Distinctive views expressed identically across identities | Separate opinions per persona; see Stylometry below |

---

### 12.3 Stylometry: Your Writing Is a Fingerprint

Stylometry is the forensic analysis of writing style to identify authorship. Researchers have linked pseudonymous authors to real identities through stylometric analysis with no technical evidence at all.

**What stylometry measures:**
- Average sentence length and variance
- Vocabulary richness (ratio of unique words to total words)
- Function word frequency (the, and, or, but, in: these are more distinctive than content words because they are subconscious)
- Preferred punctuation patterns
- Capitalization habits ("internet" vs "Internet")
- Common grammatical constructions and transition phrases
- Response timing in real-time chats
- Emoji use patterns and frequency

**The 2027 threat: LLM-based stylometry**

Traditional stylometry uses statistical analysis (n-grams, Burrows's Delta). This is effective enough to identify authors from moderate-sized writing samples. LLM-based authorship attribution in 2026-2027 is significantly more powerful:
- Fine-tuned language models identify writing style from much shorter samples than statistical methods
- LLM-based tools detect stylistic patterns invisible to human inspection
- Some platforms and threat intelligence firms are deploying these tools for attribution
- Attribution accuracy has improved beyond the 80-90% range achievable with statistical methods

**Practical countermeasures:**

```
1. Maintain a different writing persona per identity.
   Personal: your natural writing style.
   Research: deliberately different in measurable ways.

2. Concrete changes for your research persona:
   - Change comma usage patterns (fewer if you normally use many, or vice versa)
   - Change sentence length distribution (shorter or longer average)
   - Change capitalization habits
   - Avoid characteristic phrases you use in personal writing
   - Change how you handle technical abbreviations (e.g. vs e.g., i.e. vs "that is")
   - Change paragraph length distribution
   - Adopt a different stance on technical topics than your personal opinions

3. Use a local LLM to rewrite non-real-time operational communications,
   then MANUALLY post-edit the result (see Section 12.4).
   Never publish raw LLM output untouched; AI-phrasing tells can become a fingerprint.

4. For real-time chat:
   Develop different abbreviation habits per identity.
   Different emoji usage patterns. Different response timing.
   Different greeting and sign-off phrases.

5. Paraphrasing & calibration workflow (note on legacy tools):
   The older Java tool Anonymouth (2014) is unmaintained and broken on modern systems --
   do not rely on it. Instead, apply the core principle directly:
   - Write your draft, close it, and rewrite from memory in a different register.
   - Or translate a draft into another language and back locally, then edit manually.
   - Measure sentence-length variance and top function words ("the", "and", "however",
     "actually") across samples from your personal vs. research writing.
```

**Code Stylometry (Critical for Developers & Exploit Writers):**
Authorship attribution does not stop at prose. Caliskan-Islam et al. (USENIX Security 2015) demonstrated that programmers can be deanonymized at high accuracy from source code structure (Abstract Syntax Trees, variable/function naming conventions, indentation, comment phrasing, and error-message habits), and some stylistic signals even survive compilation into binaries. Keep separate formatting presets (`clang-format`, `rustfmt`, `black`), avoid signature personal comments/macros, and strip debug/DWARF paths (`-ffile-prefix-map`) before publishing research tools.

---

### 12.4 Setting Up a Local LLM for Anti-Stylometry Text Rewriting

Using a cloud-based LLM (ChatGPT, Claude, Gemini, etc.) to rewrite operational communications is a privacy problem: the cloud provider logs what you sent. Use a local LLM instead.

```bash
# Install Ollama (local LLM runner that works offline after model download)
# https://ollama.com

# On Linux:
curl -fsSL https://ollama.com/install.sh | sh

# Pull a fast, capable local model (Mistral, Qwen 2.5, or Llama 3.2)
ollama pull mistral
# Alternatives: ollama pull qwen2.5:7b   or   ollama pull llama3.2

# Test that Ollama is working
ollama run mistral "Rewrite this sentence with shorter words: The implementation is straightforward."

# Create a rewriting script using Python JSON encoding
# (prevents JSON breakage when input contains quotes, newlines, or backslashes)
cat > ~/rewrite_for_research.sh << 'EOF'
#!/bin/bash
set -euo pipefail
# Usage: echo "your text here" | ./rewrite_for_research.sh
# Or:    ./rewrite_for_research.sh < message.txt
TEXT=$(cat)
PROMPT="Rewrite the following text. Use shorter sentences than the original. Remove Oxford commas. Use a terse, technical writing style. British English spelling. Do not change any technical terms, URLs, commands, or code. Do not add explanations or preamble. Output only the rewritten text.

Text to rewrite:
${TEXT}"

python3 -c '
import json, sys, urllib.request
payload = json.dumps({
    "model": "mistral",
    "prompt": sys.stdin.read(),
    "stream": False
}).encode("utf-8")
req = urllib.request.Request(
    "http://localhost:11434/api/generate",
    data=payload,
    headers={"Content-Type": "application/json"}
)
with urllib.request.urlopen(req, timeout=120) as resp:
    print(json.loads(resp.read().decode("utf-8"))["response"])
' <<< "$PROMPT"
EOF
chmod +x ~/rewrite_for_research.sh

# Usage:
echo 'This is a "draft" message I want to send...' | ~/rewrite_for_research.sh
```

**Critical rules for this tool:**
- Use the **same style instruction every time** for the same identity (creates consistent output across messages)
- **Never paste operational content into a cloud LLM** (OpenAI, Anthropic, Google, etc.)
- The local model runs entirely on your machine: no network required after the initial download
- **Always review and manually edit the output before sending:** LLMs can alter technical details and leave recognizable AI phrasing patterns

---

### 12.5 Creating Operational Personas

```
Each operational identity needs a coherent backstory that withstands casual inspection.

Persona construction:
  Name: realistic for the claimed geographic or cultural origin
  Background: consistent claimed expertise, history, motivation
  Writing style: documented and consistent (see Stylometry section)
  Online presence: minimal but coherent; zero history is suspicious to some platforms
  Email: created over Tor; not linked to phone number or real identity
  GitHub: if needed, clean repos matching the claimed expertise

What the persona must NOT include:
  Your actual opinions on identifiable topics
  Your real geographic details (even encoded or hinted at)
  Your real-world contacts (even through follows or mutual connections)
  Any crossover with personal identity infrastructure
  Consistent time-of-day activity that matches your real timezone
  Your real interests, hobbies, or biographical details
```

---

<a id="13-secure-research-os"></a>
## 13. SECURE RESEARCH OS

> The operating system you run your research on determines what leaves traces, what can be recovered, and how exposed your activity is. Choose based on your threat model.

---

### 13.1 OS Comparison Table

| OS | Anonymity | Persistence | Difficulty | Best For |
|---|---|---|---|---|
| Tails | Very High | None (amnesic by design) | Low | Temporary, leave-no-trace sessions |
| Whonix | High | Yes (VM-based) | Medium | Daily research; Tor-only outbound |
| Qubes + Whonix | Very High | Yes (compartmentalized) | High | High-security multi-workload setup |
| Kali Linux (hardened) | Medium | Yes | Low | Practice; CTFs; tool-heavy work |
| Parrot OS | Medium | Yes | Low | Development; CTFs; lightweight alternative to Kali |

---

### 13.2 Tails: Amnesic, Leave No Trace

Tails boots from a USB drive and leaves no trace on the host machine. Every session starts clean. Tor is the only network path. When you shut it down, everything that happened in that session is gone. (Current **Tails 7.x** is built on Debian 13 Trixie and requires at least 3GB RAM.)

**Installation:**
```bash
# Download Tails from https://tails.net/install/
# Verify download via tails.net/install/ native JS check or OpenPGP signature (.sig):
# Official Tails signing key fingerprint: A490 D0F4 D311 A415 3E2B B7CA DBB8 02B2 58AC D84F
# Secure Boot note: Tails 7.x ships a signed Shim EFI loader (avoid stale/legacy 2011 host UEFI CA warnings).

# Write Tails to USB (replace /dev/sdX with your USB drive path)
# Find your USB drive path first:
lsblk

# Write Tails to USB:
sudo dd if=tails-amd64-VERSION.img of=/dev/sdX bs=16M oflag=direct status=progress
sync
# This takes 5-15 minutes; do not interrupt
```

**Boot procedure:** Enter BIOS/UEFI (F2, F12, Del, or ESC during startup). Set USB as first boot device. At the Tails Greeter: choose language; optionally set Administration Password; click "Start Tails."

**Persistent Storage (optional):** Applications > Tails > Configure Persistent Storage. Encrypts selected data on the USB that survives reboots. Choose what to persist: Tor Browser bookmarks, GPG keys, research notes. Everything else is erased on shutdown.

---

### 13.3 Whonix: Tor-Only Research VM

Whonix is a two-VM system: a Gateway VM (routes all traffic through Tor) and a Workstation VM (where you work; all traffic goes through the Gateway). Even if malware compromises the Workstation, it cannot bypass Tor because the network is handled entirely by the Gateway. (**Whonix 18** on Debian 13 Trixie is the supported release line; Whonix 17 reached EOL in early 2026.)

**Diagram 19: Whonix Gateway & Workstation Network Isolation**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_19_Whonix_Gateway_&_Workstation_Network_Isolation.png" alt="Whonix Gateway & Workstation Network Isolation" width="1600"/>

</td></tr></table>
</div>

```bash
# Hypervisor choice:
# - Linux hosts: KVM/QEMU (https://www.whonix.org/wiki/KVM) is open-source and fast
# - Windows/macOS/Linux: VirtualBox (https://www.virtualbox.org/wiki/Downloads)
#   (No proprietary VirtualBox Extension Pack is required for Whonix.)

# Download Whonix OVA (single unified Whonix-LXQt or Whonix-Xfce .Intel_AMD64.ova imports Gateway + Workstation)
# https://www.whonix.org/wiki/VirtualBox
# ALWAYS verify the OpenPGP signature before importing (instructions on the same page)

# Import the OVA into VirtualBox (File > Import Appliance > Whonix-*.ova)
# Confirm network isolation:
#   Whonix-Gateway:     Adapter 1 = NAT, Adapter 2 = Internal Network ("Whonix")
#   Whonix-Workstation: Adapter 1 = Internal Network ("Whonix"), NO other adapters

# Start Gateway first, then Workstation
# Verify Tor routing inside the Workstation:
curl -s https://check.torproject.org/api/ip
# Expected: {"IsTor":true,"IP":"..."}

# Update both VMs immediately after first boot using Whonix's recommended unprivileged updater (or Qubes Update):
upgrade-nonroot

# Take snapshots after initial setup:
# VirtualBox > Machine > Take Snapshot > Label: "Clean baseline - DATE"
```

---

### 13.4 Qubes OS: Compartmentalized Workstation

Qubes uses the Xen hypervisor to create separate security domains (qubes) for different activities. A vulnerability in one qube cannot affect others. (**Qubes OS 4.3**, released late 2025, uses Xen 4.19, Fedora 41 dom0, and Debian 13 + Whonix 18 + supported Fedora templates such as Fedora 44+, replacing EOL Fedora 42 [May 2026] and EOL Fedora 43 [Dec 2026].)

**Hardware requirements:**
- CPU: Intel or AMD 64-bit with VT-x/AMD-V and VT-d/AMD-Vi (IOMMU)
- RAM: 16GB minimum; 32GB strongly recommended
- Storage: 128GB minimum; 256GB+ recommended
- **Check hardware compatibility first:** https://www.qubes-os.org/hcl/
- Verify ISO signature against the Qubes Master Signing Key before installation

**Diagram 20: Qubes OS 4.3 (`Xen 4.19`) Research Compartment Architecture**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_20_Qubes_OS_4.3_(Xen_4.19)_Research_Compartment_Architecture.png" alt="Qubes OS 4.3 (Xen 4.19) Research Compartment Architecture" width="1250"/>

</td></tr></table>
</div>

---

### 13.5 Baseline Hardening for Any Research OS & Open-Firmware Hardware

**Hardware & Firmware Selection (Neutralizing Intel ME / AMD PSP):**
- **Open-Firmware Laptops:** Prefer **ThinkPad `T480`/`T480s`** (Coreboot 25.09+ / Libreboot with Boot Guard `deguard` + HAP bit + critical Thunderbolt 3 NVM firmware updates), **ThinkPad `X230`/`T430`** (Intel ME v8 with `AltMeDisable` + `me_cleaner`), or **NovaCustom** (**Dasharo** Coreboot + Heads measured boot). Avoid `X250` and locked commercial Intel laptops where Boot Guard cannot be neutralized.
- **Secrets & Encrypted Containers:** Store operational keys/identities offline in **KeePassXC** (never cloud password managers) and isolate working files inside **VeraCrypt** containers (hidden volumes only provide deniability if OS artifacts and outer-volume metadata stay clean, and cannot defeat statutory RIPA s.49 notice penalties).

```bash
# Enable full disk encryption (LUKS2 for Linux)
# Verify it is enabled:
sudo lsblk -o NAME,FSTYPE
# Should show: crypto_LUKS on your underlying partition

# Set system timezone to UTC
sudo timedatectl set-timezone UTC
timedatectl
# Verify: output shows UTC

# Global NetworkManager MAC address randomization (applies across ALL connections/SSIDs, not one profile)
cat << 'EOF' | sudo tee /etc/NetworkManager/conf.d/99-mac-privacy.conf
[device]
wifi.scan-rand-mac-address=yes

[connection]
wifi.cloned-mac-address=random
ethernet.cloned-mac-address=random
EOF
sudo systemctl reload NetworkManager

# Randomize hostname cleanly (avoid manufacturer/username hostnames in DHCP requests)
sudo hostnamectl set-hostname "laptop-$(tr -dc 'a-z0-9' </dev/urandom | head -c 6)"

# Enforce IPv6 privacy extensions or disable IPv6 via /etc/sysctl.d/ (Debian 13 / Ubuntu 25.04+ removed /etc/sysctl.conf)
cat << 'EOF' | sudo tee /etc/sysctl.d/99-opsec-net.conf
net.ipv6.conf.all.disable_ipv6 = 1
net.ipv6.conf.default.disable_ipv6 = 1
kernel.kptr_restrict = 2
kernel.dmesg_restrict = 1
kernel.perf_event_paranoid = 3
kernel.sysrq = 0
kernel.unprivileged_bpf_disabled = 1
net.core.bpf_jit_harden = 2
EOF
sudo sysctl --system

# Verify MAC changes on each reconnection:
ip link show | grep ether

# Set screen lock to 5 minutes or less (GNOME user session, no sudo):
gsettings set org.gnome.desktop.session idle-delay 300
gsettings set org.gnome.desktop.screensaver lock-delay 0

# Configure automatic system updates (non-interactive)
sudo apt install -y unattended-upgrades
cat << 'EOF' | sudo tee /etc/apt/apt.conf.d/20auto-upgrades
APT::Periodic::Update-Package-Lists "1";
APT::Periodic::Unattended-Upgrade "1";
EOF
```

---

### 13.6 FDE Passphrase Strength

Full disk encryption is only as strong as the passphrase used to derive the encryption key. A weak passphrase means an offline brute-force attack against the LUKS header can succeed.

```
LUKS1 defaults to PBKDF2. LUKS2 supports Argon2id, which adds memory-hardness
against GPU/ASIC brute-forcing.
CRITICAL: Converting a LUKS1 header to LUKS2 does NOT automatically upgrade
existing keyslots from PBKDF2 to Argon2id: you must explicitly convert the
keyslot (always from an unmounted Live USB, AFTER backing up the LUKS header).

# Check your LUKS version and keyslot PBKDF (replace /dev/sdXN with your encrypted partition):
sudo cryptsetup luksDump /dev/sdXN | grep -E "Version|PBKDF"

# If LUKS1 (run ONLY while unmounted from a Live USB):
# 1. Back up the header to a safe encrypted USB first:
sudo cryptsetup luksHeaderBackup /dev/sdXN --header-backup-file luks-header-backup.img
# 2. Convert header format to LUKS2:
sudo cryptsetup convert /dev/sdXN --type luks2
# 3. Convert your passphrase keyslot to Argon2id:
sudo cryptsetup luksConvertKey /dev/sdXN --pbkdf argon2id

# Passphrase requirements to resist offline brute-force:
# Minimum: 6 random words from a large wordlist (Diceware method)
# Better: 8 random words
# Best: 8 random words + special characters

# Generate a strong passphrase using Diceware:
# Roll physical dice and use the EFF large wordlist:
# https://www.eff.org/files/2016/07/18/eff_large_wordlist.txt

# NEVER use: your name, birthdate, keyboard patterns (qwerty123),
# dictionary words without modification, or anything that can be guessed
# from your public online presence.

# Optional: add a keyfile as a second factor alongside the passphrase
# (Note: only helps if the USB keyfile is stored physically separate from the laptop)
dd if=/dev/urandom of=/path/to/keyfile bs=4096 count=1
sudo cryptsetup luksAddKey /dev/sdXN /path/to/keyfile
```

---

### 13.7 Air-Gap Machine: When to Add It

An air-gap machine has no network card installed or ever connected to any network. It is used for:
- Signing code or documents that must not be exposed to a networked machine
- Storing encryption keys that must never touch the internet
- Analyzing malware in a truly isolated environment
- Phase 4 work where your tooling contains information that cannot leave the machine

Data transfer to/from an air-gap machine: USB drives only. Examine every USB drive on a separate machine before introducing it. Consider a USB data blocker (allows power, no data transfer) for charging.

You do not need an air-gap machine during Phase -1. Define your protocol for when you will need it so it is not an afterthought when Phase 4 begins.

---

<a id="14-physical-opsec-the-layer-most-guides-ignore"></a>
## 14. PHYSICAL OPSEC: THE LAYER MOST GUIDES IGNORE

> Network anonymization means nothing if your physical location is logged, your face is on a surveillance camera, your device is physically exposed, a smart device in your workspace is recording, or someone can reach your machine while you are away.

---

### 14.1 Why Physical OPSEC Matters

Aaron Swartz was caught because:
1. His laptop was physically found plugged into a network closet
2. Surveillance cameras recorded him accessing that closet
3. University network logs associated his device with the physical location

The digital evidence was confirmed and localized by physical evidence. This pattern repeats in most prosecutions: digital evidence pointing to a location, physical evidence confirming a person was there.

---

### 14.2 Workspace Selection

```
Ideal characteristics:
  Back to a wall or corner (no one can observe your screen from behind)
  Screen not visible to adjacent areas, street-facing windows, or cameras
  Cash payment for access (no credit card record placing you at the location)
  Regular enough foot traffic that you are not memorable
  Multiple entry and exit points
  No biometric access control for entry

Avoid:
  Locations where you are the only customer (you are memorable)
  Locations with extensive close-range camera coverage at screen level
  Locations that require ID or membership card
  Locations adjacent to regular law enforcement presence
  Locations where you previously operated under your real identity
```

---

### 14.3 Smart Devices: The Covert Channel in Your Workspace

This is the physical OPSEC element almost no guide addresses. Smart devices in your workspace are potential covert channels and log sources.

**Diagram 21: Smart Devices & Covert Workspace Telemetry Vectors**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_21_Smart_Devices_&_Covert_Workspace_Telemetry_Vectors.png" alt="Smart Devices & Covert Workspace Telemetry Vectors" width="780"/>

</td></tr></table>
</div>

**Protocol for operational workspace:**

```
Rule 1: No voice assistants in the operational workspace.
  Amazon Echo, Google Nest, Apple HomePod, and similar devices maintain always-on
  microphones and process audio in the cloud. A valid legal order can compel the
  manufacturer to produce any audio captured. Remove them from operational spaces
  entirely. Not "turn off": remove.

Rule 2: No smart TVs in the operational workspace with network connectivity.
  Smart TVs use Automatic Content Recognition (ACR) to log screen content
  and many include microphones. If a smart TV is present: disable network
  connectivity at the router level or unplug the ethernet; cover the microphone.

Rule 3: Disconnect IoT devices from the network in operational spaces.
  Smart lights, thermostats, and security cameras generate network traffic logs
  that can timestamp your presence with high accuracy.

Rule 4: Personal phone location.
  Never bring your personal phone into an operational workspace.
  If you must bring it: power off and place in a faraday bag before entering.

Rule 5: Printer awareness.
  Most color laser printers embed invisible microdots that encode the serial number,
  date, and time into every printed page. Do not print operational materials on a
  printer linked to your real identity.
  Use a cash-purchased printer on a network-isolated research router.
  Alternatively: print at a business services shop with cash, not with a loyalty card.
```

**Check if your printer embeds tracking dots:**
- Historical EFF tracking dot reference: https://www.eff.org/pages/list-printers-which-do-or-do-not-print-tracking-dots (note: this list is historical and no longer covers newer models; assume **every** modern commercial color laser printer embeds Machine Identification Code yellow microdots and network printers log print jobs).

---

### 14.4 AI Facial Recognition: The 2026-2027 Physical Layer

AI-powered facial recognition has been deployed at significant scale in physical environments since 2023-2024:

- **London, UK:** One of the densest camera networks globally; the Metropolitan Police deploys live facial recognition cameras at targeted locations.
- **China:** Pervasive deployment in urban areas; integrated with movement tracking systems.
- **US:** Deployment at airports (CBP uses it for international departures), some transit systems, and increasingly in retail environments.
- **Private sector:** Major retail chains, casinos, and sports venues deploy facial recognition independently of law enforcement.

**Practical mitigations for high-sensitivity physical scenarios:**
- Vary your route to operational locations
- Wear a hat and non-distinctive clothing that covers identifying features without being suspicious (a distinctive disguise makes you memorable; blending in does not)
- Avoid eye-level cameras where possible (most fixed cameras are mounted high; looking down reduces the capture angle)
- For highest-risk scenarios: IR-blocking materials on forehead and nose disrupt some facial recognition systems calibrated on visible-spectrum imagery

Know where the cameras are before you operate in a space. Pre-survey the space.

---

### 14.5 ANPR: Automatic Number Plate Recognition

If you drive to a sensitive operation location, your vehicle is logged.

```
ANPR camera networks:
  Many cities have ANPR cameras on major roads, intersections, and parking garages.
  Police vehicles in some jurisdictions scan plates continuously while driving.
  Private parking facilities typically log entry and exit by plate.
  Data is often retained for weeks to months.

Mitigation:
  Do not drive your own vehicle to sensitive locations.
  Public transit (where no ID is required; pay with cash).
  Walk or cycle from a neutral parking location several blocks away.
  Use cash for transit or bikeshare where ID is not required.

Do not:
  Park directly outside a sensitive location.
  Use a vehicle registered to your real address for sensitive operations.
```

---

### 14.6 Hardware Purchase Trail

Every device you buy with a traceable payment creates a record. That record can be subpoenaed from the retailer or matched to device logs.

```
Purchasing hardware for research:
  Cash at a physical store (not online delivery; your address is a record)
  No loyalty or rewards cards at the point of purchase
  No credit card; no debit card
  A store not near your home or workplace

Serial number and device tracking:
  Serial numbers are logged by manufacturers and retailers
  Apple devices register serial numbers at activation
  Many OEM tools embedded in firmware phone home on first boot
  Default action for any new research device: disable all telemetry
  before connecting to any network; reimage from a known clean install
  before first operational use
```

---

### 14.7 Device Security at Rest

```
When you leave the device unattended (even briefly):
  Screen lock: set to 5 minutes maximum idle timeout
  Enable screen lock manually before physically walking away
  For high-sensitivity work: full power-off when not in use
  Physical cable lock for research laptops in public spaces ($20-40)
  Never leave research hardware unattended in a vehicle

Long-term storage:
  Full disk encryption protects you if the device is seized while powered off
  The encryption key exists only in RAM while the device is running
  Power off means no key in RAM means encrypted drive = unreadable ciphertext
  Sleep/hibernate leaves the key in RAM or in swap; they are weaker than full power-off
```

---

### 14.8 Travel and Border Crossings

```
Border search authority by country:

United States (CBP):
  Under updated **CBP Directive No. 3340-049B** (effective Jan 1, 2026), basic border
  device searches require no warrant or suspicion; advanced/forensic searches require
  reasonable suspicion per directive policy (though federal circuits remain split, and
  ***United States v. Alisigwe***, 2d Cir. Sept 17, 2026, rejected district-court
  warrant mandates for manual cellphone border searches).
  Refusing passcodes: US citizens cannot be denied entry, but devices can be seized
  for extended inspection; non-citizens risk denied entry and device seizure.

United Kingdom:
  Schedule 7 of Terrorism Act 2000 & Schedule 3 of Counter-Terrorism and Border Security Act 2019
  allow suspicionless border stop, search, and device seizure. Refusing to comply under
  Schedule 7 (para. 18) is an offence carrying up to **3 months imprisonment**; separately,
  ignoring a formal **RIPA Part III (s. 49/53)** notice carries up to **2 years** (or
  **5 years** in national security or child-indecency cases).

Canada (CBSA):
  Customs Act s. 99(1)(a) authorizes border inspection of goods (including devices);
  courts have increasingly scrutinized suspicionless searches (e.g., R. v. Pike / Canfield).

Australia:
  Australian Border Force / Customs Act & Assistance and Access Act provisions
  can compel device access/assistance; refusal carries severe criminal penalties.

Travel strategy:

Option 1 (recommended): Clean travel device
  Travel with a laptop that has nothing sensitive on it.
  After arrival: connect through VPN/Tor and access research resources remotely.

Option 2: "Burner" travel laptop
  Purchase a cheap laptop for travel. Clean OS. Nothing valuable on it.

Option 3: FDE research device with duress considerations
  If you must travel with your research device:
  - FDE enabled
  - Power off completely before entering any border checkpoint (not sleep, not hibernate)
  - Consider a duress password (wipes device when entered)
  - Know your rights in your specific jurisdiction

If your device is seized at a border:
  1. Do not physically resist. Comply physically, assert rights verbally.
  2. Request a receipt for any seized device.
  3. Note the officer's name and badge number.
  4. Consult legal counsel before the device is returned.
  5. Assume the device is compromised if returned. Reimage before further use.
```

---
<a id="15-timing-and-pattern-opsec-the-invisible-fingerprint"></a>
## 15. TIMING AND PATTERN OPSEC: THE INVISIBLE FINGERPRINT

> Your activity timing is a behavioral fingerprint. If you always operate between 2am and 5am UTC, that pattern is as identifying as your IP address. Investigators use temporal analysis to narrow suspect pools geographically and personally.

---

### 15.1 What Temporal Analysis Reveals

An investigator with access to server logs can determine:
- The hours of the day your operations occur (narrows timezone, which narrows geographic region)
- The days of the week (reveals work schedule and personal patterns)
- The duration of sessions (behavioral characteristic)
- The gap between connection events (reveals your availability patterns)
- Whether you operate consistently on certain days and not others (reveals work vs personal life pattern)

Combined with other data points, timing analysis can narrow a suspect pool from thousands to dozens. Jeremy Hammond's consistent IRC timing window was a contributing factor in his identification.

---

### 15.2 Timing Countermeasures

```
Rule 1: Vary your operational timing window.
  Do not always operate in the same narrow UTC hour range.
  If you naturally work late, schedule sessions at different times across the week.
  Track your own session times for one month; if you see a cluster, disrupt it.

Rule 2: Separate infrastructure setup timing from operational use timing.
  Setting up a VPS at 2am UTC and then using it operationally at 2am UTC every night
  creates a correlation cluster. Set up infrastructure at a different time of day
  than your typical operational windows.

Rule 3: Set all research systems to UTC.
  Check: timedatectl
  Set: timedatectl set-timezone UTC
  This prevents your local timezone from leaking into file timestamps,
  document metadata, and log entries.

Rule 4: Think in UTC, not local time.
  When reviewing your own logs, server logs, or scheduling operations,
  always think in UTC. This removes the mental leakage where you think
  "I operate from 10pm to 2am" (which immediately reveals your local timezone range).

Rule 5: Introduce deliberate breaks and irregularity.
  Operate for 45 minutes, stop for 30, operate for 2 hours, stop for a week.
  An irregular session pattern is harder to fingerprint than a consistent one.
```

---

### 15.3 Traffic Correlation: The Tor Timing Attack

Traffic correlation is the attack where an adversary who can observe both your entry into the Tor network and the traffic exiting toward the destination can correlate the two streams by timing patterns alone, even without breaking encryption.

**Diagram 22: End-to-End Tor Traffic Correlation Risk**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_22_End-to-End_Tor_Traffic_Correlation_Risk.png" alt="End-to-End Tor Traffic Correlation Risk" width="850"/>

</td></tr></table>
</div>

**Realistic threat assessment:** Traffic correlation at scale requires an adversary who controls or can monitor both the entry and exit points simultaneously. For most threat models, this is a nation-state-level capability. It is not a realistic threat for standard security research against corporate targets.

**For high-sensitivity operations against nation-state-adjacent targets:**
- Tor onion services (no exit node, see Section 8.7)
- Long-lived Tor circuits with no correlation anchor (route changes break the correlation)
- Higher-latency Tor configurations (Tor's low-latency design is a tradeoff; latency adds noise)

---

### 15.4 Document and File Timestamp Leakage

File creation timestamps, modification timestamps, and access timestamps can reveal your operational timezone and working hours.

```bash
# Check timestamps on a file you are about to share
stat document.txt
# Shows: Access, Modify, Change timestamps with full timezone information

# Set all research OS timestamps to UTC (see Section 13.5)
# This ensures file timestamps show UTC, not your local timezone

# Remove embedded metadata from files before sharing (mat2; supports PDF/DOCX/JPEG/PNG/audio, not plain .txt):
sudo apt install -y mat2
mat2 --show document.pdf     # Show what metadata is present before stripping
mat2 document.pdf            # Creates document.cleaned.pdf with metadata stripped
mat2 --inplace document.pdf  # Modifies in place (also note: filesystem timestamps via stat are separate)

# Verify after stripping:
mat2 --show document.cleaned.pdf
# Should report no harmful metadata found
```

---

<a id="16-metadata-the-silent-killer"></a>
## 16. METADATA: THE SILENT KILLER

> Metadata is data about data. A document contains its text (data) and also: who created it, when, with what software, on what machine (metadata). Images contain their pixels and also: GPS coordinates, camera model, camera serial number, timestamp. Every file format has metadata. Most people never look at it. Investigators always do.

---

### 16.1 File Metadata Categories

**Diagram 23: Operational File & Network Metadata Categories**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_23_Operational_File_&_Network_Metadata_Categories.png" alt="Operational File & Network Metadata Categories" width="980"/>

</td></tr></table>
</div>

---

### 16.2 Reading Metadata: exiftool

```bash
# Install exiftool
sudo apt install -y libimage-exiftool-perl

# Read all metadata from a file
exiftool document.pdf
exiftool photo.jpg
exiftool audio.mp3

# Read only GPS coordinates from an image
exiftool -gps:all photo.jpg

# Read metadata from an email (save email as .eml first)
exiftool email.eml

# Read metadata from all files in a directory
exiftool directory/

# Write a metadata report to a file
exiftool -csv *.jpg > metadata_report.csv

# Real scenario: check what is embedded in a file before you share it
exiftool suspicious_document.docx
# Look for: Author, Creator, Producer, Software, GPS*, Latitude, Longitude
```

---

### 16.3 Stripping Metadata: mat2 (Metadata Anonymisation Toolkit 2) and Dangerzone

```bash
# Install mat2
sudo apt install -y mat2
# Or via pipx: pipx install mat2

# Check what metadata is present in a file (note: --show / -s inspects files; --list lists formats)
mat2 --show document.pdf
mat2 --show photo.jpg

# Strip all metadata from a single file
# Creates a cleaned copy with ".cleaned" before the extension
mat2 document.pdf
# Output: document.cleaned.pdf (verify and share ONLY the cleaned copy)

# Strip metadata in place (modifies the original)
mat2 --inplace document.pdf

# Strip metadata from multiple files
mat2 *.pdf
mat2 *.jpg *.png *.docx

# List supported formats or verify installed external dependencies (exiftool, ffmpeg, poppler):
mat2 --list
mat2 --check-dependencies

# Always inspect after stripping:
mat2 --show document.cleaned.pdf
# Should return: No metadata found in document.cleaned.pdf
```

**Dangerzone (For Untrusted Incoming Documents):** `mat2` strips known metadata fields from *outbound* files you trust. For *inbound* untrusted PDFs or Office documents (which may contain malicious macros, tracking pixels, or PDF exploits), convert them with **Dangerzone** (https://dangerzone.rocks), which renders each page inside a networkless container to raw pixels and rebuilds a safe, clean PDF.

---

### 16.4 Email Header Analysis and Originating IP

Every email contains headers that trace its path. A single improperly sent email can reveal your real IP address.

```bash
# Read the full headers of an email:
# In Gmail: open email > three dots > "Show original"
# In Outlook: File > Properties > Internet headers
# In Thunderbird: View > Headers > All

# What to look for in email headers:
# "Received: from" lines show the mail server relay chain
# The FIRST "Received: from" line (at the bottom of the header block)
# shows the originating connection (this may be YOUR IP ADDRESS)

# Example of a dangerous header:
# Received: from 198.51.100.42 (dynamic-198-51-100-42.isp.example.com)
#         by mail.example.com (Postfix) with ESMTP
#         id ABC123; Mon, 1 Jan 2025 12:00:00 +0000
# The IP 198.51.100.42 is the sending machine's IP.
# If that is your home IP, you just revealed your location.

# Safe email sending for research:
# Use Proton Mail over Tor (Proton strips originating IPs from headers)
# Use Riseup.net over Tor (strictly invite-only for new accounts)
# Never use Gmail, Outlook, Yahoo for operational email from a non-Tor connection
```

**ProtonMail IP handling:** ProtonMail does not include your originating IP in email headers when you send from their web or app interface. This makes it usable for research identity communications when accessed over Tor.

---

### 16.5 Network-Level Metadata

Even encrypted traffic generates metadata that can be analyzed:

| Metadata Type | What Is Revealed | Where It Is Recorded |
|---|---|---|
| Connection time | When you connected | ISP logs, server logs |
| Connection duration | How long you were active | ISP logs, server logs |
| Data volume | How much you transferred | ISP logs |
| Destination IP | Where you connected | ISP logs, DNS cache |
| DNS queries | What domains you looked up | DNS server, ISP |
| TLS SNI (Server Name Indication) | Domain name in HTTPS connections | ISP, network monitors (even without decrypting the traffic) |

**TLS SNI leakage:** When your browser connects to `https://sensitive-domain.com`, the domain name appears in plaintext in the TLS handshake (Server Name Indication field) even though the content is encrypted. **Encrypted Client Hello (ECH)** encrypts the SNI field when both browser (with DNS-over-HTTPS enabled to fetch HTTPS records) and server/CDN (such as Cloudflare) support it, hiding the hostname from passive ISP observers (though the destination CDN/IP and CDN edge provider still see it). Routing through **Tor** hides both destination IP and SNI from your ISP.

---

<a id="17-secure-deletion-leaving-nothing-behind"></a>
## 17. SECURE DELETION: LEAVING NOTHING BEHIND

> Deleting a file does not delete it. Moving it to the Trash and emptying the Trash does not delete it. Even "permanently deleted" files remain recoverable on most storage media until the storage blocks are explicitly overwritten. This is one of the most misunderstood facts in basic security.

---

### 17.1 Why Standard Deletion Does Not Work

When you "delete" a file on most operating systems:
1. The operating system removes the file's entry from the directory listing (you can no longer see it)
2. The OS marks the storage blocks previously used by the file as "available for reuse"
3. The actual data remains on the storage device until those blocks are physically overwritten by new data

An investigator with forensic tools (Autopsy, FTK, Recuva) can scan the storage device for these unlinked but still-present blocks and recover the original files, often completely, sometimes partially.

**Diagram 24: Standard Deletion vs Overwrite vs SSD Cryptographic Erasure**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_24_Standard_Deletion_vs_Overwrite_vs_SSD_Cryptographic_Erasure.png" alt="Standard Deletion vs Overwrite vs SSD Cryptographic Erasure" width="880"/>

</td></tr></table>
</div>

---

### 17.2 HDD vs SSD: Critical Difference

The secure deletion approach differs fundamentally between HDDs and SSDs.

**HDD (Hard Disk Drive: traditional spinning disks):**

Data is written to specific, addressable sectors on standard non-CoW filesystems. Overwriting those sectors with random data reliably destroys the original content (one pass suffices per **NIST SP 800-88 Rev. 2**, finalized Sept 2025). **Filesystem caveat:** Copy-on-Write (CoW) filesystems (`Btrfs`, `ZFS`, `XFS` with reflink, or `ext4` mounted with `data=journal`) write new blocks elsewhere instead of overwriting in place, so file-level `shred` cannot guarantee erasure even on an HDD: use FDE from day one.

```bash
# Securely delete a specific file on HDD (ext4 default data=ordered)
shred -vzun 3 sensitive_file.txt
# -v: verbose (shows progress)
# -z: final pass of zeros (hides that shredding occurred)
# -u: remove the file after shredding
# -n 3: three overwrite passes (one is sufficient for modern HDDs; three for comfort)

# Securely delete an entire directory on HDD
find ./sensitive_directory/ -type f -exec shred -vzun 3 {} \;
rm -rf ./sensitive_directory/

# Fill free space with zeros (overwrites unlinked blocks that may contain old data; flush cache with sync first)
dd if=/dev/zero of=/mount/point/zeros.tmp bs=1M; sync; rm -f /mount/point/zeros.tmp

# Or use secure-delete package:
sudo apt install -y secure-delete
srm -rfvz sensitive_file.txt   # Securely remove a file
sfill /mount/point             # Fill free space to overwrite unlinked blocks
```

**SSD (Solid State Drive: the critical difference):**

SSDs use wear leveling and over-provisioning: the controller distributes writes across all storage cells to extend lifespan and reserves spare NAND blocks invisible to the OS. Overwriting a file at a logical address does not overwrite the physical cells where the old data lived.

```bash
# On SSD, file-level shredding is unreliable.
# The secure approaches for SSD:

# Option 1: Full disk encryption from day one + Cryptographic Erasure (BEST)
# If the drive is LUKS-encrypted from initial setup:
# Normal file deletion leaves unreadable ciphertext in unlinked blocks.
# To wipe the entire encrypted SSD in seconds when decommissioning:
sudo cryptsetup erase /dev/sdXN
# Destroys all LUKS keyslots; remaining ciphertext becomes mathematically unrecoverable.

# Option 2: SATA SSD ATA Secure Erase (for wiping an entire SATA drive)
# First: check security status (if output shows "frozen", suspend/wake the laptop first)
sudo hdparm -I /dev/sda | grep -iE "security|frozen|erase"

# Once "not frozen":
sudo hdparm --user-master u --security-set-pass TempPass /dev/sda
sudo hdparm --user-master u --security-erase TempPass /dev/sda
# (Use --security-erase-enhanced if supported; takes 1-60 min and wipes the ENTIRE drive.)

# Option 3: NVMe Sanitize / Format (for NVMe SSDs; verify serial first via `sudo nvme list`)
sudo apt install -y nvme-cli
# Check supported Format/Sanitize capabilities (`sanicap` > 0):
sudo nvme id-ctrl /dev/nvme0 | grep -iE "fna|sanicap"
# nvme sanitize targets the CONTROLLER node (/dev/nvme0), NOT namespace /dev/nvme0n1:
# -a 2 = Block Erase | -a 4 = Crypto Erase (wait for async completion via sanitize-log!)
sudo nvme sanitize /dev/nvme0 -a 2
sudo nvme sanitize-log /dev/nvme0
# Wait until sanitize status reports complete (0xffff / 100%) before rebooting or powering off.
# Or format namespace (--ses=1 user data erase; --ses=2 cryptographic erase):
sudo nvme format /dev/nvme0n1 --ses=2
```

**The bottom line on SSDs:** Full disk encryption from initial setup is the reliable solution. File-level secure deletion on an unencrypted SSD gives false confidence.

---

### 17.3 Secure Deletion for Different Scenarios

| Scenario | Recommended Method |
|---|---|
| Single file on HDD (non-CoW) | `shred -vzun 3 filename` |
| Directory on HDD (non-CoW) | `find dir/ -type f -exec shred -vzun 3 {} \;` |
| Free space on HDD | `sfill /mountpoint` |
| Single file on SSD (encrypted volume) | Normal deletion is adequate (ciphertext remains) |
| Single file on SSD (unencrypted) | Cannot reliably secure-delete; wipe full drive via `hdparm` / `nvme sanitize` |
| Full drive (HDD) | `shred -vzn 1 /dev/sdX` (entire block device) or `cryptsetup erase` if LUKS |
| Full drive (SSD) | `cryptsetup erase` (if LUKS), `nvme sanitize`, or ATA Secure Erase (`hdparm`) |
| Memory card / USB flash | Same wear-leveling logic as SSD; FDE from setup; physical destruction when retiring |
| Physical destruction | Drill 5+ holes through platters (HDD) or through all NAND chips on both PCB sides (SSD) |

---

### 17.4 The Gutmann Method (Historical Context)

The Gutmann method (35-pass overwrite) was developed in 1996 for obsolete encoding methods used on drives from that era. **It is not necessary for modern drives.** A single-pass overwrite suffices per **NIST SP 800-88 Rev. 2** for modern HDDs with perpendicular recording (and flash SSDs require cryptographic erasure or hardware sanitize instead). Using 35 passes wastes time without additional security benefit.

---

### 17.5 RAM and Swap

Files opened in a running system may be cached in RAM or paged to swap space on disk. After deletion, the data may remain in RAM until overwritten, or on the swap partition indefinitely.

```bash
# Disable swap entirely for research work (RAM must be large enough)
sudo swapoff -a
# Permanent: comment out the swap line in /etc/fstab

# If you need swap: encrypt it with a random per-boot key
# In /etc/crypttab:
# swap_crypt /dev/sdXY /dev/urandom swap,cipher=aes-xts-plain64,size=256

# WARNING: Do NOT rely on "echo 3 > /proc/sys/vm/drop_caches" to wipe RAM!
# drop_caches only releases clean filesystem page/dentry/inode caches; it does NOT
# zero out freed process memory, heap allocations, or encryption keys.

# Real RAM-wiping controls:
# 1. Kernel memory poisoning on free (add to GRUB_CMDLINE_LINUX_DEFAULT in /etc/default/grub):
#    init_on_alloc=1 init_on_free=1 page_poison=1
# 2. Active shutdown RAM wipe via sdmem (from secure-delete package):
#    sudo sdmem -v -l -l   (wired into ram-wipe.service systemd shutdown unit; see Section 20.1)
# 3. Tails OS: memlockd pins critical shutdown utilities in RAM while kexec boots a tiny
#    second kernel on power-off to overwrite all available RAM pages cleanly.
```

---

<a id="18-what-logs-exist-on-every-system-you-touch"></a>
## 18. WHAT LOGS EXIST ON EVERY SYSTEM YOU TOUCH

> Before you touch anything, know what gets logged. "I covered my tracks" means nothing if you did not know which tracks existed. This section is your map.

---

### 18.1 Log Layers Across an Operation

**Diagram 25: Log Layers Across an Operation (Machine to Target SIEM)**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_25_Log_Layers_Across_an_Operation_(Machine_to_Target_SIEM).png" alt="Log Layers Across an Operation (Machine to Target SIEM)" width="1800"/>

</td></tr></table>
</div>

**SIEM & Kernel eBPF Critical Note:** In enterprise environments, logs are forwarded to a centralized SIEM (Splunk, ELK, Microsoft Sentinel) in real time, and modern Linux hosts increasingly run kernel-level **eBPF security sensors** (**Falco**, **Aqua Tracee**, **Cilium Tetragon**) that trace `execve()`, `connect()`, and socket calls directly in Ring 0 before userspace log files or `cron` jobs exist. Check `sudo bpftool prog list 2>/dev/null` only during authorized audits, and assume every command executed on a monitored host leaves immediate off-box telemetry.

---

### 18.2 Your Own Machine: Log Locations and Control

```bash
# ---- BASH HISTORY ----
# Location: ~/.bash_history (per user)
# Bash writes history to the file on session exit, or when HISTFILE is flushed

# Disable history for a session (before running sensitive commands)
export HISTFILE=/dev/null
# Or start a clean subshell without history / unset in current shell:
unset HISTFILE
# Note: never write `set HISTFILE=/dev/null` (that sets positional parameter $1, not the variable)

# Clear history for the current session
history -c

# Permanently disable bash history (export so subshells/scripts detect it too):
echo "export HISTFILE=/dev/null" >> ~/.bashrc
echo "export HISTSIZE=0" >> ~/.bashrc
echo "export HISTFILESIZE=0" >> ~/.bashrc
source ~/.bashrc

# ---- SYSTEMD JOURNAL ----
# Location: /var/log/journal/ (persistent) or /run/log/journal/ (volatile)
# Contains: service starts/stops, kernel messages, login events, SSH connections

# Check journal size
journalctl --disk-usage

# View recent entries
journalctl -n 100

# Clear journal entirely (requires root)
sudo journalctl --vacuum-time=1s

# Configure journal to not persist to disk (volatile only):
# Edit /etc/systemd/journald.conf:
# Storage=volatile
# RuntimeMaxUse=64M

# ---- SSH AUTH LOG ----
# Location: /var/log/auth.log (Debian/Ubuntu with rsyslog) OR systemd journald (Ubuntu 24.04 default)
# Contains: SSH logins (successful and failed), sudo usage, su usage

# View SSH events (works whether auth.log exists or journald-only)
sudo journalctl -u ssh -n 50 2>/dev/null || sudo grep sshd /var/log/auth.log | tail -50

# Reduce SSH logging verbosity (set in /etc/ssh/sshd_config.d/99-hardening.conf):
# LogLevel QUIET  (only use when fail2ban is disabled, e.g., behind VPN/Tor/fwknop allowlist)

# ---- SYSTEM LOG ----
# Location: systemd journald (journalctl) or /var/log/syslog / /var/log/messages
# Contains: kernel events, CRON jobs, network events

# ---- CRON LOG ----
# Location: journalctl -u cron (or /var/log/syslog, search for CRON entries)
# Shows: what cron jobs ran and when

# ---- APPLICATION LOGS ----
# Browser history: varies by browser; see Section 19 for details
# Vim/nano swap files: /tmp/.file.swp; residual from open sessions
# Python pip cache: ~/.cache/pip/
# wget/curl history: not logged by default but DNS resolver caches queries
```

---

### 18.3 VPS and Remote Infrastructure Logs

```bash
# On your VPS: know what is being logged before operating from it

# View live SSH connections
who
w
last | head -20
# Note: Debian 13 Trixie replaced legacy /var/log/wtmp with `wtmpdb` (use `wtmpdb last` if `/var/log/wtmp` is absent)

# Check auth log for SSH events (Ubuntu 24.04 journald or legacy auth.log)
sudo journalctl -u ssh -f 2>/dev/null || sudo tail -f /var/log/auth.log

# Web server access log (Apache)
sudo tail -f /var/log/apache2/access.log

# Web server access log (Nginx)
sudo tail -f /var/log/nginx/access.log

# Firewall log (rsyslog /var/log/ufw.log or systemd-journald kernel log fallback)
sudo tail -f /var/log/ufw.log 2>/dev/null || sudo journalctl -k -f | grep -i ufw

# Logging verbosity (matches Section 8.4 /etc/ssh/sshd_config.d/99-hardening.conf):
# OpenSSH: LogLevel VERBOSE (needed by fail2ban) or QUIET (if VPN/Tor/fwknop-only without fail2ban)
# Apache: LogLevel warn
# Nginx: error_log /var/log/nginx/error.log warn;

# Forward logs to a local encrypted store rather than leaving them on the VPS
# If your VPS is seized, you want minimal logs on it
# Consider: logging to RAM-disk only (volatile; lost on reboot)
```

---

### 18.4 Target System Logs You Trigger

When you interact with a target system, you generate logs. Understanding what you trigger helps you evaluate detection risk.

| Action | What Gets Logged | Where |
|---|---|---|
| Web page request | IP, timestamp, URI, user agent, referrer, response code | Web server access log |
| Failed login attempt | IP, username attempted, timestamp | Auth log, application log, SIEM |
| Port scan | Source IP, ports scanned, timestamps | Firewall log, IDS (Snort/Suricata) |
| SQL injection attempt | Full query string, IP, timestamp | Web app log, WAF log |
| SSH brute force | Source IP, username, timestamps | Auth log, fail2ban, SIEM |
| File download | IP, filename, timestamp, size | Web server access log |
| Directory traversal attempt | Full URI, IP, timestamp | Web server access log, WAF |
| Successful RCE | Depends on what the shell does | Multiple logs: shell, web server, SIEM |

**User agent:** Every HTTP request your browser or tool sends includes a User-Agent header that identifies the tool version. Scanners like Nmap, Nikto, sqlmap, Gobuster, and Burp Suite all have identifiable default user agents. Modify them:

```bash
# sqlmap: use a custom user agent
sqlmap -u "http://target.com/?id=1" --user-agent="Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36"

# Gobuster: use a custom user agent
gobuster dir -u http://target.com -w wordlist.txt -a "Mozilla/5.0 (compatible; Googlebot/2.1)"

# curl: specify user agent
curl -A "Mozilla/5.0 (Windows NT 10.0; Win64; x64)" https://target.com
```

---

### 18.5 Third-Party Services That Log Your Presence

| Service | Logged Data | Retention |
|---|---|---|
| Shodan / Censys | Queries you run are logged to your account | Account lifetime |
| VirusTotal | Every file you upload is stored and accessible to paying customers | Indefinitely |
| Pastebin | IP address linked to every paste | Varies; logs available to LE |
| GitHub | IP address logged for every push and clone | At least 90 days |
| HackerOne | All reports, activity, and IPs linked to your account | Account lifetime |
| Google | All searches linked to your account or IP | Varies by product |
| Shodan API | API queries linked to your API key | Account lifetime |
| Certificate Transparency (`crt.sh`) | Every public TLS certificate (including Let's Encrypt) is logged publicly and permanently | Permanent |
| Cloud LLMs (ChatGPT, Claude, etc.) | Prompts, pasted logs, payloads, and target domains logged on provider servers | Varies by policy/retention |

**VirusTotal critical note:** Every file you upload to VirusTotal is accessible to security researchers and threat intelligence firms with paid accounts. **Never upload a tool you developed, a payload you created, or a sample that could identify your operations to VirusTotal.** For malware analysis, use an isolated local sandbox: **CAPE Sandbox** (maintained successor to legacy Cuckoo Sandbox), **FLARE-VM**, or **REMnux**.

---
<a id="19-forensic-artifacts-on-your-own-machine"></a>
## 19. FORENSIC ARTIFACTS ON YOUR OWN MACHINE

> *Directly addresses the Schulte case (Section 2.5) and the most common gap in self-taught OPSEC: people secure their operations against remote discovery but leave their own machine as a fully documented evidence archive.*

The Joshua Schulte case demonstrated this more clearly than any other: the most damaging evidence was not found on the CIA's systems. It was found on his own laptop. Files he believed he had deleted. Browser history he believed he had cleared. Chat logs he believed were gone. Metadata in documents he did not know was there. All of it was recovered and used against him.

Your machine is a forensic artifact by default. Every action leaves a trace. Some traces are obvious. Many are invisible to normal operation but fully visible to forensic tools.

This section maps every significant artifact category on a research Linux machine, where it lives, and how to control it.

---

### 19.1 The Forensic Artifact Map

**Diagram 26: Local Workstation Post-Seizure Forensic Artifact Map**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_26_Local_Workstation_Post-Seizure_Forensic_Artifact_Map.png" alt="Local Workstation Post-Seizure Forensic Artifact Map" width="1400"/>

</td></tr></table>
</div>

---

### 19.2 Shell History: The Most Obvious Artifact

```bash
# Default location: ~/.bash_history (bash) or ~/.zsh_history (zsh)
# Written on session exit

# SEE WHAT IS IN YOURS RIGHT NOW:
cat ~/.bash_history | head -100

# DURING SENSITIVE SESSIONS: disable history before you start
export HISTFILE=/dev/null
export LESSHISTFILE=-
export SQLITE_HISTORY=/dev/null

# For ALL sessions: add to ~/.bashrc (use 'export' so subshells detect it)
echo 'export HISTFILE=/dev/null' >> ~/.bashrc
echo 'export HISTSIZE=0' >> ~/.bashrc
echo 'export HISTFILESIZE=0' >> ~/.bashrc
echo 'export LESSHISTFILE=-' >> ~/.bashrc
echo 'export SQLITE_HISTORY=/dev/null' >> ~/.bashrc

# Wipe existing history NOW (close any other open terminal sessions first)
history -c
rm -f ~/.bash_history ~/.lesshst ~/.sqlite_history

# For zsh or fish:
echo 'export HISTFILE=/dev/null' >> ~/.zshrc
rm -f ~/.zsh_history ~/.zhistory ~/.local/share/fish/fish_history

# Verify it is working:
echo "test_command_to_find_later"
# Start a new terminal session
cat ~/.bash_history 2>/dev/null | grep test_command_to_find_later
# Should return nothing (file should not exist or be empty)
```

---

### 19.3 Editor Swap Files, Backups, and History Artifacts

```bash
# Vim creates swap files for every open document AND records file paths/searches in ~/.viminfo!
# If you open /home/user/notes.txt in Vim, it creates /home/user/.notes.txt.swp
# and logs the path + search patterns inside ~/.viminfo (Neovim uses ~/.local/state/nvim/shada/).

# Find swap files in user and temp directories (preview BEFORE deleting):
find /home /tmp /var/tmp \( -name "*.swp" -o -name ".*.swp" \) 2>/dev/null

# Delete reviewed stale swap files:
find /home /tmp /var/tmp \( -name "*.swp" -o -name ".*.swp" \) -delete 2>/dev/null

# Configure Vim to disable swap files, backups, AND ~/.viminfo (add to ~/.vimrc):
cat >> ~/.vimrc << 'EOF'
set noswapfile
set nobackup
set nowritebackup
set viminfo=""
EOF
rm -f ~/.viminfo
# Disable Neovim persistent shada history before deleting existing files (or nvim recreates it on next run)
mkdir -p ~/.config/nvim
echo 'set shada=""' >> ~/.config/nvim/init.vim
rm -rf ~/.local/state/nvim/shada/*

# Nano creates backup files with tilde (filename~):
# Disable nano backups (add to ~/.nanorc):
echo "set nobackups" >> ~/.nanorc

# Find nano backup files in user/temp directories:
find /home /tmp /var/tmp -name "*~" -type f 2>/dev/null
```

---

### 19.4 Browser Forensic Artifacts

**Private/Incognito mode does not make browser history unrecoverable.** Private mode prevents the browser from writing to its normal history database during the session. But:
- DNS queries were made during the session (DNS cache, possibly ISP)
- Download history for files saved to disk remains
- Browser itself was opened (systemd logs show process start)
- TLS certificates were cached
- Sites may have written to disk cache before the browser knew to suppress it

```bash
# Firefox: history, cache, cookies, autofill are in the profile directory
# (.deb/tarball: ~/.mozilla/firefox/ | Ubuntu 24.04 Snap: ~/snap/firefox/common/.mozilla/firefox/)
ls -la ~/.mozilla/firefox/ ~/snap/firefox/common/.mozilla/firefox/ 2>/dev/null

# Find the active profile directory (looks like: xxxxxxxx.default-release)
ls ~/.mozilla/firefox/*.default*/ ~/snap/firefox/common/.mozilla/firefox/*.default*/ 2>/dev/null

# Key artifact files within the Firefox profile:
# places.sqlite:        browsing history, bookmarks, downloads
# cookies.sqlite:       cookies from all sessions
# formhistory.sqlite:   form autofill data
# key4.db:              stored passwords
# sessionstore.jsonlz4: open tabs and their content
# cache2/:              disk cache (page content)
# thumbnails/:          thumbnail images of visited sites

# Find the active profile directory (.default-release, .default-esr, etc.)
PROFILE_DIR=$(ls -d ~/.mozilla/firefox/*.default* ~/snap/firefox/common/.mozilla/firefox/*.default* 2>/dev/null | head -1)
if [ -n "$PROFILE_DIR" ] && [ -f "$PROFILE_DIR/places.sqlite" ]; then
  sqlite3 "$PROFILE_DIR/places.sqlite" \
    "SELECT datetime(last_visit_date/1000000,'unixepoch'), url, title FROM moz_places WHERE last_visit_date IS NOT NULL ORDER BY last_visit_date DESC LIMIT 50;"
fi

# Chromium/Chrome equivalents in:
# ~/.config/chromium/Default/ or ~/.config/google-chrome/Default/
# Key files: History (plaintext SQLite), Cookies & Login Data (OS keyring encrypted on desktop)

# Securely wipe browser history:
# Option 1: Delete the entire profile and recreate it fresh
rm -rf ~/.mozilla/firefox/*.default*/ ~/snap/firefox/common/.mozilla/firefox/*.default*/ 2>/dev/null

# Option 2: Use BleachBit (note: on SSDs without FDE, BleachBit file wiping has wear-leveling limits)
sudo apt install -y bleachbit
bleachbit --list | grep firefox
bleachbit --clean firefox.history firefox.cookies firefox.cache firefox.passwords

# For operational use: run Tor Browser which clears state on exit by default
# For research identity Firefox: configure to clear all on close (Section 10.5 user.js)
```

---

### 19.5 Recently Accessed Files (GNOME / KDE Recent Files)

Both GNOME and KDE maintain a list of recently accessed files that appears in file managers, the "Open Recent" menu of applications, and elsewhere. This list persists and is fully readable by forensic tools.

```bash
# Recent files list (GNOME):
# Location: ~/.local/share/recently-used.xbel
# Format: XML; lists every recently opened file with full path and timestamp

# View recent files:
cat ~/.local/share/recently-used.xbel

# Clear recent files:
rm ~/.local/share/recently-used.xbel
# Or truncate it:
> ~/.local/share/recently-used.xbel

# Prevent GNOME from recording recent files:
gsettings set org.gnome.privacy remember-recent-files false

# Check if the setting took effect:
gsettings get org.gnome.privacy remember-recent-files
# Should return: false

# KDE recent files: ~/.local/share/RecentDocuments/
rm ~/.local/share/RecentDocuments/*.desktop

# Recent applications in GNOME (what you launched and when):
# ~/.local/share/applications/
# and in gnome-shell's runtime data

# Thumbnail cache (contains small images of every image, video, and PDF you've viewed):
# Location: ~/.cache/thumbnails/
# Thumbnails persist after the original file is deleted
ls ~/.cache/thumbnails/

# Clear thumbnail cache:
rm -rf ~/.cache/thumbnails/*
```

---

### 19.6 SSH Known Hosts and Config Artifacts

```bash
# ~/.ssh/known_hosts:
# Contains the public key fingerprint of every server you have ever SSH'd to.
# This is a log of every server you have connected to (by IP or hostname).
cat ~/.ssh/known_hosts

# Remove specific entries (if you need to remove a target IP from your known hosts):
ssh-keygen -R "TARGET_IP_OR_HOSTNAME"

# Or edit manually:
nano ~/.ssh/known_hosts
# Delete the line containing the IP/hostname you need to remove

# ~/.ssh/config:
# May contain server aliases, usernames, and port numbers documenting your infrastructure
cat ~/.ssh/config

# Remove after operations are complete:
# Or better: keep known_hosts on an encrypted volume that gets wiped

# SSH auth logs on YOUR machine (if you run an SSH server yourself):
sudo journalctl -u ssh -n 50 2>/dev/null || sudo grep sshd /var/log/auth.log
```

---

### 19.7 Git Configuration and Commit History Leakage

```bash
# ~/.gitconfig:
# Contains your name and email as set for git commits
# Even if you never pushed this repo, this file identifies you
cat ~/.gitconfig

# What a researcher's .gitconfig might show:
# [user]
#     name = Your Real Name
#     email = your.real.email@gmail.com
# This links any git commit you make (even local) to your real identity

# Set a research-identity git config per project:
# In the research project directory:
git config user.name "ResearchHandle"
git config user.email "research@proton.me"

# Or set it globally for research use (and change it for personal projects):
git config --global user.name "ResearchHandle"
git config --global user.email "research@proton.me"

# Check commit history for leaked metadata:
git log --all --format="%an %ae %ad %cn %ce %cd" | head -20

# If you committed from your personal identity locally (BEFORE pushing):
# Use git-filter-repo (official replacement for deprecated git filter-branch)
sudo apt install -y git-filter-repo || pipx install git-filter-repo

cat > /tmp/mailmap.txt << 'EOF'
ResearchHandle <research@proton.me> <your.real.email@gmail.com>
EOF
git filter-repo --mailmap /tmp/mailmap.txt --force
rm -f /tmp/mailmap.txt

# WARNING: If you ALREADY pushed personal commits to GitHub/GitLab, rewriting and
# force-pushing does NOT guarantee erasure: public clones, forks, Archive.org,
# and cached commit URLs can retain the original commits. Delete and recreate the repo
# under a clean identity if the leak was public.
```

---

### 19.8 Python and Package Manager Artifacts

```bash
# pip / pipx caches downloaded packages:
# Location: ~/.cache/pip/ (and ~/.local/share/pipx/venvs/)
# Contains: every package you installed, with timestamps
ls ~/.cache/pip/ 2>/dev/null

# Clear pip cache:
pip cache purge 2>/dev/null || rm -rf ~/.cache/pip/

# Python history (CPython / IPython / Jupyter):
# ~/.python_history
cat ~/.python_history 2>/dev/null
rm -f ~/.python_history

# Package installation log (apt/dpkg: shows what tools you installed):
cat /var/log/dpkg.log | grep "install" | head -30
cat /var/log/apt/history.log
cat /var/log/apt/term.log

# Truncate apt/dpkg logs if required (keeps permissions intact):
sudo truncate -s 0 /var/log/dpkg.log /var/log/apt/history.log /var/log/apt/term.log
# Note: future installs will re-populate these files
```

---

### 19.9 Udev and Mounted Device History

```bash
# The OS logs every USB device you plugged in:
# Kernel log shows device identifiers when plugged in
sudo dmesg | grep -iE "usb|ttyUSB|sdb|sdc"

# Systemd-udev logs USB device events persistently:
sudo journalctl | grep "usb"

# /etc/udev/rules.d/ may contain device-specific rules that document past devices

# Block device history: mount.log or systemd journal
sudo journalctl | grep -E "mounted|umounted"

# This creates a log of every USB drive, external HDD, and other device you connected
# For research: use dedicated research USB drives; do not mix personal drives

# For Tails: this is not a problem (amnesic; all device history wiped on shutdown)
```

---

### 19.10 Print Job History (CUPS)

```bash
# CUPS (Common Unix Printing System) logs every print job:
# Location: /var/log/cups/access_log
sudo cat /var/log/cups/access_log 2>/dev/null

# Contains: timestamp, job ID, document name, pages printed
# The document name often includes the filename of what you printed

# Disable CUPS print job logging:
sudo cupsctl --no-debug-logging
# Or edit /etc/cups/cupsd.conf:
# AccessLogLevel none
# LogLevel warn

# Clear existing CUPS logs:
sudo truncate -s 0 /var/log/cups/access_log /var/log/cups/error_log 2>/dev/null

# Disable CUPS entirely (both service AND socket activation so port 631 cannot restart it):
sudo systemctl disable --now cups.service cups.socket
```

---

### 19.11 The Pre-Operation Artifact Checklist

Run before any sensitive session on a machine that will be used long-term.

```bash
#!/bin/bash
# Run at the start of each research session as a reminder
# pre_session_check.sh

echo "=== PRE-SESSION ARTIFACT CHECK ==="
echo ""
echo "[1] Shell history disabled?"
if [ "${HISTFILE:-}" = "/dev/null" ]; then
    echo "    OK: HISTFILE=/dev/null active in current shell"
elif grep -Eq '^\s*(export\s+)?HISTFILE=/dev/null\b' ~/.bashrc ~/.zshrc 2>/dev/null; then
    echo "    WARNING: configured in rc file but NOT active in current shell (run: export HISTFILE=/dev/null)"
else
    echo "    WARNING: Shell history appears active (disable it)"
fi
echo ""
echo "[2] Swap disabled?"
if [ -n "$(swapon --show 2>/dev/null)" ]; then
    echo "    WARNING: Swap is active (verify encrypted swap or run sudo swapoff -a)"
else
    echo "    OK: No swap active"
fi
echo ""
echo "[3] Vim/nano swap or backup files present in user/temp dirs?"
find /home /tmp /var/tmp \( -name "*.swp" -o -name ".*.swp" -o -name "*~" \) 2>/dev/null | head -10
echo ""
echo "[4] Vim/less/sqlite history files present?"
FOUND_HIST=0
for hf in ~/.viminfo ~/.lesshst ~/.sqlite_history; do
    if [ -e "$hf" ]; then ls -la "$hf"; FOUND_HIST=1; fi
done
[ "$FOUND_HIST" -eq 0 ] && echo "    OK: None found"
echo ""
echo "[5] Recently accessed files list:"
cat ~/.local/share/recently-used.xbel 2>/dev/null | grep "href" | head -10
echo ""
echo "[6] Thumbnails cache size:"
du -sh ~/.cache/thumbnails/ 2>/dev/null || echo "    OK: No thumbnails cache"
echo ""
echo "[7] Git config identity:"
echo "    name:  $(git config --global --get user.name 2>/dev/null || echo 'Not set')"
echo "    email: $(git config --global --get user.email 2>/dev/null || echo 'Not set')"
echo ""
echo "[8] pip cache size:"
du -sh ~/.cache/pip/ 2>/dev/null || echo "    OK: No pip cache"
echo ""
echo "=== END CHECK ==="
```

```bash
chmod +x pre_session_check.sh
./pre_session_check.sh
```

---

<a id="20-cold-boot-and-evil-maid-concrete-mitigations"></a>
## 20. COLD BOOT AND EVIL MAID: CONCRETE MITIGATIONS

> *Expanded reference covering hardware RAM encryption, TPM2+PIN measured boot, IOMMU strict DMA protection, and emergency RAM-wipe / `luksSuspend` controls.*

---

### 20.1 Cold Boot Attack: Complete Explanation and Mitigations

**The attack:**

DRAM (Dynamic RAM) chips retain their content for a period after power loss due to residual electrical charge. At room temperature, this retention is typically seconds to minutes. At low temperatures (cold spray applied to the RAM chips), retention can extend to minutes to hours. An adversary who seizes your powered-on or recently-powered-off machine can read the RAM content and extract:
- The LUKS/FDE encryption key (which lives in RAM while the disk is decrypted)
- Your GPG private key (if loaded)
- Open documents and in-memory data
- Network credentials from active sessions
- Browser session data

**Diagram 27: Cold Boot DRAM Attack & Hardware/Shutdown Defenses**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_27_Cold_Boot_DRAM_Attack_&_Hardware-Shutdown_Defenses.png" alt="Cold Boot DRAM Attack & Hardware/Shutdown Defenses" width="1000"/>

</td></tr></table>
</div>

**Diagram 28: Cold Boot DRAM Master-Key Residency & Shutdown State Transitions:**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_28_Cold_Boot_DRAM_Master-Key_Residency_&_Shutdown_State_Transitions.png" alt="Cold Boot DRAM Master-Key Residency & Shutdown State Transitions" width="900"/>

</td></tr></table>
</div>

**Concrete mitigations, in order of effectiveness:**

**Mitigation 1: Hardware Memory Encryption (AMD SME/TSME & Intel TME)**

AMD processors from Zen+ (2018) onwards include Secure Memory Encryption (SME / Transparent SME), and modern Intel vPro/Core/Xeon platforms (11th Gen+ select SKUs) offer Total Memory Encryption (TME / TME-MK). When enabled in UEFI/kernel, DRAM contents are encrypted with a boot-time ephemeral CPU key. Even if an adversary extracts the DRAM modules and dumps them directly, the RAM contents are ciphertext.

```bash
# Check if your AMD processor supports SME/TSME (or Intel TME):
dmesg | grep -iE "SME|TSME|TME|mem_encrypt"
# Look for: "AMD Memory Encryption features: SME" or "x86/tme: enabled by BIOS"

# If AMD TSME is not forced in BIOS, enable SME at kernel boot:
# Edit /etc/default/grub:
# GRUB_CMDLINE_LINUX_DEFAULT="quiet splash mem_encrypt=on"
sudo update-grub
sudo reboot

# Verify SME / TME is active after reboot (requires sudo when kernel.dmesg_restrict=1):
sudo dmesg | grep -iE "memory encryption|sme|tme|mem_encrypt"
grep -woE "sme|tme|sev" /proc/cpuinfo | sort -u
```

Note: Consumer Intel laptops without TME enabled in BIOS lack hardware RAM encryption; check your specific CPU/UEFI settings.

**Mitigation 2: TPM-Bound FDE WITH Mandatory PIN (Never Passwordless Auto-Unlock)**

> **CRITICAL SECURITY WARNING:** Never enroll a TPM2 chip into LUKS *without* `--tpm2-with-pin=yes`! Running `systemd-cryptenroll --tpm2-device=auto /dev/sdXN` alone causes the machine to automatically decrypt the disk at boot with **no password**, completely destroying FDE protection if your laptop is stolen or seized while powered off.

Binding LUKS2 to the TPM **with a PIN** and measured-boot PCRs ensures the decryption key is only released if BOTH the boot chain is unmodified AND you enter your PIN (plus, note that on discrete SPI-connected TPMs, physical SPI bus interposers can sniff unencrypted bus traffic unless salted/encrypted TPM sessions and a PIN or passphrase-only LUKS2 are used; for maximum seizure defense, pure Diceware passphrase-only LUKS2 has zero TPM hardware trust surface).

> **Ubuntu 24.04 Initramfs Compatibility Note:** `systemd-cryptenroll` TPM2 unlock requires `luks,tpm2-device=auto,tpm2-pin=yes` in `/etc/crypttab` AND `systemd-cryptsetup` in early boot (`dracut` + `tpm2-tss` or a systemd-initrd / UKI distro like Fedora or Arch). Ubuntu 24.04's default `initramfs-tools` does **not** natively parse `tpm2-device=auto`; on stock Ubuntu/Debian, switch initramfs to `dracut` (`sudo apt install -y dracut tpm2-tools`) and regenerate initramfs before relying on TPM2 unlock. Also note `--tpm2-pcrs=0+7+11` assumes a Unified Kernel Image (UKI); non-UKI GRUB systems typically bind `0+7` (or `systemd-pcrlock`), remembering that `0+7` alone does not measure `/boot` files.

```bash
# Check if your machine has a TPM:
ls /dev/tpm* /sys/class/tpm/tpm0/ 2>/dev/null

# Enroll TPM2 WITH mandatory PIN and measured boot PCRs (replace /dev/sdXN with LUKS partition):
# PCR 0: UEFI firmware | PCR 7: Secure Boot state | PCR 11: Unified Kernel Image (UKI)
# Requires tpm2-device=auto,tpm2-pin=yes in /etc/crypttab + dracut/systemd-cryptsetup initramfs
sudo systemd-cryptenroll --tpm2-device=auto --tpm2-pcrs=0+7+11 --tpm2-with-pin=yes /dev/sdXN

# View current enrollment:
sudo systemd-cryptenroll /dev/sdXN
```

**Mitigation 3: Operational Shutdown Procedure**

The simplest and most reliable cold boot mitigation: **power off completely before any risk of seizure.**

```
Procedure when seizure risk is elevated (raid suspected, leaving device in
an uncontrolled environment, traveling through border controls):

1. Save any necessary work to an encrypted container or volume
2. Close all applications
3. Perform a full system shutdown: sudo shutdown -h now
   NOT sleep (S3 state: RAM powered; key remains)
   NOT hibernate (S4 state: RAM written to disk; key persists on disk)
   NOT suspend (same as sleep)
   NOT lock screen (system running; RAM powered; key in RAM)
   FULL SHUTDOWN ONLY

4. Wait a minimum of 90 seconds after shutdown before any handover
   (at room temperature, ~90 seconds of power-off significantly reduces
   residual RAM charge; the specific timing depends on RAM type,
   age, and temperature)

5. If liquid nitrogen or cold spray is in play (nation-state scenario):
   Hardware RAM encryption (Mitigation 1) is the only reliable counter

Standard operational rule: when you step away from a research session
for more than 10 minutes, shut down cleanly; do not sleep.
```

**Mitigation 4: Active Shutdown Wipe (`ram-wipe.service`) & Emergency `luksSuspend`**

Add kernel memory clearing on allocation/free (`init_on_alloc=1 init_on_free=1 page_poison=1` in `/etc/default/grub`) plus an automated shutdown wipe (`sdmem`) and emergency key-wipe suspend (`luksSuspend`) when immediate physical seizure threatens:

```bash
# 1. Automated shutdown RAM wipe service (Debian/Ubuntu with secure-delete):
cat << 'EOF' | sudo tee /etc/systemd/system/ram-wipe.service
[Unit]
Description=Wipe free RAM with sdmem before poweroff
DefaultDependencies=no
Before=poweroff.target halt.target

[Service]
Type=oneshot
ExecStart=/usr/bin/sdmem -fllv

[Install]
WantedBy=poweroff.target halt.target
EOF
sudo systemctl enable ram-wipe.service

# 2. Emergency key eviction (clears LUKS volume master key from kernel RAM immediately;
#    unlike normal S3 sleep, disk decryption keys are purged until passphrase re-entry):
# sudo cryptsetup luksSuspend /dev/mapper/YOUR_LUKS_NAME
# (Best paired with full `sudo poweroff -f` where time permits.)
```

**Mitigation 5: RAM Module Removal (Extreme Scenarios)**

For the highest-sensitivity situations, after shutdown, remove the RAM modules from the machine and store them separately. Without RAM, the system cannot be booted and no key can be extracted. The modules themselves retain no useful data after 90 seconds at room temperature without power.

---

### 20.2 Evil Maid Attack: Complete Explanation and Mitigations

**The attack:**

An adversary with brief physical access to your powered-off device installs a malicious bootloader or hardware implant that:
- Captures your FDE passphrase as you type it on next boot
- Installs a kernel-level backdoor that activates after the FDE passphrase is entered correctly
- Logs keystrokes from that point forward

"Evil Maid" refers to the scenario where hotel room staff (or any adversary with brief physical access) has access to your device while you are away.

**Diagram 29: Evil Maid Boot Tampering Attack & Countermeasures**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_29_Evil_Maid_Boot_Tampering_Attack_&_Countermeasures.png" alt="Evil Maid Boot Tampering Attack & Countermeasures" width="850"/>

</td></tr></table>
</div>

**Concrete mitigations:**

**Mitigation 1: Physical Tamper Evidence**

```
Materials: Nail polish (dark, glittery, harder to replicate exactly) or
           commercial tamper-evident seals

Procedure:
1. Apply nail polish dots over:
   - Chassis screws (the ones that must be removed to open the case)
   - USB port edges
   - Any other seams on the case
   
2. Photograph the seals with a calibrated timestamp before leaving the device

3. On return, before powering on: compare the current state of the seals
   to the photograph under good lighting
   
4. If seals have been disturbed: DO NOT POWER ON. Treat device as compromised.
   Transfer to a clean machine via USB after forensic imaging if needed.
```

**Mitigation 2: UEFI Secure Boot + TPM PCR Measurement**

When UEFI Secure Boot is enabled and the bootloader, kernel, and initramfs are signed, any modification to them (such as installing a malicious bootloader) invalidates the signature. The TPM measures the boot chain and compares it to stored measurements (PCRs). If anything changes:
- UEFI Secure Boot halts the boot (unsigned modifications fail)
- TPM refuses to release the LUKS key (measurements do not match)

```bash
# Check UEFI Secure Boot status:
mokutil --sb-state
# Should return: SecureBoot enabled

# Enable Secure Boot in UEFI settings:
# Enter UEFI/BIOS at startup (F2, F12, Del, or ESC)
# Navigate to Security > Secure Boot > Enable

# After enabling: ensure your distribution's bootloader is signed
# Ubuntu, Fedora, Debian: bootloaders are pre-signed; Secure Boot works out of the box
# Arch Linux: requires manual signing or using a signed bootloader stub

# Check TPM PCR measurements (LUKS2 with systemd-cryptenroll + PIN + UKI/dracut systemd-initrd):
# PCR 0: UEFI firmware | PCR 7: Secure Boot state | PCR 11: UKI kernel+initrd+cmdline
# WARNING: Never bind TPM without --tpm2-with-pin=yes; configure /etc/crypttab (tpm2-device=auto,tpm2-pin=yes)
# and dracut/systemd-cryptsetup (Ubuntu 24.04 default initramfs-tools ignores tpm2-device=auto).
sudo systemd-cryptenroll --tpm2-device=auto --tpm2-pcrs=0+7+11 --tpm2-with-pin=yes /dev/sdXN
```

**Mitigation 3: BIOS/UEFI Password**

A UEFI setup password prevents an adversary from disabling Secure Boot or modifying boot order without knowing the password.

```
Set a UEFI setup password:
  Enter UEFI at startup (F2, F12, Del, or ESC during POST)
  Navigate to Security > Set Supervisor Password (or Administrator Password)
  Set a strong, unique password (separate from your FDE passphrase)
  Save and exit

This prevents: changes to Secure Boot settings, boot order modification,
modification of UEFI settings that would allow bypassing Secure Boot

This does not prevent: hardware implants installed directly on the PCB,
UEFI firmware reflashing with custom tools (sophisticated adversaries)
```

**Mitigation 4: Chassis Intrusion Detection**

Some enterprise-grade laptops and desktops include a chassis intrusion detection switch that logs when the case is opened. Check your UEFI/BIOS for a "Chassis Intrusion" or "Cover Tamper Detection" setting and enable it if present.

```bash
# Check chassis intrusion status (IPMI-equipped servers and some enterprise laptops):
sudo ipmitool sel list | grep -iE "chassis|intrusion"
# Look for: "Chassis | Chassis Intrusion | Intrusion"
```

**Mitigation 5: Detection Through Behavioral Anomalies and Offline Verification**

Never trust a potentially tampered kernel to audit its own `/boot` partition (an Evil Maid rootkit can hook file reads). Verify `/boot` and firmware from a **trusted external Live USB** (such as Tails) before unlocking your drive, then audit runtime state:

```bash
# From a TRUSTED Live USB (before entering your FDE passphrase on the suspect OS):
# Mount the unencrypted /boot partition read-only and verify hashes against your offline baseline:
sha256sum /mnt/boot/grub/grub.cfg /mnt/boot/vmlinuz-* /mnt/boot/initrd.img-*

# Once booted cleanly, audit firmware, USB HID devices, processes, and listeners:
sudo dmidecode -t bios
lsusb
sudo dmesg | grep -iE "usb|hid"
ps aux | sort -k11
sudo ss -tulpn
```

---

### 20.3 Thunderbolt, USB4, PCIe DMA, and USBGuard Mitigations

Thunderbolt 1/2/3/4, USB4, and exposed M.2/PCIe slots can grant Direct Memory Access (DMA) to hardware tools like **PCILeech**, allowing an adversary with seconds of physical access to read LUKS keys directly from RAM while the machine is powered on or sleeping. Likewise, rogue USB devices can emulate keyboards (BadUSB) even at the lock screen.

```bash
# 1. Disable Thunderbolt / external PCIe DMA in UEFI/BIOS if not required.
# 2. Enforce Kernel IOMMU with strict synchronous IOTLB flushing (iommu.strict=1 closes
#    lazy-unmap DMA windows; note: amd_iommu=on is an INVALID kernel parameter!):
#    In /etc/default/grub (GRUB_CMDLINE_LINUX_DEFAULT):
#    Intel: intel_iommu=on iommu=force iommu.strict=1
#    AMD:   amd_iommu=force_isolation iommu=force iommu.strict=1
sudo update-grub

# 3. Install USBGuard to block unrecognized USB HID/storage devices (especially when locked):
# CRITICAL: Connect your required keyboard, mouse, and dock BEFORE generating the policy,
# and inspect /etc/usbguard/rules.conf carefully before enabling so you do not lock out input!
sudo apt install -y usbguard
sudo usbguard generate-policy | sudo tee /etc/usbguard/rules.conf > /dev/null
sudo cat /etc/usbguard/rules.conf   # Verify internal hubs + keyboard/mouse are "allow"
sudo systemctl enable --now usbguard
```

---

<a id="21-when-things-go-wrong-the-burn-protocol"></a>
## 21. WHEN THINGS GO WRONG: THE BURN PROTOCOL

> *This is the section that separates operators who ran for two years from operators who ran for ten. A perfect OPSEC setup that lacks a burn protocol is a ship with no lifeboats.*

The burn protocol is the decision tree for when you believe or suspect that an operation has been compromised, your infrastructure has been identified, or you as an individual may be under investigation. Most operators think about entry. Burn protocols are about exit.

---

### 21.1 Compromise Indicators: How You Know Something Is Wrong

**Diagram 30: Compromise Indicators: Infrastructure Anomalies**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_30_Compromise_Indicators_-_Infrastructure_Anomalies.png" alt="Compromise Indicators: Infrastructure Anomalies" width="720"/>

</td></tr></table>
</div>

---

**Diagram 31: Compromise Indicators: Personal & Legal Indicators**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_31_Compromise_Indicators_-_Personal_&_Legal_Indicators.png" alt="Compromise Indicators: Personal & Legal Indicators" width="720"/>

</td></tr></table>
</div>

---

**Diagram 32: Compromise Indicators: Digital & Ecosystem Indicators**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_32_Compromise_Indicators_-_Digital_&_Ecosystem_Indicators.png" alt="Compromise Indicators: Digital & Ecosystem Indicators" width="720"/>

</td></tr></table>
</div>

---

### 21.2 The Decision Tree: Assess Before Acting

**Diagram 33: Incident Response Burn Decision Tree**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_33_Incident_Response_Burn_Decision_Tree.png" alt="Incident Response Burn Decision Tree" width="720"/>

</td></tr></table>
</div>

---

### 21.3 Low-Certainty Response: Monitor and Document

When you have a low-certainty indicator (unusual traffic, a slow VPN, a feeling something is off), the worst response is to immediately burn everything. Impulsive burning:
- Destroys evidence that could help you understand what happened
- Creates new activity that may itself be logged
- Confirms guilt to an adversary who was not yet certain

**Low-certainty procedure:**

```
1. Do not act on the suspicious infrastructure yet.

2. Establish a baseline for the anomaly:
   - What exactly is different from expected behavior?
   - What timestamp did it start?
   - Is it reproducible?
   - Is there a non-suspicious explanation?

3. Document everything now (encrypted, local only):
   - What you observed
   - When you observed it
   - Screenshots or log excerpts
   - Your current infrastructure inventory

4. Do not run new operations from compromised or potentially-compromised infrastructure
   while investigating.

5. Set a decision deadline:
   "If I cannot explain this anomaly within 48 hours, I execute partial burn."

6. Ask: has an associate's infrastructure or account been taken down?
   If yes: elevation to medium-certainty. Do not wait.
```

---

### 21.4 Partial Burn: One Asset Compromised

When a specific asset (one VPS, one domain, one identity) is confirmed or likely compromised:

```
PARTIAL BURN SEQUENCE:

Step 1: Immediately stop using the compromised asset.
        Do not disconnect, do not clean it; stop using it.
        An adversary monitoring it will see your disconnection activity.
        You learn more by watching it remain idle than by triggering their response.

Step 2: Assume adjacent assets are fingerprinted.
        If VPS-A is compromised:
        - Any domain that pointed to VPS-A is potentially linked
        - Any IP that connected to VPS-A is in their logs
        - Any identity that operated from VPS-A is known

Step 3: Evaluate each adjacent asset independently.
        For each: "Can this be linked to my real identity through the compromised asset?"
        If yes: burn it. If no: continue monitoring it for signs of compromise.

Step 4: Stand up replacement infrastructure.
        New VPS from a fresh Monero wallet (not the one used for the compromised VPS).
        New domain registered through a fresh identity.
        New communication handles.
        No infrastructure overlap with the burned assets.

Step 5: Do not reuse any of the burned infrastructure, even after the heat dies down.
        Investigators maintain logs for extended periods.
        Infrastructure that was burned once remains burned.
```

---

### 21.5 Full Burn: Certain or High-Probability Compromise

A full burn is executed when you have high confidence that you are under active investigation or that your real identity has been linked to operational activity.

**This is not a drill. Execute in order.**

```
FULL BURN SEQUENCE:

IMMEDIATE (within 30 minutes):

1. Stop all active operations. Close all sessions. Disconnect from all operational VPS.
   Log nothing to the VPS during disconnection.

2. Evaluate physical safety. If there is any reason to believe law enforcement
   is nearby or en route: this is a legal situation, not a technical one.
   Stop. Consult legal counsel before doing anything else.
   Everything below is for the scenario where you have time.

3. Power off research machine. Full shutdown. Not sleep.

SHORT-TERM (within 24 hours, if no legal process/subpoena has been served):

4. Tear down operational infrastructure (routine decommissioning, NEVER post-subpoena tampering).
   Log into each VPS through a FRESH Tor circuit (not one you have used before).
   Overwrite sensitive local keys in-app/in-memory where possible, and note that file-level
   `shred -u` on a cloud VPS is NOT reliable against SSD wear-leveling, CoW storage, or
   provider hypervisor snapshots: full provider instance destruction + key rotation is mandatory,
   then terminate the VPS instance via the provider control panel/API.
   Note: providers may still retain snapshots or hypervisor-level backups.

5. For domains: let them expire or release them. Do not update DNS.

6. Decommission research machine (only BEFORE any subpoena or known investigation;
   destroying evidence once an investigation or legal order is known is a separate crime).
   Option A: Boot from Tails USB and cryptographically erase the LUKS header:
             sudo cryptsetup erase /dev/sdXN
   Option B: On HDD: sudo shred -vzn 1 /dev/sdX
             On NVMe SSD: sudo nvme sanitize /dev/nvme0 -a 2 (controller node)
             On SATA SSD: sudo hdparm --security-erase TempPass /dev/sdX
   Option C: Physical destruction (drill through HDD platters or all NAND chips)

7. Wipe communication devices.
   GrapheneOS Duress PIN or factory reset.
   For Signal: Go to Settings > Account > Delete Account (removes server-side account state).

8. Burn the operational identity.
   Archive (encrypted) or delete old communications.
   Any accounts associated with the operational identity: delete or abandon.

9. Inform relevant associates.
   Use a FRESH communication channel they have not seen before.
   Do not use any channel associated with burned identities.
   Message: "This channel is compromised. Go dark until new contact."

LONGER-TERM:

10. Wait. Do not stand up new infrastructure immediately.
    The period immediately after a burn is when you are most likely to make mistakes.
    If law enforcement is watching: new infrastructure standing up immediately
    after the burned infrastructure went dark is a correlation they can trace.
    Wait weeks to months before establishing any new operational presence.

11. Learn from the burn.
    How was the compromise made? What was the first domino?
    Document it. Fix it in the next infrastructure build.

12. Legal consultation.
    If you believe you may face legal consequences: consult a lawyer
    who specializes in computer crime law before speaking to anyone else,
    including law enforcement. Everything you say to law enforcement
    without counsel can and will be used against you.
```

---

### 21.6 What Not to Do When Burning

```
DO NOT:
  Destroy evidence while law enforcement is watching
  (evidence destruction is often an additional charge; tampering)

DO NOT:
  Contact associates on compromised channels to warn them
  (those channels are logged; your warning is evidence of your awareness)

DO NOT:
  Stand up new infrastructure from your home IP "just to check something"
  (your home IP is likely already a documented lead)

DO NOT:
  Attempt to clean logs on a VPS that is already under law enforcement observation
  (creates tampering evidence; they may already have the logs)

DO NOT:
  Discuss the situation with friends who are not legal counsel
  (they may be interviewed; anything they know, investigators know)

DO NOT:
  Rush. Panic creates mistakes. Slow, deliberate execution of the burn
  sequence is better than fast and incomplete.
```

---

<a id="22-crew-opsec-and-cell-structure"></a>
## 22. CREW OPSEC AND CELL STRUCTURE

> *Jeremy Hammond trusted Sabu. LulzSec shared IRC channels. Scattered Spider coordinated over Discord. In every case, a single point of trust failure propagated to the entire crew. This section is the practical guide to operating with others without that failure mode.*

---

### 22.1 The Core Problem: Your Security Is Your Weakest Associate

**Diagram 34: Crew Trust Network Cascade Failure**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_34_Crew_Trust_Network_Cascade_Failure.png" alt="Crew Trust Network Cascade Failure" width="750"/>

</td></tr></table>
</div>

The security of your crew is the security of its weakest member. This is not abstract. It is the exact mechanism that produced every major group prosecution.

---

### 22.2 Vetting Associates

You cannot verify that someone is who they claim to be online. You can evaluate their demonstrated OPSEC behavior.

```
Minimum observable signals of an associate worth trusting:

1. Consistent use of encrypted communications only.
   They never send sensitive material over unencrypted channels.
   They do not slip to Telegram or Discord "just for a quick message."

2. Operational handles compartmentalized from any traceable history.
   Run Maigret on their handle. If their research handle links to a Reddit account
   with five years of personal posts: their compartmentalization is poor.

3. They understand what they are doing.
   Can they explain their own threat model? If not, their OPSEC is not principled:
   it is imitative. Imitative OPSEC fails when conditions change.

4. They have skin in the game.
   An associate who has nothing at stake is the most likely to cooperate
   with law enforcement when pressure is applied.

5. Time + observation.
   There is no shortcut to trust. Observe behavior over time.
   How do they respond under stress? Do they cut corners when tired?
   Do they use operational channels for personal messages?

Red flags:

  - Requests for more information than their role requires
  - Inconsistencies in their story about themselves
  - Sudden unexplained income or resources
  - Behavior changes: suddenly cooperative to an unusual degree
  - They were recently arrested or in legal trouble (possible informant)
  - They push for operations to proceed when you think OPSEC is insufficient
  - They ask operational questions that would only matter if they were documenting for someone else
```

---

### 22.3 Cell Structure: Need-to-Know Principle

The cell structure model compartmentalizes information so that no single associate can expose the entire operation.

**Diagram 35: Compartmentalized Crew Cell Structure**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_35_Compartmentalized_Crew_Cell_Structure.png" alt="Compartmentalized Crew Cell Structure" width="850"/>

</td></tr></table>
</div>

**Need-to-know principle:** Every associate knows only what they need to know to perform their specific role. Nothing more.

```
Application in practice:

The person doing reconnaissance does not need to know
who will execute the operation with the recon data.

The person developing tools does not need to know
what targets they will be used against.

The person managing infrastructure does not need to know
what operations run on that infrastructure.

When Associate C is arrested and cooperates: they can only expose
what they know. If need-to-know was enforced: they know very little.
This limits the blast radius.

Common violations of need-to-know:
  - Sharing operation planning in a group channel (everyone now knows everything)
  - Introducing associates to each other before their collaboration is established
  - Discussing the full operation plan in early planning stages
    (the plan changes; early participants who drop out still know the old plan)
  - Sharing target details with infrastructure people who need only to set up VPS
```

---

### 22.4 Communication Protocols for Crews

```
Rule 1: One channel per relationship, not one channel for all.
  A group Signal chat that includes all associates is a single point of failure.
  Each 1:1 relationship gets its own isolated SimpleX Chat queue (zero user IDs; preferred
  for anonymity-critical crews) or an isolated 1:1 Signal thread (using usernames only).
  Information shared in a 1:1 goes only to that person.

Rule 2: No cross-contamination of identity context.
  Do not use your research identity handle in operational contexts.
  Each role gets its own communication identity.

Rule 3: Compartmentalize operation details.
  Planning happens in the smallest group that needs to know.
  Execution details go to executors only.
  Infrastructure details go to the infrastructure person only.

Rule 4: Verbal communication protocol for sensitive real-time discussion.
  For the most sensitive coordination: in-person, in a verified clean location,
  no phones present (powered off and faraday-bagged or left at home).
  This is not always practical. But for the highest-stakes decisions: it is.

Rule 5: Dead drop for data sharing.
  Instead of sending files through a shared channel (which links sender and recipient):
  upload the file to a shared encrypted storage location.
  Each party accesses it independently, from their own infrastructure.
  The file is not linked to either party's identity through a direct transmission.

  Simple dead drop implementation:
  - An encrypted file shared via OnionShare over Tor (https://onionshare.org)
  - A GPG-encrypted payload stored on a self-hosted Vaultwarden instance accessed via Tor
  - Avoid cloud-hosted password managers (Bitwarden cloud logs access IPs and timestamps)
```

---

### 22.5 When an Associate Is Arrested or Goes Dark

```
An associate's arrest or sudden unexplained absence changes your
threat model immediately. They may have been turned. Their infrastructure
and communications may now be monitored or controlled by investigators.

IMMEDIATE ACTIONS:

1. Stop all communications with them on ALL channels.
   Not just the channel they used last. All channels.
   Investigators may operate the associate's accounts for a period
   to continue mapping the network ("sting continuation").

2. Assume they have provided everything they know.
   Your handle, your communication patterns, operation details,
   any infrastructure they had visibility into.

3. Evaluate which assets they had access to or knowledge of.
   Any VPS they knew about: burn.
   Any domain they knew about: burn.
   Any identity they knew your association with: retire.

4. Notify other associates through fresh channels.
   Not through any channel the arrested associate knew about.
   Message: "Associate X is dark. Assume full compromise of shared context."
   Keep it brief. No operational details in the notification.

5. Go dark yourself for a period.
   Let the situation stabilize. Investigators may be watching for
   remaining network members to become active after a crew member is arrested.

Signs that an associate is operating as an informant (post-arrest):
  - They resume contact quickly and ask clarifying questions about current operations
  - They push for documentation or detailed discussion of past operations
  - They encourage you to continue operations despite your caution
  - They introduce new "associates" you have not vetted
  - Their OPSEC suddenly seems improved (handler support)
  - They reference operational details they should not still remember accurately
```

---
<a id="23-phase--1-milestones-checklist"></a>
## 23. PHASE -1 MILESTONES CHECKLIST

> Every item on this checklist has two states: "I read about it" and "I verified it works." Only the second state counts. Tick items only after verification.

---

### The Standard

**Read about it:** You understand what it does and why.  
**Verified it works:** You ran the test, produced the output, watched it function with your own tools.

The checklist below specifies the verification standard for each item. If a verification step is not listed, the standard is: demonstrate to yourself that the protection works by attempting to defeat it and confirming it holds.

---

### Part A: Counter-OSINT and Past Exposure (Week 1)

- [ ] Ran Maigret against every username you have ever used (`--proxy socks5://127.0.0.1:9050`) and documented the results
- [ ] Ran HaveIBeenPwned against every email address you have ever used
- [ ] Checked Archive.org for content posted under past usernames
- [ ] Audited Git commit history for any repos you contributed to; confirmed no personal email in commit history
- [ ] Checked all images you have publicly posted using exiftool; confirmed no GPS coordinates in EXIF data
- [ ] Submitted opt-out requests to minimum five major data brokers; set calendar reminder for 6-month re-audit
- [ ] Chose a research pseudonym; confirmed clean via Maigret (zero matches across 3,000+ platforms)
- [ ] Created a research identity email at ProtonMail; account created over Tor Browser; phone number not linked to real identity

---

### Part B: Communication Security (Week 1)

- [ ] Signal installed; configured with: Signal Username enabled, phone number hidden (`Nobody`), disappearing messages 1 week max, call relay on, Registration Lock PIN on
- [ ] Telegram removed from operational use; no operational communications sent via Telegram
- [ ] Modern Ed25519/Curve25519 GPG key pair created for research identity; never uploaded to public keyservers
- [ ] GPG: encrypted and decrypted a test message to verify the workflow functions
- [ ] GPG: signed and verified a test message
- [ ] SimpleX Chat installed as primary anonymity-critical secondary communication option

---

### Part C: Phone and Mobile (Week 1-2)

- [ ] GrapheneOS installed on a factory-unlocked Google Pixel (Pixel 8/9/10 recommended); web installer used; no Google account signed in
- [ ] GrapheneOS: PIN/passphrase set (not fingerprint or face); biometrics disabled
- [ ] GrapheneOS: Auto reboot set to 18 hours (or shorter)
- [ ] GrapheneOS: `Allow 2G` disabled and LTE-only mode verified in SIM settings
- [ ] GrapheneOS: USB-C port set to `Charging-only when locked` or `Off`; apps sourced via Accrescent / Obtainium (not legacy F-Droid)
- [ ] GrapheneOS: Duress PIN/password configured
- [ ] Faraday bag purchased; tested with cellular call, WiFi hotspot scan, Bluetooth scan, and post-removal log check
- [ ] Personal phone and operational phone confirmed as separate devices; separation protocol documented
- [ ] SIM or VoIP (e.g., JMP.chat over Tor) for research communications acquired without linking to real identity

---

### Part D: Network Anonymization (Week 2)

- [ ] VPN provider selected (Mullvad, IVPN, or self-hosted XMR VPS); account created with no personal information; paid with Monero or cash
- [ ] WireGuard configured; `wg-quick up wg0` tested; `curl -s https://ifconfig.me` confirms VPN server IP, not real IP
- [ ] Kill switch configured in WireGuard config (BOTH `iptables` IPv4 and `ip6tables` IPv6 rules); tested by manually disconnecting VPN and confirming IPv4 & IPv6 traffic both fail
- [ ] Tor installed; `systemctl start tor` confirmed working; `curl --socks5-hostname 127.0.0.1:9050 -s https://check.torproject.org/api/ip` returns `"IsTor":true`
- [ ] Exit IP & ASN verified via Tor (`curl --socks5-hostname 127.0.0.1:9050 -s https://ipleak.net/json/`) showing no home ISP; interactive DNS leak test passed via Tor Browser (`https://ipleak.net` / `https://dnsleaktest.com`)
- [ ] WebRTC disabled in research browser: `https://browserleaks.com/webrtc` shows no IP leak
- [ ] WebGPU disabled in research browser: `https://webgpureport.org` shows no GPU access
- [ ] Full VPN + Tor stack verified end-to-end (Section 9.7 procedure completed); `proxychains4` static Go/UDP caveats understood
- [ ] VPS accessed successfully through Tor (`ssh -o "ProxyCommand=nc -X 5 -x 127.0.0.1:9050 %h %p" -p YOUR_PORT operator@VPS`); `echo "$SSH_CONNECTION"` on VPS shows Tor exit node IP, not real IP

---

### Part E: Browser Fingerprinting (Week 2)

- [ ] `https://coveryourtracks.eff.org` visited from research browser: result documented; target is "Strong Protection" rating
- [ ] Tor Browser downloaded from `https://www.torproject.org`; GPG signature verified before running; no extensions added (NoScript is built in; do not add uBlock Origin)
- [ ] Mullvad Browser downloaded and installed as alternative for non-Tor research sessions (ships with uBlock Origin + NoScript)
- [ ] Hardened Firefox research profile created with updated `user.js` (dFPI `cookieBehavior = 5`, WebRTC/WebGPU off) if needed for compatibility
- [ ] Research browser profiles confirmed: zero crossover with personal accounts or personal browser sessions
- [ ] Browser profiles confirmed: clear on close settings active (verified by opening research profile, logging into a test account, closing and reopening: account should be gone)

---

### Part F: Cryptocurrency and Anonymous Infrastructure (Week 2-3)

- [ ] Feather Wallet downloaded; GPG signature verified; installed on research machine (Tor routing enabled)
- [ ] Monero wallet created; 16-word Polyseed (or 25-word seed) recorded on paper; paper stored offline and physically secured
- [ ] At least one subaddress created and labeled per intended payment purpose
- [ ] Monero acquired through non-KYC means (Haveno/RetoSwap v2.0.0+, Bisq 1 + eigenwallet atomic swap, or cash P2P); not from a KYC exchange
- [ ] VPS purchased with Monero; accessed only through Tor for account creation and all subsequent sessions
- [ ] Ubuntu 24.04 / 26.04 VPS hardening script (Section 8.4) executed (`99-hardening.conf` + `ssh.socket` override + UFW + Fail2ban `backend=systemd`); tested in a second terminal before closing root
- [ ] New SSH connection tested on the hardened port with key auth: `ssh -o "ProxyCommand=nc -X 5 -x 127.0.0.1:9050 %h %p" -p YOUR_PORT operator@VPS`; confirmed working
- [ ] Domain registered through Njalla with Monero; DNS pointing to VPS; confirmed resolving
- [ ] Let's Encrypt certificate issued via certbot; `certbot renew --dry-run` succeeds; `certbot.timer` active
- [ ] Redirector (Apache or Nginx) configured over encrypted WireGuard/HTTPS backend and tested; non-C2 traffic serves realistic `200 OK` decoy
- [ ] Warrant canary for VPS/VPN providers bookmarked; checking schedule set in calendar

---

### Part G: Identity Compartmentalization and Stylometry (Week 3)

- [ ] Three-identity model documented: personal, research, operational with defined rules for each
- [ ] Personal vs. research writing variance calibrated (sentence length, punctuation, function words, and code-formatting presets for Code Stylometry)
- [ ] Ollama installed; local model pulled; safe Python-JSON `rewrite_for_research.sh` tested offline + manually post-edited
- [ ] Research identity writing persona defined in writing and practiced in at least ten research-context messages
- [ ] `mat2` installed; tested on a document from your research environment; `mat2 --show` confirms clean output
- [ ] All files created on research machine confirmed as having no personal identity in author metadata: `exiftool sample_file.pdf`
- [ ] Research OS timezone confirmed as UTC: `timedatectl` output shows UTC
- [ ] Research git config confirmed using research identity email: `git config --global user.email` returns research email

---

### Part H: Secure Research OS (Week 3)

- [ ] Selected primary research OS (Tails 7.x, Whonix 18, Qubes 4.3) based on threat model; signatures verified, installed, and configured
- [ ] Full disk encryption enabled (LUKS2 Argon2id); FDE passphrase uses minimum 6-word Diceware; confirmed can decrypt from live system
- [ ] If LUKS1: header backed up and keyslot converted via `cryptsetup convert --type luks2` + `luksConvertKey --pbkdf argon2id` from unmounted Live USB
- [ ] MAC address randomization + IPv6 disabled/privacy confirmed (`ip link show`: MAC changes on each network reconnection)
- [ ] Screen lock set to 5 minutes or less; confirmed by observation
- [ ] Swap disabled (`swapoff -a`; removed from /etc/fstab) OR confirmed swap is on encrypted volume
- [ ] If using Whonix: both Gateway and Workstation VMs updated; snapshots taken with "Clean baseline" label
- [ ] If using Qubes: hardware compatibility check passed; separate qubes created for research, personal, and malware analysis; sys-whonix routing confirmed

---

### Part I: Physical OPSEC (Week 3-4)

- [ ] Voice assistants (Amazon Echo, Google Nest, HomePod) removed from operational workspace or confirmed absent
- [ ] Smart TV in operational workspace either removed from network or microphone disabled
- [ ] IoT devices in operational workspace evaluated and either isolated on separate VLAN or disconnected
- [ ] Print protocol documented (accounting for Machine Identification Code yellow microdots on color lasers and CUPS/network printer logging; never print operational material on personal or shared printers)
- [ ] Workspace selection criteria reviewed; current operational workspace evaluated against criteria from Section 14.2
- [ ] Device power-off procedure memorized and tested: full shutdown, wait 90 seconds (not sleep, not hibernate)
- [ ] Tamper evidence method selected (nail polish or commercial seals); first application documented with photograph
- [ ] If applicable to travel: travel device strategy documented; border crossing procedure reviewed for relevant jurisdictions
- [ ] Physical surveillance awareness: routes to operational locations varied at least three times in the last month

---

### Part J: Timing and Pattern OPSEC (Week 4)

- [ ] Own operational session timing documented for one week; patterns identified and disrupted
- [ ] All research system clocks confirmed as UTC: `timedatectl`
- [ ] Research session start times distributed across at least four different UTC hour windows in the past two weeks
- [ ] File timestamps on research machine confirmed showing UTC (no local timezone leakage)

---

### Part K: Metadata (Week 4)

- [ ] exiftool installed; tested on own documents, images, and audio files; output reviewed
- [ ] `mat2` installed; tested on PDF, DOCX, JPEG; `mat2 --show` confirms clean output files (and Dangerzone noted for untrusted incoming files)
- [ ] GPS data confirmed absent from all images associated with research identity
- [ ] Email sending confirmed through Proton Mail or Riseup (invite-only) over Tor; originating IP confirmed stripped from headers by sending a test email to a controlled address and reviewing raw headers
- [ ] All files shared under research identity passed through mat2 before sharing (last 30 days)

---

### Part L: Secure Deletion (Week 4)

- [ ] Confirmed storage type for research machine: HDD or SSD (and filesystem non-CoW if HDD)
- [ ] If HDD: `shred` tested on a test file; verified file is not recoverable with `testdisk` or similar
- [ ] If SSD: FDE confirmed enabled from initial setup; understood why file-level shredding is unreliable on SSD (`cryptsetup erase` noted for rapid decommission)
- [ ] For SSD: `hdparm -I /dev/sdX | grep -iE "security|frozen"` or `nvme id-ctrl` run to verify secure erase / sanitize capability for future use
- [ ] Swap situation confirmed: either disabled or encrypted
- [ ] Browser profile configured to clear all data on close; tested and confirmed

---

### Part M: Log Awareness (Week 4)

- [ ] Shell history confirmed disabled (`export HISTFILE=/dev/null` in `.bashrc` or `.zshrc`)
- [ ] Systemd journal configured as volatile only (`Storage=volatile` in `journald.conf`) on research machine
- [ ] VirusTotal policy defined: never upload operational tools or payloads; local sandbox (CAPE Sandbox / FLARE-VM / REMnux) configured instead
- [ ] VPS SSH logging calibrated (`99-hardening.conf` + `journald` / `fail2ban` verified)
- [ ] Target log awareness: table from Section 18.4 reviewed; before each operation: specific log sources for that target identified and OPSEC calibrated accordingly

---

### Part N: Forensic Artifacts (Week 4-5)

- [ ] Vim swap files and `.viminfo` disabled (`set noswapfile`, `set viminfo=""` in `~/.vimrc`); existing swap files and `~/.viminfo` / Neovim `shada` deleted
- [ ] Nano backup files disabled (`set nobackups` in `~/.nanorc`); `LESSHISTFILE=-` and `SQLITE_HISTORY=/dev/null` configured
- [ ] GNOME recent files recording disabled (`gsettings set org.gnome.privacy remember-recent-files false`); confirmed via `gsettings get` (if using GNOME)
- [ ] Thumbnail cache cleared: `rm -rf ~/.cache/thumbnails/*`; confirmed empty
- [ ] Pre-session artifact check script from Section 19.11 saved and run at least once
- [ ] Git global config confirmed using research identity email and name (`git filter-repo` noted for local cleanup)
- [ ] pip cache cleared: `pip cache purge`; `~/.cache/pip/` confirmed empty or removed
- [ ] CUPS (print) logging disabled or CUPS removed if not needed
- [ ] SSH `known_hosts` reviewed; entries for old or test systems cleaned

---

### Part O: Cold Boot and Evil Maid (Week 4-5)

- [ ] Full power-off procedure confirmed: `sudo shutdown -h now` (not sleep, not hibernate)
- [ ] AMD/Intel processor: SME/TSME or TME availability checked (`sudo dmesg | grep -iE "memory encryption|sme|tme|mem_encrypt"`); enabled and verified if supported
- [ ] UEFI Secure Boot status checked: `mokutil --sb-state`; Secure Boot enabled if hardware supports it correctly
- [ ] UEFI setup (BIOS) password set; prevents modification of Secure Boot settings without the password
- [ ] TPM presence checked: `ls /dev/tpm*`; if TPM bound to LUKS, confirmed `--tpm2-with-pin=yes` + measured-boot PCRs (`0+7+11` UKI / `systemd-pcrlock`), NEVER passwordless auto-unlock
- [ ] Kernel IOMMU enforced (`intel_iommu=on iommu=force iommu.strict=1` / `amd_iommu=force_isolation iommu=force iommu.strict=1`) and `usbguard` policy audited before enabling
- [ ] Tamper evidence applied to chassis screws; photographed; verification procedure practiced at least once
- [ ] Shutdown procedure under stress scenario practiced: can complete in under 60 seconds from any working state

---

### Part P: Burn Protocol and Crew OPSEC (Week 5)

- [ ] Burn protocol from Section 21 read and memorized; key steps can be recalled without reference
- [ ] Infrastructure inventory maintained in an encrypted local file; current as of today
- [ ] "Go dark" signal agreed upon with any operational associates: a single pre-arranged phrase that means "burn everything, go silent"
- [ ] Legal counsel in relevant jurisdiction identified and contact information stored encrypted locally (for the scenario where you need to call someone immediately)
- [ ] If working with associates: each associate's OPSEC evaluated against Section 22.2 criteria
- [ ] Need-to-know principle applied: documented what each associate knows about your infrastructure and operations

---

### Milestone Summary

**Diagram 36: Phase -1 Five-Week Execution & Verification Gate**

<div align="center">
<table><tr><td>

<img src="../assets/diagrams/PHASE_-1/Diagram_36_Phase_-1_Five-Week_Execution_&_Verification_Gate.png" alt="Phase -1 Five-Week Execution & Verification Gate" width="1500"/>

</td></tr></table>
</div>

**Phase -1 Self-Test (run after all boxes are checked):**

```bash
#!/bin/bash
# Phase -1 Self-Test
# Run from your research machine over VPN + Tor
set -u

WARNINGS=0
warn() { echo "  WARNING: $1"; WARNINGS=$((WARNINGS + 1)); }
ok()   { echo "  OK: $1"; }

echo "=== PHASE -1 SELF-TEST ==="
echo ""

echo "[IDENTITY] Tor & Research IP check:"
TOR_JSON=$(curl --socks5-hostname 127.0.0.1:9050 -s --max-time 15 https://check.torproject.org/api/ip 2>/dev/null || true)
if echo "$TOR_JSON" | python3 -c "import sys,json; d=json.load(sys.stdin); sys.exit(0 if d.get('IsTor') is True else 1)" 2>/dev/null; then
    ok "Tor active -> $TOR_JSON"
else
    warn "Tor verification failed or timed out ($TOR_JSON)"
fi
echo ""

echo "[IDENTITY] Exit IP & ASN check via Tor (ipleak.net/json/):"
IPLEAK_JSON=$(curl --socks5-hostname 127.0.0.1:9050 -s --max-time 15 https://ipleak.net/json/ 2>/dev/null || true)
if [ -n "$IPLEAK_JSON" ]; then
    echo "$IPLEAK_JSON" | python3 -c "import sys,json; d=json.load(sys.stdin); asn=str(d.get('as_number','')).lstrip('AS'); print(f'  Exit IP: {d.get(\"ip\")} | Country: {d.get(\"country_name\")} | ISP/ASN: {d.get(\"isp_name\")} (AS{asn})')" 2>/dev/null || warn "Could not parse ipleak JSON"
else
    warn "ipleak.net exit IP endpoint unreachable (check Tor SOCKS5 127.0.0.1:9050)"
fi
echo ""

echo "[DNS] Proxychains proxy_dns & local resolver check:"
if grep -Eq '^\s*proxy_dns\b' /etc/proxychains4.conf 2>/dev/null; then
    ok "proxy_dns enabled in /etc/proxychains4.conf (also run https://ipleak.net in Tor Browser for full DNS test)"
else
    warn "proxy_dns not enabled in /etc/proxychains4.conf"
fi
echo ""

echo "[IPV6] Global IPv6 address check (should be disabled or VPN-tunneled):"
if ip -6 addr show scope global 2>/dev/null | grep -q "inet6"; then
    warn "Global IPv6 address detected; verify ip6tables kill switch or disable IPv6"
else
    ok "No global IPv6 address exposed"
fi
echo ""

echo "[SHELL HISTORY] HISTFILE & editor history settings:"
if [ "${HISTFILE:-}" = "/dev/null" ]; then
    ok "HISTFILE=/dev/null active in current shell"
elif grep -Eq '^\s*(export\s+)?HISTFILE=/dev/null\b' ~/.bashrc ~/.zshrc 2>/dev/null; then
    warn "HISTFILE=/dev/null found in shell rc but NOT active in current shell"
else
    warn "bash/zsh history appears active"
fi
[ -f ~/.viminfo ] && warn "~/.viminfo exists (set viminfo=\"\" in ~/.vimrc and remove it)" || ok "No ~/.viminfo"
[ -f ~/.lesshst ] && warn "~/.lesshst exists (export LESSHISTFILE=- and remove it)" || ok "No ~/.lesshst"
echo ""

echo "[SWAP] Active swap:"
if [ -n "$(swapon --show 2>/dev/null)" ]; then
    warn "Swap is active (verify /etc/crypttab encryption or disable with sudo swapoff -a)"
else
    ok "No swap active"
fi
echo ""

echo "[VIM] Swap and backup files in user/temp dirs:"
SWPCOUNT=$(find /home /tmp /var/tmp \( -name "*.swp" -o -name ".*.swp" -o -name "*~" \) 2>/dev/null | wc -l)
if [ "$SWPCOUNT" -gt 0 ]; then
    warn "$SWPCOUNT swap/backup file(s) found in /home /tmp /var/tmp"
else
    ok "0 swap/backup files found"
fi
echo ""

echo "[RECENT FILES] Desktop recent-files recording:"
if command -v gsettings >/dev/null 2>&1 && [ -n "${DBUS_SESSION_BUS_ADDRESS:-}" ]; then
    RF=$(gsettings get org.gnome.privacy remember-recent-files 2>/dev/null || echo "n/a")
    if [ "$RF" = "false" ]; then
        ok "GNOME remember-recent-files is false"
    elif [ "$RF" = "n/a" ]; then
        ok "GNOME schema not present (non-GNOME desktop)"
    else
        warn "GNOME remember-recent-files is $RF (disable it)"
    fi
else
    ok "Headless / non-DBus or non-GNOME session"
fi
echo ""

echo "[TIMEZONE] System timezone:"
TZ_OUT=$(timedatectl 2>/dev/null | grep "Time zone" || date +%Z)
echo "  $TZ_OUT"
if echo "$TZ_OUT" | grep -q "UTC"; then
    ok "System timezone is UTC"
else
    warn "System timezone is not UTC"
fi
echo ""

echo "[GIT] Git identity:"
echo "  name:  $(git config --global --get user.name 2>/dev/null || echo 'Not set')"
echo "  email: $(git config --global --get user.email 2>/dev/null || echo 'Not set')"
echo ""

echo "=== SELF-TEST COMPLETE (Warnings: $WARNINGS) ==="
[ "$WARNINGS" -eq 0 ] && echo "All checks passed." || echo "Review WARNING lines before proceeding to Phase 0."
```

---

<a id="24-resources"></a>
## 24. RESOURCES

> Resources are listed in three tiers: Required, Essential, and Reference. Required items are non-negotiable for Phase -1. Essential items significantly improve your capability. Reference items are for deeper study.

---

### 24.1 Required: Complete Before Advancing to Phase 0

**Case Studies and OPSEC Fundamentals:**

- **The Grugq on OPSEC** (HITB2012KUL: *"OPSEC: Because Jail is for wuftpd"*, 2012): the foundational talk on operational security for operators: https://www.youtube.com/watch?v=9XaYdCdwiWU
- **"Breaking Monero" video series**: required before using Monero for anything operational. Covers fundamental privacy tradeoffs in Monero (note: predates ring size 16 / FCMP++, still essential for mental models): https://www.youtube.com/playlist?list=PLsSYUeVwrHBnAUre2G_LYDsdo-tD0ov-y
- **"The Art of Invisibility" by Kevin Mitnick** (2017): beginner-friendly coverage of real-world OPSEC failures and mindset (treat specific mobile/crypto tool references as historical 2017 context).
- **Tor Project documentation**: the official documentation for Tor Browser, standalone Tor daemon, and bridges: https://tb-manual.torproject.org/
- **EFF Surveillance Self-Defense**: covers threat modeling and tool selection for different risk levels: https://ssd.eff.org/

---

### 24.2 Essential: Significantly Expands Capability

**Tools Documentation:**

- **Maigret documentation**: full documentation for username OSINT: https://github.com/soxoj/maigret
- **Whonix documentation**: complete setup guide and security notes (Whonix 18): https://www.whonix.org/wiki/Documentation
- **Qubes OS documentation**: installation guide, template management, qube setup (Qubes 4.3): https://www.qubes-os.org/doc/
- **Tails documentation**: getting started through advanced configuration (Tails 7.x): https://tails.net/doc/
- **Feather Wallet documentation**: Monero wallet with subaddress and Tor guide: https://docs.featherwallet.org/
- **arkenfox user.js**: comprehensive Firefox hardening configuration; read the wiki to understand each setting: https://github.com/arkenfox/user.js
- **mat2**: metadata anonymisation toolkit documentation: https://0xacab.org/jvoisin/mat2
- **Dangerzone**: containerized untrusted document sanitizer: https://dangerzone.rocks
- **Accrescent & Obtainium**: secure GrapheneOS app installation and verified direct updates: https://accrescent.app | https://obtainium.imranr.dev
- **CAPE Sandbox**: active open-source malware analysis sandbox (successor to unmaintained Cuckoo Sandbox): https://github.com/kevoreilly/CAPEv2
- **git-filter-repo**: official replacement for `git filter-branch` for scrubbing local git metadata: https://github.com/newren/git-filter-repo

*(Note: Legacy stylometry tool Anonymouth from 2014 is unmaintained and excluded from active recommendations.)*

**Guides and Deep Dives:**

- **ProPublica Tips (`propublica.org/tips`)**: investigative newsroom source security guidance (replacing older `/article/how-to-leak-to-propublica` link): https://www.propublica.org/tips/
- **Micah Lee (The Intercept & Freedom of the Press Foundation)**: source protection & operational security archive (plus his book *Hacks, Leaks, and Revelations*, No Starch Press, 2023): https://theintercept.com/staff/micah-lee/
- **Michael Bazzell: *Extreme Privacy* (5th ed.) & *OSINT Techniques***: hands-on US counter-OSINT, data-broker removal, and compartmentalized device blueprints
- **Privacy Guides**: independently vetted, peer-reviewed privacy tooling recommendations: https://www.privacyguides.org
- **Bruce Schneier: *Data and Goliath* (2015)**: surveillance systems, mass data collection, and implications; background reading
- **Graham Ivan Clark (Kirk / Open / Xanthe) case study**: the 17-year-old behind the July 2020 Twitter Bitcoin compromise; technical/social-engineering capability undone by poor OPSEC; study the arrest narrative

---

### 24.3 Reference: For Deeper Study

**Academic and Technical Papers:**

- **Narayanan, A. and Shmatikov, V. (2009): "De-anonymizing Social Networks"** (IEEE S&P): foundational paper on re-identification through graph structure
- **Caliskan-Islam, A. et al. (2015): "De-anonymizing Programmers via Code Stylometry"** (USENIX Security): proves coding style and AST structure deanonymize developers and survive compilation
- **Huang, B. et al. (2024/2025): "Authorship Attribution in the Era of LLMs: Problems, Methodologies, and Challenges"** (arXiv): surveys LLM-assisted authorship attribution and AI-text detection threats

**Tools to Install and Practice With:**

- **Mullvad Browser** (Tor-hardened VPN browser): https://mullvad.net/en/browser
- **KeePassXC & VeraCrypt** (offline credential vault & encrypted containers): https://keepassxc.org | https://veracrypt.fr
- **Coreboot / Libreboot / Dasharo** (open firmware & Intel ME neutralization): https://www.coreboot.org | https://libreboot.org | https://docs.dasharo.com
- **Trezor / Coldcard & Trocador** (hardware wallets & XMR-friendly aggregator): https://trezor.io | https://coldcard.com | https://trocador.app
- **Mempool.space / KYCP.org** (BTC transaction inspection replacing retired `oxt.me`): https://mempool.space | https://kycp.org
- **OnionShare** (anonymous Tor dead-drop sharing): https://onionshare.org
- **Whonix wiki: MAC address anonymization**: https://www.whonix.org/wiki/MAC_Address
- **Ollama** (local LLM runner): https://ollama.com
- **Haveno / RetoSwap** (Monero-native P2P DEX): https://haveno.exchange | https://retoswap.com
- **Bisq** (Bitcoin P2P DEX): https://bisq.network
- **eigenwallet** (formerly UnstoppableSwap, trustless BTC/XMR atomic swaps): https://eigenwallet.org
- **CoinATMRadar** (check local ATM rules/thresholds): https://coinatmradar.com
- **Njalla** (privacy-proxy domains & VPS, accepts XMR): https://njal.la
- **FlokiNET / Alexhost / Kyun / SporeStack** (XMR-accepting VPS options): https://flokinet.is | https://alexhost.com | https://kyun.sh (formerly kyun.host) | https://sporestack.com
- **1984 Hosting** (Icelandic VPS, accepts XMR; note Nov 2026 cyberattack/service-suspension lesson): https://1984.hosting
- **Sparrow Wallet** (Bitcoin wallet for BTC-to-XMR step): https://sparrowwallet.com
- **Feather Wallet** (best current Monero desktop wallet): https://featherwallet.org
- **JMP.chat** (XMPP phone numbers accepting Monero; for VoIP SMS/call verification): https://jmp.chat
- **SimpleX Chat** (zero-ID E2E comms): https://simplex.chat
- **Briar** (Tor-routed, works offline): https://briarproject.org
- **GrapheneOS web installer**: https://grapheneos.org/install/web

**Legal Resources:**

- **EFF's Know Your Rights** (US; for developers and security researchers): https://www.eff.org/issues/know-your-rights
- **Warrant Canary FAQ** (EFF): https://www.eff.org/pages/warrant-canary-faq
- **Reporters Committee for Freedom of the Press: Journalist's Guide to Federal Law**: useful even for non-journalists; covers search, seizure, and subpoena law
- **EFF Coders' Rights Project**: https://www.eff.org/issues/coders

**OPSEC Failures to Study:**

- **United States v. Ross William Ulbricht** (Silk Road; arrested 2013, convicted 2015): full FBI criminal complaint and trial record detail the `altoid` attribution and library arrest
- **United States v. Hector Xavier Monsegur** (LulzSec/Sabu; arrested 2011, sentenced 2014): cooperation agreement and sentencing memos
- **United States v. Jeremy Hammond** (AntiSec; arrested 2012, sentenced 2013): government sentencing documents detail timing and informant attribution
- **United States v. Joshua Schulte** (CIA Vault 7; convicted 2022-2023, sentenced Feb 2024 to 40 years): publicly available filings detail forensic artifacts recovered from his personal devices; most instructive for Section 19
- **DOJ & UK NCA Scattered Spider Prosecutions** (2023-2025; e.g., US and UK indictments/convictions for MGM, Caesars, and TfL intrusions): public charging documents illustrate communications and handle failures

---

### 24.4 Tool Installation Quick Reference

```bash
# --- CORE TOOLS ---
# Install all essential tools on a fresh Debian/Ubuntu 24.04 research OS

sudo apt update && sudo apt install -y \
    tor netcat-openbsd proxychains4 torsocks curl wget git jq \
    wireguard wireguard-tools macchanger \
    libimage-exiftool-perl mat2 secure-delete \
    gnupg gpgv \
    sqlite3 \
    vim \
    ufw fail2ban \
    bleachbit \
    nvme-cli hdparm dracut tpm2-tools \
    lyrebird \
    pipx git-filter-repo usbguard keepassxc
# Note: On older Ubuntu 24.04 systems without lyrebird in apt, substitute `obfs4proxy` (obfs4 only; no WebTunnel)
# Optional GUI tools: veracrypt, onionshare (verify vendor GPG signatures)

pipx ensurepath

# Python OSINT tools (via pipx to satisfy PEP 668 on Ubuntu 24.04 / Debian 12+)
pipx install maigret
pipx install sherlock-project

# Ollama (local LLM for anti-stylometry)
curl -fsSL https://ollama.com/install.sh | sh
ollama pull mistral

# Feather Wallet
# Download from https://featherwallet.org/download/ (verify GPG signature)
# gpg --import featherwallet-release.asc
# gpg --verify feather-x.x.x-x86_64.AppImage.asc

# KVM / VirtualBox (for Whonix 18)
# Linux KVM: https://www.whonix.org/wiki/KVM
# VirtualBox: https://www.virtualbox.org/wiki/Downloads

echo "Core tools installed. Verify each with --version or --help."
```

---

### 24.5 Time Investment Guide

| Activity | Estimated Time | When |
|---|---|---|
| Counter-OSINT audit (full) | 4-8 hours | Week 1 |
| Data broker opt-out | 4-8 hours | Week 1 |
| Communication setup (Signal, GPG) | 2-3 hours | Week 1 |
| GrapheneOS installation | 1-2 hours | Week 1-2 |
| Network stack setup (VPN + Tor + verify) | 3-4 hours | Week 2 |
| Anonymous VPS and domain | 4-6 hours (Monero acquisition adds time) | Week 2-3 |
| Secure OS installation and configuration | 3-8 hours (Qubes: 8+) | Week 3 |
| Stylometry analysis and persona development | 4-6 hours | Week 3 |
| Physical OPSEC workspace setup | 2-4 hours | Week 3-4 |
| Forensic artifact cleanup and prevention | 2-3 hours | Week 4 |
| Burn protocol design and documentation | 1-2 hours | Week 5 |
| Milestones checklist completion and self-test | 2-4 hours | Week 5 |

**Total: 35-60 hours over 3-5 weeks**

This is not a weekend project. The weeks are for practice, habit formation, and verification, not just installation. A tool you installed and tested once is not OPSEC. A behavior you repeat until it is reflexive is.

---

### 24.6 When You Are Ready to Advance

You are ready to advance to Phase 0 when:

1. Every item in the milestones checklist is checked off with verified (not just read about)
2. The Phase -1 self-test script from Section 23 passes all checks without warnings
3. You have used your secure research setup daily for at least two weeks (the habits are forming, not just the tools)
4. You can explain to someone else, without notes:
   - What your threat model is and who your realistic adversary is
   - Why you chose the specific tools you chose
   - What logs your activity generates at each layer (your machine, ISP, VPN, Tor, VPS, target)
   - What you would do if you suspected compromise

5. You have the burn protocol memorized. Not written down somewhere. In your head.

If you pass these criteria: you are operationally more secure than 99% of people doing security research today. The technical skills that come in Phase 0 through Phase 4 will build on this foundation. Without this foundation: those skills are a building on sand.

---

<div align="right">

**What comes next in Phase 0:** Linux Fundamentals and Core Tooling<br/>
*The BlackHAT Roadmap | Maintained by Sagar Biswas ([@SagarBiswas-MultiHAT](https://github.com/SagarBiswas-MultiHAT))*<br/>
*Curated Ecosystem: [Awesome Cybersecurity Paths](https://github.com/SagarBiswas-MultiHAT/awesome-cybersecurity-paths) · [Penetration Testing Roadmap](https://github.com/SagarBiswas-MultiHAT/penetration-testing-roadmap) · [Awesome Cybersecurity Books](https://github.com/SagarBiswas-MultiHAT/awesome-cybersecurity-books)*<br/>
*Licensed under Creative Commons Attribution-ShareAlike 4.0 International (CC BY-SA 4.0)*

</div>

---

