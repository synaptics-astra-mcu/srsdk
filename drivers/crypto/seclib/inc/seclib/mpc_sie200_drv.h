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

#ifndef __MPC_SIE200_DRV_H
#define __MPC_SIE200_DRV_H

#include "seclib.h"

#define MPC_ID_ROM      0x0
#define MPC_ID_XSPI     0x1

void mpc_sie_lock_down(uint32_t id);

psa_status_t mpc_sie_set_region(uint32_t id, uint32_t start, uint32_t end, uint32_t ns);

#endif /* __MPC_SIE200_DRV_H */
