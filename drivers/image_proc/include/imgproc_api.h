/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2025 Synaptics Incorporated
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

/// @file imgproc_api.h

#ifndef __IMG_PROC_API_MODULE_H__
#define __IMG_PROC_API_MODULE_H__
#include "imgproc.h"

/**
 * Initialize image proc context
 * @param[in] none
 * @param[out] IMGP_HANDLE - handle for Image proc
 */
IMGP_HANDLE IMGP_Init();

/**
 * Terminate image proc context - Reset IP
 * @param[in] ctx - Image proc context
 * @param[out] RESULT
*/
RESULT IMGP_Exit(IMGP_HANDLE handle);

/**
 * Initialize image proc context
 * @param[in] ctx - Image proc context
 * @param[in] callback function pointer
 * @param[in] context to come with callback function
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_RegisterForEventCallback(IMGP_HANDLE handle, IMGP_EventCallback callback,
                                      void* cbContext);

/**
 * Create a new image pipeline context
 * @param[in] handle - Image proc handle
 * @param[in] src - pipeline source element
 * @param[out]void - allocated context pointer
*/
IMGP_PIPE_HANDLE IMGP_PipelineCreate(IMGP_HANDLE handle, IMGP_SRC_TYPE_t src,
                                                            IMGP_SRC_CONFIG_t *src_cfg);

/**
 * Destroy image pipeline context
 * @param[in] handle - pipeline context
 * @param[out] RESULT
*/
RESULT IMGP_PipelineDestroy(IMGP_HANDLE imgp_handle, IMGP_PIPE_HANDLE handle);

/**
 * To set properties for a pipeline
 * @param[in] handle - pipeline context
 * @param[in] pointer to get config
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineGetProp(IMGP_PIPE_HANDLE handle, IMGP_CONFIG_t *config);

/**
 * To set properties for a pipeline
 * @param[in] handle - pipeline context
 * @param[in] config such as capture_mode, skip, width, height etc
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineSetProp(IMGP_PIPE_HANDLE handle, IMGP_CONFIG_t *config);

/**
 * Connect or disconnect sink element to a pipeline.
 * To connect a sink pass the sink to API. To connect multiple sink 'logical OR' sinks
 * To disconnect a sink avoid sink element 
 * @param[in] handle - pipeline context
 * @param[in] sink - multiple sink elements can be connected by doing logical OR
 *                   eg: To connect both sink IMGP_SINK_DHUB|IMGP_SINK_DEV
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineConnectSink(IMGP_PIPE_HANDLE handle, IMGP_SINK_TYPE_t sink);

/**
 * Start image pipeline stream
 * @param[in] handle - pipeline context
 * @param[in] pl - image pipeline - DhubToDv/CsiHostToDhub/CsiHostToDev/CsiHostToDev&Dhub
 * @param[out] RESULT
*/
RESULT IMGP_PipelineStart(IMGP_PIPE_HANDLE handle);

/**
 * Stop image pipeline stream
 * @param[in] handle - pipeline context
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_PipelineStop(IMGP_PIPE_HANDLE handle);

/**
 * To enqueue frames for pipeline
 * @param[in] handle - pipeline context
 * @param[in] frame - frame handle to be enqueued
 *     For CSIHost to Dhub - push the frame address where frame has to be generated
 *     For Dhub to Dev - push the frames where input is loaded
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_PipelineEnqueueBuf(IMGP_PIPE_HANDLE handle, void *frame);

/**
 * Capture frame from CSI Host
 * @param[in] handle - pipeline context
 * @param[out] RESULT - success[0] / error
*/
RESULT IMGP_TriggerFrameCapture(IMGP_PIPE_HANDLE handle, IMGP_SINK_TYPE_t sink_id);

/**
 * Print CSI, Dhub status
 * @param[in] handle - pipeline context
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_DisplayStatus(IMGP_PIPE_HANDLE handle);

/**
 * Get handle frame counter
 * @param[in] handle - pipeline context
 * @param[in] counters - dst counter array pointer
 * @param[out] RESULT - success[0] / error
 */
RESULT IMGP_GetCounters(IMGP_PIPE_HANDLE handle, uint32_t *counters);

#endif
