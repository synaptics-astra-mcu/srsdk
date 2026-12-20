# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

BUILD ?= EXAMPLE
USE_PREINSTALLED_SDK ?= 0
USE_CUSTOM_TOOLS ?= 0
ENABLE_BUILD_MODE_DISPATCH ?= 0

MAKEFLAGS += --no-print-directory

ifndef APP_DIR
APP_DIR := $(CURDIR)
endif

ifeq ($(strip $(SRSDK_DIR)),)
$(error SRSDK_DIR is not set. Export SRSDK_DIR=<sdk-root> before running make)
endif

ifeq ($(wildcard $(SRSDK_DIR)/tools/make/example_app.mk),)
$(error SRSDK_DIR='$(SRSDK_DIR)' does not point to the SDK root. Expected $(SRSDK_DIR)/tools/make/example_app.mk)
endif

SDK_PATH := $(SRSDK_DIR)
CONFIGS_DIR := $(APP_DIR)/configs

ifeq ($(USE_CUSTOM_TOOLS),1)
TOOLS_DIR := $(APP_DIR)/tools
else
TOOLS_DIR := $(SDK_PATH)/tools
endif

ifeq ($(OS),Windows_NT)
	RM := rm -rf
	MKDIR := cmake -E make_directory
	PYTHON_EXE := python.exe
	CP := cp
else
	RM := rm -rf
	MKDIR := mkdir -p
	PYTHON_EXE := python3
	CP := cp
endif

-include .config

project := $(shell echo $(CONFIG_PROJECT)_$(CONFIG_BUILD_TYPE) | tr -d '"')
prj_dir := "$(APP_DIR)"
ACTIVE_BUILD_TYPE := $(shell echo $(CONFIG_BUILD_TYPE) | tr -d '"')

# Strip quotes from CONFIG_COMPILER and convert to uppercase
compiler_lower := $(shell echo $(CONFIG_COMPILER) | tr -d '"')
ifeq ($(compiler_lower),gcc)
compiler := GCC
endif

ifeq ($(compiler_lower),ac6)
compiler := AC6
endif

ifeq ($(compiler_lower),llvm)
compiler := LLVM
endif

BOARD :=
ifeq ($(strip $(BOARD)),)
	BOARD := $(shell echo $(CONFIG_BOARD) | tr -d '"\r' | tr '[:lower:]' '[:upper:]')
endif

# Determine install directory based on USE_PREINSTALLED_SDK
ifeq ($(USE_PREINSTALLED_SDK),1)
	INSTALL_DIR := $(SRSDK_DIR)/install/$(BOARD)/$(ACTIVE_BUILD_TYPE)
	SDK_CMAKE_DIR := $(INSTALL_DIR)/lib/cmake/SynapticsSDK
	CMAKE_USE_PREINSTALLED := -DUSE_PREINSTALLED_SDK=1
else
	INSTALL_DIR := $(APP_DIR)/install/$(BOARD)/$(ACTIVE_BUILD_TYPE)
	SDK_CMAKE_DIR := $(INSTALL_DIR)/lib/cmake/SynapticsSDK
	CMAKE_USE_PREINSTALLED := -DUSE_PREINSTALLED_SDK=0
endif

KCONFIG_FILE := $(APP_DIR)/kconfig

DEFCONFIG_SCRIPT := $(TOOLS_DIR)/scripts/kconfig/defconfig.py
SAVEDEFCONFIG_SCRIPT := $(TOOLS_DIR)/scripts/kconfig/savedefconfig.py
MENUCONFIG_SCRIPT := $(TOOLS_DIR)/scripts/kconfig/menuconfig.py
GENCONFIG_SCRIPT := $(TOOLS_DIR)/scripts/kconfig/genconfig.py

ifeq ($(OS),Windows_NT)
	CONFIGS_DIR_NATIVE := $(shell cygpath -m "$(CONFIGS_DIR)")
	DEFCONFIG_FILES := $(notdir $(shell $(PYTHON_EXE) -c "import glob, os; path=r'$(CONFIGS_DIR_NATIVE)'; files=glob.glob(os.path.join(path, '*_defconfig')); print(' '.join(os.path.basename(f) for f in files))"))
else
	DEFCONFIG_FILES := $(notdir $(shell $(PYTHON_EXE) -c "import glob, os; print(' '.join(os.path.basename(f) for f in glob.glob(r'$(CONFIGS_DIR)/*_defconfig')))"))
endif

ifndef DEFAULT_DEFCONFIG
DEFAULT_DEFCONFIG := $(firstword $(DEFCONFIG_FILES))
endif

.PHONY: list_defconfigs help help_generic menuconfig build build_app build_advanced build_sdk savedefconfig edit %_defconfig post_defconfig build_all clean clean_package all default_config astrasdk

# Pattern rule to apply defconfig and optionally build
%_defconfig:
	$(eval DEFCONFIG_NAME := $@)
	@echo "Applying defconfig: $(DEFCONFIG_NAME)"
	@if [ ! -f "$(CONFIGS_DIR)/$(DEFCONFIG_NAME)" ]; then \
		echo "ERROR: Defconfig '$(DEFCONFIG_NAME)' not found in $(CONFIGS_DIR)"; \
		exit 1; \
	fi
	SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
	$(PYTHON_EXE) "$(DEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" "$(CONFIGS_DIR)/$(DEFCONFIG_NAME)"
	@if [ "$(EDIT)" = "1" ]; then \
		echo "Opening menuconfig..."; \
		cd "$(APP_DIR)" && \
		SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
		$(PYTHON_EXE) "$(MENUCONFIG_SCRIPT)" "$(KCONFIG_FILE)"; \
	fi
	@CFG_BOARD=$$(sed -n 's/^CONFIG_BOARD="\(.*\)"/\1/p' .config | head -n1 | tr '[:lower:]' '[:upper:]'); \
	CFG_BUILD_TYPE=$$(sed -n 's/^CONFIG_BUILD_TYPE="\(.*\)"/\1/p' .config | head -n1); \
	if [ -z "$$CFG_BOARD" ]; then CFG_BOARD="$(BOARD)"; fi; \
	if [ -z "$$CFG_BUILD_TYPE" ]; then CFG_BUILD_TYPE="$(ACTIVE_BUILD_TYPE)"; fi; \
	$(MAKE) post_defconfig \
		DEFCONFIG_NAME=$(DEFCONFIG_NAME) \
		BUILD=$(BUILD) \
		USE_PREINSTALLED_SDK=$(USE_PREINSTALLED_SDK) \
		BOARD="$$CFG_BOARD" \
		CONFIG_BUILD_TYPE="$$CFG_BUILD_TYPE"

post_defconfig: genconfig
	@if [ "$(BUILD)" = "NONE" ]; then \
		echo "BUILD=NONE: Defconfig applied successfully. Skipping build."; \
	elif [ "$(BUILD)" = "SRSDK" ]; then \
		echo "BUILD=SRSDK: Building SDK then app (app-local install)"; \
		$(MAKE) build_all DEFCONFIG_NAME=$(DEFCONFIG_NAME); \
	else \
		echo "BUILD=EXAMPLE: Building app only"; \
		if [ "$(USE_PREINSTALLED_SDK)" = "1" ]; then \
			SDK_BUILD_TYPE="$(ACTIVE_BUILD_TYPE)"; \
			SDK_CONFIG_HEADER_PATH="$(SRSDK_DIR)/install/$(BOARD)/$$SDK_BUILD_TYPE/config.h"; \
			if [ -f "$$SDK_CONFIG_HEADER_PATH" ]; then \
					$(PYTHON_EXE) "$(TOOLS_DIR)/scripts/sdk_rebuild.py" ./build/config.h "$$SDK_CONFIG_HEADER_PATH"; \
				if [ $$? -eq 1 ]; then \
					echo "Building advanced..."; \
					$(MAKE) build_advanced \
						DEFCONFIG_NAME=$(DEFCONFIG_NAME) \
						INSTALL_DIR="$(SRSDK_DIR)/install/$(BOARD)/$$SDK_BUILD_TYPE" \
						SDK_CMAKE_DIR="$(SRSDK_DIR)/install/$(BOARD)/$$SDK_BUILD_TYPE/lib/cmake/SynapticsSDK"; \
				else \
					echo "Building all..."; \
					$(MAKE) build_all DEFCONFIG_NAME=$(DEFCONFIG_NAME) USE_PREINSTALLED_SDK=0; \
				fi; \
			else \
				echo "ERROR: File not found: $$SDK_CONFIG_HEADER_PATH"; \
				exit 1; \
			fi; \
		else \
			$(MAKE) build DEFCONFIG_NAME=$(DEFCONFIG_NAME); \
		fi; \
	fi

list_defconfigs:
	@echo "Available defconfigs:"
	@if [ -z "$(DEFCONFIG_FILES)" ]; then \
		echo "  No defconfigs found in $(CONFIGS_DIR)"; \
	else \
		for cfg in $(sort $(DEFCONFIG_FILES)); do \
			echo "  - $$cfg"; \
		done; \
	fi

menuconfig:
	@echo "Running Menuconfig"
	cd "$(APP_DIR)" && \
	SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
	$(PYTHON_EXE) "$(MENUCONFIG_SCRIPT)" "$(KCONFIG_FILE)"

genconfig:
	@echo "Generating config.h"
	${MKDIR} build
	cd "$(APP_DIR)" && \
	SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
	$(PYTHON_EXE) "$(GENCONFIG_SCRIPT)" "$(KCONFIG_FILE)" --header-path "$(APP_DIR)/build/config.h"

# Build SDK and install to app-local directory
build_sdk: genconfig
	@echo "Building SRSDK libraries (app-local install)"
	${MKDIR} build
	cd build && ${MKDIR} ${project}
	cd build/${project} && ${MKDIR} ${compiler}
	cd build/${project}/${compiler} && cmake -G "Ninja" ${prj_dir} -DBUILD=SRSDK -DBOARD=$(BOARD) -DTOOLS_DIR="$(TOOLS_DIR)" -DCURRENT_BUILD_TYPE=${CONFIG_BUILD_TYPE} -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cd build/${project}/${compiler} && ninja
	@echo "Installing SDK to $(INSTALL_DIR)"
	cd build/${project}/${compiler} && cmake --install . --prefix "$(INSTALL_DIR)"
	@echo "SDK build and install completed"

# Build the current app based on the requested BUILD mode.
build:
	@if [ "$(ENABLE_BUILD_MODE_DISPATCH)" = "1" ] && [ "$(BUILD)" = "SRSDK" ]; then \
		echo "BUILD=SRSDK: Rebuilding SDK and app from current .config"; \
		$(MAKE) build_all; \
	else \
		$(MAKE) build_app; \
	fi

# Build app with app-local SDK install
build_app: genconfig
	@echo "Building app with app-local SDK"
	@echo "  SDK location: $(INSTALL_DIR)"
	${MKDIR} build
	cd build && ${MKDIR} ${project}
	cd build/${project} && ${MKDIR} ${compiler}
	cd build/${project}/${compiler} && cmake -G "Ninja" ${prj_dir} \
		-DBUILD=EXAMPLE \
		-DBOARD=$(BOARD) \
		-DTOOLS_DIR="$(TOOLS_DIR)" \
		$(CMAKE_USE_PREINSTALLED) \
		-DSynapticsSDK_DIR="$(SDK_CMAKE_DIR)" \
		-DCURRENT_BUILD_TYPE=${CONFIG_BUILD_TYPE} \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cd build/${project}/${compiler} && ninja
	@echo "Build completed successfully for ${project} ${compiler}"

# Build app with preinstalled SDK from SRSDK_DIR/install/<BOARD>
build_advanced: genconfig
	@echo "═══════════════════════════════════════════════════════════"
	@echo " Building app with PREINSTALLED SDK"
	@echo "═══════════════════════════════════════════════════════════"
	@echo "  SDK location: $(INSTALL_DIR)"
	@echo "  SDK package:  $(SDK_CMAKE_DIR)"
	@echo "───────────────────────────────────────────────────────────"
	@if [ ! -d "$(INSTALL_DIR)" ]; then \
		echo "ERROR: Preinstalled SDK not found at $(INSTALL_DIR)"; \
		echo ""; \
		echo "Please build and install SDK first:"; \
		echo "  cd $(SRSDK_DIR)"; \
		echo "  make default_config BOARD=$(BOARD)"; \
		echo "  make astrasdk BOARD=$(BOARD)"; \
		echo ""; \
		exit 1; \
	fi
	@if [ ! -f "$(SDK_CMAKE_DIR)/SynapticsSDKConfig.cmake" ]; then \
		echo "ERROR: SDK CMake package not found at $(SDK_CMAKE_DIR)"; \
		echo ""; \
		echo "SDK directory exists but CMake package is missing."; \
		echo "Please rebuild and install SDK."; \
		echo ""; \
		exit 1; \
	fi
	@echo "✓ Preinstalled SDK found"
	@echo "───────────────────────────────────────────────────────────"
	${MKDIR} build
	cd build && ${MKDIR} ${project}
	cd build/${project} && ${MKDIR} ${compiler}
	cd build/${project}/${compiler} && cmake -G "Ninja" ${prj_dir} \
		-DBUILD=EXAMPLE \
		-DBOARD=$(BOARD) \
		-DTOOLS_DIR="$(TOOLS_DIR)" \
		-DCURRENT_BUILD_TYPE=${CONFIG_BUILD_TYPE} \
		-DUSE_PREINSTALLED_SDK=1 \
		-DSynapticsSDK_DIR="$(SDK_CMAKE_DIR)" \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cd build/${project}/${compiler} && ninja

# Build SDK then app (both in app-local install)
build_all:
	@echo "Building SDK and app (app-local install)"
	$(MAKE) build_sdk
	$(MAKE) build_app

UNAME_S := $(shell uname -s)
# Detect WSL by checking /proc/version for "microsoft" or "WSL"
IS_WSL := $(shell if [ -f /proc/version ] && grep -qi "microsoft\|wsl" /proc/version 2>/dev/null; then echo "1"; else echo "0"; fi)

imagegen:
	@echo "Generating Image for $(BOARD)"
	SRSDK_DIR="$(SDK_PATH)" APP_DIR="$(APP_DIR)" TOOLS_DIR="$(TOOLS_DIR)" $(PYTHON_EXE) "$(TOOLS_DIR)/image_gen/syna_img_tool.py" --imagegen  --genx_tool "genx_img_v3"

savedefconfig:
	@echo "Saving minimal defconfig from current .config..."
	@if [ -z "$(OUT)" ]; then \
		out_name=defconfig; \
	else \
		out_name=$(OUT)_defconfig; \
	fi; \
	out_path="$(CONFIGS_DIR)/$$out_name"; \
	SRCTREE="$(SDK_PATH)" srctree="$(SDK_PATH)" \
	$(PYTHON_EXE) "$(SAVEDEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" --out "$$out_path"; \
	echo "Defconfig saved to $$out_path"

clean:
	${RM} build/${project}/${compiler} build/*.h
	${RM} out/${project}

clean_package:
	${RM} install/$(BOARD)

all: clean_package


default_config:
	@if [ -z "$(DEFAULT_DEFCONFIG)" ]; then \
		echo "ERROR: No defconfig found in $(CONFIGS_DIR)"; \
		exit 1; \
	fi
	@$(MAKE) $(DEFAULT_DEFCONFIG) BUILD=NONE BOARD=$(BOARD)

astrasdk:
	@if [ -z "$(BOARD)" ]; then \
		echo "ERROR: BOARD is required. Usage: make astrasdk BOARD=<BOARD>"; \
		exit 1; \
	fi
	@$(MAKE) -C "$(SRSDK_DIR)" default_config BOARD=$(BOARD)
	@$(MAKE) -C "$(SRSDK_DIR)" astrasdk BOARD=$(BOARD)

help: help_generic

help_generic:
	@echo "Standalone App Build System"
	@echo "============================================"
	@echo ""
	@echo "Usage:"
	@echo "  make <defconfig_name> BOARD=<BOARD> [BUILD={EXAMPLE|SRSDK|NONE}] [USE_PREINSTALLED_SDK={0|1}]"
	@echo ""
	@echo "Build Modes:"
	@echo "  BUILD=EXAMPLE  Build app only (default)"
	@echo "  BUILD=SRSDK    Build SDK + app"
	@echo "  BUILD=NONE     Apply defconfig only"
	@echo ""
	@echo "SDK Commands (from SDK root):"
	@echo "  make default_config BOARD=<BOARD>"
	@echo "  make astrasdk BOARD=<BOARD>"
	@echo ""
	@echo "Available defconfigs in $(CONFIGS_DIR):"
	@if [ -z "$(DEFCONFIG_FILES)" ]; then \
		echo "  (none)"; \
	else \
		for cfg in $(sort $(DEFCONFIG_FILES)); do echo "  - $$cfg"; done; \
	fi
	@echo ""
	@echo "Example:"
	@if [ -n "$(DEFAULT_DEFCONFIG)" ]; then \
		echo "  make $(DEFAULT_DEFCONFIG) BOARD=<BOARD> BUILD=EXAMPLE"; \
	else \
		echo "  make <defconfig_name> BOARD=<BOARD> BUILD=EXAMPLE"; \
	fi
	@echo ""
	@echo "Targets:"
	@echo "  <defconfig_name>  Apply defconfig and build based on BUILD mode"
	@echo "  default_config    Apply first defconfig from configs/ with BUILD=NONE"
	@echo "  build             Build app with app-local SDK"
	@echo "  build_advanced    Build app with preinstalled SDK from SRSDK_DIR/install/<BOARD>"
	@echo "  build_sdk         Build and install SDK (app-local)"
	@echo "  build_all         Build SDK then app (app-local)"
	@echo "  list_defconfigs   List available defconfigs"
	@echo "  menuconfig        Run interactive configuration menu"
	@echo "  savedefconfig     Save current config as defconfig"
	@echo "  clean             Remove build artifacts"
	@echo "  clean all         Remove build artifacts and app-local SDK install"
