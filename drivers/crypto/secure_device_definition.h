/*
 * Copyright (c) 2019-2023 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing software
 * distributed under the License is distributed on an "AS IS" BASIS
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @file secure_device_definition.h
 * @brief Definitions for peripherals and memory components used on the secure side of application.
 */

#ifndef __SECURE_DEVICE_DEFINITION_H__
#define __SECURE_DEVICE_DEFINITION_H__

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include "device_cfg.h"
#include "ppc_sse300_drv.h"
#include "mpc_sie_drv.h"

//*************************** Variable declarations ****************************

/* ARM PPC driver structures */
extern struct ppc_sse300_dev_t PPC_SSE300_MAIN0_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP0_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP1_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP2_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_MAIN_EXP3_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_PERIPH0_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_PERIPH1_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP0_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP1_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP2_DEV_S;
extern struct ppc_sse300_dev_t PPC_SSE300_PERIPH_EXP3_DEV_S;


/* ARM MPC SIE 300 driver structures */
extern struct mpc_sie_dev_t MPC_VM0_DEV_S;
extern struct mpc_sie_dev_t MPC_VM1_DEV_S;
extern struct mpc_sie_dev_t MPC_ROM_DEV_S;
extern struct mpc_sie_dev_t MPC_XSPI_DEV_S;

#ifdef __cplusplus
}
#endif

#endif  /* __SECURE_DEVICE_DEFINITION_H__ */
