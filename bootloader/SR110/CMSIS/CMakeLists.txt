#SRSDK - SR110_BOOTLOADER - CMSIS - CMakeLists.txt

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
${CMAKE_CURRENT_LIST_DIR}/Native_Driver/sr110_cm55_hw
)
