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
* @file  	imgproc_wrapper.c
*
* @brief	API to image processing blocks
*
* @details Flow:
*
*/

#include "syna_device.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#include "FreeRTOS.h"
#include "semphr.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "Driver_Common.h"
#include "clk.h"
#include "imgproc_wrapper.h"
#include "img_pipe_registers.h"
#include "img_gbl_registers.h"
#include "csi_host.h"
#include "img_pipeline.h"
#include "imagepipe.h"
#include "imgproc.h"
#include "imgproc_api.h"
#include "devapp.h"
#if CONFIG_INFRA_LOGGER_ENABLED
#include "logger.h"
#endif //CONFIG_INFRA_LOGGER_ENABLED

/**
 * Pattern generator -- debug purpose
 */
#define  PATTERN_GENERATOR_ACTIVE 	1
// Max number of data path
#define  MAX_NUM_OF_DATA_PATH 		2
#define  NUM_OF_FRAMES_TO_DHUB      2


// IMAGE PROC STATE
enum image_proc_state
{
	IMAGE_PROC_STATE_IDLE = 0,
	IMAGE_PROC_STATE_INITIALIZED,
	IMAGE_PROC_STATE_STARTED,
};

// Data path PROC STATE
typedef enum data_path_state
{
	DATA_PATH_IDLE = 0,
	DATA_PATH_CONFIGURED,
	DATA_PATH_STARTED,
} data_path_state_t;

typedef struct data_path_st
{
	image_proc_data_path_t 		data_path;
	image_prop_t 				properties;
	data_path_state_t 			state;
	IMGP_CONFIG_t 				config;
	IMGP_SRC_TYPE_t  			src_id;
	IMGP_SINK_TYPE_t 			sink;
	frame_ready_cb_f 			ready_cb;
	FRAME_BUF_t 				frame[NUM_OF_FRAMES_TO_DHUB];
} data_path_t;

typedef struct image_proc_mngmnt
{
	enum image_proc_state 		state;
	IMGP_HANDLE 				imgp_handle;		///< handle to IMGP_CTX_t
	IMGP_PIPE_HANDLE 			pl_handle[IMGP_SRC_MAX];
	int 						selected_pl;
	data_path_t				    stream[MAX_NUM_OF_DATA_PATH];
} image_proc_mngmnt_t;


static image_proc_mngmnt_t image_mngmnt =
{
	.state = IMAGE_PROC_STATE_IDLE,
};

configuration csi_config;
int g_clk_mode = 1;

void mipi_enable_clocks(void);
void mipi_disable_clocks(void);
void mdelay(int n);

/**
 * @brief Initialize image proc
 *
 * @param
 *
 * @return
 */
static void EventHandler(IMGP_EVENT_t event, void* cbContext)
{
	if (image_mngmnt.stream[(int)cbContext].ready_cb)
	    	image_mngmnt.stream[(int)cbContext].ready_cb(event.code);

    // Do operation on frame and enqueue back
    IMGP_PipelineEnqueueBuf(event.payload.handle, event.payload.frame);
}

/**
 * @brief Initialize image proc
 *
 * 		  Call IMGP_Init, get handle to IMGP Context
 *
 * 		  Register internal callback for EOF
 *
 * @param
 *
 * @return on success 		IMAGE_PROC_RC_OK
 * 		   			    	IMAGE_PROC_RC_ALREADY_INITIALIZED
 */
uint32_t image_proc_init(void)
{
	if (image_mngmnt.state != IMAGE_PROC_STATE_IDLE)
		return IMAGE_PROC_RC_ALREADY_INITIALIZED;

	mipi_enable_clocks();
	LOG_DEBUG(LOG_MOD_CSI, "image_proc_init()\n");
	image_mngmnt.imgp_handle = IMGP_Init();
	//IMGP_RegisterForEventCallback( image_mngmnt.imgp_handle , EventHandler, NULL);

	image_mngmnt.state = IMAGE_PROC_STATE_INITIALIZED;
	return IMAGE_PROC_RC_OK;
}

/**
 * @brief De Initialize image proc
 *
 *
 * @param
 * @return on success 		IMAGE_PROC_RC_OK
 * 		   			    	IMAGE_PROC_RC_NOT_INITIALIZED
 */
uint32_t image_proc_deinit(void)
{
	if (image_mngmnt.state == IMAGE_PROC_STATE_IDLE)
		return IMAGE_PROC_RC_NOT_INITIALIZED;

	LOG_DEBUG(LOG_MOD_CSI, "*image_proc_deinit*\n");
	IMGP_Exit(image_mngmnt.imgp_handle);
	mipi_disable_clocks();

	image_mngmnt.state = IMAGE_PROC_STATE_IDLE;
	return IMAGE_PROC_RC_OK;
}

/**
 * @brief 					Allocate and configure a data path
 *
 * @param					config  - configuration for the data path
 * @param					*handle - reutrn handle to the allocated data path
 *
 * @return on success 		IMAGE_PROC_RC_OK
 * 							IMAGE_PROC_RC_NOT_INITIALIZED
 * 							IMAGE_PROC_RC_DATA_PATH_ALL_BUSY
 */
static uint32_t image_proc_data_path_alloc(uint8_t *handle, image_proc_configure_t *config)
{
	int inx = 0;

	// Not all the steps are required to be repeated on every EOF,
	// if resolution is not changing. The steps required to be followed after every EOF are tagged with (On every EOF) comment

	if (image_mngmnt.state == IMAGE_PROC_STATE_IDLE)
		return IMAGE_PROC_RC_NOT_INITIALIZED;

	for (; inx < MAX_NUM_OF_DATA_PATH; inx++)
	{
		if (image_mngmnt.stream[inx].state == DATA_PATH_IDLE)
		{
			image_mngmnt.stream[inx].state = DATA_PATH_CONFIGURED;
			// do next ...
			*handle = inx;
			break;
		}
	}

	if (inx == MAX_NUM_OF_DATA_PATH)
		return IMAGE_PROC_RC_DATA_PATH_ALL_BUSY;

	// DATA_PATH_IDLE
	image_mngmnt.stream[*handle].properties.timing = config->image_prop.timing;
	image_mngmnt.stream[*handle].properties.interface = config->image_prop.interface;//interface: 0 - 48-bit 1 - 16-bit interface
	image_mngmnt.stream[*handle].properties.virt_ch = config->image_prop.virt_ch;// 0 - 3
	image_mngmnt.stream[*handle].properties.auto_flush = config->image_prop.auto_flush; //0 or 1
	image_mngmnt.stream[*handle].properties.fmt = config->image_prop.fmt;
	image_mngmnt.stream[*handle].properties.width = config->image_prop.width;
	image_mngmnt.stream[*handle].properties.height = config->image_prop.height;
	image_mngmnt.stream[*handle].properties.lanes = config->image_prop.lanes;
	image_mngmnt.stream[*handle].properties.dphy_freq = config->image_prop.dphy_freq;
	image_mngmnt.stream[*handle].properties.comp_en = config->image_prop.comp_en;
	image_mngmnt.stream[*handle].properties.lane_eq = config->image_prop.lane_eq;
	image_mngmnt.stream[*handle].properties.dphy_term = config->image_prop.dphy_term;

	// "Configure Capture frame: [skip_frame] [capture_mode 0:continuous 1:single_hw 2:single_sw 3:n_hw 4:n_sw] [capture_interval]"),
	memcpy(&image_mngmnt.stream[*handle].config, &config->capture_behave, sizeof(IMGP_CONFIG_t));

	image_mngmnt.stream[*handle].ready_cb = NULL;

	return IMAGE_PROC_RC_OK;
}


/**
 * @brief 					Select a data path
 *
 * 							IMGP_PipelineCreate -- create the pipe line
 * 								IMGP_PipelineConnectSrc
 *									Reset source<host...> and init
 *							IMGP_PipelineEnqueueBuf -- prepare commands queue
 *								 For CSIHost to Dhub - push the frame address where frame has to be generated
 *     							 For Dhub to Dev - push the frames where input is loaded
 *							IMGP_PipelineSetProp -- set pipe line properties
 *							IMGP_PipelineConnectSink -- connect Sink
 *
 *
 * @param					p_handle				OUT handle to the data path
 * @param					data_path  				valid data path
 * @param					img_addr				source/destination memory address
 * @param					img_size				size of memory allocated in bytes
 * * @param					p_config				setup configuration
 *
 * @return on success 		IMAGE_PROC_RC_OK
 * 							IMAGE_PROC_RC_DATA_PATH_ERROR_HANDLE
 * 							IMAGE_PROC_RC_DATA_PATH_NOT_INITIALIZED
 * 							IMAGE_PROC_RC_DATA_PATH_INVALID
 */
uint32_t image_proc_datapath_select(uint8_t *p_handle, image_proc_data_path_t data_path, uint32_t img_addr, uint32_t img_size, image_proc_configure_t *p_config)
{
	uint32_t rc;
	LOG_DEBUG(LOG_MOD_CSI, "image_proc_datapath_select path:%d img_addr:%x img_size:%x \n",
			data_path, img_addr, img_size);

	rc = image_proc_data_path_alloc(p_handle, p_config);
	if (rc != IMAGE_PROC_RC_OK)
		return rc;

	if (*p_handle >= MAX_NUM_OF_DATA_PATH)
			return IMAGE_PROC_RC_DATA_PATH_ERROR_HANDLE;

	if (image_mngmnt.stream[*p_handle].state == DATA_PATH_IDLE)
		return IMAGE_PROC_RC_DATA_PATH_NOT_INITIALIZED;

	if (data_path == IMG_PROC_PATH_INVALID_LAST)
		return IMAGE_PROC_RC_DATA_PATH_INVALID;

	// Create pipeline
	IMGP_SRC_CONFIG_t src_cfg;
#ifdef CSI_DEV
	// set dw_csi_config configuration
	memcpy((void *)&csi_config, ((void *)&(p_config->config)), sizeof(dw_csi_config));
#endif
	src_cfg.width = image_mngmnt.stream[*p_handle].properties.width;
	src_cfg.height = image_mngmnt.stream[*p_handle].properties.height;
	src_cfg.fmt = image_mngmnt.stream[*p_handle].properties.fmt;
	src_cfg.comp_en = image_mngmnt.stream[*p_handle].properties.comp_en;
	src_cfg.lane_eq = image_mngmnt.stream[*p_handle].properties.lane_eq;
	src_cfg.dphy_term = image_mngmnt.stream[*p_handle].properties.dphy_term;

	if (data_path != IMG_PROC_PATH_DHUB_TO_DV)
	{
		src_cfg.csi.timing = image_mngmnt.stream[*p_handle].properties.timing;
		src_cfg.csi.virt_ch = image_mngmnt.stream[*p_handle].properties.virt_ch;
		src_cfg.csi.lanes = image_mngmnt.stream[*p_handle].properties.lanes;
		src_cfg.csi.dphy_freq = image_mngmnt.stream[*p_handle].properties.dphy_freq;
		src_cfg.csi.interface = image_mngmnt.stream[*p_handle].properties.interface;
	}

	// mark data path used
	image_mngmnt.stream[*p_handle].data_path = data_path;

	// [source 0:csi0 1:csi1 2:dhub] [sink dhub:1 dev:2]"),
	switch(data_path)
	{
		case IMG_PROC_PATH_CSI2HOST0_TO_DH:
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_DHUB;
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX1;
			break;

		case IMG_PROC_PATH_CSI2HOST0_TO_DV:
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_DEV;
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX1;
			break;

		case IMG_PROC_PATH_CSI2HOST0_TO_DH_DV:
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX1; // TODO:ethan supported?
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_DEV|IMGP_SINK_DHUB; // ????????????????????????????????? not clear???
			break;

		case IMG_PROC_PATH_CSI2HOST1_TO_DV:
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX2;
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_DEV;
			break;
		case IMG_PROC_PATH_CSI2HOST1_TO_DH:
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX2;
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_DHUB;
			break;

		case IMG_PROC_PATH_CSI2HOST1_TO_DH_DV:
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX2;
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_DEV|IMGP_SINK_DHUB;
			break;

		case IMG_PROC_PATH_DHUB_TO_DV:
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_DHUB;
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_DEV;
			break;
		case IMG_PROC_PATH_CSI2HOST0_TO_IMGRES:
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_IMGRES;
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX1;
			break;
		case IMG_PROC_PATH_CSI2HOST1_TO_IMGRES:
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_IMGRES;
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX2;
			break;
		case IMG_PROC_PATH_CSI2HOST0_TO_IMGRES_DV:
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_IMGRES|IMGP_SINK_DEV;
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX1;
			break;
		case IMG_PROC_PATH_CSI2HOST1_TO_IMGRES_DV:
			image_mngmnt.stream[*p_handle].sink = IMGP_SINK_IMGRES | IMGP_SINK_DEV;
			image_mngmnt.stream[*p_handle].src_id = IMGP_SRC_CSI_RX2;
			break;
		case IMG_PROC_PATH_INVALID_LAST:
			return IMAGE_PROC_RC_DATA_PATH_INVALID;
	}

	// Setup Pipeline with source & sink: [source 0:csi0 1:csi1 2:dhub] [sink dhub:1 dev:2]
	LOG_DEBUG(LOG_MOD_CSI, "Create Pipeline source id=<%d>, 0:csi0  1:csi1 2:dhub\n",image_mngmnt.stream[*p_handle].src_id);
	image_mngmnt.pl_handle[image_mngmnt.stream[*p_handle].src_id] = IMGP_PipelineCreate((IMGP_HANDLE )image_mngmnt.imgp_handle, image_mngmnt.stream[*p_handle].src_id, &src_cfg);

	// case DHUB participate we need to insert frame address to the queue
	if (image_mngmnt.stream[*p_handle].src_id == IMGP_SRC_DHUB || (image_mngmnt.stream[*p_handle].sink & IMGP_SINK_DHUB) ||
			((image_mngmnt.stream[*p_handle].sink & IMGP_SINK_IMGRES) && (image_mngmnt.stream[*p_handle].config.imgres_paths & IMGRES_DHUB)))
	{
		int i;

		/// Push a minimum of 2 frames
		/// if only one frame is available then push 2 frames with same frame address
		for (i = 0; i < NUM_OF_FRAMES_TO_DHUB; i++)
		{
			LOG_DEBUG(LOG_MOD_CSI, "IMGP_PipelineEnqueueBuf, frame->phy_addr %x\n", img_addr);
			image_mngmnt.stream[*p_handle].frame[i].phy_addr = (void *)img_addr;
			IMGP_PipelineEnqueueBuf(image_mngmnt.pl_handle[image_mngmnt.stream[*p_handle].src_id] , &(image_mngmnt.stream[*p_handle].frame[i])/*frame*/);
		}
	}

	IMGP_PipelineSetProp(image_mngmnt.pl_handle[image_mngmnt.stream[*p_handle].src_id] , &image_mngmnt.stream[*p_handle].config);
	LOG_INFO(LOG_MOD_CSI, "Pipeline Sink=<%d>   dhub:1 dev:2 imgres:4]\n",image_mngmnt.stream[*p_handle].sink);
	if (IMGP_PipelineConnectSink(image_mngmnt.pl_handle[image_mngmnt.stream[*p_handle].src_id] , image_mngmnt.stream[*p_handle].sink) != IMGP_SUCCESS) {
		LOG_ERROR(LOG_MOD_CSI, "IMGP_PipelineConnectSink failed \n");
		return IMAGE_PROC_RC_FAIL;
	}

	return IMAGE_PROC_RC_OK;
}

/**
 * @brief 					Release data path and resources
 *
 * @param					handle - valid data path handle to release
 * @return on success 		IMAGE_PROC_RC_OK
 * 							IMAGE_PROC_RC_DATA_PATH_NOT_SELECTED
 */
uint32_t image_proc_datapath_release(uint8_t handle)
{
	if (image_mngmnt.state == IMAGE_PROC_STATE_IDLE)
		return IMAGE_PROC_RC_NOT_INITIALIZED;

	if (handle >= MAX_NUM_OF_DATA_PATH)
		return IMAGE_PROC_RC_DATA_PATH_ERROR_HANDLE;

	if (image_mngmnt.stream[handle].state == DATA_PATH_IDLE)
		return IMAGE_PROC_RC_DATA_PATH_NOT_CONFIGURED;

	LOG_DEBUG(LOG_MOD_CSI, "image_proc_datapath_release\n");

	// always return  IMGP_SUCCESS
	if (IMGP_PipelineDestroy(image_mngmnt.imgp_handle , image_mngmnt.pl_handle[image_mngmnt.stream[handle].src_id] ) != IMGP_SUCCESS)
		return IMAGE_PROC_RC_FAIL;

	// mark invalid datapath and reset state
	image_mngmnt.stream[handle].data_path = IMG_PROC_PATH_INVALID_LAST;
	image_mngmnt.stream[handle].state = DATA_PATH_IDLE;

	return IMAGE_PROC_RC_OK;
}


/**
 * @brief Start capture the stream according to the configuration
 *
 * @param					handle - data path handle to start
 * @param					frame_ready_cb_f - register a callback
 * 							to be notified on frame ready
 *

 * @return on success 		IMAGE_PROC_RC_OK
 * 							IMAGE_PROC_RC_DATA_PATH_NOT_INITIALIZED
 * 							IMAGE_PROC_RC_DATA_PATH_NOT_CONFIGURED
 * 							IMAGE_PROC_RC_DATA_PATH_ALREADY_STARTED
 */
uint32_t image_proc_start_capture(uint8_t handle, frame_ready_cb_f ready_cb)
{
	if (image_mngmnt.state == IMAGE_PROC_STATE_IDLE)
			return IMAGE_PROC_RC_NOT_INITIALIZED;

	if (handle >= MAX_NUM_OF_DATA_PATH)
		return IMAGE_PROC_RC_DATA_PATH_ERROR_HANDLE;

	if (image_mngmnt.stream[handle].state != DATA_PATH_CONFIGURED)
		return IMAGE_PROC_RC_DATA_PATH_NOT_CONFIGURED;

	image_mngmnt.stream[handle].ready_cb = ready_cb;

	IMGP_RegisterForEventCallback( image_mngmnt.imgp_handle , EventHandler, (void*)(uint32_t)handle);

	// Start selected pipeline [pl 0:csiRx1 1:csiRx2 2:Dhub]
	IMGP_PipelineStart(image_mngmnt.pl_handle[image_mngmnt.stream[handle].src_id]);

	image_mngmnt.state = IMAGE_PROC_STATE_STARTED;

	//TODO: ETHAN REMOVE ?????????????????????????????????????????????????????????????????????
	//mdelay(100000);// need a delay in case we use trigger after the start

	return IMAGE_PROC_RC_OK;

}


/**
 * @brief Trigger capture of a frame, one shot
 *
 * @param					handle - data path handle to stop
 * @return on success 		IMAGE_PROC_RC_OK
 * 							IMAGE_PROC_RC_FAIL
 *
 */
uint32_t image_proc_trigger_capture(uint8_t handle)
{
	if (IMGP_TriggerFrameCapture(image_mngmnt.pl_handle[image_mngmnt.stream[handle].src_id], image_mngmnt.stream[handle].sink) != IMGP_SUCCESS)
		return IMAGE_PROC_RC_FAIL;

	return IMAGE_PROC_RC_OK;
}


/**
 * @brief Stop capture the stream
 *
 * @param					handle - data path handle to stop
 *
 * @return on success 		IMAGE_PROC_RC_OK
 * 							IMAGE_PROC_RC_DATA_PATH_NOT_STARTED
 * 							IMAGE_PROC_RC_DATA_PATH_NOT_CONFIGURED
 */
uint32_t image_proc_stop_capture(uint8_t handle)
{
	if (image_mngmnt.state != IMAGE_PROC_STATE_STARTED)
		return IMAGE_PROC_RC_DATA_PATH_NOT_STARTED;

	if (handle >= MAX_NUM_OF_DATA_PATH)
		return IMAGE_PROC_RC_DATA_PATH_ERROR_HANDLE;

	if (image_mngmnt.stream[handle].state != DATA_PATH_CONFIGURED)
		return IMAGE_PROC_RC_DATA_PATH_NOT_CONFIGURED;

	// need here to expose handle via the source... they decide it over the source and this is how pipeline create
	RESULT res = IMGP_PipelineStop(image_mngmnt.pl_handle[image_mngmnt.stream[handle].src_id]);

	return (res == IMGP_SUCCESS) ? IMAGE_PROC_RC_OK : IMAGE_PROC_RC_FAIL;
}

/**
 * 	@brief  For debug, display register status
 *
 * 	@param	handle
 */
int  image_proc_status(uint8_t handle)
{
	int status  = IMGP_DisplayStatus(image_mngmnt.pl_handle[image_mngmnt.stream[handle].src_id]);
	return status;
}

int image_proc_get_frames_counters(uint8_t handle, uint32_t *counters)
{
	int status = IMGP_GetCounters(image_mngmnt.pl_handle[image_mngmnt.stream[handle].src_id], counters);
	return status;
}


typedef int (*irq_handle_func)(void* param);
int diag_GICSetHandle(int intId, irq_handle_func handle, void* param)
{
	// We use the same interrupt handler name as in the vector
	//NVIC_SetVector((IRQn_Type)intId, (uint32_t)handle);
	return 0;
}

void diag_GICSetInt(int MPid, int intId, int enable)
{
	if (enable)
		NVIC_EnableIRQ((IRQn_Type)intId);
	else
		NVIC_DisableIRQ((IRQn_Type)intId);
}

void mdelay(int n)
{
	for (int i = 0; i < (n * 4); i++)
		;
}

void delay_us_real(int n)
{
	for (int i = 0; i < (n * 4); i++)
		;
}

void delay_us(int n)
{
	delay_us_real(n);
}


/**
 * sysPLL0                         frequency 400000000
 * sysPLL1                         frequency 200000000
 * cpu_clk                         frequency 400000000 [SYSPLL0/1]
 * ahb_clk                         frequency 100000000 [SYSPLL0/4]
 * apb_clk                         frequency 50000000 [SYSPLL0/8]
 * ipi_clk                         frequency 133333336 [SYSPLL0/3]
 * i2c0_mstr_core_clk              frequency 100000000 [SYSPLL0/4]
 * i2c1_mstr_core_clk              frequency 100000000 [SYSPLL0/4]
 * i2c_slv_core_clk                frequency 100000000 [SYSPLL0/4]
 * usb2_core_clk                   frequency 100000000 [SYSPLL0/4]
 * img_dphyrx1_txclkesc            frequency 100000000 [SYSPLL0/4]
 * img_dphyrx2_txclkesc            frequency 100000000 [SYSPLL0/4]
 * img_scan_byte_clk               frequency 200000000 [SYSPLL0/2]
 */
void mipi_enable_clocks(void)
{
	uint32_t out_rate;
	//en_clk_status out_status;

	//clk_get_rate(SYSPLL0_CLKOUT, &out_rate);
	//clk_is_enabled(SYSPLL0_CLKOUT, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate SYSPLL0_CLKOUT %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(SYSPLL1_CLKOUT, &out_rate);
	//clk_is_enabled(SYSPLL1_CLKOUT, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate SYSPLL1_CLKOUT %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(CPU_CLK, &out_rate);
	//clk_is_enabled(CPU_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate CPU_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(AHB_CLK, &out_rate);
	//clk_is_enabled(AHB_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate AHB_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(APB_CLK, &out_rate);
	//clk_is_enabled(APB_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate APB_CLK %d is enabled %d\n", out_rate, out_status);

	clk_get_rate(IPI_CLK, &out_rate);
	clk_enable(IPI_CLK);
	//clk_is_enabled(IPI_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IPI_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_CFG_CLK, &out_rate);
	clk_enable(IMG_CFG_CLK);
	//clk_is_enabled(IMG_CFG_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_CFG_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_APB_CLK, &out_rate);
	clk_enable(IMG_APB_CLK);
	//clk_is_enabled(IMG_APB_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_APB_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_SYS_CLK, &out_rate);
	clk_enable(IMG_SYS_CLK);
	//clk_is_enabled(IMG_SYS_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_SYS_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(I2C0_MSTR_CORE_CLK, &out_rate);
	//clk_is_enabled(I2C0_MSTR_CORE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate I2C0_MSTR_CORE_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(I2C1_MSTR_CORE_CLK, &out_rate);
	//clk_is_enabled(I2C1_MSTR_CORE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate I2C1_MSTR_CORE_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(I2C_SLV_CORE_CLK, &out_rate);
	//clk_is_enabled(I2C_SLV_CORE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate I2C_SLV_CORE_CLK %dis enabled %d\n", out_rate, out_status);

	clk_get_rate(IMG_DPHYRX1_TXCLKESC, &out_rate);
	clk_enable(IMG_DPHYRX1_TXCLKESC);
	//clk_is_enabled(IMG_DPHYRX1_TXCLKESC, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_DPHYRX1_TXCLKESC %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_DPHYRX2_TXCLKESC, &out_rate);
	//clk_enable(IMG_DPHYRX2_TXCLKESC);
	//clk_is_enabled(IMG_DPHYRX2_TXCLKESC, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_DPHYRX2_TXCLKESC %dis enabled %d\n", out_rate, out_status);

	clk_get_rate(IMG_SCAN_BYTE_CLK, &out_rate);
	clk_enable(IMG_SCAN_BYTE_CLK);
	//clk_is_enabled(IMG_SCAN_BYTE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_SCAN_BYTE_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_CAM_CLK, &out_rate);
	//clk_enable(IMG_CAM_CLK);
	//clk_is_enabled(IMG_CAM_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_CAM_CLK %dis enabled %d\n", out_rate, out_status);
	//clk_enable(IMG_TEST_CLK150M_GRP0);
	//clk_enable(IMG_TEST_CLK312P5M_GRP0);
	//clk_enable(IMG_TEST_CLK312P5M_GRP1);
	//clk_enable(IMG_TEST_CLK400M_GRP0);

	//hw_reg_write(GLOBAL_S_BASE_ADDRESS+GLOBAL_CAMERA_MUTECNTL_OFFSET, 0x19);
	//hw_reg_write(GLOBAL_S_BASE_ADDRESS+GLOBAL_IPI_CLK_CTRL_OFFSET, 0x5d);
}

/**
 * sysPLL0                         frequency 400000000
 * sysPLL1                         frequency 200000000
 * cpu_clk                         frequency 400000000 [SYSPLL0/1]
 * ahb_clk                         frequency 100000000 [SYSPLL0/4]
 * apb_clk                         frequency 50000000 [SYSPLL0/8]
 * ipi_clk                         frequency 133333336 [SYSPLL0/3]
 * i2c0_mstr_core_clk              frequency 100000000 [SYSPLL0/4]
 * i2c1_mstr_core_clk              frequency 100000000 [SYSPLL0/4]
 * i2c_slv_core_clk                frequency 100000000 [SYSPLL0/4]
 * usb2_core_clk                   frequency 100000000 [SYSPLL0/4]
 * img_dphyrx1_txclkesc            frequency 100000000 [SYSPLL0/4]
 * img_dphyrx2_txclkesc            frequency 100000000 [SYSPLL0/4]
 * img_scan_byte_clk               frequency 200000000 [SYSPLL0/2]
 */
void mipi_disable_clocks(void)
{
	uint32_t out_rate;
	//en_clk_status out_status;

	//clk_get_rate(SYSPLL0_CLKOUT, &out_rate);
	//clk_is_enabled(SYSPLL0_CLKOUT, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate SYSPLL0_CLKOUT %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(SYSPLL1_CLKOUT, &out_rate);
	//clk_is_enabled(SYSPLL1_CLKOUT, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate SYSPLL1_CLKOUT %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(CPU_CLK, &out_rate);
	//clk_is_enabled(CPU_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate CPU_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(AHB_CLK, &out_rate);
	//clk_is_enabled(AHB_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate AHB_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(APB_CLK, &out_rate);
	//clk_is_enabled(APB_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate APB_CLK %d is enabled %d\n", out_rate, out_status);

//	clk_get_rate(IPI_CLK, &out_rate);
	clk_disable(IPI_CLK);
	//clk_is_enabled(IPI_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IPI_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_CFG_CLK, &out_rate);
	clk_disable(IMG_CFG_CLK);
	//clk_is_enabled(IMG_CFG_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_CFG_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_APB_CLK, &out_rate);
	clk_disable(IMG_APB_CLK);
	//clk_is_enabled(IMG_APB_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_APB_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_SYS_CLK, &out_rate);
	clk_disable(IMG_SYS_CLK);
	//clk_is_enabled(IMG_SYS_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_SYS_CLK %d is enabled %d\n", out_rate, out_status);

	//clk_get_rate(I2C0_MSTR_CORE_CLK, &out_rate);
	//clk_is_enabled(I2C0_MSTR_CORE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate I2C0_MSTR_CORE_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(I2C1_MSTR_CORE_CLK, &out_rate);
	//clk_is_enabled(I2C1_MSTR_CORE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate I2C1_MSTR_CORE_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(I2C_SLV_CORE_CLK, &out_rate);
	//clk_is_enabled(I2C_SLV_CORE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate I2C_SLV_CORE_CLK %dis enabled %d\n", out_rate, out_status);

//	clk_get_rate(IMG_DPHYRX1_TXCLKESC, &out_rate);
	clk_disable(IMG_DPHYRX1_TXCLKESC);
	//clk_is_enabled(IMG_DPHYRX1_TXCLKESC, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_DPHYRX1_TXCLKESC %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_DPHYRX2_TXCLKESC, &out_rate);
	//clk_enable(IMG_DPHYRX2_TXCLKESC);
	//clk_is_enabled(IMG_DPHYRX2_TXCLKESC, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_DPHYRX2_TXCLKESC %dis enabled %d\n", out_rate, out_status);

//	clk_get_rate(IMG_SCAN_BYTE_CLK, &out_rate);
	clk_disable(IMG_SCAN_BYTE_CLK);
	//clk_is_enabled(IMG_SCAN_BYTE_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_SCAN_BYTE_CLK %dis enabled %d\n", out_rate, out_status);

	//clk_get_rate(IMG_CAM_CLK, &out_rate);
	//clk_enable(IMG_CAM_CLK);
	//clk_is_enabled(IMG_CAM_CLK, &out_status);
	//LOG_INFO(LOG_MOD_SYSTEM, "SR100 clock rate IMG_CAM_CLK %dis enabled %d\n", out_rate, out_status);
	//clk_enable(IMG_TEST_CLK150M_GRP0);
	//clk_enable(IMG_TEST_CLK312P5M_GRP0);
	//clk_enable(IMG_TEST_CLK312P5M_GRP1);
	//clk_enable(IMG_TEST_CLK400M_GRP0);

	//hw_reg_write(GLOBAL_S_BASE_ADDRESS+GLOBAL_CAMERA_MUTECNTL_OFFSET, 0x19);
	//hw_reg_write(GLOBAL_S_BASE_ADDRESS+GLOBAL_IPI_CLK_CTRL_OFFSET, 0x5d);
}