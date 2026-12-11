/*
 * (C) Copyright 2025 Synaptics Incorporated. All rights reserved.
 *
 * This program is the proprietary software of Synaptics and/or its licensors,
 * and may only be used, duplicated, modified or distributed under the authorized
 * license from Synaptics.
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER THIS LICENSE OR
 * COPYRIGHT LAW IS PROHIBITED.
 */

#ifndef _UC_FID_HGD_H_
#define _UC_FID_HGD_H_

#ifdef __cplusplus
extern "C" {
#endif

/* ****************************** Include files ********************************* */

#include <stdint.h>
#include "service_uc_manager.h"
#include "logger.h"

/* ************************** Function Declarations **************************** */

/**
 * \addtogroup group_uc_fid_hgd_macro_definitions
 * \{
 * \brief Macro definitions for Face Id Detection model configurations.
 */
#define IMAGE_FRAME_SIZE                (CONFIG_APP_CAPTURE_FRAME_WIDTH * IMAGE_HEIGHT)

/** \} group_uc_fid_hgd_macro_definitions */

/******************************* Type Definitions ****************************** */

/**
 * \typedef usecase_status_t
 * \brief 32-bit signed integer used for usecase status codes.
 *
 * Used with \ref UC_MANAGER_RC_OK and \ref UC_MANAGER_RC_ERROR.
 */
typedef int32_t usecase_status_t;

/*************************** Function Declarations ***************************** */

/**
 * \addtogroup group_uc_fid_hgd
 * \{
 * \brief Functions for Face ID Detection  Use Case operations (create, start, stop, etc.)
 */

/**
 * \brief Create use case Face ID  Detection data flow by configuring the required hardware
 * and connecting tasks via queues (FE --> NN --> PP)
` * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_create();

/**
 * \brief   Start running data flow
 * 
 * \param   None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_start();

/**
 * \brief   Stop all tasks associated with Face ID Detection
 * 
 * \param   None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_stop();

/**
 * \brief   Resume all tasks
 *
 * \param   None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_resume();

/**
 * \brief   Kill all tasks
 *
 * \param   None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_kill();

/**
 * \brief  Configure Vision supported parameters 
 *         Sends a configuration message to the control task if all required 
 * 	   task handles are valid.
 *
 * \param  message Configuration message containing command and associated data
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_config(uc_message_t message);

/**
 * \brief Automatically create and start the Face ID + Hand Gesture Detection use case
 *
 * \param None
 *
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_fid_hgd_autorun();

/**
 * @brief Register person detection use case with the manager
 */

void uc_fid_hgd_register(void);

/**
 * @brief Prints name of the loaded application
 */
void uc_fid_hgd_loaded_application(void);

/** \} */  /* end of group_uc_fid_hgd */


#ifdef __cplusplus
}
#endif
#endif  /*_UC_FID_HGD_H_ */

