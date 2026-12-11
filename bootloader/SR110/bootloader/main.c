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
 * @file main.c
 *
 * @brief This file contains the Bootloader main implementation
 *
 * @details Implementation of a basic power-up sequence of busses, PLL,
 * 			clock setting and boot procedures from Flash memory or External
 * 			Host.
 */

//****************************** Include files *********************************
// Type Definitions
#include "typedefs.h"
// internal common definitions
#include "internal_common.h"
// Devices
#include "dev_xspi.h"
#include "dev_i2cs.h"
#include "dev_i3cs.h"
#include "dev_spis.h"
#include "dev_uart.h"
// Security
#include "crypto.h"
// Operation Code
#include "opcodes.h"
// Utilities
#include "utils.h"
// Flash Services
#include "xspi_flash_srv.h"
// Hardware Registers
#include "aon_por_registers.h"
#include "aon_main_registers.h"
#include "global_registers.h"
// Hardware Macros
#include "hw_reg_macro.h"
// Clock Driver
#include "clk.h"
//
#include "fw_update.h"
#include "nvm.h"
#include "region_limits.h"
#include "app_hook.h"

//**************************** Macro definitions *******************************

// macro to holds a list of specific device functions
#define DEV_FUNC_LIST(x) { 	dev_i3cs_##x, 	\
							dev_i2cs_##x, 	\
							dev_spis_##x,	\
							dev_uart_##x,	\
							dev_xspi_##x }

// vm0 offset for intermediate buffer for security
#define VM0_IM_BUFFER_OFFSET 0x00013000

// AON_MEM
#define AON_MEM_BASE_ADDRESS 			(0x50352000)
#define DUMP_MEM_ADDR_OFFSET			(0x10)
#define RAM_DUMP_OFFSET					(0x10)
#define MINI_DUMP_OFFSET				(0x10)
#define CORE_DUMP_OFFSET				(0x10)
#define M55_SW_RST_CAUSE_OFFSET			(0x14)
#define BCM_BOOT_FLASH_STS_OFFSET 		(0x30)
// Security status for boot from flash
#define BCM_BOOT_FLASH_SPK_FAIL 		(0x6662666F) // BCM boot from flash SPK failure
#define BCM_BOOT_FLASH_APBL_FAIL 		(0x4C424442) // BCM boot from flash APBL failure
#define BCM_BOOT_FLASH_PASS 			(0x00000000) // BCM boot from flash success
// Reset Cause Offsets
#define TRACK_RST_CAUSE_FLASH_OFFSET	(0x1FF000)
#define TRACK_RST_CAUSE_RAM_OFFSET 		(0x33FFFFFF - 0xFFF)

#define APBL_VER_MAGIC_VAL              (0x4150424C)  //APBL magic word (this is the ASCI value for 'APBL') 
//
#define SYNC_WORD 						(0x5A5B)
#define WAIT_NOP_ANALOG_CALIB 			(1000)
// SW Reset Cause
#define M55_SW_RST_CAUSE_WD_SECURE 		(0x01)
#define M55_SW_RST_CAUSE_WARM_BOOT 		(0x02)
//
#define CHUNK_SIZE_IN_BYTES 			(512)
//
#define MAX_XSPI_BAILOUT_NUM 			(1)
//
#define UART0_CORE_CLK_RATE 			(50000000)
///                                    * [2:0]: EMA=011   
///                                    * [4:3]: EMAW = 01 
///                                    * [5]: EMAS=0          
///                                    * [6]: RAWL=0          
///                                    * [8:7]: RAWLM=00  
///                                    * [9]: WABL=1      
///                                    * [11:10]: WABLM=00
#define UCTRL0_RF1P_HDE 				((3<<0) | (1<<3) | (0<<5) | (0<<6) | (0<<7) | (1<<9) | (0<<10))
///                                    * [1:0]:  RTSEL = 10 (EMA[1:0])
///                                    * [3:2]: PTSEL = 10 (KEN,EMA[2])
///                                    * [5:4]: TRB = 00

#define UCTRL0_ROM 						((2<<0) | (2<<2) | (0<<4))
///                                    * [2:0]: EMAA=011       
///                                    * [5:3]: EMAB = 011     
///                                    * [6]: EMAS=0           
///                                    * [7]: WABL=1           
///                                    * [9:8]: WABLM=00       
///                                    * [11:10]: EMAWA=10     
///                                    * [13:12]: EMAWB=10     

#define UCTRL0_SRDP_HDE					((3<<0) | (3<<3) | (0<<6) | (1<<7) | (0<<8) | (2<<10) | (2<<12))
///                                    * [2:0]: EMA=010          
///                                    * [4:3]: EMAW = 00        
///                                    * [5]: EMAS=0             
///                                    * [6]: RAWL=1             
///                                    * [8:7]: RAWLM=01         
///                                    * [9]: WABL=1             
///                                    * [12:10]: WABLM=000      
///                                    * [13]: STOV=0                    

#define UCTRL1_SR1P_UHDE				((2<<0) | (0<<3) | (0<<5) | (1<<6) | (1<<7) | (1<<9) | (0<<10) | (0<<13))
///                                    * [2:0]: EMAA=011  
///                                    * [5:3]: EMAB = 011
///                                    * [6]: EMASA=0     
///                                    * [7]: WABL=0      
///                                    * [9:8]: WABLM=00  
///                                    * [10]: STOV=0
#define UCTRL1_RF2P_HD2C 				((3<<0) | (3<<3) | (0<<6) | (0<<7) | (0<<8) | (0<<10))

#define VCORE_900MV_WAIT_NOP 6000

/**
 * @struct
 * @brief Always ON Memory parameters
 *
 */
typedef struct
{
	uint32_t BCM_ROM_address_of_SPK_image_in_LP_PROC;
	uint32_t BCM_SPK_address_of_APBL_image_in_LP_PROC;
	uint32_t BCM_Boot_partition_Info;
	uint32_t BCM_RESERVED_1;
	uint32_t M55_SW_update_flags;
	uint32_t M55_SW_reset_cause;
	uint32_t M55_RESERVED_1;
	uint32_t M55_RESERVED_2;
	uint32_t M4_WD;
	uint32_t M4_SW_reset_cause;
	uint32_t M4_RESERVED_1;
	uint32_t M4_RESERVED_2;
	uint32_t BCM_AON_GP_SW_Cache;
	uint32_t PM_RESERVED_1;
	uint32_t PM_RESERVED_2;
	uint32_t PM_RESERVED_3;
	uint32_t PM_RESERVED_5;
	uint32_t APBL_VER_MAGIC;
	uint32_t APBL_VER_NUMBER;
}st_AON_PARAMS;

#define M55_APBL_VER_MAGIC_OFFSET			(0x44)    //offset of the APBL magic number variable in the AON struct  
#define M55_APBL_VER_NUMBER_OFFSET			(0x48)    //offset of the APBL version number in the AON struct  

/**
 * @struct
 * @brief Boot API Command Sub Header
 *
 */
typedef struct
{
	uint16_t 	sync_word;
	uint8_t 	srv_id;
	uint8_t 	op_code;
}st_BOOT_API_CMD_HDR;

/**
 * @struct
 * @brief Boot API Command Header
 *
 */
typedef struct
{
	st_BOOT_API_CMD_HDR hdr;
	uint32_t 			RESERVED_1;
	uint32_t 			RESERVED_2;
	uint32_t 			RESERVED_3;
	uint32_t 			RESERVED_4;
	uint32_t 			RESERVED_5;
	uint32_t 			RESERVED_6;
	uint32_t 			RESERVED_7;
}st_BOOT_API_GEN_CMD;

/**
 * @struct
 * @brief Boot API Command Header for opcode 0x12 and 0x13
 *
 */
typedef struct
{
	st_BOOT_API_CMD_HDR hdr;
	uint32_t 			RESERVED_1;
	uint32_t 			num_words_1;
	uint32_t 			num_words_2;
	uint32_t 			exe_addr;
	uint32_t 			im_addr;
	uint32_t 			img_type;
	uint32_t 			flags;
}st_BOOT_API_DWLD_SCR_IMG_CMD;

/**
 * @struct
 * @brief Boot API Command Header for opcode 0x0C
 *
 */
typedef struct
{
	st_BOOT_API_CMD_HDR hdr;
	uint32_t 			RESERVED_1;
	uint32_t 			address;
	uint32_t 			RESERVED_3;
	uint32_t 			RESERVED_4;
	uint32_t 			RESERVED_5;
	uint32_t 			RESERVED_6;
	uint32_t 			RESERVED_7;
}st_BOOT_API_RUN_IMG_CMD;

/**
 * @union
 * @brief Union type to access the OTP PRC_CAL reg
 *
 */
typedef union
{
  struct
  {
    uint32_t hprc_csel:6;   // bit: 0..5
    uint32_t reserved1:4;   // bit: 6..9
    uint32_t hprc_calib:1;  // bit: 10
    uint32_t lprc_ibias:3;  // bit: 11..13
    uint32_t lprc_csel:4;   // bit: 14..17
    uint32_t lprc_calib:1;  // bit: 18
    uint32_t reserved2:13;  // bit: 19..31
  } bits;                   // Structure used for bit  access
  uint32_t word;            // Type      used for word access
} PRC_OTP;

/**
 * @union
 * @brief Union type to access the OTP BUCK_CAL reg.
 *
 */
typedef union
{
  struct
  {
    uint32_t onTimerDac:5;  // bit: 0..4
    uint32_t offTimerDac:5; // bit: 5..9
    uint32_t BUCK_calib:1;  // bit: 10
    uint32_t reserved1:21;  // bit: 11..31
  } bits;                   // Structure used for bit  access
  uint32_t word;            // Type      used for word access
} BUCK_OTP;

/**
 * @union
 * @brief Union type to access the OTP BG_CAL reg.
 *
 */
typedef union
{
  struct
  {
    uint32_t por_vbg_buf_div_trim:5; // bit: 0..4
    uint32_t reserved1:5;            // bit: 5..9
    uint32_t PMU_calib:1;            // bit: 10
    uint32_t reserved2:5;            // bit: 11..15
    uint32_t vout_calib:5;           // bit: 16..20
    uint32_t reserved3:3;            // bit: 21..23
    uint32_t vdd_ana_ldo_trim:4;     // bit: 24..27
    uint32_t vdd_aon_ldo_trim:4;     // bit: 28..31
  } bits;                            // Structure used for bit  access
  uint32_t word;                     // Type      used for word access
} PMU_OTP;

/**
 * @struct
 * @brief Calibration Parameters
 *
 */
typedef struct
{
	PRC_OTP 	PRC_CAL;
	PMU_OTP 	PMU_CAL;
	BUCK_OTP 	BUCK_CAL;
}st_CALIB_PARAMS;

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
t_st_M55_BOOT_ROM_INFO g_st_boot_rom_info; 	// holds info passed from M55 BootROM into APBL during boot from External Host
static st_AON_PARAMS g_st_aon_params;		// holds the AlwaysOn memory parameters
static uint8_t attempt_num = 0; 			// holds the bailout attempt number
static uint32_t g_jump_addr = 0;			// Target FW entry point address
static st_nvm_fw g_st_nvm_fw = {0};
uint32_t g_flash_offset; 					// holds the flash offset (in bytes) in case of boot from flash

// Pointers for a device interface functions
uint32_t 	(*g_fp_dev_open)		(void*); 			// Interface initialization
uint32_t 	(*g_fp_dev_close)		(void); 			// Interface de-initialization
void		(*g_fp_dev_tx_data)		(void*, uint32_t); 	// Write num of bytes into the interface Tx FIFO
uint32_t 	(*g_fp_dev_rx_byte)		(void); 			// Read byte from the interface Rx FIFO
uint32_t 	(*g_fp_dev_rx_word)		(void); 			// Read 4bytes from the interface Rx FIFO

// Interface functions table per device
static uint32_t (*g_dev_open_tbl[DEVICE_MAX])		(void*) 			= DEV_FUNC_LIST(open);
static uint32_t (*g_dev_close_tbl[DEVICE_MAX])		(void) 				= DEV_FUNC_LIST(close);
static void 	(*g_dev_tx_data_tbl[DEVICE_MAX])	(void*, uint32_t) 	= DEV_FUNC_LIST(tx_data);
static uint32_t (*g_dev_rx_byte_tbl[DEVICE_MAX])	(void) 				= DEV_FUNC_LIST(rx_byte);
static uint32_t (*g_dev_rx_word_tbl[DEVICE_MAX])	(void) 				= DEV_FUNC_LIST(rx_word);

// Opcodes table
static void (*g_opcode_tbl[])(void) = { NULL,									// op-code 0x01: Place Holder
										NULL, 									// op-code 0x02: Place Holder
										NULL, 									// op-code 0x03: Place Holder
										NULL,									// op-code 0x04: Place Holder
										NULL, 									// op-code 0x05: Place Holder
										NULL,									// op-code 0x06: Place Holder
										NULL,									// op-code 0x07: Place Holder
										NULL,									// op-code 0x08: Place Holder
										NULL,									// op-code 0x09: Place Holder
										p_opcode_rd_ver,						// op-code 0x0A: Read Boot ROM version
										NULL,									// op-code 0x0B: Place Holder
										p_opcode_run_img,						// op-code 0x0C: Run APBL Image
										p_opcode_run_img,						// op-code 0x0D: Run FW Image
										p_opcode_flash_srv,						// op-code 0x0E: Flash Operations
										NULL,									// op-code 0x0F: Place Holder
										NULL,									// op-code 0x10: Place Holder
										NULL, 									// op-code 0x11: Download SPK - not relevant for APBL
										p_opcode_dwnld_secure_img_dec_ip,		// op-code 0x12: Download Secure Img xip
										p_opcode_dwnld_secure_img_dec_not_ip}; 	// op-code 0x13: Download Secure Img not xip

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
static void 	p_get_boot_rom_info				(t_st_M55_BOOT_ROM_INFO *p_rom_hdr);
static void 	p_ext_host_cmd_parser			(void);
static void 	p_rd_sync_hdr					(void);
static void 	p_dev_set_funcs					(t_en_DEVICE en_selected_if);
static void 	p_xspi_bailout					(t_en_DEVICE en_selected_if);
static void 	p_rst_cause_handler				(void);
static void 	p_m4_wd_rst_handler				(void);
static void 	p_m55_wd_rst_handler			(void);
static void 	p_bcm_rst_handler				(void);
static void 	p_sw_rst_handler				(void);
static void 	p_hw_pad_rst_handler			(void);
static void 	p_por_rst_handler				(void);
static void 	p_ram_dump_handler				(void);
static void 	p_get_aon_params				(st_AON_PARAMS *aon_mem);
static void 	p_boot_src_handler				(void);
static void 	p_boot_from_flash_handler		(void);
static void 	p_boot_from_ext_host_handler	(void);
static void 	p_flash_cmd_parser				(void);
static uint32_t p_dwnld_secure_img_dec_ip		(st_BOOT_API_DWLD_SCR_IMG_CMD *cmd);
static uint32_t p_dwnld_secure_img_dec_not_ip	(st_BOOT_API_DWLD_SCR_IMG_CMD *cmd);
static void 	p_run_img						(st_BOOT_API_RUN_IMG_CMD *cmd);
static void 	p_set_analog_calib_params		(st_CALIB_PARAMS *params);
static void 	p_handle_sw_rst_wd_secure		(void);
static void 	p_handle_sw_rst_warm_boot		(void);
static void 	p_adjust_uart_core_clk			(void);
static uint32_t	p_set_clk_cfg					(en_clk_pll_config config);
static uint32_t p_rd_opcode						(void);
static uint32_t p_get_boot_src					(void);
static bool 	p_is_pll_strap					(void);
static void 	p_rwtc_cfg_0p9					(void);
static void 	p_set_vcore_900mV				(void);
static void 	p_handle_spk_update				(void);
static void 	p_handle_apbl_update			(void);
static uint32_t	p_apbl_post						(void);
static uint32_t p_get_primary_slot_offset		(uint32_t image_id);
static void 	p_swap_slots					(uint32_t image_id);
static uint32_t xspic_update_verification_offset(void);
static void 	p_set_ocd_limit					(void);

void xspic_fetch_from_flash_dma(uint32_t chunk_size_in_bytes,
								   uint32_t total_size_in_bytes,
								   uint32_t *src_flash_offset_in_bytes,
								   uint32_t *dst_addr);

static bool wake_from_hibernation(void);
/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

// _weak it basically means that if you (the coder) do not define it, it is defined here.
//  NOTE: 	This function Should not be modified, when it is needed, the track_reset_cause
// 			could be implemented in other places:
//			1.	For platforms with flash, this can write to a flash address and increment the count corresponding to a particular cause.
//			2.	For platforms without flash ( only with host interfaces) this can update a RAM area ( NOINIT area, which is neither initialized by Boot loader or firmware) and later the host can query and take that information.
__attribute__((weak)) void track_reset_cause(uint32_t addr, uint32_t cause) {}

#if !defined(__ARMCC_VERSION)

__attribute__((cmse_nonsecure_entry))

void dummy_veneer(void){	

}

#endif

/**
 * @fn int main(int, char*[])
 * @brief Application entry point
 *
 * @param argc
 * @param argv
 * @return Should not return (an endless loop)
 */
int main(int argc, char *argv[])
{
	st_CALIB_PARAMS calib_params;
	uint32_t rc = CRYPTO_OK;
	uint32_t apbl_ver_number;
	uint32_t apbl_magic_number;

	HW_REG_FIELD_WRITE(	AON_MAIN_BASE_ADDRESS, 									// disable Timer1 before SDK is up
						AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL,
						ENABLE_TIMER1,
						0);
	p_get_aon_params(&g_st_aon_params); 										// Read AON_MEM parameters
	// Save APBL version number in AON memory for later use by the FW
	apbl_ver_number = p_opcode_get_apbl_ver();
	apbl_magic_number = APBL_VER_MAGIC_VAL;
	hw_reg_write(AON_MEM_BASE_ADDRESS + M55_APBL_VER_NUMBER_OFFSET, apbl_ver_number);     //write version number in AON memory
	hw_reg_write(AON_MEM_BASE_ADDRESS + M55_APBL_VER_MAGIC_OFFSET, apbl_magic_number);   //write magic number to indicate version number is valid

	p_rst_cause_handler();														// Handle Reset Cause
	rc = crypto_init(); 														// Init crypto driver
	if (CRYPTO_OK == rc)
	{
		rc = crypto_config_security_access();									// Set MPC, PPC and SAU
		if (CRYPTO_OK == rc)
		{
			if (p_is_pll_strap())												// is it strap with PLL?
			{
				rc = crypto_get_calibration_regs(&calib_params.PRC_CAL.word, 	// Get calib params (ask BCM for the calibration data for HPRC, LPRC and Buck)
												 &calib_params.PMU_CAL.word,
												 &calib_params.BUCK_CAL.word);
				if (CRYPTO_OK == rc)
				{
					p_set_analog_calib_params(&calib_params); 					// Set calib params into analog regs
					p_rwtc_cfg_0p9();											// Change EMA values to 0.9 via RWTC (Read Write Timing control) configuration to 0.9V prior to clock increasing
					p_set_vcore_900mV();										// Set output level into 900mV
					rc = p_set_clk_cfg(CLK_PLL_CFG_HIGH); 						// Switch CPU_CLK into 400Mhz
					p_set_ocd_limit(); 											//
				}
			}
			else
			{
				rc = p_set_clk_cfg(CLK_PLL_CFG_OFF);							// Run from XTAL (24MHz)
			}
			if (ARM_DRIVER_OK == rc)
			{
				rc = p_app_hook();                                              // App hook to configure Camera or any other device prior to SDK boot
				p_boot_src_handler();											// Handle Boot Source
			}
		}
	}

	// Shouldn't get into here ...
	return 0;
}


/**
 * @fn bool is_exe_adr_TCM(uint32_t exe_addr)
 * @brief
 *
 * @return
 */
static bool p_is_exe_adr_TCM(uint32_t exe_addr)
{
	bool b_ret_val = false;

	if ( (exe_addr >= ITCM_BASE_ADDRESS  &&  exe_addr <= ITCM_END_ADDRESS)
			||
		 (exe_addr >= DTCM_BASE_ADDRESS  &&  exe_addr <= DTCM_END_ADDRESS)	)

		b_ret_val = true;

	return b_ret_val ;
}


/**
 * @fn bool p_is_pll_strap(void)
 * @brief
 *
 * @return
 */
static bool p_is_pll_strap(void)
{
	uint32_t test_val = 0, strap0_val = 0;
	bool b_ret_val = true;

	test_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, TEST);
	strap0_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, STRAP0);
	b_ret_val = ((0 == strap0_val) && test_val) ? true : false;
	return b_ret_val;
}

/**
 * @fn void p_boot_src_handler(void)
 * @brief Branch to Boot from Flash or Boot from External Host according to strap pins value
 *
 */
static void p_boot_src_handler(void)
{
	if (p_is_pll_strap()) 																				// is it strap with PLL?
	{
		p_adjust_uart_core_clk();																		// adjust uart0 and uart1 core clocks
	}
	(BOOT_SRC_FLASH == p_get_boot_src()) ? p_boot_from_flash_handler() : p_boot_from_ext_host_handler();// Get Boot Source by reading the Boot Strap register
}

/**
 * @fn void p_boot_from_flash_handler(void)
 * @brief Handle Boot From Flash
 *
 */
static void p_boot_from_flash_handler(void)
{
	uint32_t rc = ARM_DRIVER_OK;

	g_st_boot_rom_info.device = DEVICE_XSPI;									// Overwrite the info we read from Boot ROM with xSPI device
	rc = dev_xspi_open((void*)NULL);											// Init the xSPI
	if (ARM_DRIVER_OK == rc) 													// check rc
	{
		rc = nvm_get_data(&g_st_nvm_fw); 										// get nvm data from flash
		if (NVM_RC_OK == rc) 													// check rc
		{
			g_flash_offset = p_get_primary_slot_offset(FW_UPDATE_IMG_TYPE_SDK); // get flash offset from primary slot
			rc = crypto_AXIcryptOTF_init(&g_st_nvm_fw.data.security);			// init AXI OTF
			if (CRYPTO_OK == rc)
			{
				p_handle_spk_update(); 											// handle SPK update
				p_handle_apbl_update(); 										// handle APBL update
				p_flash_cmd_parser();											// execute Flash commands in an endless loop
			}
		}
	}
	p_xspi_bailout(DEVICE_I2CS); 												// Should not getting into here... otherwise it means Boot from Flash has failed.
}

/**
 * @fn void p_boot_from_ext_host_handler(void)
 * @brief Handle Boot from External Host
 *
 */
static void p_boot_from_ext_host_handler(void)
{
	uint32_t u32_ret_val = APBL_RC_OK;

	p_get_boot_rom_info(&g_st_boot_rom_info);									// Get the selected interface
	p_dev_set_funcs(g_st_boot_rom_info.device); 								// Set interface funcs
#if MANUAL_CHIP_SABRE_C0
	p_opcode_gen_tx_msg(OPCODE_DWNLD_SCR_IMG_DEC_IP, &u32_ret_val, sizeof(uint32_t)); 	// Generate SUCCESS respond (for opcode 0x12) towards Host (which is pending on respond)
#else
	p_opcode_gen_tx_msg(OPCODE_RUN_APBL_IMG, &u32_ret_val, sizeof(uint32_t)); 	// Generate SUCCESS respond (for opcode 0x0C) towards Host (which is pending on respond)	
#endif
	p_ext_host_cmd_parser();													// Execute External Host commands in an endless loop
}

/**
 * @fn uint32_t p_get_boot_src(void)
 * @brief Read the boot source (based on Boot Strap register)
 *
 * @return BOOT_FLASH(0x00) or BOOT_EXT_HOST(0x01)
 */
static uint32_t p_get_boot_src(void)
{
	uint32_t u32_val = 0, ret_boot_src = BOOT_SRC_FLASH;

	u32_val = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_BOOTSTRAP_OFFSET); 										// Read the Global Boot Strap register value
	if ((BOOT_PLL_QSPI == (u32_val & BOOT_SRC_MASK)) 	||
		(BOOT_PLLBYP_QSPI == (u32_val & BOOT_SRC_MASK))) 														// Boot from Flash strap
	{
		if (BCM_BOOT_FLASH_SPK_FAIL ==  g_st_aon_params.BCM_AON_GP_SW_Cache || 
		    BCM_BOOT_FLASH_APBL_FAIL == g_st_aon_params.BCM_RESERVED_1)									// Do we get fail indication from BCM
		{
			ret_boot_src = BOOT_SRC_EXT_HOST;																	// BCM failed to load APBL, lets continue in Ext Mode
		}
	}
	else																										// Boot from Ext Host
	{
		ret_boot_src = BOOT_SRC_EXT_HOST;
	}

	return ret_boot_src;
}

/**
 * @fn uint32_t p_set_clk_cfg(en_clk_pll_config)
 * @brief Set the clock tree according to a given configuration
 *
 * @param config - PLL configuration (OFF, LOW, MID, HIGH)
 * @return
 */
static uint32_t p_set_clk_cfg(en_clk_pll_config config)
{
	uint32_t ret_code = ARM_DRIVER_OK;

	ret_code = clk_init_tree(config);

	return ret_code;
}

/**
 * @fn void p_get_boot_rom_info(t_st_ROM_HDR*)
 * @brief Read the Boot ROM Header through Generic3 register
 *
 * @param p_rom_hdr - Pointer for ROM Header parameter structure
 */
static void p_get_boot_rom_info(t_st_M55_BOOT_ROM_INFO *p_rom_hdr)
{
	uint32_t serial_data[4] = {0, 0, 0, 0};
	uint32_t u32_val = 0;

	u32_val = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_SW_GENERIC3_OFFSET); // Read Generic3 data
	serial_data[0] = (u32_val & 0xFF000000) >> 24; 							// Extract higher byte as device type
	serial_data[1] = (u32_val & 0x00FF0000) >> 16; 							// Extract next byte as param_1
	serial_data[2] = (u32_val & 0x0000FF00) >> 8; 							// Extract next byte as param_2
	serial_data[3] = (u32_val & 0x000000FF); 								// Extract next byte as param_3
	*p_rom_hdr = *(t_st_M55_BOOT_ROM_INFO*)serial_data; 					// Write extracted data into given pointer
}

/**
 * @fn void p_flash_cmd_parser(void)
 * @brief Command parser for Boot from Flash
 *
 */
static void p_flash_cmd_parser(void)
{
	st_BOOT_API_GEN_CMD cmd;
	uint32_t rc = CRYPTO_OK;
	st_nvm_fw_update_component *p_component = &g_st_nvm_fw.data.sw_update.components[FW_UPDATE_IMG_TYPE_SDK];
	st_nvm_fw_update_component *p_tmp_component;

	while (1)
	{
		xspic_fetch_from_flash_direct(sizeof(st_BOOT_API_GEN_CMD), sizeof(st_BOOT_API_GEN_CMD), &g_flash_offset, (uint32_t*)&cmd); 			// Read the next command header from flash
		if (SYNC_WORD != cmd.hdr.sync_word) 																								// Get out of here if sync word hasn't been found ...
		{
			rc = CRYPTO_FAIL;
			goto exit_err;
		}

		switch (cmd.hdr.op_code)
		{
			case OPCODE_DWNLD_SCR_IMG_DEC_IP: 		rc = p_dwnld_secure_img_dec_ip((st_BOOT_API_DWLD_SCR_IMG_CMD*)&cmd);  		break; 		// Handle Download Secure Image, Decryption in place  		(0x12)
			case OPCODE_DWNLD_SCR_IMG_DEC_NOT_IP: 	rc = p_dwnld_secure_img_dec_not_ip((st_BOOT_API_DWLD_SCR_IMG_CMD*)&cmd); 	break; 		// Handle Download Secure Image, Decryption not in place 	(0x13)

			// below two opcodes are not much relevant for flash boot in secure mode (keep it only for backward computability)
			case OPCODE_RUN_APBL_IMG:
			case OPCODE_RUN_FW_IMG:					p_run_img((st_BOOT_API_RUN_IMG_CMD*)&cmd);									break; 		// Handle Run Image 										(0x0C)
			default: 																											break;		// Un-supported opcode
		}
exit_err:
		if (CRYPTO_OK != rc)																												// in-case of failure crypto respond, get out of here...
		{
			if (p_component->state == FW_UPDATE_STATE_STAGED) 																				// do we came here from component state of STAGED?
			{
				p_component->state = FW_UPDATE_STATE_FAILED; 																				// set component state into FAILED
				g_st_nvm_fw.data.sw_update.state = FW_UPDATE_STATE_FAILED; 																	// set global state into FAILED
				p_component->failure_cause = FW_UPDATE_RC_DECRYPTION_ERR; 																	// set component failure case
				g_st_nvm_fw.data.sw_update.failure_cause = FW_UPDATE_RC_DECRYPTION_ERR;														// set global failure case
				for (int i = 0; i < g_st_nvm_fw.data.sw_update.num_components; i++)
				{
					p_tmp_component = &g_st_nvm_fw.data.sw_update.components[i];
					if (p_tmp_component->state == FW_UPDATE_STATE_STAGED)
					{
						p_tmp_component->state = FW_UPDATE_STATE_FAILED; 																	// set component state into FAILED
					}
				}
				rc = nvm_set_data(&g_st_nvm_fw); 																							// write nvm data to flash
			}
			break;
		}
	}
	// Should not getting into here... otherwise it means Boot from Flash has failed.
}

/**
 * @fn void p_ext_host_cmd_parser(void)
 * @brief Command parser for Boot from External Host
 *
 */
static void p_ext_host_cmd_parser(void)
{
	uint32_t u32_val = 0;

	while (1)
	{
		if(g_st_boot_rom_info.device != DEVICE_I3CS)
		{
			p_rd_sync_hdr();								// Read 2-Bytes as Sync Header
			u32_val = p_rd_opcode();						// Read Opcode
		}
		else												// I3CS returned 4-Bytes thus threat it differently
		{
			u32_val = dev_i3cs_rx_word();					// Read 4-Bytes from I3C fifo
			if ((u32_val & 0xFFFF) != CMD_SYNC) continue;	// Keep reading till Sync Header is found
			u32_val = (u32_val & 0xFF000000) >> 24;			// Read Opcode
		}

		// Getting here means we have read Sync Header and Opcode bytes via the selected interface

		if ((OPCODE_RD_VER == u32_val) 					||	// Filter out unsupported opcodes
			(OPCODE_SET_JUMP_ADDR == u32_val) 			||
			(OPCODE_RUN_FW_IMG == u32_val) 				||
#if !MANUAL_CHIP_SABRE_C0
			(OPCODE_RUN_APBL_IMG == u32_val) 			||
#endif
			(OPCODE_FLASH_SRV == u32_val) 				||
			(OPCODE_DWNLD_SPK_IMG == u32_val) 			||
			(OPCODE_DWNLD_SCR_IMG_DEC_IP == u32_val) 	||
			(OPCODE_DWNLD_SCR_IMG_DEC_NOT_IP == u32_val))
		{
			g_opcode_tbl[u32_val - 1]();					// Execute the given Opcode
		}
	}
}

/**
 * @fn void p_rd_sync_hdr(void)
 * @brief Sync Header validity with "moving/sliding window" (blocking as long as the Sync Header is not valid).
 *
 */
static void p_rd_sync_hdr(void)
{
	uint32_t u32_val1;
	uint32_t u32_val2;

	u32_val1 = g_fp_dev_rx_byte(); 							// Read first Byte
	while (1)												// will break the loop only with expected Sync Header of 0x5B5A
	{
		u32_val2 = g_fp_dev_rx_byte();						// Read the next Byte
		if ((0x5b == u32_val1) && (0x5a == u32_val2))		// Break on getting 0x5B5A
			break;
		else 												// Continue reading from the interface
		{
			u32_val1 = g_fp_dev_rx_byte();					// Read the next Byte
			if ((0x5b == u32_val2) && (0x5a == u32_val1))	// Break on getting 0x5B5A
				break;
		}
	}
}

/**
 * @fn uint32_t p_rd_opcode(void)
 * @brief Read Boot API Opcode number
 *
 * @return Boot API Opcode number
 */
static uint32_t p_rd_opcode(void)
{
	uint32_t u32_val = g_fp_dev_rx_byte();				// Read 1st byte as Service ID
	u32_val = ((u32_val << 8) | (g_fp_dev_rx_byte())); 	// Read the next byte as Opcode

	return (u32_val & 0xFF); 							// Return only Opcode
}

/**
 * @fn void p_dev_set_funcs(t_en_DEVICE)
 * @brief Set device functions according to selected interface
 *
 * @param en_selected_if - External Host interface (SPIS, I2CS, I3CS, UART)
 */
static void p_dev_set_funcs(t_en_DEVICE en_selected_if)
{
	g_fp_dev_open 		= g_dev_open_tbl[en_selected_if];
	g_fp_dev_close 		= g_dev_close_tbl[en_selected_if];
	g_fp_dev_tx_data 	= g_dev_tx_data_tbl[en_selected_if];
	g_fp_dev_rx_byte 	= g_dev_rx_byte_tbl[en_selected_if];
	g_fp_dev_rx_word 	= g_dev_rx_word_tbl[en_selected_if];
}

/**
 * @fn void p_xspi_bailout(t_en_DEVICE)
 * @brief xSPI bailout due to:
 * 		  1. Init xSPI failure
 * 		  2. Finding SYNC_WORD failure
 * 		  3. Opcode failure
 *
 * @param en_selected_if = Ext Host interface to switch to
 */
static void p_xspi_bailout(t_en_DEVICE en_selected_if)
{
	uint32_t i2c_addr = 0x42, image_offset = 0, rc = ARM_DRIVER_OK;

	attempt_num ++;
	if (attempt_num <= MAX_XSPI_BAILOUT_NUM)
	{
		p_swap_slots(FW_UPDATE_IMG_TYPE_SDK);								// SDK boot from primary address has failed, swap addresses and re-try to boot
		g_flash_offset = p_get_primary_slot_offset(FW_UPDATE_IMG_TYPE_SDK); // get new SDK offset
		rc = nvm_set_data(&g_st_nvm_fw);									// save changed nvm data to flash
		if (NVM_RC_OK == rc)
		{
			p_flash_cmd_parser();											// trying to fetch Boot API commands through the updated SDK offset
		}
	}

	// Should not getting into here... otherwise it means two sequential Boot from Flash attempts were failed.

	g_st_boot_rom_info.device = en_selected_if;								// overwrite Boot from Flash with new selected Ext Host interface
	switch (g_st_boot_rom_info.device)
	{
		case DEVICE_I2CS: dev_i2cs_open((void*)&i2c_addr);	break; 			// init the selected interface
		default:											break;
	}
	p_dev_set_funcs(g_st_boot_rom_info.device); 							// set interface funcs according to chosen device
	p_ext_host_cmd_parser();							 					// executes Ext Host commands in an endless loop
}

/**
 * @fn void p_rst_cause_handler(void)
 * @brief Read the Reset Cause register and handle it
 *
 * Note Reset Cause bits are never set together
 */
static void p_rst_cause_handler(void)
{
#if  0 // avoid clearing the reset cause in AON & GLOBAL domains
	uint32_t u32_rst_cause = 0;

	u32_rst_cause = hw_reg_read(AON_POR_BASE_ADDRESS + AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS_OFFSET); 	// Read the Reset Cause
	hw_reg_write(AON_POR_BASE_ADDRESS + AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS_OFFSET, u32_rst_cause); 	// Clear the cause so that the next reboot will get the new Reset Cause.
	switch (u32_rst_cause)
	{
		case AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS__M4WD_MASK: 		p_m4_wd_rst_handler(); 	break; 	// M4 Watchdog HW reset
		case AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS__M55WD_MASK: 		p_m55_wd_rst_handler();	break;	// M55 Watchdog HW reset
		case AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS__BCMRESET_MASK: 	p_bcm_rst_handler();	break;	// BCM reset
		case AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS__SW_REST_MASK: 		p_sw_rst_handler();		break;	// SW reset
		case AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS__HWPADRESET_MASK: 	p_hw_pad_rst_handler();	break;	// HW pad reset
		case AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS__PORRESET_MASK: 	p_por_rst_handler();	break;	// POR reset
		default: 																				break;	// default
	}
#endif
}

/**
 * @fn void p_m4_wd_rst_handler(void)
 * @brief Handle M4 WD reset
 *
 */
static void p_m4_wd_rst_handler(void)
{
	// TBD
}

/**
 * @fn void p_m55_wd_rst_handler(void)
 * @brief Handle M55 WD reset
 *
 */
static void p_m55_wd_rst_handler(void)
{
	// TBD
}

/**
 * @fn void p_bcm_rst_handler(void)
 * @brief Handle BCM reset
 *
 */
static void p_bcm_rst_handler(void)
{
	// TBD
}

/**
 * @fn void p_sw_rst_handler(void)
 * @brief Handle M55 SW reset
 *
 */
static void p_sw_rst_handler(void)
{
	// TODO: Get RAM and Flash addresses from Nilanjan

	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_RESET_STATUS_OFFSET, 0); 	// Clear the SW chip Reset Status register.
	switch (g_st_aon_params.M55_SW_reset_cause) 						// handle next level reset cause
	{
		case (M55_SW_RST_CAUSE_WD_SECURE): p_handle_sw_rst_wd_secure(); break;
		case (M55_SW_RST_CAUSE_WARM_BOOT): p_handle_sw_rst_warm_boot(); break;
		// TODO: Keep handling other SW Reset Cause ...
		default: 														break;
	}
}

/**
 * @fn void p_hw_pad_rst_handler(void)
 * @brief Handle HW PAD reset
 *
 */
static void p_hw_pad_rst_handler(void)
{
	// TBD
}

/**
 * @fn void p_por_rst_handler(void)
 * @brief Handle POR reset
 *
 */
static void p_por_rst_handler(void)
{
	// TBD
}

/**
 * @fn void p_handle_sw_rst_wd_secure(void)
 * @brief
 *
 */
static void p_handle_sw_rst_wd_secure(void)
{
	hw_reg_write(AON_MEM_BASE_ADDRESS + M55_SW_RST_CAUSE_OFFSET, 0);			// 	1. Clear SW reset cause
	track_reset_cause(TRACK_RST_CAUSE_FLASH_OFFSET, M55_SW_RST_CAUSE_WD_SECURE);// 	2. Do the reset cause track
	p_ram_dump_handler(); 	 	 	 	 	 	 	 	 	 	 	 	 	 	// 	3. Handle RAM Dump
}

/**
 * @fn void p_handle_sw_rst_warm_boot(void)
 * @brief
 *
 */
static void p_handle_sw_rst_warm_boot(void)
{

}

/**
 * @fn void p_ram_dump_handler(void)
 * @brief Dump RAM
 *
 */
static void p_ram_dump_handler(void)
{
	if (g_st_aon_params.M55_SW_update_flags) 						// Check if RAM Dump flag is TRUE
	{
		hw_reg_write(AON_MEM_BASE_ADDRESS + RAM_DUMP_OFFSET, 0); 	// Reset the RAM Dump flag
		// TODO: Dump RAM
	}
}

/**
 * @fn void p_get_aon_params(st_AON_PARAMS*)
 * @brief Read the Always On parameters
 *
 * @param aon_mem - Pointer to Always On parameters structure
 */
static void p_get_aon_params(st_AON_PARAMS *aon_mem)
{
	memset (aon_mem, 0, sizeof(st_AON_PARAMS));
	memcpy(aon_mem, (const void *)AON_MEM_BASE_ADDRESS, sizeof(st_AON_PARAMS));
}

/**
 * @fn void p_dwnld_secure_img_dec_ip(st_BOOT_API_DWLD_SCR_IMG_CMD*)
 * @brief Handle opcode 0x12 for boot from Flash: Download secure Image Decryption In Place (SRAM)
 *
 * @param cmd - Pointer to opcode 0x12 Boot API structure
 */
static uint32_t p_dwnld_secure_img_dec_ip(st_BOOT_API_DWLD_SCR_IMG_CMD *cmd)
{
	t_st_MSG_HDR_FLAGS msg_hdr_flags;
	uint32_t u32_ret_val = CRYPTO_OK;

	msg_hdr_flags.word = cmd->flags; 														// Read 'flags' word
	if ((M55_SW_RST_CAUSE_WARM_BOOT == g_st_aon_params.M55_SW_reset_cause) && 				// In case SW Reset cause is Warm Boot and 'warm boot' bit in image
		(msg_hdr_flags.bits.warm_boot))														// header flag field is set, skip loading this image.
	{
			g_flash_offset += ((cmd->num_words_1 << 2) + (cmd->num_words_2 << 2)); 			// Forward the flash offset to next command
			return u32_ret_val;
	}
																							// SPK verify
	u32_ret_val = crypto_verify_image((uint32_t*)(cmd->im_addr + XSPI_XIP_BASE_ADDRESS), 	// pointer to the image header on the flash
									 (uint32_t*)(cmd->exe_addr + XSPI_XIP_BASE_ADDRESS),	// pointer to the image body on the flash
									 ((cmd->num_words_1 + cmd->num_words_2) << 2),
									 cmd->img_type);
	return u32_ret_val;
}


/**
 * @fn void p_dwnld_secure_img_dec_not_ip(st_BOOT_API_DWLD_SCR_IMG_CMD*)
 * @brief Handle opcode 0x13 for boot from Flash: Download secure Image Decryption Not In Place (I/DTCM)
 *
 * @param cmd - Pointer to opcode 0x13 Boot API structure
 */
static uint32_t p_dwnld_secure_img_dec_not_ip(st_BOOT_API_DWLD_SCR_IMG_CMD *cmd)
{
	t_st_MSG_HDR_FLAGS msg_hdr_flags;
	uint32_t flash_offset = 0;
	uint32_t rc = CRYPTO_OK;
	st_nvm_fw_update_component *p_component;
	st_nvm_image_slot *p_slot;
	uint32_t im_buffer_addr = VM0_START_ADDR + VM0_IM_BUFFER_OFFSET;
	bool b_is_tcm_addr = false;

	msg_hdr_flags.word = cmd->flags; 																			// Read 'flags' word
	// Skip image if requested
	if ( msg_hdr_flags.bits.warm_boot &&
		( wake_from_hibernation() || (M55_SW_RST_CAUSE_WARM_BOOT == g_st_aon_params.M55_SW_reset_cause)))
	{
			g_flash_offset += ((cmd->num_words_1 << 2) + (cmd->num_words_2 << 2)); 								// Forward the flash offset to next command
			if(msg_hdr_flags.bits.last_img)
				goto label_last;
			return rc;
	}

	if(msg_hdr_flags.bits.jump_addr) 																			// in case jump add bit in command header flag filed is set, extract
	{																											// the address from bytes 4-7 of the header itself
		g_jump_addr = cmd->RESERVED_1;
	}

	g_flash_offset += (cmd->num_words_1 << 2); 																	// Set the flash offset into Body Data

	if(p_is_exe_adr_TCM(cmd->exe_addr))																			// handle ITCM/DTCM execution address - use intermediate address in SRAM so BCM can access it
	{
		xspic_fetch_from_flash_dma(	CHUNK_SIZE_IN_BYTES, 														// Copy Body Data from flash to intermediate address in SRAM
									(cmd->num_words_2 << 2),
									&g_flash_offset,
									(uint32_t*)(im_buffer_addr));
		g_flash_offset += (cmd->num_words_2 << 2);
		flash_offset = xspic_update_verification_offset();														// update the flash offset before crypto verification
		rc = crypto_verify_image( 	(uint32_t*)(cmd->im_addr + flash_offset + XSPI_XIP_BASE_ADDRESS), 			// pointer to the image header on the flash
									(uint32_t*)(im_buffer_addr), 												// pointer to the image body in intermediate address (in SRAM)
									((cmd->num_words_1 + cmd->num_words_2) << 2),
									cmd->img_type);
		if(rc == CRYPTO_OK)																						// copy from intermediate address in SRAM to execution address (ITCM/DTCM)
			memcpy((uint32_t*)(cmd->exe_addr), (uint32_t*)(im_buffer_addr), (cmd->num_words_2 << 2));
	}
	else																										// handle non ITCM/DTCM execution address (VM0, VM1 etc.)
	{
		xspic_fetch_from_flash_dma(	CHUNK_SIZE_IN_BYTES, 														// Copy Body Data from flash to execution address
									(cmd->num_words_2 << 2),
									&g_flash_offset,
									(uint32_t*)(cmd->exe_addr));
		g_flash_offset += (cmd->num_words_2 << 2);
		flash_offset = xspic_update_verification_offset();														// update the flash offset before crypto verification
		rc = crypto_verify_image	((uint32_t*)(cmd->im_addr + flash_offset + XSPI_XIP_BASE_ADDRESS), 			// pointer to the image header on the flash
									(uint32_t*)(cmd->exe_addr), 	                                        	// pointer to the image body in SRAM
									((cmd->num_words_1 + cmd->num_words_2) << 2),
									cmd->img_type);
	}

label_last:
	if((msg_hdr_flags.bits.last_img) && ((CRYPTO_OK == rc))) 													// in case "last img" bit in command header "flag" filed is set, jump
	{																											// to FW target address (only in-case Crypto drv has success respond )
		if (g_st_nvm_fw.data.sw_update.state == FW_UPDATE_STATE_STAGED)
		{
			for (int i = 0; i < g_st_nvm_fw.data.sw_update.num_components; i++)
			{
				p_component = &g_st_nvm_fw.data.sw_update.components[i];
				p_slot = &p_component->slots[p_component->secondary_slot];
				if (p_component->state == FW_UPDATE_STATE_STAGED)
				{
					p_slot->image_is_bootable = FW_UPDATE_IMG_BOOTABLE;
					p_component->state = FW_UPDATE_STATE_TRIAL; 												// change fw_update_state into TRIAL
				}
			}

			g_st_nvm_fw.data.sw_update.state = FW_UPDATE_STATE_TRIAL;
			rc = nvm_set_data(&g_st_nvm_fw); 																	// write the updated state into flash
		}
		//save crypto_db addr
		crypto_save_crypto_db_addr();
		p_opcode_jump_into_img_entry_point(g_jump_addr); 														// jump to loaded and verified image
	}
	
	return rc;
}

/**
 * @fn void p_run_img(st_BOOT_API_RUN_IMG_CMD*)
 * @brief Handle opcode 0x0C
 *
 * @param cmd - Pointer to opcode 0x0C Boot API structure
 */
static void p_run_img(st_BOOT_API_RUN_IMG_CMD *cmd)
{
	p_opcode_jump_into_img_entry_point(cmd->address);
}

/*
 *  "prc_cal" value into AON_Main_PMU_CNTL1 register:
 *  18          17     14 13      11 10			 4       0
 *  lprc_calib  lprc_csel lprc_ibias hprc _calib hprc_csel
 *
 * 	"buck_cal" value into AON_Main_PMU_CNTL2 register:
 * 	10			9         5	4        0
 *	BUCK_calib	offTimerDac	onTimerDac
 *
 *  "bg_cal" value into AON_Main_POR_CNTL register:
 *  10        4                  0
 *  BG_calib  por_vbg_buf_div_trim
 *
 */
/**
 * @fn void p_set_analog_calib_params(st_CALIB_PARAMS*)
 * @brief Set calib params into analog regs
 * 		  (For each value there is validity bit (BUCK_calib,
 * 		  BG_calib, hprc_calib and lprc_calib) that need to
 * 		  be checked before setting the register)
 *
 * @param calib_params - Pointer to calibration parameters structure
 */
static void p_set_analog_calib_params(st_CALIB_PARAMS *calib_params)
{
	if (calib_params->PRC_CAL.bits.hprc_calib)   // hprc_calib field of OTP will never be programmed as 1. SW need to calibrate HPRC/LPRC before using those clocks
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL1, HPRC_CSEL, calib_params->PRC_CAL.bits.hprc_csel);
	if (calib_params->PRC_CAL.bits.lprc_calib)
	{
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL1, LPRC_CSEL, calib_params->PRC_CAL.bits.lprc_csel);
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL1, LPRC_IBIAS, calib_params->PRC_CAL.bits.lprc_ibias);
	}

	if (calib_params->BUCK_CAL.bits.BUCK_calib)   // BUCK_calib field defined in OTP is obsolete and will never be programmed as 1
	{
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL2, ONTIMERDAC, calib_params->BUCK_CAL.bits.onTimerDac);
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL2, OFFTIMERDAC, calib_params->BUCK_CAL.bits.offTimerDac);
	}

	if (calib_params->PMU_CAL.bits.PMU_calib)
	{
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_POR_CNTL, POR_VBG_BUF_DIV_TRIM, calib_params->PMU_CAL.bits.por_vbg_buf_div_trim);
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL3, VOUT_CALIB, calib_params->PMU_CAL.bits.vout_calib);
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL1, VDD_AON_LDO_TRIM, calib_params->PMU_CAL.bits.vdd_aon_ldo_trim);
		HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL1, VDD_ANA_LDO_TRIM, calib_params->PMU_CAL.bits.vdd_ana_ldo_trim);
#if USE_DBG_PRINTS
		p_utils_dbg_msg("%s() - vout_calib = 0x%08X\n",__func__,calib_params->PMU_CAL.bits.vout_calib);
		p_utils_dbg_msg("%s() - vdd_aon_ldo_trim = 0x%08X\n",__func__,calib_params->PMU_CAL.bits.vdd_aon_ldo_trim);
		p_utils_dbg_msg("%s() - vdd_ana_ldo_trim = 0x%08X",__func__,calib_params->PMU_CAL.bits.vdd_ana_ldo_trim);
#endif
	}

	p_utils_wait_nop(WAIT_NOP_ANALOG_CALIB);
}

/**
 * @fn void p_rwtc_cfg(void)
 * @brief Read Write Timing control settings for foure memory spaces:
 * 			1. AON_MAIN - currently not supported
 * 			2. GEAR1
 * 			3. LPPROC
 * 			4. Global
 *
 */
static void p_rwtc_cfg_0p9(void)
{
	uint32_t update_sts = 0;

	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_STS_OFFSET, LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_SET(1)); 						// Write 1 to clear the rwtc_update_done flag/bit
	hw_reg_write_mask(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_CTRL_OFFSET, (LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_MASK |				// 0: Software to go through update procedure to take the new RWTC into effect
																					LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_MASK),  					// make sure RWTC update process is not trigger
																					0x0);

	hw_reg_write(LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_RWTC_CTRL0_OFFSET, 	(LP_PROC_CLK_RST_LPP_RWTC_CTRL0__RF1P_HDE_SET(UCTRL0_RF1P_HDE) 	| 	// set LP_PROC ctrl0
																					LP_PROC_CLK_RST_LPP_RWTC_CTRL0__ROM_SET(UCTRL0_ROM) 			|
																					LP_PROC_CLK_RST_LPP_RWTC_CTRL0__SRDP_HDE_SET(UCTRL0_SRDP_HDE)));
	hw_reg_write(LP_CLKRST_BASE_ADDRESS + LP_PROC_CLK_RST_LPP_RWTC_CTRL1_OFFSET, 	(LP_PROC_CLK_RST_LPP_RWTC_CTRL1__SR1P_UHDE_SET(UCTRL1_SR1P_UHDE) |	// set LP_PROC ctrl1
																					LP_PROC_CLK_RST_LPP_RWTC_CTRL1__RF2P_HD2C_SET(UCTRL1_RF2P_HD2C)));

	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_G1_RWTC_CTRL0_OFFSET, 		(LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_SET(UCTRL0_RF1P_HDE) 	|		// set GEAR1 ctrl0
																					LPS_GEAR1_G1_RWTC_CTRL0__ROM_SET(UCTRL0_ROM) 				|
																					LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_SET(UCTRL0_SRDP_HDE)));
	hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_G1_RWTC_CTRL1_OFFSET, 		(LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_SET(UCTRL1_SR1P_UHDE) 	|		// set GEAR1 ctrl1
																					LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_SET(UCTRL1_RF2P_HD2C)));

	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_SOC_RWTC_CTRL0_OFFSET, 				(GLOBAL_SOC_RWTC_CTRL0__RF1P_HDE_SET(UCTRL0_RF1P_HDE) 		|		// set GLOBAL ctrl0
																					GLOBAL_SOC_RWTC_CTRL0__ROM_SET(UCTRL0_ROM) 					|
																					GLOBAL_SOC_RWTC_CTRL0__SRDP_HDE_SET(UCTRL0_SRDP_HDE)));
	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_SOC_RWTC_CTRL1_OFFSET, 				(GLOBAL_SOC_RWTC_CTRL1__SR1P_UHDE_SET(UCTRL1_SR1P_UHDE) 	|		// set GLOBAL ctrl1
																					GLOBAL_SOC_RWTC_CTRL1__RF2P_HD2C_SET(UCTRL1_RF2P_HD2C)));

	HW_REG_FIELD_WRITE(LPS_G1_REGS_BASE_ADDRESS, LPS_GEAR1_RWTC_UPDATE_CTRL, UPDATE_RWTC, 1)					// 0 to 1 transition in this bit triggers the RWTC update process
	update_sts = hw_reg_read(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_STS_OFFSET); 																// polling on 'done' flag to ensure RWTC update ended
	while (!update_sts)
	{
		update_sts = hw_reg_read(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_RWTC_UPDATE_STS_OFFSET);
	}

}
/**
 * @fn void p_set_vcore_0_9(void)
 * @brief control the output level, Vout[mV]= 775+trim*25
 *
 */
static void p_set_vcore_900mV(void)
{
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL3, VOUT, 0x5)
	p_utils_wait_nop(VCORE_900MV_WAIT_NOP);    // 6000 nops will give ~0.5ms using -O2 optimization
}
/**
 * @fn void p_adjust_uart_core_clk(void)
 * @brief Set UART0 + UART1 core clk into 50MHz (like in Boot ROM via Ext Host with PLL)
 *
 */
static void p_adjust_uart_core_clk(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_UART0_CORE_CLK_CTRL, SEL, 4);							// Set uart0 divider into 8 (400/8=50)
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_UART1_CORE_CLK_CTRL, SEL, 4);							// Set uart1 divider into 8 (400/8=50)
}

/**
 * @fn void p_handle_spk_update(void)
 * @brief
 *
 */

#define SPK_SLOT_0 	(0x0)
#define SPK_SLOT_1 	(0x1)
/**
 * @fn void p_handle_spk_update(void)
 * @brief
 *
 */

/*
 When booted up, we were using SPK A, OTP A
 On Update Request: primary slot become B, OTP B

 Failure case (BCM failed to load intended SPK):
 	 BCM boots SPK A, still, primary slot B, OTP B
 	 APBL comes up and mark SPK state as FAILED
 	 FW Update Service came up. It report failure. Still, primary slot B, OTP B. (A is Good, B is Bad) 			// HOW'S SDK KNOWS SPK UPD GET FAILED? (ONLY WHEN HOST ISSUE ACCEPT, IT WILL GET BAD STATE ERR)
 	 We need to do a re-swap (today it is missing) - set primary slot to A. still, OTP B, A is good, B is Bad 	// SWAP to be done via APBL once failure is detected i.e. intended slot is differ than generic4
 	 On next update request to come:
 	 	 Write to B (secondary slot) by that bad is being erased
 	 	 set primary slot to B
 	 	 no need to update OTP
 	 	 flow continues

 What we need to Simulate:
 Just before SW reset for SPK update:
 	 set generic4 reg (instead of BCM): in good case, to intended SPK, in bad case, to fall back SPK. 			// HOW TO SIMULATE BAD CASE?
*/
static void p_handle_spk_update(void)
{
	uint32_t spk_slot, rc;
	st_nvm_fw_update_component *p_component = &g_st_nvm_fw.data.sw_update.components[FW_UPDATE_IMG_TYPE_SPK]; 	// get SPK component object
	st_nvm_image_slot *p_slot = &p_component->slots[p_component->primary_slot]; 								// get primary slot object
	st_nvm_fw_update_component *p_tmp_component;

	if ((g_st_nvm_fw.data.sw_update.state == FW_UPDATE_STATE_STAGED) && 										// check that global & component states are STAGED
		(p_component->state == FW_UPDATE_STATE_STAGED))
	{
		spk_slot = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_SW_GENERIC4_OFFSET); 								// get the booted up SPK as marked by BCM

		if (spk_slot != p_component->primary_slot)																// Check if the intended SPK is booted up?
		{
			p_swap_slots(FW_UPDATE_IMG_TYPE_SPK);																// swap SPK slots
			p_component->state = FW_UPDATE_STATE_FAILED; 														// set SPK component state into FAILED
			g_st_nvm_fw.data.sw_update.state = FW_UPDATE_STATE_FAILED;											// set global state into FAILED
			p_component->failure_cause = FW_UPDATE_RC_BCM_LOAD_INTENDED_SPK_ERR;								// set component failure case
			g_st_nvm_fw.data.sw_update.failure_cause = FW_UPDATE_RC_BCM_LOAD_INTENDED_SPK_ERR;					// set global failure case
			for (int i = 0; i < g_st_nvm_fw.data.sw_update.num_components; i++)
			{
				p_tmp_component = &g_st_nvm_fw.data.sw_update.components[i];
				if (p_tmp_component->state == FW_UPDATE_STATE_STAGED)
				{
					p_tmp_component->state = FW_UPDATE_STATE_FAILED; 											// set component state into FAILED
				}
			}
			rc = nvm_set_data(&g_st_nvm_fw); 																	// write nvm data to flash
		}
	}
}

/**
 * @fn void p_handle_apbl_update(void)
 * @brief
 *
 */
static void p_handle_apbl_update(void)
{
	uint32_t rc = FW_UPDATE_RC_OK;
	uint32_t apbl_slot = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_SW_GENERIC5_OFFSET); 							// get the booted up APBL as marked by BCM
	st_nvm_fw_update_component *p_component = &g_st_nvm_fw.data.sw_update.components[FW_UPDATE_IMG_TYPE_APBL]; 	// get APBL component object
	st_nvm_fw_update_component *p_tmp_component;

	if ((g_st_nvm_fw.data.sw_update.state == FW_UPDATE_STATE_STAGED) && 										// check that global & component states are STAGED
		(p_component->state == FW_UPDATE_STATE_STAGED))
	{
		if (apbl_slot == p_component->primary_slot) 															// check whether the intended APBL is booted or not
		{
			rc = p_apbl_post();																					// do APBL POST test
		}
		else
		{
			g_st_nvm_fw.data.apbl_slot = apbl_slot; 															// update nvm with old APBL
			rc = FW_UPDATE_RC_SPK_LOAD_INTENDED_APBL_ERR;
			goto exit_func;

		}
	}

exit_func:
	if (FW_UPDATE_RC_OK != rc) 																					// check rc
	{
		//p_swap_slots(FW_UPDATE_IMG_TYPE_APBL);																	// swap APBL slots
		p_component->state = FW_UPDATE_STATE_FAILED; 															// set APBL component state into FAILED
		g_st_nvm_fw.data.sw_update.state = FW_UPDATE_STATE_FAILED;												// set global state into FAILED
		p_component->failure_cause = rc;																		// set component failure case
		g_st_nvm_fw.data.sw_update.failure_cause = rc;															// set global failure case
		for (int i = 0; i < g_st_nvm_fw.data.sw_update.num_components; i++)
		{
			p_tmp_component = &g_st_nvm_fw.data.sw_update.components[i];
			if (p_tmp_component->state == FW_UPDATE_STATE_STAGED)
			{
				p_tmp_component->state = FW_UPDATE_STATE_FAILED; 												// set component state into FAILED
			}
		}
		rc = nvm_set_data(&g_st_nvm_fw); 																		// write nvm data to flash
	}
}

/**
 * @fn uint32_t p_apbl_post(void)
 * @brief
 *
 * @return
 */
static uint32_t p_apbl_post(void)
{
	uint32_t rc = FW_UPDATE_RC_OK;
	st_nvm_fw st_nvm_fw;
	uint32_t crc_val;

	rc = nvm_get_data(&st_nvm_fw); 						// fetch NVM data from flash
	if (NVM_RC_OK == rc) 								// check rc
	{
		crc_val = st_nvm_fw.crc32; 						// save current crc val
		rc = nvm_set_data(&st_nvm_fw);					// set NVM data to flash
		if (NVM_RC_OK == rc) 							// check rc
		{
			rc = nvm_get_data(&st_nvm_fw); 				// fetch NVM A data from flash
			if (NVM_RC_OK == rc) 						// check rc
			{
				if (st_nvm_fw.crc32 != crc_val) 		// verify new crc is well written
				{
					rc = FW_UPDATE_RC_APBL_POST_ERR;	// flash error
				}
			}
		}
	}

	if (NVM_RC_OK != rc)
	{
		rc = FW_UPDATE_RC_APBL_POST_ERR; 				// flash error
	}

	return rc;
}

/**
 * @fn uint32_t em_get_active_image_offset_from_NVM(st_adjustment_attr*)
 * @brief Read the active image offset from the NVRAM area in the flash
 * 		  ((flash size - last sector size) + 4).
 *		  In-case, NVRAM does not exist or the active image offset stored
 *		  in NVRAM is differ than two expected values, a default flash offset
 *		  will be returned.
 *
 * @param st_adj_attr
 * @return flash offset for the active image
 */
static uint32_t p_get_primary_slot_offset(uint32_t image_id)
{
	st_nvm_fw_update_component *p_component = &g_st_nvm_fw.data.sw_update.components[image_id];
	st_nvm_image_slot *p_slot = &p_component->slots[p_component->primary_slot];

	return p_slot->slot_address;
}

/**
 * @fn void p_swap_slots(uint32_t)
 * @brief
 *
 * @param image_id
 */
static void p_swap_slots(uint32_t image_id)
{
	st_nvm_fw_update_component *p_component = &g_st_nvm_fw.data.sw_update.components[image_id];
	st_nvm_image_slot *p_slot;
	uint32_t tmp_slot = p_component->primary_slot;

	p_component->primary_slot = p_component->secondary_slot;
	p_component->secondary_slot = tmp_slot;
}

/**
 * @fn uint32_t xspic_update_verification_offset(void)
 * @brief update the verification address
 * 		  If SDK_A active : verification_offset = 0
 * 		  If SDK_B active : verification_offset =  SDK_B_offset SDK_A_offset
 *
 *
 * @return
 */
static uint32_t xspic_update_verification_offset(void)
{
	uint32_t flash_offset = 0;
	st_nvm_fw_update_component *p_component = &g_st_nvm_fw.data.sw_update.components[FW_UPDATE_IMG_TYPE_SDK]; 	// get sdk component object
	st_nvm_image_slot 	*p_primary_slot = &p_component->slots[p_component->primary_slot]; 						// get primary slot object

	if(p_primary_slot->slot_address == g_st_nvm_fw.data.image_offset.SDK_image_A_offset) 						// is primary slot address equals to SDK A address?
		flash_offset = 0;
	else
		flash_offset = g_st_nvm_fw.data.image_offset.SDK_image_B_offset - g_st_nvm_fw.data.image_offset.SDK_image_A_offset;

	return flash_offset;
}

/**
 * @fn void p_set_ocd_limit(void)
 * @brief
 *
 */
static void p_set_ocd_limit(void)
{
	uint32_t val = 0;

	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL3, OCD_CLIMIT, 0x7); // increase current limit to 600mA

	val = HW_REG_FIELD_READ(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL4, PMU_CNTL_4);
	val |= (1 << 15);																		 // this bit controls a select line internal to PMU to select ocd_limit
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_PMU_CNTL4, PMU_CNTL_4, val);
}

static bool wake_from_hibernation(void)
{

	uint32_t reg_addr = (AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE_OFFSET);
	volatile uint32_t cause_mask =  *(volatile uint32_t*)reg_addr;

	if(cause_mask & 0x7ffffff0)
		return true;

	return false;
}

//EOF
