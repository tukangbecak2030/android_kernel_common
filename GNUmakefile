RODIN_TREE := $(CURDIR)

RODIN_JOBS := $(shell nproc)

RODIN_TOOLCHAIN_DIR ?= $(RODIN_TREE)/../prebuilts/llvm-23.1.8-rust-1.100.1
RODIN_PAHOLE_PATH := $(if $(wildcard $(RODIN_TREE)/tools/pahole),$(RODIN_TREE)/tools/pahole:)
RODIN_TOOLCHAIN_PATH := $(if $(wildcard $(RODIN_TOOLCHAIN_DIR)/bin),$(RODIN_TOOLCHAIN_DIR)/bin:)
export PATH := $(RODIN_PAHOLE_PATH)$(RODIN_TOOLCHAIN_PATH)$(PATH)

ifneq ($(wildcard $(RODIN_TOOLCHAIN_DIR)/lib),)
LIBCLANG_PATH ?= $(RODIN_TOOLCHAIN_DIR)/lib
export LIBCLANG_PATH
else ifeq ($(origin LIBCLANG_PATH),undefined)
RODIN_CLANG_BIN := $(shell command -v clang 2>/dev/null)
ifneq ($(RODIN_CLANG_BIN),)
RODIN_CLANG_LIBDIR := $(abspath $(dir $(RODIN_CLANG_BIN))../lib)
ifneq ($(wildcard $(RODIN_CLANG_LIBDIR)/libclang*.so*),)
export LIBCLANG_PATH := $(RODIN_CLANG_LIBDIR)
endif
endif
endif

PAHOLE ?= $(RODIN_TREE)/tools/pahole/pahole
export PAHOLE

export KCFLAGS := -Wno-unused-command-line-argument

export ARCH := arm64
ifneq ($(wildcard $(RODIN_TOOLCHAIN_DIR)/bin),)
LLVM ?= $(RODIN_TOOLCHAIN_DIR)/bin/
else
LLVM ?= 1
endif
export LLVM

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
