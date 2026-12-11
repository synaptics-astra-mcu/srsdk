# security CMakeLists.txt

target_sources(soc PRIVATE
${CMAKE_CURRENT_LIST_DIR}/secure_definition.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/soc/SL2610/common/security>
)