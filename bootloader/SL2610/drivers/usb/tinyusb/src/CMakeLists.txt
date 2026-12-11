# Minimal TinyUSB CDC Device Build
# Only includes:
# - tinyusb core
# - device stack
# - CDC class
# - Synopsys DWC2 device controller

if (CONFIG_MODULE_BL_USB_ENABLED)

    target_sources(${TARGET} PRIVATE
        # Core
        ${CMAKE_CURRENT_LIST_DIR}/src/tusb.c
        ${CMAKE_CURRENT_LIST_DIR}/src/common/tusb_fifo.c

        # Device stack
        ${CMAKE_CURRENT_LIST_DIR}/src/device/usbd.c
        ${CMAKE_CURRENT_LIST_DIR}/src/device/usbd_control.c

        # CDC class only
        ${CMAKE_CURRENT_LIST_DIR}/src/class/cdc/cdc_device.c

        # DWC2 device controller (required for Synaptics)
        ${CMAKE_CURRENT_LIST_DIR}/src/portable/synopsys/dwc2/dcd_dwc2.c
        ${CMAKE_CURRENT_LIST_DIR}/src/portable/synopsys/dwc2/dcd_dwc2_syna.c
    )

    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src/portable/synopsys/dwc2/dcd_dwc2_lld.c
    )

    target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/
        ${CMAKE_CURRENT_LIST_DIR}/src
        ${CMAKE_CURRENT_LIST_DIR}/src/class/cdc
        ${CMAKE_CURRENT_LIST_DIR}/src/common
        ${CMAKE_CURRENT_LIST_DIR}/src/device
        ${CMAKE_CURRENT_LIST_DIR}/src/portable/synopsys/dwc2
    )

endif()
