#SRSDK SOC - SR110 - common - drivers - clk - CMakeLists.txt

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/clk_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
