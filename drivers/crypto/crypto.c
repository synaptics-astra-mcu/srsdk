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
 * @file	crypto.c
 *
 * @brief	This file implements the cryptographic driver
 *
 * @details
 */

//****************************** Include files *********************************

#include "sau_cfg.h"
#include "ppc_cfg.h"
#include "mpc_cfg.h"
#include "Driver_Common.h"
// #if CONFIG_MODULE_SACFG_ENABLED
	#include "sacfg_registers.h"
// #endif
#include "hw_reg_macro.h"
#include "bcm_registers.h"
#include "global_registers.h"
//#include "aon.h"								// enable this line and disable the next one when APBL
#include "aon_main_registers.h"					// will contain the AON driver
#include "cmsis_compiler.h"
#include "crypto.h"
#include "crypto_internal.h"
#include "string.h"

#if CONFIG_MODULE_CRYPTO_TFM_ENABLED
#if CONFIG_MODULE_CACHE_ENABLED
#include "cache.h"
#endif //CONFIG_MODULE_CACHE_ENABLED
#include "clk.h"

	#define BCM_CLOCK_ENABLE(clk_id)		clk_enable(clk_id);
	#define BCM_CLOCK_DISABLE(clk_id)		clk_disable(clk_id);
	#define CACHE_ENABLE(cache_type)		cache_enable(cache_type);
	#define CACHE_DISABLE(cache_type)		cache_disable(cache_type);
#else
	#define BCM_CLOCK_ENABLE(clk_id)		{}
	#define BCM_CLOCK_DISABLE(clk_id)		{}
	#define CACHE_ENABLE(cache_type)		{}
	#define CACHE_DISABLE(cache_type)		{}
#endif
//**************************** Variable definition *******************************

st_crypto_internal 	crypto_db;					// crypto_db stores parameters from the opt
uint32_t g_debug_vec;

#if CONFIG_MODULE_CRYPTO_TFM_ENABLED
	__attribute__((section(".sram.data"))) st_axi_crypto_otf axi_crypto_otf_db;
#else
	st_axi_crypto_otf axi_crypto_otf_db;
#endif


//**************************** Static function implementation ****************************

/**
 * @brief	    wait number of nops (no operation)
 * @param[in]   num_nop - number of nops to wait
 * @return	    N/A
 */
static void wait_num_of_nop(uint32_t num_nop)
{
	volatile uint32_t i;

	for (i = 0; i <num_nop; i++)
		__NOP();
}

/**
 * @brief	    Check if the BCM command completed. this is a BLOCKING function.
 * @return	    N/A
 */
static uint32_t bcm_wait_for_complete(void)
{
	// read Command Complete bit
	uint32_t ret_code = CRYPTO_FAIL;
	uint32_t cmd_cmplt = -1;
    uint32_t counter = 0;

    while(counter < MAX_ITTERATIONS_OF_WAIT_TO_BCM)
    {
        // read Command Complete bit
        cmd_cmplt = HW_REG_FIELD_READ(BCM_BASE_ADDRESS, BCM_HST_INTERRUPT_RST, SP_CMD_CMPLT);

        if (cmd_cmplt == 1)
        {
        	ret_code = CRYPTO_OK;
            break;
        }
        wait_num_of_nop(WAIT_FOR_BCM_REPLY);
        counter++;
    }

    g_debug_vec = ret_code;

#if BYPASS_SPK_BUG
    if (ret_code == CRYPTO_FAIL)
    {
    	ret_code = CRYPTO_OK;
    }
#endif

    return ret_code;
}

/**
 * @brief	    Read the return status from the BCM
 * @return	    Crypto driver return code - see en_crypto_rc
 */
static uint32_t read_bcm_status(void)
{
    // read Command Complete bit
	uint32_t ret_stat = CRYPTO_FAIL;
	uint32_t ret_code = CRYPTO_FAIL;

#if DEBUG_ENABLED
    p_utils_set_gpio(2);
#endif

    ret_stat = bcm_wait_for_complete();

    if (ret_stat == CRYPTO_OK)
    {
		// read return status
		ret_stat = HW_REG_FIELD_READ(BCM_BASE_ADDRESS, BCM_CMD_RET_STATUS, CMD_RET_STATUS);
		if (!ret_stat)   // status code 0x00000000 is STATUS_SUCCESS
		{
			ret_code = CRYPTO_OK;
		}
    }
#if DEBUG_ENABLED
    p_utils_clr_gpio(2);
#endif

    g_debug_vec |= (ret_code << 1);
    return ret_code;
}

/**
 * @brief	    clear BCM command complete interrupt.
 * @return	    N/A
 */
static void bcm_clear_cmd_cmplt_interrupt(void)
{
	// write to clear
    HW_REG_FIELD_WRITE(BCM_BASE_ADDRESS, BCM_HST_INTERRUPT_RST, SP_CMD_CMPLT, 1);
}

/**
 * @brief	    init secure mode from otp to crypto_db
 * @return	    Crypto driver return code - see en_crypto_rc
 */
static uint32_t crypto_secure_mode_init(void)
{
	uint32_t ret_code = CRYPTO_OK;
	short security_mode = SECURITY_MODE_UNSECURED;

	//pointers to otp secure mode bits
//	uint32_t* p_otp_unsecured_mode = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_UNSECURE_OFFSET);
	uint32_t* p_otp_dev_mode 	   = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_DEV_OFFSET);
	uint32_t* p_otp_secure_mode    = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_SECURE_OFFSET);
	uint32_t* p_otp_rma_mode 	   = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_RMA_OFFSET);

	//check secure mode by checking which bits are on
	if (*p_otp_rma_mode == 0xFFFFFFFF)
	{
		security_mode = SECURITY_MODE_RMA;
	}
	else if (*p_otp_secure_mode == 0xFFFFFFFF)
	{
		security_mode = SECURITY_MODE_SECURED;
	}
	else if (*p_otp_dev_mode == 0xFFFFFFFF)
	{
		security_mode = SECURITY_MODE_DEVELOPMENT;
	}

	crypto_db.otp_db.security_mode  = security_mode;

	return ret_code;
}

/**
 * @brief	    init pmu_prc, pmu_bg, pmu_buck field from otp to crypto_db
 * @return	    Crypto driver return code - see en_crypto_rc
 */
static uint32_t crypto_otp_pmu_init(void)
{
	uint32_t ret_code = CRYPTO_OK;
	// pointers to otp fields
	uint32_t* p_otp_pmu_prc  = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_ANALOG_PRC_CAL_OFFSET);
	uint32_t* p_otp_pmu_bg   = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_ANALOG_BG_CAL_OFFSET);
	uint32_t* p_otp_pmu_buck = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_ANALOG_BUCK_CAL_OFFSET);

	// init crypto_db fields
	crypto_db.otp_db.pmu_prc_cal	= *p_otp_pmu_prc;
	crypto_db.otp_db.pmu_bg_cal		= *p_otp_pmu_bg;
	crypto_db.otp_db.pmu_buck_cal	= *p_otp_pmu_buck;

	return ret_code;
}

/**
 * @brief	    Init versions from the OTP to crypto_db
 * @return	    Crypto driver return code - see en_crypto_rc
 */
static uint32_t crypto_version_init(void)
{
	uint32_t ret_code = CRYPTO_OK;
	uint32_t nspe_version = 0, tf_version = 0, bl_version = 0, boot_version = 0;
	int i;

	//pointers to otp secure mode bits
	uint32_t* p_otp_nspe_version = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_NSPE_VERSION_OFFSET);
	uint32_t* p_otp_tf_version 	 = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_TF_VERSION_OFFSET);
	uint32_t* p_otp_bl_version   = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_BL_VERSION_OFFSET);
	uint32_t* p_otp_boot_version = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_BOOT_VERSION_OFFSET);

	for (i = 0; i < CRYPTO_VERSION_SIZE; i++)
	{
		if (p_otp_nspe_version[i] != 0)
		{
			// if the version field is not 0 than it was incremented
			nspe_version++;
		}
		if (p_otp_tf_version[i] != 0)
		{
			// if the version field is not 0 than it was incremented
			tf_version++;
		}
		if (p_otp_bl_version[i] != 0)
		{
			// if the version field is not 0 than it was incremented
			bl_version++;
		}
		if (p_otp_boot_version[i] != 0)
		{
			// if the version field is not 0 than it was incremented
			boot_version++;
		}
	}

	crypto_db.otp_version.nspe_version = nspe_version;
	crypto_db.otp_version.tf_version   = tf_version;
	crypto_db.otp_version.bl_version   = bl_version;
	crypto_db.otp_version.boot_version = boot_version;

	return ret_code;
}

/**
 * @brief	    Init spk partition indicator from the OTP to crypto_db
 * @return	    Crypto driver return code - see en_crypto_rc
 */
static uint32_t crypto_init_boot_partition(void)
{
	uint32_t ret_code = CRYPTO_OK;
	uint32_t num_of_inc = 0; // number of partition increment that has been done so far
	int i;

	//pointers to otp secure mode bits
	uint32_t* p_otp_boot_partition = (uint32_t*)(CRYPTO_OTP_DUMP_START_ADDRESS + CRYPTO_OTP_DUMP_BOOT_PARTITION_OFFSET);

	for (i = 0; i < CRYPTO_BOOT_PARTITION_INDICATOR_SIZE; i++)
	{
		if (p_otp_boot_partition[i] != 0)
		{
			// if the partition field is not 0 than it was incremented
			num_of_inc++;
		}
		else
		{
			break;
		}
	}
	// by the number of increment we can know which SPK is in use.
	// SPK-A even, SPK-B odd
	if ((num_of_inc & 0x1) == 0) // even
	{
		crypto_db.otp_boot_partition = CRYPTO_SPK_A;
	}
	else						// odd
	{
		crypto_db.otp_boot_partition = CRYPTO_SPK_B;
	}

	return ret_code;
}

/**
 * 
 * @brief	    initialize axi_crypto_otf_db parameters from NVM security struct,
 * 				for each defined section, init the following parameterts: ctl, start_address, end_adress, offset
 * @return	    num_of_section - number of initialize secure sections in flash
 */
static uint32_t init_axi_crypto_sections_arr(st_nvm_security* st_regions_param)
{
	uint32_t *p_index = (uint32_t *)(st_regions_param);  // Pointer to the first section control block
	uint32_t num_of_section = *p_index++; // number of defined sections
	uint32_t i;

	for (i = 0; i < num_of_section; i++)
	{
		axi_crypto_otf_db.axi_crypto_config_data[i].ctl 		= *(p_index + AXI_CRYPTO_CTL_INDEX) | (*(p_index + AXI_CRYPTO_KEY_INDEX) << 1);
		axi_crypto_otf_db.axi_crypto_config_data[i].start_addr  = *(p_index + AXI_CRYPTO_START_ADDRESS_INDEX) + MEMMAP_XSPI_XIP_BASE_ADDRESS;
		axi_crypto_otf_db.axi_crypto_config_data[i].end_addr 	= *(p_index + AXI_CRYPTO_END_ADDRESS_INDEX) + MEMMAP_XSPI_XIP_BASE_ADDRESS;
		axi_crypto_otf_db.axi_crypto_config_data[i].addr_offset = *(p_index + AXI_CRYPTO_OFFSET_INDEX);

		p_index = p_index + AXI_CRYPTO_FIELDS_PER_SECTION; // Move the index pointer to the next section control block
	}

	return num_of_section;
}

/**
 * @brief	    function gets region_id ctl_mode: enable/disable and change the section's mode.
 * @return	    Crypto driver return code - see en_crypto_rc
 */
static uint32_t crypto_AXIcryptOTF_control_cmd(uint32_t region_id, short ctl_mode)
{
	uint32_t ret_code = CRYPTO_OK;
	uint32_t axi_control_cmd = BCM_SPK_PI_CONTROL_AXI_CRYPTO;
	uint32_t ctl_status = (axi_crypto_otf_db.axi_crypto_config_data[region_id].ctl & CRYPTO_AXI_OTF_CTRL_CLEAR) | ctl_mode; //calculate the new ctl status - key and control mode

	axi_crypto_otf_db.axi_crypto_config_data[region_id].ctl = ctl_status; //update struct
	
	hw_reg_write(BCM_BASE_ADDRESS + BCM_CMD_PARAM0_OFFSET, (uint32_t)region_id); //Region ID (from 0 to 7)
	hw_reg_write(BCM_BASE_ADDRESS + BCM_CMD_PARAM1_OFFSET, (uint32_t)ctl_status); //Enable (=1) or Disable (=0)
	
	HW_REG_FIELD_WRITE(BCM_BASE_ADDRESS, BCM_CMD, CMD, axi_control_cmd);

	ret_code = read_bcm_status();

    // clear command complete interrupt
    bcm_clear_cmd_cmplt_interrupt();

	return ret_code;
}

/**
 * @brief	    generic function for both functions: crypto_AXIcryptOTF_enable and crypto_AXIcryptOTF_disable
 * 				the function gets flash_address, finds the section in this address and change the control mode to ctl_mode
 * 				in flash_address == null: change all section control mode to ctl_mode
 * @return	    Crypto driver return code - see en_crypto_rc
 */
static uint32_t crypto_AXIcryptOTF_change_ctl_mode(uint32_t flash_address, short ctl_mode)
{
	uint32_t ret_code = CRYPTO_OK;
	short index;
	short section_index = AXI_CRYPTO_INVALID_SECTION;

	BCM_CLOCK_ENABLE(BCM_CLK)

	// if zero - enable all sections
	if (!(flash_address))
	{
		for (index = 0; index < axi_crypto_otf_db.num_of_sections; index++)
		{
			ret_code =  ret_code || crypto_AXIcryptOTF_control_cmd(index,ctl_mode);
		}
	}
	else
	{
		//check if the address in flash and in which section
		for (index = 0; index < axi_crypto_otf_db.num_of_sections; index++)
		{
			if (flash_address < axi_crypto_otf_db.axi_crypto_config_data[index].end_addr &&
				flash_address >= axi_crypto_otf_db.axi_crypto_config_data[index].start_addr)
				{
					section_index = index;
					break;
				}
		}
		/* print error and warning - currently not available

		if (section_index == AXI_CRYPTO_INVALID_SECTION) //if the adrees is not in any section - print warning
		{
			printf("Warning: this address is not in any section\n"); //check print
		}
		else if (axi_crypto_otf_db.axi_crypto_config_data[section_index].ctl == ctl_mode) //if the address is already in enabled section - print error
		{

			LOG_ERROR(LOG_MOD_CRYPTO, "Error: this address is already in %d ctl mode (disable = 0, enable = 1,)\n", ctl_mode);
		}
		*/
		if (section_index != AXI_CRYPTO_INVALID_SECTION)
		{			
			ret_code = crypto_AXIcryptOTF_control_cmd(section_index,ctl_mode); //enable the section that include the given address
		}
	}
	BCM_CLOCK_DISABLE(BCM_CLK)

	return ret_code;
}

/**
 * @brief	    Set low power configuration to secure
 * @return	    N/A
 */
static void crypto_lp_set_secure(void)
{
	int secure_value = 1;

//	aon_set_lpproc_secur_state(secure_value);		// enable this line and disable next one when APBL will contain the AON driver
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_CONFIG, LPP_SECURITY, secure_value);
}


//**************************** Function implementation ****************************

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_verify_image(uint32_t *p_addr_hdr_sig, uint32_t *p_addr_body, uint32_t img_size, en_crypto_image_type img_type)
{
	uint32_t ret_code = CRYPTO_FAIL;
	uint32_t bcm_image_type = 0;

	//p_utils_dbg_msg("crypto_verify_image: 0x%04X\n", img_type);	// Print APBL version number over UART1
	BCM_CLOCK_ENABLE(BCM_CLK)

	g_debug_vec = 0;
    // update CMD parameters
    hw_reg_write(BCM_BASE_ADDRESS + BCM_CMD_PARAM0_OFFSET, (uint32_t)p_addr_hdr_sig);
    hw_reg_write(BCM_BASE_ADDRESS + BCM_CMD_PARAM1_OFFSET, (uint32_t)p_addr_body);
    hw_reg_write(BCM_BASE_ADDRESS + BCM_CMD_PARAM2_OFFSET, img_size);

    switch (img_type)
    {
		case CRYPTO_M55_TF:
			bcm_image_type = BCM_PI_VERIFY_M55_TF;
			break;
		case CRYPTO_M4_TF:
			bcm_image_type = BCM_PI_VERIFY_M4_TF;
			break;
		case CRYPTO_LX7_TF:
			bcm_image_type = BCM_PI_VERIFY_LX7_TF;
			break;
		case CRYPTO_MODEL_TF:
			bcm_image_type = BCM_PI_VERIFY_MODEL_TF;
			break;
		default:
			//p_utils_dbg_msg("IMAGE_TYPE_NOT_SUPPORTED\n");
			break;
    }

    HW_REG_FIELD_WRITE(BCM_BASE_ADDRESS, BCM_CMD, CMD, bcm_image_type);

    // wait for the command to complete
	ret_code = read_bcm_status();

    // clear command complete interrupt
    bcm_clear_cmd_cmplt_interrupt();

    g_debug_vec |= (ret_code << 2);

    //p_utils_dbg_msg("APBL debug_vec 0x%04X\n",g_debug_vec);
    BCM_CLOCK_DISABLE(BCM_CLK)

#if CONFIG_MODULE_CRYPTO_STUBS
	return CRYPTO_OK;
#endif

    return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_is_secure_chip(void)
{
	uint32_t security_mode = 1; // secured

	if (crypto_db.otp_db.security_mode == SECURITY_MODE_UNSECURED)
	{
		security_mode = 0;
	}

	return security_mode;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_save_crypto_db_addr(void)
{
	/* save crypto_db address */
	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_SW_GENERIC3_OFFSET, (uint32_t)&crypto_db);
	return CRYPTO_OK;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_restore_crypto_db(void)
{
	/* save crypto_db address */
	uint32_t apbl_crypto_db;
	apbl_crypto_db = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_SW_GENERIC3_OFFSET);
	/* Sanity check added to prevent using the invalid or 32-bit unaligned address*/
	if ((apbl_crypto_db == 0U) || ((apbl_crypto_db & 0x3U) != 0U)) {
            return CRYPTO_FAIL;
	}
	memcpy(&crypto_db, (uint32_t *)apbl_crypto_db, sizeof(crypto_db));

	return CRYPTO_OK;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_init(void)
{
	uint32_t ret_code = CRYPTO_OK;

	// init crypto_db versions
	ret_code |= crypto_version_init();

	// init crypto_db with boot partition
	ret_code |= crypto_init_boot_partition();

	// init crypto_db secure mode
	ret_code |= crypto_secure_mode_init();
	
	// init 3 fields from otp
	ret_code |= crypto_otp_pmu_init();
	
	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_config_security_access(void)
{
	uint32_t ret_code = CRYPTO_OK;
	int32_t err = ARM_DRIVER_OK;

	// set LP security
	crypto_lp_set_secure();

#if CONFIG_MODULE_CRYPTO_SAU_CFG
	// set SAU
	crypto_sau_cfg();
#endif

#if CONFIG_MODULE_CRYPTO_PPC_CFG
	// set PPC
	err |= crypto_ppc_init_cfg();
#endif

#if CONFIG_MODULE_SACFG_ENABLED
    // set all MSC (master security controller) from non-secure to secure mode;
    hw_reg_write(SACFG_BASE_ADDRESS + SACFG_NSMSCEXP_OFFSET, 0);
#endif

#if CONFIG_MODULE_CRYPTO_MPC_CFG
	// set MPC
	err |= crypto_mpc_init_cfg();
#endif

	if (err != ARM_DRIVER_OK)
	{
		ret_code = CRYPTO_FAIL;
	}

	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_get_calibration_regs(uint32_t *prc_cal, uint32_t *bg_cal, uint32_t *buck_cal)
{
	uint32_t ret_code = CRYPTO_OK;

	// write 3 register with values from OTP
	*prc_cal  = crypto_db.otp_db.pmu_prc_cal; 
	*bg_cal   = crypto_db.otp_db.pmu_bg_cal;
	*buck_cal = crypto_db.otp_db.pmu_buck_cal;

	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_AXIcryptOTF_init(st_nvm_security* st_regions_param)
{
	uint32_t num_of_regions;
	uint32_t ret_code = CRYPTO_OK;

	BCM_CLOCK_ENABLE(BCM_CLK)
	CACHE_DISABLE(CACHE_TYPE_DATA)

	num_of_regions = init_axi_crypto_sections_arr(st_regions_param);

	if (num_of_regions > 0) // for non-secure images we skip BCM 
	{
		axi_crypto_otf_db.num_of_sections = num_of_regions;

		hw_reg_write(BCM_BASE_ADDRESS + BCM_CMD_PARAM0_OFFSET, axi_crypto_otf_db.num_of_sections);
		hw_reg_write(BCM_BASE_ADDRESS + BCM_CMD_PARAM1_OFFSET, (uint32_t)&axi_crypto_otf_db.axi_crypto_config_data);
		// build array in length 8 of the struct (init first enter os struct), prepare 2 parameters and write to HW, ass wait

		HW_REG_FIELD_WRITE(BCM_BASE_ADDRESS, BCM_CMD, CMD, BCM_SPK_PI_CONFIG_AXI_CRYPTO);

		// wait for the command to complete
		ret_code = read_bcm_status();

		// clear command complete interrupt
		bcm_clear_cmd_cmplt_interrupt();
	}

	BCM_CLOCK_DISABLE(BCM_CLK)
	CACHE_ENABLE(CACHE_TYPE_DATA)

	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_AXIcryptOTF_enable(uint32_t flash_address)
{
	uint32_t ret_code = CRYPTO_OK;
	uint32_t ctl_mode = CRYPTO_AXI_OTF_ENABLE;

	ret_code = crypto_AXIcryptOTF_change_ctl_mode(flash_address, ctl_mode);

	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_AXIcryptOTF_disable(uint32_t flash_address)
{
	uint32_t ret_code = CRYPTO_OK;
	uint32_t ctl_mode =  CRYPTO_AXI_OTF_DISABLE;

	ret_code = crypto_AXIcryptOTF_change_ctl_mode(flash_address, ctl_mode);

	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_get_random_number(uint32_t p_rnd_num[RANDOM_NUMBER_ARRAY_SIZE])
{
	uint32_t ret_code = CRYPTO_OK;
	uint32_t get_random_number_cmd = BCM_PI_GET_RANDOM_NUMBER;

	BCM_CLOCK_ENABLE(BCM_CLK)

	HW_REG_FIELD_WRITE(BCM_BASE_ADDRESS, BCM_CMD, CMD, get_random_number_cmd);

	ret_code = read_bcm_status();

	p_rnd_num[0] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS0_OFFSET);
	p_rnd_num[1] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS1_OFFSET);
	p_rnd_num[2] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS2_OFFSET);
	p_rnd_num[3] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS3_OFFSET);
	p_rnd_num[4] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS4_OFFSET);
	p_rnd_num[5] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS5_OFFSET);
	p_rnd_num[6] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS6_OFFSET);
	p_rnd_num[7] = hw_reg_read(BCM_BASE_ADDRESS + BCM_CMD_STATUS7_OFFSET);

    // clear command complete interrupt
	bcm_clear_cmd_cmplt_interrupt();

	BCM_CLOCK_DISABLE(BCM_CLK)

	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_reseed_rng(void)
{
	uint32_t ret_code = CRYPTO_OK;
	uint32_t reseed_rng_cmd = BCM_PI_RESEED_RNG;

	BCM_CLOCK_ENABLE(BCM_CLK)

	HW_REG_FIELD_WRITE(BCM_BASE_ADDRESS, BCM_CMD, CMD, reseed_rng_cmd);

	ret_code = read_bcm_status();

    // clear command complete interrupt
    bcm_clear_cmd_cmplt_interrupt();

    BCM_CLOCK_DISABLE(BCM_CLK)

	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_update_otp_version(int8_t update_boot, int8_t update_bl, int8_t update_tf, int8_t update_nspe, int8_t* p_status)
{
	uint32_t ret_code = CRYPTO_OK;
	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    Crypto driver return code - see en_crypto_rc
 */
uint32_t crypto_update_boot_partition_indicator_otp(void)
{
	uint32_t ret_code = CRYPTO_OK;
	return ret_code;
}

/**
 * @brief	    full description at crypto.h
 * @return	    return the current boot partition from the OTP.
 */
en_crypto_spk_indicator crypto_get_boot_partition(void)
{
	return crypto_db.otp_boot_partition;
}
