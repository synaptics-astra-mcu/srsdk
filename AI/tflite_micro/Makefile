# Copyright 2022 The TensorFlow Authors. All Rights Reserved.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
# ==============================================================================
#
# Simple Makefile that serves as a smokes-check for project generation on x86.
#
# Execute the following command after copying this Makefile to the root of the
# TFLM tree created with the project generation script:
# make -j8 examples

BUILD_TYPE :=
OPTIMIZATION := -O2
TENSORFLOW_ROOT := ./
DEBUG :=

compiler ?= GCC

COMMON_FLAGS := \
  -DTF_LITE_STATIC_MEMORY \
  -DCMSIS_NN \
  -DTF_LITE_STRIP_ERROR_STRINGS \
  -DTF_LITE_DISABLE_X86_NEON \
  -mcpu=cortex-m55 \
  -fmessage-length=0 \
  -mthumb \
  -mlittle-endian \
  -funsigned-char \
  -Wno-packed -Wno-unused-macros -Wno-parentheses-equality -Wno-reserved-identifier \
  -ffunction-sections -fdata-sections \
  -fshort-enums \
  $(DEBUG) \
  $(OPTIMIZATION)

ifeq ($(compiler), GCC)
GCC_FLAGS := \
  -Wno-missing-noreturn

TOOLCHAIN_PREFIX := arm-none-eabi
CXX := $(TOOLCHAIN_PREFIX)-g++
CC := $(TOOLCHAIN_PREFIX)-gcc
AR := $(TOOLCHAIN_PREFIX)-ar

else ifeq ($(compiler), AC6)
AC6_FLAGS := \
  --target=arm-arm-none-eabi \
  -Wno-missing-variable-declarations -Wno-missing-prototypes -Wno-missing-noreturn -Wno-nonportable-include-path \
  -Wno-reserved-id-macro -Wno-documentation-unknown-command -Wno-documentation -Wno-license-management \
  -fshort-wchar \
  -fno-rtti

CXX := armclang
CC := armclang
AR := armar
endif

INCLUDES := \
  -I. \
  -I./third_party/gemmlowp \
  -I./third_party/flatbuffers/include \
  -I./third_party/kissfft \
  -I./third_party/kissfft/tools \
  -I./third_party/ruy \
  -I./third_party/cmsis_nn \
  -I./third_party/cmsis_nn/Include \
  -I./third_party/cmsis/CMSIS/Core/Include \
  -I./third_party/ethos_u_core_driver/include

ifneq ($(TENSORFLOW_ROOT),)
  INCLUDES += -I$(TENSORFLOW_ROOT)
endif

ifneq ($(EXTERNAL_DIR),)
  INCLUDES += -I$(EXTERNAL_DIR)
endif

ifeq ($(compiler), GCC)
CXXFLAGS := \
  -std=c++11 \
  -fno-rtti \
  -fno-exceptions \
  -fno-threadsafe-statics \
  $(COMMON_FLAGS) \
  $(GCC_FLAGS)

CCFLAGS := \
  -std=c11 \
  $(COMMON_FLAGS) \
  $(GCC_FLAGS)

else ifeq ($(compiler), AC6)
CXXFLAGS := \
  -std=c++11 \
  -fno-rtti \
  -fno-exceptions \
  -fno-threadsafe-statics \
  $(COMMON_FLAGS) \
  $(AC6_FLAGS)

CCFLAGS := \
  -std=c11 \
  $(COMMON_FLAGS) \
  $(AC6_FLAGS)
endif

ARFLAGS := -r 

GENDIR := bin
OBJDIR := $(GENDIR)/obj
LIB := $(GENDIR)/libtflm.lib

# files to filter out
FILTER_OUT_SRCS := \
	./tensorflow/lite/micro/cortex_m_corstone_300/micro_time.cc \
	./tensorflow/lite/micro/cortex_m_corstone_300/system_setup.cc \
	./third_party/cmsis/Device/ARM/ARMCM55/Source/startup_ARMCM55.c \
	./third_party/cmsis/Device/ARM/ARMCM55/Source/system_ARMCM55.c \
	./tensorflow/lite/micro/all_ops_resolver.cc

#tflite sources (c and c++) 
TFLM_CC_SRCS := $(shell find $(TENSORFLOW_ROOT)tensorflow -name "*.cc" -o -name "*.c")
TFLM_CC_SRCS += $(shell find $(TENSORFLOW_ROOT)third_party/cmsis -name "*.cc" -o -name "*.c")
TFLM_CC_SRCS += $(shell find $(TENSORFLOW_ROOT)third_party/cmsis_nn -name "*.cc" -o -name "*.c")
TFLM_CC_SRCS += $(shell find $(TENSORFLOW_ROOT)third_party/flatbuffers -name "*.cc" -o -name "*.c")
TFLM_CC_SRCS += $(shell find $(TENSORFLOW_ROOT)third_party/gemmlowp -name "*.cc" -o -name "*.c")
TFLM_CC_SRCS += $(shell find $(TENSORFLOW_ROOT)third_party/kissfft -name "*.cc" -o -name "*.c")
TFLM_CC_SRCS += $(shell find $(TENSORFLOW_ROOT)third_party/ruy -name "*.cc" -o -name "*.c")

# filter out the non supported or non necessary files
TFLM_CC_SRCS := $(filter-out  $(FILTER_OUT_SRCS), $(TFLM_CC_SRCS))

# convert .c or .cc to .o and append objdir folder
OBJS := $(addprefix $(OBJDIR)/, $(patsubst %.c,%.o,$(patsubst %.cc,%.o,$(TFLM_CC_SRCS))))

$(OBJDIR)/%.o: %.cc
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CCFLAGS) $(INCLUDES) -c $< -o $@

$(LIB): $(OBJS)
	@mkdir -p $(dir $@)
	$(AR) $(ARFLAGS) $(LIB) $(OBJS)

clean:
	rm -rf $(GENDIR)

libtflm: $(LIB)

all: libtflm

all_sources:  $(TFLM_CC_SRCS)
	@echo $(TFLM_CC_SRCS)

.PHONY: libtflm