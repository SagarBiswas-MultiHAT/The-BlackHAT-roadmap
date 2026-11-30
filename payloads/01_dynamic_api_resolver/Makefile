# Author: Sagar Biswas (@SagarBiswas-MultiHAT)
# Repository: https://github.com/SagarBiswas-MultiHAT/The-BlackHAT-roadmap
# SPDX-License-Identifier: MIT

CC ?= x86_64-w64-mingw32-gcc
WARN_FLAGS ?= -std=c11 -Wall -Wextra -Wstrict-prototypes -Werror
CFLAGS ?= $(WARN_FLAGS) -O2 -s
PYTHON ?= python

ifeq ($(findstring x86_64,$(CC)),x86_64)
ENTRY_SYM ?= ResolverEntry
else ifneq (,$(filter i386% i486% i586% i686%,$(notdir $(CC))))
ENTRY_SYM ?= _ResolverEntry
else ifeq ($(findstring i686,$(CC)),i686)
ENTRY_SYM ?= _ResolverEntry
else
ENTRY_SYM ?= ResolverEntry
endif

ifneq (,$(findstring gcc,$(CC)))
OBJDUMP ?= $(patsubst %gcc,%objdump,$(CC))
STRINGS ?= $(patsubst %gcc,%strings,$(CC))
else
OBJDUMP ?= objdump
STRINGS ?= strings
endif

TARGET_STD = resolver.exe
TARGET_NOCRT = resolver_nocrt.exe
TARGET_TEST = test_resolver.exe

.PHONY: all nocrt test verify inspect clean help

all: $(TARGET_STD)

$(TARGET_STD): main.c resolver.c resolver.h hashes.h
	$(CC) $(CFLAGS) -o $@ main.c resolver.c

nocrt: $(TARGET_NOCRT)

$(TARGET_NOCRT): main.c resolver.c resolver.h hashes.h
	$(CC) $(WARN_FLAGS) -O2 -s -DRESOLVER_NO_CRT -nostdlib -ffreestanding -fno-stack-protector -fno-ident -fno-unwind-tables -fno-asynchronous-unwind-tables -Wl,-e,$(ENTRY_SYM) -Wl,--subsystem,console -o $@ main.c resolver.c

test: $(TARGET_TEST)
	@echo [*] Verifying header definitions with hash_gen.py...
	$(PYTHON) hash_gen.py --verify hashes.h
	@echo [*] Executing native resolver test suite...
	@$(PYTHON) -c "import subprocess, os, sys; target = os.path.join('.', '$(TARGET_TEST)') if sys.platform != 'win32' else os.path.abspath('$(TARGET_TEST)'); sys.exit(subprocess.call([target]))"

$(TARGET_TEST): tests/test_resolver.c resolver.c resolver.h hashes.h
	$(CC) $(CFLAGS) -o $@ tests/test_resolver.c resolver.c

verify:
	$(PYTHON) hash_gen.py --verify hashes.h

inspect: $(TARGET_STD) $(TARGET_NOCRT)
	@echo [*] Inspecting static import table of $(TARGET_STD):
	-$(OBJDUMP) -p $(TARGET_STD) | grep -i "DLL Name" || true
	@echo [*] Checking for cleartext target API strings in $(TARGET_STD):
	-$(STRINGS) $(TARGET_STD) | grep -E "GetTickCount64|HeapAlloc|HeapFree|AddDllDirectory|LoadLibraryA" || echo "[+] No target strings found."
	@echo [*] Inspecting static import table of $(TARGET_NOCRT) (expecting empty):
	-$(OBJDUMP) -p $(TARGET_NOCRT) | grep -i "DLL Name" || echo "[+] Verified: zero static DLL imports in $(TARGET_NOCRT)."
	@echo [*] Checking for cleartext target API strings in $(TARGET_NOCRT):
	-$(STRINGS) $(TARGET_NOCRT) | grep -E "GetTickCount64|HeapAlloc|HeapFree|AddDllDirectory|LoadLibraryA" || echo "[+] No target strings found."

clean:
	@$(PYTHON) -c "import os, glob; [os.remove(f) for p in ['$(TARGET_STD)', '$(TARGET_NOCRT)', '$(TARGET_TEST)', '*.o'] for f in glob.glob(p)]"

help:
	@echo Available targets:
	@echo   all      - Build standard resolver demonstration (resolver.exe)
	@echo   nocrt    - Build zero-CRT standalone binary (resolver_nocrt.exe)
	@echo   test     - Build and run native test harness (test_resolver.exe)
	@echo   verify   - Verify precomputed hashes in hashes.h via hash_gen.py
	@echo   inspect  - Audit import tables and strings for indicators
	@echo   clean    - Remove compiled binaries and intermediate objects
