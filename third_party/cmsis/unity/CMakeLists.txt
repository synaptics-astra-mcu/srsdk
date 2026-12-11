target_sources(third_party PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/unity_memory.c
    ${CMAKE_CURRENT_LIST_DIR}/unity_fixture.c
    ${CMAKE_CURRENT_LIST_DIR}/unity.c
)

# Public include directories for CMSIS UNITY
target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/third_party/cmsis/unity>
)
