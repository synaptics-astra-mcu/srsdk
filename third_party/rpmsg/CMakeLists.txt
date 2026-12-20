# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK thrid_party - RPMSG - CMakeLists.txt

target_sources(soc PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../rpmsg-lite/lib/common/llist.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../rpmsg-lite/lib/rpmsg_lite/rpmsg_lite.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../rpmsg-lite/lib/virtio/virtqueue.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../rpmsg-lite/lib/rpmsg_lite/rpmsg_queue.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../rpmsg-lite/lib/rpmsg_lite/rpmsg_ns.c
    ${CMAKE_CURRENT_SOURCE_DIR}/../rpmsg-lite/lib/rpmsg_lite/porting/environment/rpmsg_env_freertos.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rpmsg_platform.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../rpmsg-lite/lib/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../rpmsg-lite/lib/include/environment/freertos>
    $<INSTALL_INTERFACE:include/soc/SL2610/common>
)

target_compile_definitions(sdk_includes INTERFACE
    RL_USE_MCUX_OSIF=0
    RL_USE_ENVIRONMENT_CONTEXT=0
    RL_BUFFER_PAYLOAD_SIZE=496
    RL_BUFFER_COUNT=256
)

