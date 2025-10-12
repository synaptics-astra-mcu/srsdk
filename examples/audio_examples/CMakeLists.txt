#SRSDK Sample Applications - audio examples CMakeLists.txt

if(CONFIG_UC_AUDIO_MIC_ENABLED)
    add_subdirectory(uc_audio_mic)
endif()

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
${CMAKE_CURRENT_LIST_DIR}/config
)