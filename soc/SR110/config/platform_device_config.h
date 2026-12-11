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


/**
* @file  platform_device_config.h
*
* @brief CM55 platform device configurator
* @details This file contains definitions which describe the CM55 device
*
*/

#ifndef _PLATFORM_DEVICE_CONFIG_H_
#define _PLATFORM_DEVICE_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Arm::Machine Learning.NPU Support.Ethos-U Driver.Generic U55 */
// enabling global pre includes
#ifndef ETHOSU_ARCH
	#define ETHOSU_ARCH							u55
#endif

#define ETHOSU55								1

/* ethos driver: disable logs */
#ifndef ETHOSU_LOG_SEVERITY
	#define ETHOSU_LOG_SEVERITY					(-1)
#endif

/* tensorflow::Machine Learning.TensorFlow.Kernel.Ethos-U */
// enabling global pre includes

#ifndef TF_LITE_STATIC_MEMORY
	#define TF_LITE_STATIC_MEMORY				1
#endif

// /* tensorflow::disable logs and string error strings */
#ifndef TF_LITE_STRIP_ERROR_STRINGS
	#define TF_LITE_STRIP_ERROR_STRINGS
#endif

#ifndef TF_LITE_DISABLE_X86_NEON
	#define TF_LITE_DISABLE_X86_NEON			1
#endif

#ifndef CMSIS_NN
	#define CMSIS_NN
#endif

#ifdef __cplusplus
}
#endif

#endif // _PLATFORM_DEVICE_CONFIG_H_
