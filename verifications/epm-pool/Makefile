KEYSTONE_BUILD_DIR ?= $(abspath ../../.build-keystone)
SDK_DIR ?= $(KEYSTONE_BUILD_DIR)/sdk-install
RUNTIME_DIR ?= $(KEYSTONE_BUILD_DIR)/examples/hello-native
CROSS_COMPILE ?= riscv64-linux-gnu-
OUT := $(CURDIR)/build
LIBS := $(SDK_DIR)/lib/libkeystone-host.a $(SDK_DIR)/lib/libkeystone-edge.a

.PHONY: guest
guest: $(OUT)/baseline
	$(MAKE) -C ../edgecall -f guest/guest.mk OUT=$(OUT) SDK_DIR=$(abspath $(SDK_DIR)) FREE_MEM_MIB=2 $(OUT)/runner $(OUT)/eapp
	cp $(RUNTIME_DIR)/eyrie-rt $(RUNTIME_DIR)/loader.bin run.py $(OUT)/

$(OUT)/baseline: baseline.cpp $(LIBS) Makefile
	mkdir -p $(OUT)
	$(CROSS_COMPILE)g++ $(CCFLAGS) -Wall -Wextra -Werror -std=c++17 -include cstdint -I$(SDK_DIR)/include $< $(LIBS) -o $@

.PHONY: qemu-init
qemu-init: $(OUT)/init

$(OUT)/init: ../../scripts/tests/jupiter2-ftpm-ima.c qemu-guest.c Makefile
	mkdir -p $(OUT)
	$(CROSS_COMPILE)gcc $(CCFLAGS) -DEPM_GUEST -O2 -Wall -Wextra -Werror -static $(filter %.c,$^) -o $@
