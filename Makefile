.DEFAULT_GOAL := build

mkfile_location := $(CURDIR)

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

-include .config

build_config:
ifeq ($(CONFIG_PROJECT_SR110_CM55_FW),y)
project := sr110_cm55_fw
prj_dir := "${mkfile_location}"
endif

ifeq ($(CONFIG_PROJECT_SR110_BOOTLOADER),y)
project := sr110_bootloader
prj_dir := "${mkfile_location}"
endif

ifeq ($(CONFIG_PROJECT_TENSORFLOW),y)
project := tflite_micro
prj_dir := "${mkfile_location}"
endif

ifeq ($(CONFIG_COMPILER_GCC),y)
compiler := GCC
endif

ifeq ($(CONFIG_COMPILER_AC6),y)
compiler := AC6
endif

CONFIGS_DIR := $(mkfile_location)/examples/configs
KCONFIG_FILE := $(mkfile_location)/kconfig
DEFCONFIG_SCRIPT := $(mkfile_location)/tools/scripts/kconfig/defconfig.py
SAVEDEFCONFIG_SCRIPT := $(mkfile_location)/tools/scripts/kconfig/savedefconfig.py

DEFCONFIG_FILES := $(notdir $(shell $(PYTHON_EXE) -c "import glob, os; print(' '.join(os.path.basename(f) for f in glob.glob(r'$(CONFIGS_DIR)/*_defconfig')))" 2>null))

.PHONY: list_defconfigs help $(DEFCONFIG_FILES) menuconfig build savedefconfig

$(DEFCONFIG_FILES):
	@echo "Applying defconfig: $@"
	@if [ ! -f "$(CONFIGS_DIR)/$@" ]; then \
		echo "ERROR: Defconfig '$@' not found"; \
		exit 1; \
	fi
	$(PYTHON_EXE) "$(DEFCONFIG_SCRIPT)" --kconfig "$(KCONFIG_FILE)" "$(CONFIGS_DIR)/$@"

list_defconfigs:
	@echo "Available defconfigs:"
	@if [ -z "$(DEFCONFIG_FILES)" ]; then \
		echo "  No defconfigs found in $(CONFIGS_DIR)"; \
	else \
		for cfg in $(DEFCONFIG_FILES); do \
			echo "  - $$cfg"; \
		done; \
	fi

menuconfig:
	@echo "Running Menuconfig!!!"
	cd "$(mkfile_location)" && $(PYTHON_EXE) ./tools/scripts/kconfig/menuconfig.py "$(KCONFIG_FILE)"

genconfig: build_config
	@echo "Generating Autoconf"
	${MKDIR} build
	cd "$(mkfile_location)" && $(PYTHON_EXE) ./tools/scripts/kconfig/genconfig.py "$(KCONFIG_FILE)" --header-path "$(mkfile_location)/build/config.h"

build: genconfig
	@echo "Building Executable"
	${MKDIR} build
	cd build && ${MKDIR} ${project}
	cd build/${project} && ${MKDIR} ${compiler}
	cd build/${project}/${compiler} && cmake -G "Ninja" ${prj_dir} -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cd build/${project}/${compiler} && ninja
	@echo Build completed Successfully for ${project} ${compiler}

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

cpp_check:build
	cd $(mkfile_location) && $(PYTHON_EXE) ./tools/scripts/cppcheck.py

clean:
	cd "${mkfile_location}" && ${RM} build/${project}/${compiler}

help:
	@echo "Usage: make [target]"
	@echo ""
	@echo "To apply default settings for an application, run:"
	@echo "  make <name_of_application>"
	@echo "  (You can use tab completion to see available application names)"
	@echo "  example: make cm55_demo_sample_app"
	@echo ""
	@echo "To build the project, just run:"
	@echo "  make"
	@echo "  or"
	@echo "  make build"
	@echo "Other useful targets:"
	@echo "  clean           	Remove build output directories"
	@echo "  help            	Show this help message"
	@echo "  list_defconfigs 	List all available defconfig options"
	@echo "  menuconfig      	Run interactive Kconfig menu"
	@echo "  save_defconfigs 	Save current minimal configuration as defconfig"
	@echo ""
	@echo "Available applications (defconfigs):"
	@if [ -z "$(DEFCONFIG_FILES)" ]; then \
		echo "  No defconfigs found in $(CONFIGS_DIR)"; \
	else \
		for cfg in $(DEFCONFIG_FILES); do \
			echo "  - $$cfg"; \
		done; \
	fi