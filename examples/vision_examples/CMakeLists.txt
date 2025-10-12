#SRSDK Sample Applications - vision examples CMakeLists.txt

if(CONFIG_VISION_SAMPLE_APP_ENABLED)

    add_subdirectory(uc_person_classification)

    add_subdirectory(uc_person_detection)

    add_subdirectory(uc_person_segmentation)

    add_subdirectory(uc_person_pose_detection)

    add_subdirectory(uc_jpeg_preroll)

    add_subdirectory(image_stitching)

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/config
    )
endif()
