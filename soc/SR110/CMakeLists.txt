#SRSDK SOC - SR110 - CMakeLists.txt

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    add_subdirectory(cm55)
endif()

add_subdirectory(common)
