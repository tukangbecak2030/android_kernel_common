RODIN_TREE := $(CURDIR)

RODIN_JOBS := $(shell nproc)

RODIN_CLANG_DIR ?= clang-r596125
RODIN_RUST_DIR ?= rust-toolchain/linux-x86/1.91.1.p5
export PATH := $(RODIN_TREE)/tools/pahole:$(RODIN_TREE)/../prebuilts/$(RODIN_RUST_DIR)/bin:$(RODIN_TREE)/../prebuilts/clang/host/linux-x86/$(RODIN_CLANG_DIR)/bin:$(PATH)
export LIBCLANG_PATH := $(RODIN_TREE)/../prebuilts/clang/host/linux-x86/$(RODIN_CLANG_DIR)/lib
export PAHOLE := $(RODIN_TREE)/tools/pahole/pahole

export KCFLAGS := -Wno-unused-command-line-argument

export ARCH := arm64
export LLVM := $(CURDIR)/../prebuilts/clang/host/linux-x86/$(RODIN_CLANG_DIR)/bin/

export KCONFIG_EXT_PREFIX := rodin-ext/
export DEVICE_MODULES_REL_DIR := kernel_device_modules
export KMOD_REL_DIR := kernel_modules
export DEVICE_MODULES_PATH := $(CURDIR)/kernel_device_modules
export DEVCIE_MODULES_INCLUDE := -I$(CURDIR)/kernel_device_modules/include
export MTK_PLATFORM := mt6899

ifeq ($(wildcard $(CURDIR)/.config),)
.PHONY: rodin-config
rodin-config:
	$(MAKE) gki_defconfig rodin.config
rodin-default: rodin-config
endif

.PHONY: rodin-default
rodin-default:
	+@if echo "$${MAKEFLAGS}" | grep -q jobserver; then \
		$(MAKE) --no-print-directory Image.lz4 modules; \
	else \
		$(MAKE) --no-print-directory -j$(RODIN_JOBS) Image.lz4 modules; \
	fi

.DEFAULT_GOAL := rodin-default

include Makefile
