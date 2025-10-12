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

#include <assert.h>
#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <string.h>

#include "sacfg_registers.h"
#include "aon_main_registers.h"

#include "hw_reg_macro.h"									// for pin muxing initialization
#include "hardware_defs.h"

#include "clk.h"
#include "irq.h"
#include "Driver_Common.h"
#include "syna_system_init.h"
#include "logger.h"

#if CONFIG_MODULE_TIMERS_ENABLED
#include "timer.h"
#endif //CONFIG_MODULE_TIMERS_ENABLED

#if CONFIG_MODULE_LP_SENSE_ENABLED
#include "cdm_sense.h"
#endif //CONFIG_MODULE_LP_SENSE_ENABLED

#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif //CONFIG_MODULE_DMA_ENABLED

#include "pinmux.h"

#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif //CONFIG_MODULE_UART_ENABLED

#if CONFIG_MODULE_I2C_ENABLED
#include "i2c.h"
#include "io_expander.h"
#endif //CONFIG_MODULE_I2C_ENABLED

#if CONFIG_MODULE_GPIO_ENABLED
	#include "gpio.h"
#endif //CONFIG_MODULE_GPIO_ENABLED

#if CONFIG_MODULE_IMAGE_PROC_ENABLED
#include "imgproc_wrapper.h"
#endif //CONFIG_MODULE_IMAGE_PROC_ENABLED

#if CONFIG_MODULE_MPU_ENABLED
#include "mpu.h"
#include "mpu_table.h"
#endif //CONFIG_MODULE_MPU_ENABLED

#if CONFIG_MODULE_SPI_ENABLED
#include "spi.h"
#endif //CONFIG_MODULE_SPI_ENABLED

#if  CONFIG_MODULE_IPC_ENABLED
#include "ipc.h"
#endif //CONFIG_MODULE_IPC_ENABLED

#if CONFIG_MODULE_CACHE_ENABLED
#include "cache.h"
#endif //CONFIG_MODULE_CACHE_ENABLED

#if CONFIG_MODULE_USB_ENABLED
#include "usb.h"
#endif // CONFIG_MODULE_USB_ENABLED

#if CONFIG_MODULE_XSPI_ENABLED
	#include "xspi_flash.h"
#endif //CONFIG_MODULE_XSPI_ENABLED

#if CONFIG_MODULE_CRYPTO_ENABLED
#include "crypto.h"
#endif //CONFIG_MODULE_CRYPTO_ENABLED

#if CONFIG_MODULE_AON_ENABLED
	#include "aon.h"
#endif //CONFIG_MODULE_AON_ENABLED

#if CONFIG_MODULE_PWR_MNG_ENABLED
	#include "pwr_mng.h"
#endif //CONFIG_MODULE_PWR_MNG_ENABLED

#if CONFIG_SYNA_SERVICE_ENABLED
#include "fw_tasks.h"
#endif //CONFIG_SYNA_SERVICE_ENABLED

#if !defined(__ARMCC_VERSION)
__attribute__((cmse_nonsecure_entry))
void dummy_veneer(void){	
}
#endif
const char *g3_wake_cause[] = { "N/A", "N/A", "N/A", "N/A", "LPP_TRIG0", "LPP_TRIG1", "LPP_TRIG2", "LPP_TRIG3", "AON_I2C_TRIG1", "AON_I2C_TRIG2", "AON_I2C_TRIG3",
                               "AON_I2C_TRIG4", "TIMER1", "TIMER2", "TIMER3", "LP_GPI0_HIGH", "LP_GPI1_HIGH", "LP_GPI2_HIGH", "LP_GPI3_HIGH", "LP_GPI0_LOW", "LP_GPI1_LOW",
                               "LP_GPI2_LOW", "LP_GPI3_LOW", "IMG_FRM_END", "CDM_EVENT", "STAT_EVENT", "AUDIO_EVENT", "LPS_ERR", "G1_TIMEOUT_ERR", "I2C_ERR",
                               "M4_WATCHDOG" };

#if CONFIG_MODULE_I2C_ENABLED
static i2c_expander_configs i2c_exp_cfg = {0};
#endif //CONFIG_MODULE_I2C_ENABLED

/**
 * @brief  Fix security for ethos-u NPU
 */
int32_t sse300_sec_acc_init(void)
{
    uint32_t val = 0;
    uint32_t offset = 0;

    val = hw_reg_read(SACFG_BASE_ADDRESS + SACFG_SPCSECCTRL_OFFSET);

    if (val & 1)
    {
    	LOG_ERROR(LOG_MOD_SYSTEM, "Unable to write security related register\n");
    	LOG_ERROR(LOG_MOD_SYSTEM,"You can reset or turn off PD_SYS\n");
        return -1;
    }

    for (offset = 0; offset < 16; offset += 4)
    {
        // allow secure unprivileged and privileged access, also align MPU setting
    	hw_reg_write(SACFG_BASE_ADDRESS + SACFG_PERIPHSPPPCEXP0_OFFSET + offset, 0xFFFF);
    }

    // set all MSC (master security controller) from non-secure to secure mode;
    hw_reg_write(SACFG_BASE_ADDRESS + SACFG_NSMSCEXP_OFFSET, 0);

    return 0;
}

void clk_init(void)
{
	clk_init_tree(CLK_PLL_CFG_HIGH);			// init clock tree
	SystemCoreClockUpdate();					// set system clock
}

void sys_print_bootstrap_mode()
{
	uint32_t strap0_val, test_val;

	test_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, TEST);
	strap0_val = HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, GLOBAL_BOOTSTRAP, STRAP0);

	LOG_INFO(LOG_MOD_SYSTEM, 	 "#############################################################################\n");
	if (strap0_val && test_val)
		LOG_INFO(LOG_MOD_SYSTEM, "##              System started in HW Bypass mode (24Mhz)                   ##\n");
	else
		LOG_INFO(LOG_MOD_SYSTEM, "##                    System started in PLL mode                           ##\n");
	LOG_INFO(LOG_MOD_SYSTEM,	 "#############################################################################\n");
}

void systick_init()
{
	uint32_t system_core_clk;
	uint32_t soc_base_clk;

	SCB->ICSR |= SCB_ICSR_PENDSTCLR_Msk; 			// Reset systick pending to 0 via bit 25

	clk_get_rate(CPU_CLK, &system_core_clk);		// System clock rate
	clk_get_rate(SOC_BASE_CLK, &soc_base_clk);		// soc_base clock rate
	LOG_INFO(LOG_MOD_SYSTEM, "System clock rate = %d MHz\n", system_core_clk / 1000000);
	LOG_INFO(LOG_MOD_SYSTEM, "soc_base_clock (slow_clk) rate = %d MHz\n", soc_base_clk / 1000000);
#if !CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
	LOG_INFO(LOG_MOD_SYSTEM, "SysTick is clocked by cpu_clk (PLL) at rate of %d MHz\n", system_core_clk / 1000000);
#else
	LOG_INFO(LOG_MOD_SYSTEM, "SysTick is clocked by slow_timer (XTAL) at rate of %d MHz\n", soc_base_clk / 1000000);
#endif
}

#if CONFIG_MODULE_UART_ENABLED
/**
 * @brief	Configure the UART pin muxing
 * @return	none
 */
void uart_config_mux(void)
{
#if CONFIG_MODULE_UART_0_ENABLED
    /// configure UART0 pins
    /* select port UART0_RX_C */
    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_UART_PORT_CTRL, UART0_RX_SEL, 2);
    pinmux_set_pin_function(I2C_SLV_SDA, I2C_SLV_SDA__UART0_TX);
    pinmux_set_pin_function(I2C_SLV_SCL, I2C_SLV_SCL__UART0_RX);
    pinmux_set_pin_function(GPIO5, GPIO5__UART0_RTS);
    pinmux_set_pin_function(CIU_VSYNC, CIU_VSYNC__UART0_CTS);
#endif

#if CONFIG_MODULE_UART_1_ENABLED
    /// configure UART1 pins
    pinmux_set_pin_function(SPI_MSTR_MOSI, SPI_MSTR_MOSI__UART1_TX);
    pinmux_set_pin_function(SPI_MSTR_MISO, SPI_MSTR_MISO__UART1_RX);
#endif

#if CONFIG_MODULE_UART_LP_ENABLED
    /// configure LP_UART pins, use SPI_SLV_CLK/CS) as LP_UART_TX/RX
    pinmux_set_pin_function(SPI_SLV_CLK, SPI_SLV_CLK__UART_LP_TX);
    pinmux_set_pin_function(SPI_SLV_CS, SPI_SLV_CS__UART_LP_RX);
#endif
}

/**
 * @brief	Initialize the UART instances and sets config parameters
 * @return	Success/error status
 */
uint32_t syna_uart_driver_init_config(uart_instance_en id)
{
    uint32_t rc;
    uint32_t achieved_baudrate;
    uart_config_t ctl;

    if ((rc = uart_init(id)) != UART_OK)
        return rc;

    ctl.baud_rate = CONFIG_MODULE_UART_HIGH_BAUD_RATE;
    ctl.flow_control = 0;
    ctl.stop_bits = UART_STOP_BITS_ONE;
    ctl.parity = UART_PARITY_NONE;
    ctl.char_len = UART_CHAR_LEN_EIGHT;

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, no flow control */
    if ((rc = uart_set_configuration(id, &ctl, &achieved_baudrate)) != UART_OK)
        return rc;

    return UART_OK;
}

/**
 * @brief	Initialize the UART instances and related system configurations: pinmux, clocks
 * @return	Success/error status
 */
uint32_t syna_uart_init(void)
{
    uint32_t rc;
    uart_config_mux();

#if CONFIG_MODULE_UART_0_ENABLED
    rc = syna_uart_driver_init_config(UART0);
    if (rc != UART_OK)
        return rc;
#endif

#if CONFIG_MODULE_UART_1_ENABLED
    rc = syna_uart_driver_init_config(UART1);
    if (rc != UART_OK)
        return rc;
#endif

#if CONFIG_MODULE_UART_LP_ENABLED
    rc = syna_uart_driver_init_config(UARTLP);
    if (rc != UART_OK)
        return rc;
#endif

    return UART_OK;
}
#endif		/* CONFIG_MODULE_UART_ENABLED */

static void setup_buffering() {
    static char stdout_buf[256];
    setvbuf(stdout, stdout_buf, _IOLBF, sizeof(stdout_buf)); // Line buffered
}

#if CONFIG_MODULE_I2C_ENABLED
/**
 * @brief	Configure the I2C master pin muxing
 * @return	none
 */

void i2c_config_mux(void)
{
    i2c_instance_en i2c_inst = board_get_i2c_instance();

    switch (i2c_inst)
    {
        case I2CM0:
            // config I2CM0 pins
            pinmux_set_pin_function(I2C0_MS_SCL, I2C0_MS_SCL__I2C0_MS_SCL);
            pinmux_set_pin_function(I2C0_MS_SDA, I2C0_MS_SDA__I2C0_MS_SDA);

            // config I2CM0 pins attributes
            hw_reg_write(I2C_SDACNTL_ADDRESS, 0xB8);
            hw_reg_write(I2C_SCLCNTL_ADDRESS, 0xB8);
            break;
        case I2CM1:
#if CONFIG_SR110_RDK_REV_C
            HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_I2C_PORT_CTRL, I2C1_MS_SCL_SEL, 1)
            HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_I2C_PORT_CTRL, I2C1_MS_SDA_SEL, 1)
            HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_I2C1_MS_SEL, 1)
            HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_I2C1_MS_SEL, 1)
            HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, SWIRE_POWER_DOWN, 0)
            HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_GPIO_SEL, 0)
            HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_GPIO_SEL, 0)
#else
            // config I2CM1 pins (muxed with UART1)
            pinmux_set_pin_function(SPI_MSTR_MOSI, SPI_MSTR_MOSI__I2C1_MS_SCL);
            pinmux_set_pin_function(SPI_MSTR_MISO, SPI_MSTR_MISO__I2C1_MS_SDA);
#endif
            break;
        default:
            break;
    }

#if CONFIG_MODULE_I2C_S_ENABLED
    {
        // config I2CS pins
        pinmux_set_pin_function(I2C_SLV_SCL, I2C_SLV_SCL__I2C_SLV_SCL);
        pinmux_set_pin_function(I2C_SLV_SDA, I2C_SLV_SDA__I2C_SLV_SDA);

        // config I2CS pins attributes
        hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SDACNTL_OFFSET, 0xB8);	/// DS=0, IE=1, PE=1, PUD=1, SHCHMIT=1 -> 0xB8
        hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SCLCNTL_OFFSET, 0xB8);	/// DS=0, IE=1, PE=1, PUD=1, SHCHMIT=1 -> 0xB8
    }
#endif
}

/**
 * @brief	Initialize the I2C master/slave instances and related system configurations: pinmux, clocks
 * @return	Success/error status
 */
uint32_t syna_i2c_init(void)
{
    uint32_t rc;
    i2c_config_mux();		// TODO: remove when pinmux control table is available
    return ARM_DRIVER_OK;
}
#endif // CONFIG_MODULE_I2C_ENABLED


#if CONFIG_MODULE_USB_ENABLED

#if !CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS

#if CFG_TUSB_DEBUG
	#define USB_DEV_STACK_SIZE				USB_DEFAULT_DEVICE_STACK_SIZE_DBG
#else
	#define USB_DEV_STACK_SIZE				USB_DEFAULT_DEVICE_STACK_SIZE
#endif

#define USB_DEVICE_TASK_PRIORITY			USB_DEFAULT_DEVICE_TASK_PRIORITY

size_t  g_usb_event_loop_stack_size = USB_DEFAULT_EVENT_LOOP_STACK_SIZE;
size_t  g_usb_device_stack_size = USB_DEV_STACK_SIZE;
uint8_t g_usb_device_task_priority = USB_DEVICE_TASK_PRIORITY;
uint8_t g_usb_event_loop_task_priority = USB_DEFAULT_EVENT_LOOP_TASK_PRIORITY;

#if configSUPPORT_STATIC_ALLOCATION
	StackType_t  g_usb_event_loop_stack[USB_DEFAULT_EVENT_LOOP_STACK_SIZE];
	StaticTask_t g_usb_event_loop_taskdef;
	StackType_t  g_usb_device_stack[USB_DEV_STACK_SIZE];
	StaticTask_t g_usb_device_taskdef;
#endif

#endif // !CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS

/**
 * @brief	initialize the USB instances and related system configurations:
 * @return	Success/error status
 */
uint32_t sys_usb_init(void)
{
	uint32_t rc;
	if ((rc = usb_all_install()) != ARM_DRIVER_OK)
		return rc;

	return ARM_DRIVER_OK;
}
#endif // CONFIG_MODULE_USB_ENABLED

#if CONFIG_MODULE_XSPI_ENABLED
/**
 * @brief	Initialize xSPI flash instance
 * @return	Success/error status
 */
int32_t sys_xspi_flash_init(void)
{
	return p_xspi_flash->cmsis.Initialize(NULL);
}
#endif //CONFIG_MODULE_XSPI_ENABLED

/**
 * @brief   Print device info
 *
 * @return  success/error status
 */
int32_t sys_get_device_info(void)
{
    int32_t rc = 0;
    LOG_INFO(LOG_MOD_SYSTEM, "\n");
    LOG_INFO(LOG_MOD_SYSTEM, "SR110 SDK version %d.%d.%d\n", SDK_VER_MAJOR, SDK_VER_MINOR, SDK_VER_REVISION);

#if defined(BUILD_TIME) && defined (GIT_HASH) && defined (MACHINE_INFO)
    LOG_INFO(LOG_MOD_SYSTEM, "Build Time: %s\tGit Hash: %s\t Machine ID: %s\n", BUILD_TIME, GIT_HASH, MACHINE_INFO);
#endif


#if CONFIG_MODULE_PWR_MNG_ENABLED
    {
        int8_t bit_position;
        uint32_t g3_wake_causes_mask, aon_reset_cause_mask;

        // Get gear3 wake up causes mask
        g3_wake_causes_mask = pwr_mng_get_g3_wake_causes_mask();
        LOG_INFO(LOG_MOD_AON, "Gear3 wake causes mask:  %x\n", g3_wake_causes_mask);

        bit_position = bitmask_to_bit_position(g3_wake_causes_mask);
        // Print wake event
        if (bit_position < 4)   /// No bit "1" was found on bit-mask, this is full POR
        {
            LOG_INFO(LOG_MOD_AON, "Gear3 wake-up cause:  %s\n", "None (Full POR)");
        }
        else
        {
            LOG_INFO(LOG_MOD_AON, "Gear3 wake-up cause:  %s\n", g3_wake_cause[bit_position]);
            if ((g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK)
                || (g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK)
                || (g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_LP_GPIO1_HIGH_MASK)
                || (g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK)) {
#if CONFIG_UC_JPEG_PREROLL_ENABLED || CONFIG_UC_DOORBELL_ENABLED
                LOG_INFO(LOG_MOD_AON, "Going to power off the sensor \n");
                i2c_exp_cfg.value = 1;
#if CONFIG_BOARD_SR110_RDK
                // i2c_exp_cfg.gpio_id = 0;  //TODO: To conclude on GPIO0
                i2c_exp_cfg.port = 1;
                i2c_exp_cfg.gpio_id = 5;
                i2c_exp_gpio_output_set(&i2c_exp_cfg); // shutdown pin from expander
#else
                // Sensor shutdown via expander GPIO
                i2c_exp_cfg.gpio_id = 0;
                i2c_exp_cfg.value = 1;
                i2c_exp_gpio_output_set(&i2c_exp_cfg);
                i2c_exp_cfg.gpio_id = 1;
                i2c_exp_gpio_output_set(&i2c_exp_cfg);
#endif
#endif //CONFIG_UC_JPEG_PREROLL_ENABLED
            }
    #if (CONFIG_MODULE_LP_SENSE_ENABLED)
            if(g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_CDM_EVENT_MASK)
            {
                st_image_sense_cdm_status image_sense_cdm_status;
                img_sense_cdm_get_status(&image_sense_cdm_status);
                LOG_INFO(LOG_MOD_LP_SENSE, "num_of_hotpix %d\n", image_sense_cdm_status.num_of_hotpix);
                LOG_INFO(LOG_MOD_LP_SENSE, "num_of_eros_hotpix %d\n", image_sense_cdm_status.num_of_eros_hotpix);
                LOG_INFO(LOG_MOD_LP_SENSE, "cdm_state %d (0 - Stopped; 1 - Waiting for next frame; 2 - Processing current frame)\n", image_sense_cdm_status.u_cdm_status.cdm_status_bits.cdm_state);
                LOG_INFO(LOG_MOD_LP_SENSE, "change_detected %d\n", image_sense_cdm_status.u_cdm_status.cdm_status_bits.change_detected);
                LOG_INFO(LOG_MOD_LP_SENSE, "x_porj_seq %d\n", image_sense_cdm_status.u_cdm_status.cdm_status_bits.x_porj_seq);
                LOG_INFO(LOG_MOD_LP_SENSE, "y_porj_seq %d\n", image_sense_cdm_status.u_cdm_status.cdm_status_bits.y_porj_seq);
                LOG_INFO(LOG_MOD_LP_SENSE, "hot_pix_num_above_th %d (0 - Threshold was not exceeded; 1 - Threshold was exceeded)\n", image_sense_cdm_status.u_cdm_status.cdm_status_bits.hot_pix_num_above_th);
                LOG_INFO(LOG_MOD_LP_SENSE, "cdm_conversion_done %d\n",  image_sense_cdm_status.lps_status_cdm_conversion_done_stat);
                LOG_INFO(LOG_MOD_LP_SENSE, "image_change_detected %d\n",    image_sense_cdm_status.lps_status_image_change_detected_stat);
            }
    #endif
        }
        // Get AON POR cause
        aon_reset_cause_mask = pwr_mng_get_aon_reset_causes_mask();
        LOG_INFO(LOG_MOD_AON, "AON POR causes mask:  %x\n", aon_reset_cause_mask);

    }

  #endif // CONFIG_MODULE_PWR_MNG_ENABLED
    return rc;
}

#if CONFIG_MODULE_CRYPTO_ENABLED && CONFIG_MODULE_XSPI_ENABLED
#define ATTRIBUTE_MAGIC_NUMBER	(0x5500B05B)
#define	NV_DATA_A_OFFSET		(0x94)																	// should be removed once nvm_driver data is ready

static int32_t sys_axi_crypto_otf_init(void)
{
	st_nvm_fw 	local_st_nvm;
	uint32_t	*attribute_magic_num = (uint32_t*)(XSPI_XIP_BASE_ADDRESS);
	uint32_t 	*nvm_offset_in_flash = (uint32_t*)((XSPI_XIP_BASE_ADDRESS +  NV_DATA_A_OFFSET));		// should be removed once nvm_driver data is ready
	uint32_t 	*nvm_address_in_flash = (uint32_t*)((XSPI_XIP_BASE_ADDRESS +  *nvm_offset_in_flash ));	// should be removed once nvm_driver data is ready
	uint32_t	rc;

	if (*attribute_magic_num == ATTRIBUTE_MAGIC_NUMBER)
	{
		if (*nvm_address_in_flash == FW_NVM_MAGIC_NUM)															// should be changed once nvm_driver data is ready
		{
			memcpy( &local_st_nvm, nvm_address_in_flash, sizeof(st_nvm_fw));									// should be changed once nvm_driver data is ready

			rc = crypto_AXIcryptOTF_init(&local_st_nvm.data.security);

			if ( rc != ARM_DRIVER_OK)
			{
				LOG_ERROR(LOG_MOD_SYSTEM, "crypto_AXIcryptOTF_init() failed! rc = %d\n", rc);
			}
		}
		else
		{
			//rc = ARM_DRIVER_ERROR_PARAMETER;
			LOG_WARNING(LOG_MOD_SYSTEM, "fw_nvm section is not valid! \n");
		}
	}
	else
	{
		//rc = ARM_DRIVER_ERROR;
		LOG_WARNING(LOG_MOD_SYSTEM, "No flash found \n");
	}

	return ARM_DRIVER_OK; // return OK as we don't want to fail the case host boot with flash attached but not programmed.
}
#endif // CONFIG_MODULE_CRYPTO_ENABLED && CONFIG_MODULE_XSPI_ENABLED

int syna_system_init(void)
{
	int32_t rc = ARM_DRIVER_OK;
	bool error_occured = false;

	// initialize security bits for ethos-u
	if (sse300_sec_acc_init() != 0)
	{
		return -1;
	}

    setup_buffering();
    sys_print_bootstrap_mode();
	clk_init();
	irq_init();

#if CONFIG_MODULE_LOGGER_ENABLED
	logger_init(CONFIG_LOGGER_DEFAULT_INTERFACE, LOGGER_BUFFER_DEFAULT_SIZE, LOGGER_ENABLE_ALL_MODULES, CONFIG_LOG_LVL_LOWEST_AVAILABLE, LOGGER_MODE_ASCII);		 // all drivers init msg print only to console
#endif

#if CONFIG_LOG_ROUTING_ENABLED
	receiver_init();
#endif

board_pinmux_init();

#if CONFIG_MODULE_AON_ENABLED
	if ((rc = aon_init()) != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_AON, "aon_init() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_MPU_ENABLED
	mpu_region_t mpu_regions_table[MPU_NUM_OF_REGIONS] = {NULL};
	mpu_create_region_table(mpu_regions_table);
	if ((rc = mpu_init(mpu_regions_table)) != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_MPU,"mpu_init() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_CACHE_ENABLED
	#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
	if ((rc = cache_enable(CACHE_TYPE_INSTRUCTION)) != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_CACHE,"cache_enable(CACHE_TYPE_INSTRUCTION) failed! rc = %d\n", rc);
		error_occured = true;
	}
	#endif

	#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
	if ((rc = cache_enable(CACHE_TYPE_DATA)) != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_CACHE,"cache_enable(CACHE_TYPE_DATA) failed! rc = %d\n", rc);
		error_occured = true;
	}
	#endif
#endif // CONFIG_MODULE_CACHE_ENABLED

#if CONFIG_MODULE_TIMERS_ENABLED
	if ((rc = timer_init()) != ARM_DRIVER_OK)
	{
		printf("timer_init() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_UART_ENABLED
	if ((rc = syna_uart_init()) != ARM_DRIVER_OK)
	{
		printf("syna_uart_init()  failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_I2C_ENABLED
	if ((rc = syna_i2c_init()) != ARM_DRIVER_OK)						/// init both the master and slave
	{
		LOG_ERROR(LOG_MOD_I2C_MST,"syna_i2c_init() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_USB_ENABLED && CONFIG_MODULE_USB_INIT_DEVICE_ON_BOOT
	rc = sys_usb_init();
	if ((rc != ARM_DRIVER_OK) && (rc != USB_ERROR_NOT_CONNECTED))
	{
		LOG_ERROR(LOG_MOD_USB,"sys_usb_init() failed! rc = %d\n",rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_WATCHDOG_ENABLED && WATCHDOG_ENABLED
	if ((rc = watchdog_start(WATCHDOG_TIMEOUT_SECONDS)) != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_WATCHDOG,"watchdog_start() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_XSPI_ENABLED
	rc = sys_xspi_flash_init();
	if ((rc != ARM_DRIVER_OK) && (rc != XSPI_FLASH_ERROR_NO_FLASH))
	{
		LOG_ERROR(LOG_MOD_SYSTEM, "sys_xspi_flash_init() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_IMAGE_PROC_ENABLED
	if ((rc = image_proc_init()) != IMAGE_PROC_RC_OK)
	{
		LOG_ERROR(LOG_MOD_SYSTEM, "image_proc_init() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if  CONFIG_MODULE_IPC_ENABLED
	if ((rc = ipc_init()) != IPC_RC_OK)
	{
		LOG_ERROR(LOG_MOD_IPC, "ipc_init() failed! rc = %d\n", rc);
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_CRYPTO_ENABLED && CONFIG_MODULE_XSPI_ENABLED
	rc = sys_axi_crypto_otf_init();

	if ( rc != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_SYSTEM, "sys_axi_crypto_otf_init() failed! rc = %d\n", rc);
		error_occured = true;
	}

#endif

#if CONFIG_MODULE_LP_SENSE_ENABLED
	lp_sense_init();
#endif

// Power manager initi will done last, After drivers init, and shut down unused pheripherials and clocks
#if CONFIG_MODULE_PWR_MNG_ENABLED
	if ((rc = pwr_mng_init()) != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_MPU, "pwr_mng_init() failed! rc = %d\n", rc);		// TODO - add module pwr_mng in logger
		error_occured = true;
	}
#endif

#if CONFIG_MODULE_LOGGER_ENABLED
	logger_set_interface(CONFIG_LOGGER_DEFAULT_INTERFACE);
#endif

sys_get_device_info();
	return 0;
}

void syna_service_init(void)
{
#if CONFIG_SYNA_SERVICE_ENABLED
	fw_idle_task_create();
#endif

}
