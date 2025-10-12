#SRSDK Usecases - UC Image Stitching - CMakeLists.txt

if(CONFIG_UC_DOORBELL_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/image_stitching.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
