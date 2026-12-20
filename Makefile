# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
# Synaptics SRSDK - Root Makefile (Multi-CPU Aware)
# ==============================================================================

.DEFAULT_GOAL := astrasdk

# ==============================================================================
# Platform Detection and Tool Setup
# ==============================================================================

ifeq ($(OS),Windows_NT)
    RM := rm -rf
    MKDIR := mkdir -p
    PYTHON_EXE := python.exe
    CP := cp
    DIFF := diff
else
    RM := rm -rf
    MKDIR := mkdir -p
    PYTHON_EXE := python3
    CP := cp
    DIFF := diff
endif

# ==============================================================================
# SDK Path Configuration
# ==============================================================================

ifeq ($(SRSDK_DIR),)
    SDK_PATH := $(CURDIR)
else
    SDK_PATH := $(SRSDK_DIR)
endif

BOARD :=
VALID_BOARDS := SR110_RDK SL2610_RDK SL2610_PEK SL2610_CORALBOARD

EXAMPLE_DIR ?= $(CURDIR)

CONFIGS_DIR := $(EXAMPLE_DIR)/configs/$(BOARD)/

mkfile_location := $(CURDIR)

# ==============================================================================
# Load Configuration
# ==============================================================================

-include .config

ifeq ($(strip $(BOARD)),)
    BOARD := $(shell echo $(CONFIG_BOARD) | tr -d '"\r' | tr '[:lower:]' '[:upper:]')
endif

# ==============================================================================
# Configuration Variables
# ==============================================================================

BOARD_LOWER := $(shell echo $(BOARD) | tr '[:upper:]' '[:lower:]')

CONFIGS_DIR := $(mkfile_location)/configs/$(BOARD)
BUILD_LIST := $(shell echo $(CONFIG_BUILD_LIST) | tr -d '"\r')
COMPILER_LOWER := $(shell echo $(CONFIG_COMPILER) | tr -d '"')
SINGLE_BUILD_TYPE := $(shell echo $(CONFIG_BUILD_TYPE) | tr -d '"\r')
INSTALL ?= auto

ifeq ($(COMPILER_LOWER),gcc)
    compiler := GCC
else ifeq ($(COMPILER_LOWER),ac6)
    compiler := AC6
else
    compiler := GCC
endif

ifeq ($(compiler_lower),ac6)
compiler := AC6
endif

ifeq ($(compiler_lower),llvm)
compiler := LLVM
endif

# ==============================================================================
# Script Paths
# ==============================================================================

KCONFIG_FILE := $(SDK_PATH)/kconfig
DEFCONFIG_SCRIPT := $(mkfile_location)/tools/scripts/kconfig/defconfig.py
SAVEDEFCONFIG_SCRIPT := $(mkfile_location)/tools/scripts/kconfig/savedefconfig.py
MENUCONFIG_SCRIPT := $(mkfile_location)/tools/scripts/kconfig/menuconfig.py
GENCONFIG_SCRIPT := $(mkfile_location)/tools/scripts/kconfig/genconfig.py
CPPCHECK_SCRIPT := $(mkfile_location)/tools/scripts/cppcheck.py
DEFAULT_CONFIG := $(mkfile_location)/configs/$(BOARD)/default_package_defconfig

# ==============================================================================
# Platform-Specific Path Handling
# ==============================================================================

ifeq ($(OS),Windows_NT)
    CONFIGS_DIR_NATIVE := $(shell cygpath -m "$(CONFIGS_DIR)")
    DEFCONFIG_FILES := $(notdir $(shell $(PYTHON_EXE) -c "import glob, os; path=r'$(CONFIGS_DIR_NATIVE)'; files=glob.glob(os.path.join(path, '*_defconfig')); print(' '.join(os.path.basename(f) for f in files))"))
else
    CONFIGS_DIR_NATIVE := $(CONFIGS_DIR)
    DEFCONFIG_FILES := $(notdir $(shell $(PYTHON_EXE) -c "import glob, os; print(' '.join(os.path.basename(f) for f in glob.glob(r'$(CONFIGS_DIR_NATIVE)/*_defconfig')))"))
endif

# ==============================================================================
# Build Mode Detection
# ==============================================================================

ifeq ($(BUILD_LIST),)
    IS_MULTI := no
else
    IS_MULTI := yes
endif

SINGLE_NON_INSTALL_TYPES := bootloader downloader tflite_micro
SINGLE_NON_INSTALL_PATTERNS := %_bootloader %_downloader %_tflite_micro %_bootloader_fw %_downloader_fw %_tflite_micro_fw
SINGLE_INSTALLABLE := $(if $(or $(filter $(SINGLE_NON_INSTALL_TYPES),$(SINGLE_BUILD_TYPE)),$(filter $(SINGLE_NON_INSTALL_PATTERNS),$(SINGLE_BUILD_TYPE))),0,1)
AUTO_INSTALL_SINGLE := $(SINGLE_INSTALLABLE)

ifneq ($(filter $(INSTALL),0 1 auto),$(INSTALL))
$(error Invalid INSTALL value '$(INSTALL)'. Use INSTALL=auto, INSTALL=0, or INSTALL=1)
endif

# ==============================================================================
# Phony Targets
# ==============================================================================

.PHONY: list_defconfigs help menuconfig build savedefconfig astrasdk genconfig
.PHONY: build_config default_config cpp_check clean

# ==============================================================================
# Dynamic Defconfig Targets
# ==============================================================================

%_defconfig:
	@echo "Applying defconfig: $@"
	@if [ ! -f "$(CONFIGS_DIR)/$@" ]; then \
		echo "ERROR: Defconfig '$@' not found in $(CONFIGS_DIR)"; \
		exit 1; \
	fi
	$(PYTHON_EXE) "$(DEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" "$(CONFIGS_DIR)/$@"

# ==============================================================================
# Configuration Targets
# ==============================================================================

build_config:

menuconfig:
	@echo "Running Menuconfig..."
	cd "$(mkfile_location)" && \
	SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
	$(PYTHON_EXE) "$(MENUCONFIG_SCRIPT)" "$(KCONFIG_FILE)"

genconfig: build_config
	@echo "Generating Autoconf header..."
	$(MKDIR) build
	cd "$(mkfile_location)" && \
	SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
	$(PYTHON_EXE) "$(GENCONFIG_SCRIPT)" "$(KCONFIG_FILE)" --header-path "$(mkfile_location)/build/config.h"

default_config:
	@echo "Applying default package defconfig..."
	@if [ ! -f "$(DEFAULT_CONFIG)" ]; then \
		echo "ERROR: Default config not found: $(DEFAULT_CONFIG)"; \
		exit 1; \
	fi
	SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
	$(PYTHON_EXE) "$(DEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" "$(DEFAULT_CONFIG)"

savedefconfig:
	@echo "Saving minimal defconfig from current .config..."
	@if [ -z "$(OUT)" ]; then \
		out_name=defconfig; \
	else \
		out_name=$(OUT)_defconfig; \
	fi; \
	out_path="$(CONFIGS_DIR)/$$out_name"; \
	$(PYTHON_EXE) "$(SAVEDEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" --out "$$out_path"; \
	echo "Defconfig saved to $$out_path"

# ==============================================================================
# Build Targets
# ==============================================================================

build:
	$(if $(filter yes,$(IS_MULTI)), \
		$(call multi_cpu_mode), \
		$(call single_cpu_mode))

astrasdk:
	@echo "Running astrasdk build flow (build + install where applicable)..."
	@$(MAKE) --no-print-directory build INSTALL=1

# ==============================================================================
# Single CPU Build Functions
# ==============================================================================

define single_cpu_mode
	$(if $(filter 1,$(INSTALL)), \
		$(if $(filter 1,$(SINGLE_INSTALLABLE)), \
			$(call single_cpu_install), \
			$(call single_cpu_build)), \
		$(if $(filter 0,$(INSTALL)), \
			$(call single_cpu_build), \
			$(if $(filter 1,$(AUTO_INSTALL_SINGLE)), \
				$(call single_cpu_install), \
				$(call single_cpu_build))))
endef

define single_cpu_build
	$(MAKE) genconfig
	$(eval PROJ_NAME := $(shell echo $(CONFIG_PROJECT)_$(CONFIG_BUILD_TYPE) | tr '[:upper:]' '[:lower:]'))
	$(eval B_DIR := build/$(PROJ_NAME)/$(compiler))
	@echo "Building: $(PROJ_NAME)"
	@echo "Compiler: $(compiler)"
	@echo "Build directory: $(B_DIR)"
	$(MKDIR) $(B_DIR)
	cd $(B_DIR) && cmake -G "Ninja" $(mkfile_location) \
		-DBUILD=SRSDK \
		-DCURRENT_BUILD_TYPE=$(CONFIG_BUILD_TYPE) \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cd $(B_DIR) && ninja
	@echo "Build completed: $(PROJ_NAME)"
endef

define single_cpu_install
	$(MAKE) genconfig
	$(eval PROJ_NAME := $(shell echo $(CONFIG_PROJECT)_$(CONFIG_BUILD_TYPE) | tr '[:upper:]' '[:lower:]'))
	$(eval B_DIR := build/$(PROJ_NAME)/$(compiler))
	@echo "Building and installing: $(PROJ_NAME)"
	@echo "Compiler: $(compiler)"
	@echo "Build directory: $(B_DIR)"
	$(MKDIR) $(B_DIR)
	cd $(B_DIR) && cmake -G "Ninja" $(mkfile_location) \
		-DBUILD=SRSDK \
		-DCURRENT_BUILD_TYPE=$(CONFIG_BUILD_TYPE) \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cd $(B_DIR) && ninja
	cd $(B_DIR) && cmake --install . --prefix "$(CURDIR)/install/$(BOARD)/$(CONFIG_BUILD_TYPE)"
	@echo "Build and installation completed: $(PROJ_NAME)"
	@echo "Installed to: $(CURDIR)/examples/install/$(BOARD)/$(CONFIG_BUILD_TYPE)"
endef

# ==============================================================================
# Multi-CPU Build Functions
# ==============================================================================

define multi_cpu_mode
	$(if $(filter 0,$(INSTALL)), \
		$(call multi_cpu_build), \
		$(call multi_cpu_install))
endef

define multi_cpu_build
	@for entry in $(BUILD_LIST); do \
		echo ""; \
		echo "========================================"; \
		echo "Processing: $$entry"; \
		echo "========================================"; \
		\
		DOMAIN=$${entry%%_*}; \
		MAIN_DEFCONFIG="$(CONFIGS_DIR)/$(BOARD_LOWER)_main_defconfig"; \
		\
		if echo "$$entry" | grep -q "secure"; then \
			SECURITY="secure"; \
			CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_secure_fw_defconfig"; \
			CMAKE_BUILD_TYPE="$${DOMAIN}_secure_fw"; \
			CMAKE_FLAGS=""; \
		elif echo "$$entry" | grep -q "nonsecure"; then \
			SECURITY="nonsecure"; \
			CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_nonsecure_fw_defconfig"; \
			CMAKE_BUILD_TYPE="$${DOMAIN}_nonsecure_fw"; \
			CMAKE_FLAGS=""; \
		else \
			CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${entry}_defconfig"; \
			CMAKE_BUILD_TYPE="$$entry"; \
			CMAKE_FLAGS=""; \
		fi; \
		\
		PROJ_NAME=$$(echo $(CONFIG_PROJECT)_fw | tr '[:upper:]' '[:lower:]'); \
		B_DIR="build/$$PROJ_NAME/$$entry"; \
		\
		if [ ! -f "$$CPU_DEFCONFIG" ]; then \
			echo "ERROR: Configuration file missing"; \
			echo "  Expected: $$CPU_DEFCONFIG"; \
			exit 1; \
		fi; \
		\
		echo "Merging & Applying: $$CPU_DEFCONFIG"; \
		if echo "$$entry" | grep -qE "(bootloader|downloader)"; then \
			{ grep -v "CONFIG_BOARD" "$$MAIN_DEFCONFIG"; echo ""; cat "$$CPU_DEFCONFIG"; } > $(mkfile_location)/.merged_config; \
		else \
			{ cat "$$MAIN_DEFCONFIG"; echo ""; cat "$$CPU_DEFCONFIG"; } > $(mkfile_location)/.merged_config; \
		fi; \
		\
		cd "$(mkfile_location)" && SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" $(PYTHON_EXE) "$(DEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" $(mkfile_location)/.merged_config || exit 1; \
		$(MKDIR) build && SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" $(PYTHON_EXE) "$(GENCONFIG_SCRIPT)" "$(KCONFIG_FILE)" --header-path "$(mkfile_location)/build/config.h" || exit 1; \
		$(MKDIR) $(mkfile_location)/$$B_DIR; \
		cd $(mkfile_location)/$$B_DIR && cmake -G "Ninja" $(mkfile_location) -DBUILD=SRSDK -DCURRENT_BUILD_TYPE=$$CMAKE_BUILD_TYPE -DCMAKE_EXPORT_COMPILE_COMMANDS=ON $$CMAKE_FLAGS || exit 1; \
		cd $(mkfile_location)/$$B_DIR && ninja || exit 1; \
		rm -f $(mkfile_location)/.merged_config; \
	done
endef

define multi_cpu_install
	@for entry in $(BUILD_LIST); do \
		echo ""; \
		echo "========================================"; \
		echo "Processing & Installing: $$entry"; \
		echo "========================================"; \
		\
		FULL_ENTRY="$$entry"; \
		BASE_NAME=$${FULL_ENTRY%_fw}; \
		if echo "$$BASE_NAME" | grep -qE "_(bootloader|downloader|secure|nonsecure|tflite_micro)$$"; then \
			FUNCTION=$$(echo "$$BASE_NAME" | grep -oE "(bootloader|downloader|secure|nonsecure|tflite_micro)$$"); \
			DOMAIN=$$(echo "$$BASE_NAME" | sed "s/_$${FUNCTION}$$//"); \
		else \
			DOMAIN="$$BASE_NAME"; \
			FUNCTION="fw"; \
		fi; \
		\
		MAIN_DEFCONFIG="$(CONFIGS_DIR)/$(BOARD_LOWER)_main_defconfig"; \
		\
		if [ "$$FUNCTION" = "secure" ]; then \
			SECURITY="secure"; \
			ROLE="fw"; \
			CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_secure_fw_defconfig"; \
			CMAKE_BUILD_TYPE="$${DOMAIN}_secure_fw"; \
			CMAKE_FLAGS=""; \
			B_DIR_SUFFIX="$${DOMAIN}_secure"; \
			FW_SUFFIX="_fw"; \
			NEEDS_INSTALL="yes"; \
			INSTALL_SUFFIX="$${DOMAIN}_secure_fw"; \
		else \
			SECURITY="nonsecure"; \
			ROLE="$$FUNCTION"; \
			\
			if [ "$$ROLE" = "fw" ]; then \
				FW_SUFFIX="_fw"; \
				CMAKE_BUILD_TYPE="$${DOMAIN}_fw"; \
				CMAKE_FLAGS=""; \
				CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_fw_defconfig"; \
				NEEDS_INSTALL="yes"; \
				INSTALL_SUFFIX="$${DOMAIN}_fw"; \
				B_DIR_SUFFIX="$$DOMAIN"; \
			elif [ "$$ROLE" = "nonsecure" ]; then \
				FW_SUFFIX="_fw"; \
				CMAKE_BUILD_TYPE="$${DOMAIN}_nonsecure_fw"; \
				CMAKE_FLAGS=""; \
				CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_nonsecure_fw_defconfig"; \
				NEEDS_INSTALL="yes"; \
				INSTALL_SUFFIX="$${DOMAIN}_nonsecure_fw"; \
				B_DIR_SUFFIX="$${DOMAIN}_nonsecure"; \
			elif [ "$$ROLE" = "bootloader" ]; then \
				if echo "$$FULL_ENTRY" | grep -q "_fw$$"; then \
					FW_SUFFIX="_fw"; \
					CMAKE_BUILD_TYPE="$${DOMAIN}_bootloader"; \
					CMAKE_FLAGS=""; \
					CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_bootloader_fw_defconfig"; \
					NEEDS_INSTALL="no"; \
					INSTALL_SUFFIX="$${DOMAIN}_bootloader_fw"; \
					B_DIR_SUFFIX="$${DOMAIN}_bootloader"; \
				else \
					FW_SUFFIX="_bootloader"; \
					CMAKE_BUILD_TYPE="bootloader"; \
					CMAKE_FLAGS=""; \
					CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_bootloader_defconfig"; \
					NEEDS_INSTALL="no"; \
					INSTALL_SUFFIX=""; \
					B_DIR_SUFFIX="$${DOMAIN}_bootloader"; \
				fi; \
			elif [ "$$ROLE" = "downloader" ]; then \
				if echo "$$FULL_ENTRY" | grep -q "_fw$$"; then \
					FW_SUFFIX="_fw"; \
					CMAKE_BUILD_TYPE="$${DOMAIN}_downloader_fw"; \
					CMAKE_FLAGS=""; \
					CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_downloader_fw_defconfig"; \
					NEEDS_INSTALL="no"; \
					INSTALL_SUFFIX="$${DOMAIN}_downloader_fw"; \
					B_DIR_SUFFIX="$${DOMAIN}_downloader"; \
				else \
					FW_SUFFIX="_downloader"; \
					CMAKE_BUILD_TYPE="bootloader"; \
					CMAKE_FLAGS=""; \
					CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_downloader_defconfig"; \
					NEEDS_INSTALL="no"; \
					INSTALL_SUFFIX=""; \
					B_DIR_SUFFIX="$${DOMAIN}_downloader"; \
				fi; \
			else \
				FW_SUFFIX="_$$ROLE"; \
				CMAKE_BUILD_TYPE="$$ROLE"; \
				CMAKE_FLAGS=""; \
				CPU_DEFCONFIG="$(CONFIGS_DIR)/$(CONFIG_PROJECT)_$${DOMAIN}_$${ROLE}_defconfig"; \
				NEEDS_INSTALL="no"; \
				INSTALL_SUFFIX=""; \
				B_DIR_SUFFIX="$${DOMAIN}_$$ROLE"; \
			fi; \
		fi; \
		\
		PROJ_NAME=$$(echo $(CONFIG_PROJECT)$${FW_SUFFIX} | tr '[:upper:]' '[:lower:]'); \
		B_DIR="build/$$PROJ_NAME/$$B_DIR_SUFFIX"; \
		\
		if [ ! -f "$$MAIN_DEFCONFIG" ] || [ ! -f "$$CPU_DEFCONFIG" ]; then \
			echo "ERROR: Configuration files missing for $$DOMAIN ($$ROLE)"; \
			exit 1; \
		fi; \
		\
		echo "Merging & Applying Config..."; \
		if [ "$$ROLE" = "bootloader" ] && [ ! "$$FULL_ENTRY" = *"_fw" ]; then \
			{ grep -v "CONFIG_BOARD" "$$MAIN_DEFCONFIG"; echo ""; cat "$$CPU_DEFCONFIG"; } > $(mkfile_location)/.merged_config; \
		elif [ "$$ROLE" = "downloader" ] && [ ! "$$FULL_ENTRY" = *"_fw" ]; then \
			{ grep -v "CONFIG_BOARD" "$$MAIN_DEFCONFIG"; echo ""; cat "$$CPU_DEFCONFIG"; } > $(mkfile_location)/.merged_config; \
		else \
			{ cat "$$MAIN_DEFCONFIG"; echo ""; cat "$$CPU_DEFCONFIG"; } > $(mkfile_location)/.merged_config; \
		fi; \
		\
		cd "$(mkfile_location)" && SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" $(PYTHON_EXE) "$(DEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" $(mkfile_location)/.merged_config || exit 1; \
		$(MKDIR) build && SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" $(PYTHON_EXE) "$(GENCONFIG_SCRIPT)" "$(KCONFIG_FILE)" --header-path "$(mkfile_location)/build/config.h" || exit 1; \
		\
		$(MKDIR) $(mkfile_location)/$$B_DIR; \
		cd $(mkfile_location)/$$B_DIR && cmake -G "Ninja" $(mkfile_location) -DBUILD=SRSDK -DCURRENT_BUILD_TYPE=$$CMAKE_BUILD_TYPE -DCMAKE_EXPORT_COMPILE_COMMANDS=ON $$CMAKE_FLAGS || exit 1; \
		cd $(mkfile_location)/$$B_DIR && ninja || exit 1; \
		\
		if [ "$$NEEDS_INSTALL" = "yes" ]; then \
			echo "Installing to prebuilds..."; \
			cd $(mkfile_location)/$$B_DIR && cmake --install . --prefix "$(CURDIR)/prebuilds/$(BOARD)/$(CONFIG_SOC)/$$DOMAIN" || exit 1; \
			echo "Installing to examples/install..."; \
			cd $(mkfile_location)/$$B_DIR && cmake --install . --prefix "$(CURDIR)/install/$(BOARD)/$$INSTALL_SUFFIX" || exit 1; \
		fi; \
		\
		rm -f $(mkfile_location)/.merged_config; \
		echo "Completed Install: $$FULL_ENTRY"; \
	done
endef

# ==============================================================================
# Utility Targets
# ==============================================================================

list_defconfigs:
	@echo "Available defconfigs in $(CONFIGS_DIR):"
	@if [ -z "$(DEFCONFIG_FILES)" ]; then \
		echo "  No defconfigs found"; \
	else \
		for cfg in $(DEFCONFIG_FILES); do \
			echo "  - $$cfg"; \
		done; \
	fi

cpp_check: build
	@echo "Running Cppcheck..."
	cd $(mkfile_location) && $(PYTHON_EXE) $(CPPCHECK_SCRIPT)

clean_all:
	@echo "Cleaning build artifacts..."
	cd "${mkfile_location}" && ${RM} -r build/${project}/* build/*.h
	cd "${mkfile_location}" && ${RM} -r prebuilds/${BOARD}/*

clean:
	@echo "Cleaning build artifacts..."
	cd "${mkfile_location}" && ${RM} -r build/${project}/${CONFIG_BUILD_TYPE} build/*.h

all: clean_all

# ==============================================================================
# Help Target
# ==============================================================================

help:
	@printf "\n\
\n\
USAGE:\n\
  make [target] [BOARD=<board_name>]\n\
\n\
COMMON TARGETS:\n\
  help                     Show this help message\n\
  astrasdk                 Default target: make build INSTALL=1\n\
  build                    Unified build target (INSTALL=auto|0|1)\n\
  clean                    Remove all build artifacts\n\
  list_defconfigs          List available defconfigs for current board\n\
  menuconfig               Run interactive configuration menu\n\
  genconfig                Generate autoconf header from .config\n\
  default_config           Apply default package configuration\n\
  savedefconfig            Save minimal defconfig (use OUT=name)\n\
  cpp_check                Run static analysis with Cppcheck\n\
  <defconfig_name>         Apply specific defconfig\n\
\n\
CONFIGURATION TARGETS:\n\
  build_config             Prepare build configuration\n\
\n\
VARIABLES you can pass on the command line:\n\
  BOARD=<board>            Board name\n\
\n\
Examples (apply defconfig / build):\n\
  make <bootloader/tflite_defconfig> BOARD=<BOARD> Apply the chosen defconfig (e.g. bootloader or tflite)\n\
  make astrasdk                                    Default build flow (INSTALL=1 with build-type pivots)\n\
  make build                                       Build only or build+install automatically by build type\n\
  make build INSTALL=0                             Always build only (never install)\n\
  make build INSTALL=1                             Request install flow (non-installable types still build-only)\n\
  make default_config BOARD=<BOARD>                Load default config to build SDK\n\
  make astrasdk BOARD=<BOARD>                      Run the default astrasdk flow for a board\n\
\n\
BUILD MODES:\n\
  Single-CPU Build:\n\
    Triggered when CONFIG_BUILD_LIST is empty or not defined\n\
\n\
  Multi-CPU Build:\n\
    Triggered when CONFIG_BUILD_LIST is set in .config\n\
"
