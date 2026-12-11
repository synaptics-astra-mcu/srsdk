/*
 * Copyright (c) 2016 Freescale Semiconductor, Inc.
 * Copyright 2016-2023 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef RPMSG_CONFIG_H_
#define RPMSG_CONFIG_H_

/*!
 * @addtogroup config
 * @{
 * @file
 */

//! @name Configuration options
//@{

//! @def RL_USE_ENVIRONMENT_CONTEXT
//!
//! When enabled, the platform layer can specify the environment context
//! used in env_init()/env_deinit() calls.
//! When disabled, a default context value of 0 will be used.
//!
//! Possible values: 0 (disabled), 1 (enabled)
//! Default value:   0 (disabled)
//!
#ifndef RL_USE_ENVIRONMENT_CONTEXT
#define RL_USE_ENVIRONMENT_CONTEXT (0)
#endif

//! @def RL_USE_STATIC_API
//!
//! Static API functions (no dynamic allocation) enabled/disabled.
//! The default value is 0 (static API disabled).
#define RL_USE_STATIC_API (0)

//! @def RL_DEBUG_CHECK_BUFFERS
//!
//! Enable/disable buffer payload and buffer pointer checking.
//! Useful for debugging purposes.
//! The default value is 0 (disabled).
#define RL_DEBUG_CHECK_BUFFERS (0)

//! @def RL_BUFFER_PAYLOAD_SIZE
//!
//! Size of the buffer payload, it must be equal to (240, 496, 1008, ...)
//! [2^n - 16]. RPMsg buffer size is payload size + 16 bytes.
//! Linux-aligned: 512 - 16 = 496 bytes payload.
#ifndef RL_BUFFER_PAYLOAD_SIZE
#define RL_BUFFER_PAYLOAD_SIZE (496)
#endif

//! @def RL_BUFFER_COUNT
//!
//! Number of the buffers, it must be power of two (2, 4, 8, 16, 32, 64, 128, 256, 512, ...)
//! Linux-aligned: 256 buffers for FPGA bring-up.
#ifndef RL_BUFFER_COUNT
#define RL_BUFFER_COUNT (256U)
#endif

//! @def RL_API_HAS_ZEROCOPY
//!
//! Zero-copy API functions enabled/disabled.
//! The default value is 1 (enabled).
#define RL_API_HAS_ZEROCOPY (1)

//! @def RL_USE_MCMGR_IPC_ISR_HANDLER
//!
//! When enabled, the env_isr() function is called from the MCMGR ISR handler.
//! When disabled, the env_isr() function must be called from the application ISR handler.
//! The default value is 0 (disabled).
#define RL_USE_MCMGR_IPC_ISR_HANDLER (0)

//! @def RL_CLEAR_USED_BUFFERS
//!
//! Clearing used buffers before returning back to the pool of free buffers
//! enabled/disabled.
//! The default value is 0 (disabled).
#define RL_CLEAR_USED_BUFFERS (0)

//! @def RL_ALLOW_CONSUMED_BUFFERS_NOTIFICATION
//!
//! Allow notification callbacks about consumed buffers.
//! The default value is 0 (disabled).
#define RL_ALLOW_CONSUMED_BUFFERS_NOTIFICATION (0)

//! @def RL_ALLOW_CUSTOM_SHMEM_CONFIG
//!
//! Allow custom shared memory configuration.
//! The default value is 0 (disabled).
#define RL_ALLOW_CUSTOM_SHMEM_CONFIG (1)

//! @def RL_PLATFORM_SL2610_CM52_SM
//!
//! Platform definition for SL2610 CM52 System Manager
#define RL_PLATFORM_SL2610_CM52_SM (1)

//@}

#endif /* RPMSG_CONFIG_H_ */
