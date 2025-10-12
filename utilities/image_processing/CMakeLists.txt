#SRSDK Utilities - image_processing - CMakeLists.txt
 
if(CONFIG_VISION_SAMPLE_APP_ENABLED)
    add_subdirectory(post_process)
    add_subdirectory(pre_process)
endif()