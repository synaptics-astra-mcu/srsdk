if(CONFIG_UC_AUDIO_MIC_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/uc_audio_mic.c
    ${CMAKE_CURRENT_LIST_DIR}/ddf_plugin.c
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    )
    
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()