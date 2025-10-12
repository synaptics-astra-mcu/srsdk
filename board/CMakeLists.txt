#SRSDK - Board - CMakeLists.txt

if(CONFIG_BOARD_SR110_RDK)
    add_subdirectory(SR110_RDK)
elseif(CONFIG_BOARD_SR110_EVB)
    add_subdirectory(SR110_EVB)
endif()