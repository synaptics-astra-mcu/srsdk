#SRSDK - BOOTLOADER_SR110 - CMakeLists.txt

add_subdirectory(CMSIS)
add_subdirectory(bootloader)
add_subdirectory(drivers)
add_subdirectory(device)
add_subdirectory(common)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_SOURCE_DIR}
${CMAKE_CURRENT_SOURCE_DIR}/config
${CMAKE_CURRENT_SOURCE_DIR}/include
)
