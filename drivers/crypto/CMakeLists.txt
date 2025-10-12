#SRSDK Drivers - crypto - CMakeLists.txt

if(CONFIG_MODULE_CRYPTO_ENABLED)
    if(CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/secure_device_definition.c
        ${CMAKE_CURRENT_LIST_DIR}/ppc_sse300_drv.c
        ${CMAKE_CURRENT_LIST_DIR}/ppc_cfg.c
        ${CMAKE_CURRENT_LIST_DIR}/mpc_sie_drv.c
        ${CMAKE_CURRENT_LIST_DIR}/mpc_cfg.c
        ${CMAKE_CURRENT_LIST_DIR}/sau_cfg.c
        ${CMAKE_CURRENT_LIST_DIR}/crypto.c
        )
    endif()
    if(CONFIG_PROJECT_SR110_CM55_FW)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/crypto.c
        )
    endif()

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
