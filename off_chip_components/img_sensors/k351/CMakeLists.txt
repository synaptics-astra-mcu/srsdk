#SRSDK Off-Chip-Components - img_sensors - k351 - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/k351_def_cfg.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
