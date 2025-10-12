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

/** @file dw_mipi_csi_wrapper.h */

#ifndef __DW_MIPI_CSI_WRAPPER_H__
#define __DW_MIPI_CSI_WRAPPER_H__


struct dw_csi;

/**
 * Rest host controller
 * @param[in] host - CSI host dev context
 * @param[out] RESULT - success[0] / error
*/
RESULT dw_mipi_csi_host_config(struct dw_csi *host);

/**
 * Rest host controller
 * @param[in] host - CSI host dev context
 * @param[in] id - csi host id
 * @param[out] RESULT - success[0] / error
*/
RESULT dw_mipi_csi_host_init(struct dw_csi *host, uint8_t id);

/**
 * Rest host controller
 * @param[in] id - csi host id
 * @param[out] void
*/
void dw_mipi_csi_dev_reset(struct dw_csi *dev);

/**
 * Rest host controller
 * @param[in] host - CSI host dev context
 * @param[out] RESULT - success[0] / error
*/
RESULT dw_mipi_csi_dev_config(struct dw_csi *dev);

/**
 * Rest dev controller
 * @param[in] host - CSI dev context
 * @param[out] void
*/
void dw_mipi_csi_dev_wakeup(struct dw_csi *dev);

/**
 * Get the CSI configuration
 * @param[in] index - index of csi host
 * @param[in] config - csi configuration structure to be filled
 * @param[out] void
*/
void dw_mipi_get_configure(int index, void *config);
/**
 * Rest dev controller
 * @param[in] host - CSI dev context
 * @param[in] id - csi host id
 * @param[out] return - success[0] / error
*/
RESULT dw_mipi_csi_dev_init(struct dw_csi *dev);

#endif
