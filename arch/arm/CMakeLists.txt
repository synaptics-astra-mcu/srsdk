# SRSDK Architecture ARM - CMakeLists.txt
# ARM Cortex-M architecture-specific implementations

# Add ARM architecture source files
target_sources(arch PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/arch_pwr.c
)
