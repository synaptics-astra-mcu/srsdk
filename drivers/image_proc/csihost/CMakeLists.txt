#SRSDK Drivers - image_proc - csihost - CMakeLists.txt

target_sources(${TARGET} PRIVATE

${CMAKE_CURRENT_LIST_DIR}/source/snps_dphy_wrap.c
${CMAKE_CURRENT_LIST_DIR}/source/snps_dphy_gen3.c
${CMAKE_CURRENT_LIST_DIR}/source/snps_dphy_csi2.c
${CMAKE_CURRENT_LIST_DIR}/source/dw_mipi_wrapper.c
${CMAKE_CURRENT_LIST_DIR}/source/dw_mipi_csi.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}/include
${CMAKE_CURRENT_LIST_DIR}
)