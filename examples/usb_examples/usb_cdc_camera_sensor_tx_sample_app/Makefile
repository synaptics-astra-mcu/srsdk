# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

.DEFAULT_GOAL := build

APP_DIR := $(CURDIR)
APP_NAME := usb_cdc_camera_sensor_tx_sample_app
DEFAULT_DEFCONFIG := sr110_rdk_cm55_usb_cdc_camera_sensor_tx_sample_app_defconfig
ENABLE_BUILD_MODE_DISPATCH := 1

ifeq ($(strip $(SRSDK_DIR)),)
$(error SRSDK_DIR is not set. Export SRSDK_DIR=<sdk-root> before running make)
endif

ifeq ($(wildcard $(SRSDK_DIR)/tools/make/example_app.mk),)
$(error SRSDK_DIR='$(SRSDK_DIR)' does not point to the SDK root. Expected $(SRSDK_DIR)/tools/make/example_app.mk)
endif

include $(SRSDK_DIR)/tools/make/example_app.mk
