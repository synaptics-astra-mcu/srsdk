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
 * @file dma_channel.c
 *
 * @brief   dma channel configuration, part of the dma driver
 * 			Configures a channel flow
 *
 * @details After allocating a channel by the DMA driver
 *          Configure a channel:
 *          	dma_config_channel: must be called for transfer attributes
 *          Channel with source triggers -- add trigger capability by calling:
 *          	dma_config_channel_trigger_in:
 *          Channel with destination  triggers -- add trigger capability by calling:
 *          	dma_config_channel_trigger_in:
 *          Channel with 2d -- add 2d capability by calling:
 *          	dma_config_channel_2d
 *
 */

#include "syna_device.h"
#include "dma.h"
#include "hardware_reg.h"
#include "hw_reg_macro.h"
#include "dma1_registers.h"
#include "mem_attrib_tt.h"
#include "dev_common.h"
#include "region_defs.h"

///////////////// STATIC VAR /////////////////

// holds number of in / out trigger lines

#define DMA_NUM_OF_CHANNELS					8

#define DMA_CHANNEL_N(base_addr, ch_num)    (base_addr + (DMA_CHANNEL_CHANNEL_BLOCK_SIZE * ch_num))
#define DMA_CH_OFFS(instance, ch_num) 	 	(ch_mngmnt[instance].ch_attribute[ch_num].base_address + (DMA_CHANNEL_CHANNEL_BLOCK_SIZE * ch_num))
#define DMA_CH_MNG(instance, ch_num)		(ch_mngmnt[instance].ch_attribute[ch_num])

struct ch_attribute
{
	uint32_t  extended_fifo_depth;      // bit fields for extended fifo depth channels	CH_BUILDCFG0
	uint8_t   support_2d;      			// bit fields for 2d channel support 		  	CH_BUILDCFG1
	uint8_t   has_trigin;      			// Has hardware trigger input ports 			CH_BUILDCFG1
	uint8_t   is_free; 	    			// is channel available == 1
	uint8_t   trig_in_sel;     			// configured trigger in number, 0xff for invalid
	enum dma_channel_secured_type 		secured;
	enum dma_channel_privileged_type 	privileged;
	dma_interrupt_cb_f 					dma_callback;
	uint32_t							base_address;
};

struct channel_management
{
	uint32_t			address;
	uint32_t  			number_of_channels;         // num of hw channels  DMA_BUILDCFG0 NUM_CHANNELS
	uint16_t  			num_of_in_trigger_lines;    // number of hw trigger in channels  DMA_BUILDCFG1
	struct ch_attribute	ch_attribute[DMA_NUM_OF_CHANNELS];
};

////////////////// STATIC data //////////////////

//static struct ch_attribute dma_channel_internal_info[DMA_NUM_OF_CHANNELS] = {{0}};
static struct channel_management ch_mngmnt[DMA_NUM_INSTANCE] = {
		{.address = DMA0_BASE_ADDRESS,
		 .number_of_channels = 0,},
		{.address = DMA1_BASE_ADDRESS,
		 .number_of_channels = 0,},
};

static void dma_reset_channel(dma_instance_t instance, uint32_t ch);
static void dma350_ch_set_desmemattr(uint32_t instance, int32_t ch, uint8_t memattr, uint8_t shareattr);
static void dma350_ch_set_srcmemattr(uint32_t instance, int32_t ch, uint8_t memattr, uint8_t shareattr);
static bool is_tcm_memory(uint32_t addr);

/////////////////////// IMPLEMENTATION ////////////////////////////////////////////

/**
 * @brief read HW attributes of channels
 *
 *  read number of trigger input and trigger out
 *  and set them in the channel
 *  set all channels as free
 *
 *  @param dma_instance_t:  	instance of the DMA
 *
 *  @return  DMA_CHANNEL_RC_OK					on success
 *  		 DMA_RC_INVALID_INSTANCE
 *  		 DMA_CHANNEL_RC_ERR_NUMBER_OF_CHANNEL
 */
INIT_CODE uint32_t dma_channel_construct_all(dma_instance_t instance)
{
	if (instance != DMA_INSTANCE_0 && instance != DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	ch_mngmnt[instance].num_of_in_trigger_lines =
			HW_REG_FIELD_READ(ch_mngmnt[instance].address, DMA0_DMA_BUILDCFG1, NUM_TRIGGER_IN);

	ch_mngmnt[instance].number_of_channels =
			HW_REG_FIELD_READ(ch_mngmnt[instance].address, DMA0_DMA_BUILDCFG0, NUM_CHANNELS) + 1;

	if (ch_mngmnt[instance].number_of_channels > DMA_NUM_OF_CHANNELS)
	{
		ch_mngmnt[instance].number_of_channels = 0;
		return DMA_RC_ERR_NUMBER_OF_CHANNEL;
	}

	// loop on all channels and read the capabilities
	for (int i = 0; i < ch_mngmnt[instance].number_of_channels; i++)
	{
		ch_mngmnt[instance].ch_attribute[i].extended_fifo_depth = // [7:0] DATA_BUFF_SIZE
				HW_REG_FIELD_READ(DMA_CHANNEL_N(ch_mngmnt[instance].address, i), DMA0_DMACH0_CH_BUILDCFG0, DATA_BUFF_SIZE) + 1;

		ch_mngmnt[instance].ch_attribute[i].support_2d =  // HAS_2D bit 2
				HW_REG_FIELD_READ(DMA_CHANNEL_N(ch_mngmnt[instance].address, i), DMA0_DMACH0_CH_BUILDCFG1, HAS_2D);

		ch_mngmnt[instance].ch_attribute[i].has_trigin = // HAS_TRIGIN bit 5
				HW_REG_FIELD_READ(DMA_CHANNEL_N(ch_mngmnt[instance].address, i), DMA0_DMACH0_CH_BUILDCFG1, HAS_TRIGIN);

		ch_mngmnt[instance].ch_attribute[i].is_free = 1;
	}
	return DMA_RC_OK;
}

/**
 * @brief de init all channels stop if needed
 *

 *
 *  @param dma_instance_t:  	instance of the DMA
 *
 *  @return  DMA_CHANNEL_RC_OK					on success
 */
uint32_t dma_channel_deinit_all(dma_instance_t instance)
{
	if (instance != DMA_INSTANCE_0 && instance !=  DMA_INSTANCE_1)
			return DMA_RC_INVALID_INSTANCE;

	if (ch_mngmnt[instance].number_of_channels != DMA_NUM_OF_CHANNELS)
			return DMA_RC_CHANNEL_NOT_CONFIGURED;

	// loop on all channels and stop if needed
	for (int i = 0; i < ch_mngmnt[instance].number_of_channels; i++)
	{
		uint32_t rc= dma_channel_stop(instance, i);

		if (rc != DMA_RC_OK)
			return DMA_RC_ERR_CHANNEL_STOP;
	}
	return DMA_RC_OK;
}

/**
 * @brief Channel Configuration
 *		 
 * 		  NOT THREAD SAFE
 *
 * 		  Set the following channel attributes:
 *		  src to copy from  - dst address target
 *		  src/dst type<peripheral/memory>
 *		  callback for channel events
 *		  increment step (1 for peripheral)
 *		  src/dest secured/privileged
 *
 *		  - NOTE -
 *		  callback function from interrupt context, defer work to your task
 * @param  dma_instance_t  	IN  instance of the DMA
 * @param  ch  				IN  channel id
 * @param  config  			IN  generic channel configuration
 *
 * @return 	DMA_CHANNEL_RC_OK					on success
 *  		DMA_RC_INVALID_CHANNEL_NUMBER 		no such channel
 *          DMA_CHANNEL_RC_INVALID_SRC_ADDR 	invalid source address
 *  		DMA_CHANNEL_RC_INVALID_DEST_ADDR 	invalid destination address
 *  		DMA_RC_ERR_2D_NOT_AVAILABLE			req for 2d but no support
 */
uint32_t dma_channel_config(dma_instance_t instance, int32_t ch, dma_channel_cnfg_t *config)
{
	struct dma350_memattr memattr;

	if (instance != DMA_INSTANCE_0 && instance !=  DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	if (ch >= ch_mngmnt[instance].number_of_channels)
		return DMA_RC_INVALID_CHANNEL_NUMBER;

	// SOURCE ADDRESS
	// get source memory attribute
	if (dma_get_memattr((void*)config->src.address, &memattr, false) != DMA350_LIB_ERR_NONE) // ???? true before ????
		return DMA_RC_INVALID_DEST_ADDR;

	dma350_ch_set_srcmemattr(instance, ch, memattr.mpu_attribute, memattr.mpu_shareability);

	if (memattr.nonsecure)
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRANSCFG, SRCNONSECATTR, 0x1); // - 1: Non-secure
	}
	else
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRANSCFG, SRCNONSECATTR, 0x0); // 0: Secure
	}

	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRANSCFG, SRCMAXBURSTLEN, config->src_max_burst_size);

	// Channel Source Address Register
	hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_SRCADDR_OFFSET, config->src.address);

	if(is_tcm_memory(config->src.address))
		hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_SRCADDRHI_OFFSET, 1);

	// DESTINATION ADDRESS
	// get destination memory attribute
	if (dma_get_memattr((void*)config->dst.address, &memattr, true) != DMA350_LIB_ERR_NONE)
		return DMA_RC_INVALID_DEST_ADDR;


	dma350_ch_set_desmemattr(instance, ch, memattr.mpu_attribute, memattr.mpu_shareability);

	if(memattr.nonsecure)
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRANSCFG, DESNONSECATTR, 0x1); // - 1: Non-secure
	}
	else
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRANSCFG, DESNONSECATTR, 0x0);
	}

	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRANSCFG, DESMAXBURSTLEN, config->dst_max_burst_size);

	// Channel Destination Address Register
	hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_DESADDR_OFFSET, config->dst.address);

	if(is_tcm_memory(config->dst.address))
		hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_DESADDRHI_OFFSET, 1);

	// register callback
	ch_mngmnt[instance].ch_attribute[ch].dma_callback = config->dma_callback;

	// CH_XSIZE Lower Bits [15:0]
	// This register defines the number of data units copied during the DMA command up to 16 bits
	//in the X dimension
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XSIZE, SRCXSIZE, config->src_x_size);
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XSIZE, DESXSIZE, config->dst_x_size);

	// Assume we have same size for now src dst
	if (config->src_x_size > (uint32_t)0x0FFFF)
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XSIZEHI, SRCXSIZEHI, (config->src_x_size & 0xFFFF0000UL) >> 16U);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XSIZEHI, DESXSIZEHI, (config->dst_x_size & 0xFFFF0000UL) >> 16U);
	}
	else
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XSIZEHI, SRCXSIZEHI, 0);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XSIZEHI, DESXSIZEHI, 0);
	}

	//TODO: if needs to imlement command mpde
	//HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, DONETYPE, 0x1);

	// set transize Transfer Entity Size Size in bytes = 2^TRANSIZE.
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, TRANSIZE, config->transfer_size);

	//XTYPE  001: continue Copy data in a continuous manner from source to the destination
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, XTYPE, config->xtype);

	//YTYPE  001: continue Copy data in a continuous manner from source to the destination
	///< enables and disables the 2D operation and determines its type.
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, YTYPE, config->ytype);

	// DMA0_DMACH0_CH_XADDRINC  -- Channel X Dimension Address Increment Register SRCXADDRINC
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XADDRINC, SRCXADDRINC, config->src_x_addr_inc);
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_XADDRINC, DESXADDRINC, config->dst_x_addr_inc);

	// CMDRESTARTINFEN Enable Infinite Automatic Command Restart
	// The infinite loop of automatic restarts can only be broken by DISABLECMD or STOPCMD
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_AUTOCFG, CMDRESTARTINFEN, config->cmd_restart_inf);

	if (config->ytype != CHANNEL_CTRL_YTYPE_OPERATION_1D_ONLY)
	{
		if (ch_mngmnt[instance].ch_attribute[ch].support_2d == 0)
			return DMA_RC_ERR_2D_NOT_AVAILABLE;

		///< The Y direction address stride at the source
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_YADDRSTRIDE, SRCYADDRSTRIDE, config->dma_2d.src_y_stride);
		///< The Y direction address stride at the destination
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_YADDRSTRIDE, DESYADDRSTRIDE, config->dma_2d.dst_y_stride);
		///< The number of rows of data to be transferred at the source
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_YSIZE, SRCYSIZE, config->dma_2d.src_y_size);
		///< The number of rows of data to be written at the destination
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_YSIZE, DESYSIZE, config->dma_2d.dst_y_size);
	}

	return DMA_RC_OK;
}

/**
 * @brief	configure trigger input/source
 *
 *			Configure trigger attributes only
 *
 * @param   instance	    instance of the DMA
 * @param 	ch				channel
 * @param 	trig_in   		trigger settings
 * @return 	DMA_RC_OK 		on success
 * 			DMA_RC_INVALID_INSTANCE
 *			DMA_CHANNEL_RC_INVALID_CHANNEL no such channel
 *			DMA_RC_ERR_SEC_CFG_LCK security is locked, error
 */
uint32_t dma_channel_config_trigger_in(dma_instance_t instance, int32_t ch, dma_trigger_in_transfer_t *trig_in)
{
	if (instance != DMA_INSTANCE_0 && instance != DMA_INSTANCE_1)
			return DMA_RC_INVALID_INSTANCE;

	if (ch >= ch_mngmnt[instance].number_of_channels)
		return DMA_RC_INVALID_CHANNEL_NUMBER;

	if (ch_mngmnt[instance].ch_attribute[ch].has_trigin == 0)
		return DMA_RC_NO_IN_TRIGGER_AVAILABLE;

	if (HW_REG_FIELD_READ(ch_mngmnt[instance].address, DMA0_SCFG_CTRL, SEC_CFG_LCK) != 0)
		return DMA_RC_ERR_SEC_CFG_LCK;

	if (trig_in->sel >= ch_mngmnt[instance].num_of_in_trigger_lines)
		return DMA_RC_ERR_TRIGGER_IN_INVALID_NUM;

	// can reduce number of write here.. use register write directly ...
	uint32_t scfg = hw_reg_read(ch_mngmnt[instance].address + DMA0_SCFG_TRIGINSEC0_OFFSET);
	if (trig_in->is_source)
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRIGINCFG, SRCTRIGINSEL, 	trig_in->sel);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRIGINCFG, SRCTRIGINTYPE, 	trig_in->type);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRIGINCFG, SRCTRIGINMODE, 	trig_in->mode);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRIGINCFG, SRCTRIGINBLKSIZE,trig_in->blksize);

		// CH_INTREN -- for debug enable interrupt notification on trigger
		// INTREN_SRCTRIGINWAIT  Channel is waiting for Source Trigger Interrupt Enable
		// When set to HIGH,enables INTR_SRCTRIGINWAIT to be set and raise an interrupt when
		// STAT_SRCTRIGINWAIT status flag is asserted
		//HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_SRCTRIGINWAIT, 0x1);

		//  USESRCTRIGIN Enable Source Trigger Input use for this command. 1: enable
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, USESRCTRIGIN, 0x1);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, USEDESTRIGIN, 0x0);

		if (HW_REG_FIELD_READ(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_SRCTRANSCFG, SRCNONSECATTR)) // - 1: Non-secure
			scfg |= (0x1UL << trig_in->sel); // non secure
		else
			scfg &= ~(0x1UL << trig_in->sel); // secure
	}
	else
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRIGINCFG, DESTRIGINSEL, 	trig_in->sel);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRIGINCFG, DESTRIGINTYPE, 	trig_in->type);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRIGINCFG, DESTRIGINMODE, 	trig_in->mode);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRIGINCFG, DESTRIGINBLKSIZE,trig_in->blksize);
		//HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_DESTRIGINWAIT, 0x1);

		//  USESRCTRIGIN Enable Source Trigger Input use for this command. 1: enable
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, USESRCTRIGIN, 0x0);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CTRL, USEDESTRIGIN, 0x1);

		if (HW_REG_FIELD_READ(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_DESTRANSCFG, DESNONSECATTR)) // - 1: Non-secure
			scfg |= (0x1UL << trig_in->sel); // non secure
		else
			scfg &= ~(0x1UL << trig_in->sel); // secure
	}
	hw_reg_write(ch_mngmnt[instance].address + DMA0_SCFG_TRIGINSEC0_OFFSET, scfg);

	return DMA_RC_OK;
}

/**
 * @brief	get input trigger
 *
 * @param 	OUT in_trig_id = input trigger id
 * @return  DMA_RC_OK on success
 * 			DMA_CHANNEL_RC_NO_IN_TRIGGER_AVAILABLE -  no more input trigger lines
 */
uint32_t	dma_channel_get_src_trigger_in(dma_instance_t instance, int32_t ch, uint8_t *in_trig_id)
{
	return DMA_RC_OK;
}

/**
 * @brief Start channel
 *
 *		  NOT THREAD SAFE
 * 		  Start copy data according channel configuration
 * 		  If callback function registered on configuration, events are reported
 * 		  - NOTE -
 *		  callback function from interrupt context, defer work to your task
 *		  Enable interrupts on done and error
 *
 * @param   instance	 instance of the DMA
 * @param   ch  		 channel to start
 *
 * @return 	DMA_RC_OK on success
 * 			DMA_RC_INVALID_INSTANCE
 *			DMA_CHANNEL_RC_INVALID_CHANNEL no such channel
 *			DMA_RC_ERR_STAT_OPERATION       dma encounters an error during its operation
 */
uint32_t	dma_channel_start(dma_instance_t instance, int32_t ch)
{

	if (instance != DMA_INSTANCE_0 && instance != DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	if (ch >= ch_mngmnt[instance].number_of_channels)
		return DMA_RC_INVALID_CHANNEL_NUMBER;

	// Channel Interrupt Enable Register, Done Interrupt Enable
	// When set to HIGH, enables the INTR_DONE to be set
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_DONE, 0x1);
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_ERR, 0x1);

	// ENABLECMD  When set to 1, enables the channel to run its programmed task
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CMD, ENABLECMD, 0x1);

	// verify status Channel Status Register STAT_ERR
	// Error Status Flag. This flag will be set to HIGH if the DMA encounters an error during
	// its operation
	if (HW_REG_FIELD_READ(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_STATUS, STAT_ERR) != 0)
		return DMA_RC_ERR_STAT_OPERATION;

	if(instance == DMA_INSTANCE_0 )
		NVIC_EnableIRQ(DMA0_CHANNEL0_IRQn + ch); // channel start from 0
	else
		NVIC_EnableIRQ(DMA1_CHANNEL0_IRQn + ch); // channel start from 0
	return DMA_RC_OK;
}

/**
 * @brief Stop a channel
 *
 *		  NOT THREAD SAFE
 * 		  Stop a channel
 * 		  If callback function registered on configuration, events are reported
 * 		  - NOTE -
 *		  callback function from interrupt context, defer work to your task
 *
 *		  flow
 *		  enable interrupt for stop
 *		  send stop cmd
 *		  verify no error
 *
 * @param   instance	 instance of the DMA
 * @param  ch  	channel id
 *
 * @return 	DMA_RC_OK on success
 * 			DMA_RC_INVALID_INSTANCE
 *			DMA_CHANNEL_RC_INVALID_CHANNEL no such channel
 *			DMA_RC_ERR_STAT_OPERATION       dma encounters an error during its operation
 */
uint32_t dma_channel_stop(dma_instance_t instance, int32_t ch)
{
	if (instance != DMA_INSTANCE_0 && instance != DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	if (ch >= ch_mngmnt[instance].number_of_channels)
		return DMA_RC_INVALID_CHANNEL_NUMBER;

	// channels is free, nothing to do
	if (ch_mngmnt[instance].ch_attribute[ch].is_free)
		return DMA_RC_OK;

	NVIC_DisableIRQ(DMA0_CHANNEL0_IRQn + ch); // channel start from 0

	// Channel Interrupt Enable Register, Stopped Interrupt Enable
	// enables INTR_STOPPED to be set and raise an interrupt when STAT_STOPPED status flag is
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_STOPPED, 0x1);

	// Disable INTREN_DONE
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_DONE, 0x0);

	// Stop Current DMA Operation remain high until the DMA channel
	// is stopped cleanly.
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_CMD, STOPCMD, 0x1);

	// verify status Channel Status Register STAT_ERR
	// Error Status Flag. This flag will be set to HIGH if the DMA encounters an error during
	// its operation
	if (HW_REG_FIELD_READ(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_STATUS, STAT_ERR) != 0)
		return DMA_RC_ERR_STAT_OPERATION;

	return DMA_RC_OK;
}

/**
 * @brief get channel information
 *
 * @param  ch     channel
 * @param info    return information on the channel
 * 				  secured/non, privileged/non, errors,
 * 				  enabled, allocated, active, state,
 *
 * @return DMA_RC_OK on success
 * 			DMA_RC_INVALID_INSTANCE
 * 		   	DMA_CHANNEL_RC_INVALID_CHANNEL no such channel
 */
uint32_t	dma_channel_get_info(dma_instance_t instance, int32_t ch, dma_channel_information_t *info)
{
	if (instance != DMA_INSTANCE_0 && instance != DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	if (ch >= ch_mngmnt[instance].number_of_channels)
		return DMA_RC_INVALID_CHANNEL_NUMBER;

	// CH_ERRINFO  Channel Error Information Register
	info->error = hw_reg_read(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_ERRINFO_OFFSET);
	// CH_STATUS Channel Status Register
	info->status = hw_reg_read(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_STATUS_OFFSET);
	info->is_free = ch_mngmnt[instance].ch_attribute[ch].is_free;
	info->secured = ch_mngmnt[instance].ch_attribute[ch].secured;
	info->privileged = ch_mngmnt[instance].ch_attribute[ch].privileged;
	return DMA_RC_OK;
}

/**
 * @brief  get ongoing transfer status
 *
 * @param ch	   channel id
 * @param status
 * 				   read current value of source and destination address
 * 				   approximate hint of the remaining number of lines in both read and write directions
 * 				   Note! for peripheral the address is fixed
 *
 * @return DMA_CHANNEL_RC_OK on success
 * 		   DMA_CHANNEL_RC_INVALID_CHANNEL no such channel
 */
uint32_t	dma_channel_get_transfer_status(dma_instance_t instance, int32_t ch, dma_channel_transfer_status_t *status)
{
	// CH_SRCADDR  ongoing while transfer
	// CH_DESADDR
	// CH_XSIZE
	return DMA_RC_OK;
}

/**
 * @brief Get channel address
 *
 *		  NOT THREAD SAFE
 * 		  Get DMA channel register frame address
 * 		  In order to manipulate directly the channel register
 *
 *
 * @param  ch  			IN channel
 *
 * @return 	DMA_CHANNEL_RC_OK on success
 *			DMA_CHANNEL_RC_INVALID_CHANNEL no such channel
 */
uint32_t dma_channel_get_base_Address(dma_instance_t instance, int32_t ch, uint32_t **channel_base_addr)
{
	return DMA_RC_OK;
}

// Internal function
// returns number of built in channels for the dma instance
uint32_t dma_get_total_num_of_channels(dma_instance_t instance)
{
	return ch_mngmnt[instance].number_of_channels;
}

static uint32_t dma_set_channel_secure_privilege(dma_instance_t instance,
												 uint32_t channel,
												 enum 	dma_channel_secured_type 	secured,
												 enum 	dma_channel_privileged_type 	privileged)
{
	// set channel secured / privileged
	uint32_t scfg_chsec;

	if (secured == DMA_CHANNEL_TYPE_SECURED)
	{
		ch_mngmnt[instance].ch_attribute[channel].base_address = ch_mngmnt[instance].address;
		// clear reset configuratoin must be called befoe other
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_CMD, STOPCMD, 0x1);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_CMD, CLEARCMD, 0x1);

		// accessed by secure privileged accesses only
		scfg_chsec = hw_reg_read(ch_mngmnt[instance].address + DMA0_SCFG_CHSEC0_OFFSET);
		scfg_chsec = scfg_chsec &  ~(0x1UL << channel); // clear bit for security

		// must read again to validate write
		scfg_chsec = hw_reg_read(ch_mngmnt[instance].address + DMA0_SCFG_CHSEC0_OFFSET);
		if (scfg_chsec & (0x1UL << channel))
			return DMA_RC_ERR_CAN_NOT_SET_NOW;

		if (privileged == DMA_CHANNEL_TYPE_PRIV)
		{
			// channel pointer
			HW_REG_FIELD_WRITE(ch_mngmnt[instance].address, DMA0_SEC_CHPTR, CHPTR, channel);
			// set channel privileged
			HW_REG_FIELD_WRITE(ch_mngmnt[instance].address, DMA0_SEC_CHCFG, CHPRIV, 0x01);

			// read again
			uint32_t is_privileged =  HW_REG_FIELD_READ(ch_mngmnt[instance].address, DMA0_SEC_CHCFG, CHPRIV);
			if(is_privileged == 0)
				return DMA_RC_ERR_CAN_NOT_SET_NOW;
		}
	}
	else
	{
		ch_mngmnt[instance].ch_attribute[channel].base_address = DMA0_NS_BASE_ADDRESS;
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_CMD, STOPCMD, 0x1);
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_CMD, CLEARCMD, 0x1);

		if (privileged == DMA_CHANNEL_TYPE_PRIV)
		{
			// channel pointer
			HW_REG_FIELD_WRITE(DMA0_NS_BASE_ADDRESS, DMA0_NSEC_CHPTR, CHPTR, channel);
			// set channel privileged
			HW_REG_FIELD_WRITE(DMA0_NS_BASE_ADDRESS, DMA0_NSEC_CHCFG, CHPRIV, 0x01);

			// read again
			uint32_t is_privileged =  HW_REG_FIELD_READ(DMA0_NS_BASE_ADDRESS, DMA0_SEC_CHCFG, CHPRIV);
			if (is_privileged == 0)
				return DMA_RC_ERR_CAN_NOT_SET_NOW;
		}
	}

	if (privileged == DMA_CHANNEL_TYPE_PRIV)
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_DESTRANSCFG, DESPRIVATTR, 0x1); // 1: Privileged
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_SRCTRANSCFG, SRCPRIVATTR, 0x1); //
	}
	else
	{
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_DESTRANSCFG, DESPRIVATTR, 0x0); // 0: Unprivileged
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_SRCTRANSCFG, SRCPRIVATTR, 0x0); //
	}


	return DMA_RC_OK;
}

// Internal function
// allocate a free channel according to access required
// return
// DMA_RC_NO_MORE_CHANNELS
// DMA_RC_ERR_CAN_NOT_SET_NOW
uint32_t	dma_channel_get_free_channel(dma_instance_t instance, dma_channel_access_t access, uint32_t *ch)
{
	uint32_t rc = DMA_RC_NO_MORE_CHANNELS;

	for (int i = 0; i < ch_mngmnt[instance].number_of_channels; i++)
	{
		if (ch_mngmnt[instance].ch_attribute[i].is_free) // channel is free
		{
			// finds a free and match
			if ((access.fifo_depth == ch_mngmnt[instance].ch_attribute[i].extended_fifo_depth ||
				 access.fifo_depth == DMA_CHANNEL_FIFO_DEPTH_ANY) &&
			    (ch_mngmnt[instance].ch_attribute[i].support_2d == access.support_2d  ||
			      access.support_2d == DMA_CHANNEL_SUPPORT_1_2_ANY) &&
				(ch_mngmnt[instance].ch_attribute[i].has_trigin == access.trigger_in  ||
				 access.trigger_in == DMA_CHANNEL_ANY_TRIGGER))
			{
				// Stop Current DMA Operation. Once set to 1, his will remain high until the DMA channel
				// is stopped cleanly. Then this will return to 0 and ENABLECMD is also cleared.
				*ch = i;

				// channel match with attributes, allocate it, set secured privileged for the channel
				rc = dma_set_channel_secure_privilege(instance, i, access.secured, access.privileged);
				if (rc != DMA_RC_OK)
					break;

				ch_mngmnt[instance].ch_attribute[i].is_free = 0;
				ch_mngmnt[instance].ch_attribute[i].secured = access.secured;
				ch_mngmnt[instance].ch_attribute[i].privileged = access.privileged;
				ch_mngmnt[instance].ch_attribute[i].trig_in_sel = 0xFF; // invalidate

				rc = DMA_RC_OK;

				break;
			}
		}
	}
	return rc;
}

// Internal function
// Return channel resource to the pool
uint32_t dma_channel_return_free_channel(dma_instance_t instance, uint32_t ch)
{
	uint32_t rc = DMA_RC_FAIL;

	if (ch < ch_mngmnt[instance].number_of_channels)
	{
		if (ch_mngmnt[instance].ch_attribute[ch].is_free == 0)
		{
			ch_mngmnt[instance].ch_attribute[ch].is_free = 1;

			// reset channel to defaults
			dma_reset_channel(instance, ch);
			rc = DMA_RC_OK;
		}
	}
	return rc;
}

/**
 * @brief Process DMA interrupts
 *
 *		  Interrupts provide indication of internal state changes of the DMA channel and the DMA unit
 *        as well.
 *        Each channel has its own separate interrupt.
 *        One global Non-secure interrupt
 *        One global Secure and Secure violation interrupt if TrustZone
 *
 *        Flow
 *        Identify interrupt source
 *        global interrupt, internally for the DMA handling  ???????
 *        channel interrupt, report to registered callback for the channel
 *
 *
 */
void dma_interrupt_sec_handler(void)
{
	uint32_t status;

	// loop on all channels and read the capabilities
	for (dma_instance_t instance = DMA_INSTANCE_0; instance < DMA_NUM_INSTANCE; instance++)
	{
		for (int ch = 0; ch < ch_mngmnt[instance].number_of_channels; ch++)
		{
			if (ch_mngmnt[instance].ch_attribute[ch].is_free == 0)
			{
				// read CH_STATUS register
				status = hw_reg_read(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_STATUS_OFFSET);

				if (status & DMA_CH_STAT_ALL_MASK)
				{
					// At least one interrupt is active
					if (ch_mngmnt[instance].ch_attribute[ch].dma_callback)
						ch_mngmnt[instance].ch_attribute[ch].dma_callback(status);
				}
			}
		}
	}
}

void dma_interrupt_non_sec_handler(void)
{

}

/**
 * @brief	Reset a channel
 *
 * 			Reset to defaults unique settings that
 * 			are not always written: Trigger and	2D
 *
 * @param instance
 * @param ch
 */
static void dma_reset_channel(dma_instance_t instance, uint32_t ch)
{
	// Remove Trigger configuration

	// CH_INTREN -- disable interrupt
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_SRCTRIGINWAIT, 0x0);
	HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, ch), DMA0_DMACH0_CH_INTREN, INTREN_DESTRIGINWAIT, 0x0);

	// reset value
	hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_SRCTRIGINCFG_OFFSET, DMA0_DMACH0_CH_SRCTRIGINCFG_RESET);
	hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_DESTRIGINCFG_OFFSET, DMA0_DMACH0_CH_DESTRIGINCFG_RESET);

	// CH_CTRL to reset value
	hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_CTRL_OFFSET, DMA0_DMACH0_CH_CTRL_RESET);
}

/**
 * @brief	
 *
 * @param	instance
 * @param	channel
 * @return	none
 */
static inline void channel_int_callback(dma_instance_t instance, uint32_t channel)
{
	uint32_t status = hw_reg_read(DMA_CH_OFFS(instance, channel) +  DMA0_DMACH0_CH_STATUS_OFFSET);

	if (ch_mngmnt[instance].ch_attribute[channel].dma_callback)
		ch_mngmnt[instance].ch_attribute[channel].dma_callback(status);

	if (status & DMA_CH_INTREN_DONE)
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_STATUS, STAT_DONE, 0x1);

	if (status & DMA_CH_INTREN_ERR)
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_STATUS, STAT_ERR, 0x1);

	if (status & DMA_CH_INTREN_STOPPED)
		HW_REG_FIELD_WRITE(DMA_CH_OFFS(instance, channel), DMA0_DMACH0_CH_STATUS, STAT_STOPPED, 0x1);
}

ISR_CODE void DMA0_Channel0_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 0);
}

ISR_CODE void DMA0_Channel1_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 1);
}

ISR_CODE void DMA0_Channel2_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 2);
}

ISR_CODE void DMA0_Channel3_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 3);
}

ISR_CODE void DMA0_Channel4_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 4);
}

ISR_CODE void DMA0_Channel5_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 5);
}

ISR_CODE void DMA0_Channel6_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 6);
}

ISR_CODE void DMA0_Channel7_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_0, 7);
}


ISR_CODE void DMA1_Channel0_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 0);
}

ISR_CODE void DMA1_Channel1_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 1);
}

ISR_CODE void DMA1_Channel2_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 2);
}

ISR_CODE void DMA1_Channel3_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 3);
}

ISR_CODE void DMA1_Channel4_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 4);
}

ISR_CODE void DMA1_Channel5_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 5);
}

ISR_CODE void DMA1_Channel6_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 6);
}

ISR_CODE void DMA1_Channel7_Handler(void)
{
	channel_int_callback(DMA_INSTANCE_1, 7);
}





/**
 * @brief	
 *
 * @param	instance
 * @param	ch
 * @param	memattr
 * @param	shareattr
 * @return	none
 */
static void  dma350_ch_set_srcmemattr( uint32_t instance, int32_t ch,
		  	  	  	  	  	    uint8_t memattr, uint8_t shareattr)
{
	unsigned int reg_val;

	reg_val = hw_reg_read(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_SRCTRANSCFG_OFFSET);

	reg_val =
		/* Only set Lo, Hi, and Share attributes */
		(reg_val &
		 ((~DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_MASK) &
		  (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_MASK) &
		  (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_MASK))
		 /* memattr already has Lo and Hi values in correct order */
		 ) |
		((memattr & 0x000000FFUL) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_POS)
		/* Add shareability attribute */
		| ((shareattr & 0x00000003UL) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_POS);

	hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_SRCTRANSCFG_OFFSET, reg_val);
}

/**
 * @brief	
 *
 * @param	instance
 * @param	ch
 * @param	memattr
 * @param	shareattr
 * @return	none
 */
static void dma350_ch_set_desmemattr(uint32_t instance, int32_t ch,
							  uint8_t memattr, uint8_t shareattr)
{
	unsigned int reg_val;

	reg_val = hw_reg_read(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_DESTRANSCFG_OFFSET);

    reg_val =
        /* Only set Lo, Hi, and Share attributes */
        (reg_val &
         ((~DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_MASK) &
          (~DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_MASK) &
          (~DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_MASK))
         /* memattr already has Lo and Hi values in correct order */
         ) |
        ((memattr & 0x000000FFUL) << DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_POS)
        /* Add shareability attribute */
        | ((shareattr & 0x00000003UL) << DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_POS);

    hw_reg_write(DMA_CH_OFFS(instance, ch) + DMA0_DMACH0_CH_DESTRANSCFG_OFFSET, reg_val);
}

static bool is_tcm_memory(uint32_t addr)
{
	if(addr >= S_CODE_START && addr < (S_CODE_START + S_CODE_SIZE) )
		return true;

	if(addr >= S_DATA_START && addr < (S_DATA_START + S_DATA_SIZE) )
		return true;

	return false;
}
