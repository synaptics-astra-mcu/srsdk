#SRSDK thrid_party - FATFS - CMakeLists.txt

if(CONFIG_MODULE_SDIO_ENABLED)
target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/ff.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}/
)
endif()