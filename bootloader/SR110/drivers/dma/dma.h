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
* @file  dma.h
*
* @brief DMA Driver for the arm 350 controller
*
* @details Flow:  There are 2 dma controllers in the system
* 				  initialize instance with dma_init
* 				  request a channel dma_request_channel
* 				  release when not needed dma_release_channel
*/

#ifndef _DMA_H_
#define _DMA_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

////////////////////////////////////////////////////////////////////////
/////////////////////// DMA ///////////////////////////
////////////////////////////////////////////////////////////////////////
enum dma_return_code_t
{
	DMA_RC_OK = 0,							///<  return code success
	DMA_RC_INVALID_INSTANCE,        		///<  no such instance
	DMA_RC_ALREADY_INITIALIZED,				///<  dma was already initialized
	DMA_RC_BUSY,							///<
	DMA_RC_NO_MORE_CHANNELS,				///<  no free channel
	DMA_RC_INVALID_CHANNEL_NUMBER,			///<  no such channel number
	DMA_RC_CHANNEL_BUSY,
	DMA_RC_CHANNEL_NOT_ALLOCATED,
	DMA_RC_NOT_INITIALIZED,
	DMA_RC_SEM_ALLOC_TIMEOUT,				///< semaphore allocation timeout
	DMA_RC_SEM_GIVE_ERROR,					///< couldnt give semaphore
	DMA_RC_INVALID_CHANNEL,
	DMA_RC_INVALID_SRC_ADDR,
	DMA_RC_INVALID_DEST_ADDR,
	DMA_CHANNEL_RC_BUSY_STOPPING,
	DMA_RC_NO_IN_TRIGGER_AVAILABLE,
	DMA_RC_ERR_NUMBER_OF_CHANNEL,			///< reading IP numbe of channel is wrong
	DMA_RC_CHANNEL_NOT_CONFIGURED, 		 	///< channel was not configured
	DMA_RC_ERR_CHANNEL_STOP, 				///< error stopping the channel
	DMA_RC_ERR_CAN_NOT_SET_NOW, 			///< error can not set security attribute
	DMA_RC_ERR_STAT_OPERATION, 				///< error DMA0_DMACH0_CH_STATUS STAT_ERR
	DMA_RC_ERR_SEC_CFG_LCK, 				///< error Security is locked, can not configure
	DMA_RC_ERR_TRIGGER_IN_INVALID_NUM, 		///< error non exist trigger in number
	DMA_RC_ERR_2D_NOT_AVAILABLE,			///< 2d is not available for this channel



	DMA_RC_FAIL,
};

enum dma_ch_interrupt_t
{
    DMA_CH_INTREN_DONE = 1<<0,
    DMA_CH_INTREN_ERR = 1<<1,
    DMA_CH_INTREN_DISABLED = 1<<2,
    DMA_CH_INTREN_STOPPED = 1<<3,
    DMA_CH_INTREN_SRCTRIGINWAIT = 1<<8,
    DMA_CH_INTREN_DESTRIGINWAIT = 1<<9,
    DMA_CH_INTREN_TRIGOUTACKWAIT = 1<<10,

	DMA_CH_STAT_ALL_MASK = DMA_CH_INTREN_DONE | DMA_CH_INTREN_ERR |
						   DMA_CH_INTREN_DISABLED | DMA_CH_INTREN_STOPPED |
						   DMA_CH_INTREN_SRCTRIGINWAIT | DMA_CH_INTREN_DESTRIGINWAIT|
						   DMA_CH_INTREN_TRIGOUTACKWAIT
};

enum dma_channel_secured_type
{
	DMA_CHANNEL_TYPE_SECURED = 0,			///<  secured channel
	DMA_CHANNEL_TYPE_NON_SECURED,			///<  non secured channel
};

enum dma_channel_privileged_type
{
	DMA_CHANNEL_TYPE_PRIV = 0,				///<  privileged channel
	DMA_CHANNEL_TYPE_NON_PRIV,  			///<  non privileged channel
};

typedef enum dma_instance
{
	DMA_INSTANCE_0 = 0,						///<  instance 0 of dma, max of 2
	DMA_INSTANCE_1 = 1,						///<  instance 1 of dma, max of 2
	DMA_NUM_INSTANCE
} dma_instance_t;

enum dma_channel_fifo_depth
{
	DMA_CHANNEL_FIFO_DEPTH_SHORT	= 4,	///<  channel fifo depth of 4
	DMA_CHANNEL_FIFO_DEPTH_LONG 	= 16,	///<  channel fifo depth of 16
	DMA_CHANNEL_FIFO_DEPTH_ANY 		= 33,	///<  do not check fifo depth
	DMA_CHANNEL_FIFO_DEPTH_INVALID 	= 34,	///<  invalid
};

enum dma_channel_support_2d
{
	DMA_CHANNEL_SUPPORT_1D = 0,				///<  channel support 1d
	DMA_CHANNEL_SUPPORT_2D = 1,				///<  channel support 2d
	DMA_CHANNEL_SUPPORT_1_2_ANY,			///<  do not check support
};

enum dma_channel_trigger_in
{
	DMA_CHANNEL_NO_TRIGGER 	= 0,			///<  channel doesnt support trigger
	DMA_CHANNEL_HAS_TRIGGER = 1,			///<  channel support trigger in
	DMA_CHANNEL_ANY_TRIGGER,				///<  do not check support
};


/**
 * @struct dma_channel_access
 *
 * determine channel capability and access
 * 	secured / privileged / fifo depth and does it support 2d
 */
typedef struct dma_channel_access
{
    enum 	dma_channel_secured_type 		secured;
    enum 	dma_channel_privileged_type 	privileged;
    enum 	dma_channel_fifo_depth 			fifo_depth;
    enum	dma_channel_support_2d			support_2d;
    enum 	dma_channel_trigger_in			trigger_in;
} dma_channel_access_t;

////////////////////////////////////////////////////////////////////////
/////////////////////// API ////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

uint32_t dma_init(dma_instance_t instance);
uint32_t dma_deinit(dma_instance_t instance);
uint32_t dma_request_channel(dma_instance_t instance, uint32_t *ch, dma_channel_access_t access);
uint32_t dma_release_channel(dma_instance_t instance, uint32_t ch);
uint32_t dma_get_num_channels(dma_instance_t instance);


////////////////////////////////////////////////////////////////////////
/////////////////////// DMA CHANNEL ///////////////////////////
////////////////////////////////////////////////////////////////////////



/// Size of all registers in a channel
///
#define DMA_CHANNEL_CHANNEL_BLOCK_SIZE  (0x100)

/**
 * @brief   callback
 *
 * @details event callback
 *
 *  		called from interrupt context, defer work to a task
 */
typedef uint32_t (*dma_interrupt_cb_f)(uint32_t status/*enum dma_ch_interrupt_t*/);


enum channel_state_interrupt_enable
{
	CHANNEL_STATE_INTERRUPT_ENALBE = 0,
	CHANNEL_STATE_INTERRUPT_DISABLE
};

enum channel_restart_mode
{
	CHANNEL_RESTART_ONE_TIME = 0,
	CHANNEL_RESTART_INFINITE = 1
};

/**
 * Operation type for Y direction:
 */
typedef enum channel_ctrl_ytype
{
	CHANNEL_CTRL_YTYPE_OPERATION_1D_ONLY = 0x0,		///< Only do 1D transfers.
	CHANNEL_CTRL_YTYPE_OPERATION_2D_CONT = 0x1,		///< Copy 2D data in a continuous manner
	CHANNEL_CTRL_YTYPE_OPERATION_2D_WRAP = 0x2,		///< Wrap the 2D source area within the destination 2D area
	CHANNEL_CTRL_YTYPE_OPERATION_2D_FILL = 0x3,		///< Fill the remainder of the destination area with FILLVAL
} ch_ctrl_ytype_t;

/**
 * Operation type for Y direction:
 */
typedef enum channel_ctrl_xtype
{
	CHANNEL_CTRL_XTYPE_OPERATION_DISABLE = 0x0,		///< disable� - No data transfer will take place for this command
	CHANNEL_CTRL_XTYPE_OPERATION_2D_CONT = 0x1,		///< Copy data in a continuous manner from source to the destination. For 1D
													///<operations it is expected that SRCXSIZE is equal to DESXSIZE
	CHANNEL_CTRL_XTYPE_OPERATION_2D_WRAP = 0x2,		///< Wrap the 2D source area within the destination 2D area
	CHANNEL_CTRL_XTYPE_OPERATION_2D_FILL = 0x3,		///< Fill the remainder of the destination area with FILLVAL
} ch_ctrl_xtype_t;

typedef enum trig_in_type
{
	TRIG_IN_SW = (uint8_t)0,
	TRIG_IN_HW = (uint8_t)2
} trig_in_type_t;

typedef enum trig_in_mode
{
	TRIG_IN_MODE_CMD = 		(uint8_t)0,
	TRIG_IN_MODE_PER_FLOW = (uint8_t)3
} trig_in_mode_t;

typedef enum trig_in_req
{
	DMA_TRIG_I_I2C_M0_DMA_RX_REQ		=		0                      ,
	DMA_TRIG_I_I2C_M0_DMA_TX_REQ		=		1					   ,
	DMA_TRIG_I_I2C_M1_DMA_RX_REQ		=		2					   ,
	DMA_TRIG_I_I2C_M1_DMA_TX_REQ		=		3					   ,
	DMA_TRIG_I_I2C_S_DMA_RX_REQ 		=		4					   ,
	DMA_TRIG_I_I2C_S_DMA_TX_REQ 		=		5					   ,
	DMA_TRIG_I_SSI_SPI_M_DMA_RX_REQ 	=		6					   ,
	DMA_TRIG_I_SSI_SPI_M_DMA_TX_REQ 	=		7					   ,
	DMA_TRIG_I_SSI_SPI_DMA_RX_REQ		=		8                      ,
	DMA_TRIG_I_SSI_SPI_DMA_TX_REQ		=		9                      ,
	DMA_TRIG_I_UART_0_DMA_RX_REQ		=		10                     ,
	DMA_TRIG_I_UART_0_DMA_TX_REQ		=		11                     ,
	DMA_TRIG_I_UART_1_DMA_RX_REQ		=		12                     ,
	DMA_TRIG_I_UART_1_DMA_TX_REQ		=		13					   ,
	DMA_TRIG_I3C_0_DMA_REQ_RX			=		14					   ,
	DMA_TRIG_I3C_0_DMA_REQ_TX			=		15					   ,
	DMA_TRIG_I3C_1_DMA_REQ_RX			=		16					   ,
	DMA_TRIG_I3C_1_DMA_REQ_TX			=		17					   ,
	DMA_TRIG_I_SOUNDWIRE_AHB32_BURST	=		18					   ,
	DMA_TRIG_I_SOUNDWIRE_AHB32			=		19					   ,
	DMA_TRIG_I_I2S						=		20					   ,
	DMA_TRIG_I_I2S_						=		21					   ,
	DMA_TRIG_I_UART_2_RX				=		22					   ,
	DMA_TRIG_I_UART_2_TX				=		23					   ,
	DMA_TRIG_I_LPSENSE_FMIN0_B_RDY		=		24					   ,
	DMA_TRIG_I_LPSENSE_FMIN1_B0_RDY		=		25					   ,
	DMA_TRIG_I_LPSENSE_FMIN0_B1_RDY		=		26					   ,
	DMA_TRIG_I_LPSENSE_FMIN0_B2_RDY		=		27					   ,
	DMA_TRIG_I_LPSENSE_AUDIO_THRS		=		28

} trig_in_req_t;

/**
 * @brief   Trigger source/dest in configuration
 *
 * @details  register used: CH_SRCTRIGINCFG/CH_DESTRIGINCFG	source/dest trigger Input Select,
 *           Trigger Input Type, Trigger Input Mode, Trigger Input Default Transfer Size request
 *	CH_CTRL
 *		USESRCTRIGIN Enable Source Trigger Input use for this command.
 */
typedef struct dma_trigger_in_transfer
{
	trig_in_req_t 	sel; 				///< Source/dest Trigger Input Select SRCTRIGINSEL
	trig_in_type_t	type; 				///< Source/dest Trigger Input Type 0=SW, 2=HW Trigger
	trig_in_mode_t 	mode; 				///< Source/dest Trigger Input Mode SRCTRIGINMODE
	uint8_t 		blksize; 			///< Source/dest Defined transfer size per trigger + 1  SRCTRIGINBLKSIZE
	uint8_t			is_source;			///< is_Source   =1 Source trigger in,  =0 Destination trigger in
} dma_trigger_in_transfer_t;

/**
 * @brief   Trigger out configuration
 */
typedef struct dma_out_trigger_transfer
{
	uint16_t sel; 				///< Trigger Output Select TRIGOUTSEL
	uint16_t type; 				///< Trigger Output Type 0: Software, 2: HW Trigger Acknowledgement TRIGOUTTYPE
} dma_trigger_out_transfer_t;

typedef struct dma_address
{
	uint32_t        					address; 	///< address to transfer/read data, aligned with the transfer size
	//dma_address_type_t					type;
	//enum dma_channel_secured_type 		secured;
	//enum dma_channel_privileged_type 	privileged;
} dma_address_t;

/**
 * @brief   2d channel operation
 * @details Configurable parameters of the 2D operation
 *
 */
typedef struct dma_2d_channel
{
	int16_t			src_y_stride; 	///< The Y direction address stride at the source CH_YADDRSTRIDE
	int16_t			dst_y_stride;   ///< The Y direction address stride at the destination CH_YADDRSTRIDE
	uint16_t		src_y_size;     ///< Y  number of lines CH_YSIZE SRCYSIZE
	uint16_t		dst_y_size;    	///< Y  number of lines CH_YSIZE DESYSIZE
} dma_2d_channel_t;

/**
 * @brief   dma channel configuration
 * @details determine the behavior of the channel
 *          dma_callback - callback on events
 *          source_type -  peripheral / memory
 *          enable_int -   channel interrupt enable register
 */
typedef struct dma_channel_cnfg
{
	dma_address_t			src;
	dma_address_t			dst;
	dma_2d_channel_t		dma_2d;
	uint8_t					enable_int;
	uint8_t					cmd_restart_inf;	/// <Automatic restart of commands CH_AUTOCFG
	uint8_t					priority; 			///< Channel Priority, 0 lowest
	uint32_t				transfer_size; 		///< size of the data elements the command moves, power of 2
	uint32_t				src_x_size;    		///< number of data elements moved in X direction or 1D transfers
	uint32_t				dst_x_size;
	ch_ctrl_xtype_t		    xtype;				///< 001: �continue� - Copy data in a continuous manner
	ch_ctrl_ytype_t			ytype; 				///< enables and disables the 2D operation and determines its type.
	int16_t            		src_x_addr_inc; 	///< increment between each transfer_size DESADDR_next = DESADDR + 2^TRANSIZE * DESXADDRINC
	int16_t            		dst_x_addr_inc;		///< increment of 0 can be a peripheral
	uint32_t 				src_max_burst_size; ///< limits the maximum number of beats sent out by the DMAC
	uint32_t 				dst_max_burst_size; ///< limits the maximum number of beats sent out by the DMAC
	uint8_t				    wrap_type;       	///< when the source and the destination X-sizes are not equal
	dma_interrupt_cb_f 		dma_callback;
} dma_channel_cnfg_t;

/**
 * @brief channel information
 *
 */
typedef struct dma_channel_information
{
	uint32_t	error;		///< channel error indication register.. see CH_ERRINFO
	uint32_t	status;		///< Channel Status Register status of the DMA command .. see  CH_STATUS for details
	uint8_t 	is_free;	///< 1=channel is free
	enum dma_channel_secured_type 		secured;	    ///< secured channel
	enum dma_channel_privileged_type 	privileged;     ///< privileged channel
} dma_channel_information_t;

/**
 * @brief dma transfer status
 *
 */
typedef struct dma_channel_transfer_status
{
	uint32_t        		source_address; ///< approximate hint at the actual address the DMA channel is going to read from
	uint32_t        		dest_address;
	uint32_t				reamain_lines;  ///< approximate hint of the remaining number of lines in both read and write directions
} dma_channel_transfer_status_t;


////////////////////////////////////////////////////////////////////////
/////////////////////// API ////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
uint32_t	dma_channel_config(dma_instance_t instance, int32_t ch, dma_channel_cnfg_t *config);
uint32_t	dma_channel_config_trigger_in(dma_instance_t instance, int32_t ch, dma_trigger_in_transfer_t *trig_in);
uint32_t	dma_channel_get_transfer_status(dma_instance_t instance, int32_t ch, dma_channel_transfer_status_t *status);
uint32_t	dma_channel_get_info(dma_instance_t instance, int32_t ch, dma_channel_information_t *status);
uint32_t	dma_channel_start(dma_instance_t instance, int32_t ch);
uint32_t    dma_channel_stop(dma_instance_t instance, int32_t ch);
uint32_t    dma_channel_get_base_Address(dma_instance_t instance, int32_t ch, uint32_t **channel_base_addr);
uint32_t	dma_channel_get_src_trigger_in(dma_instance_t instance, int32_t ch, uint8_t *in_trig_id);

/**
 * @brief set defaults in configuration channel
 *
 * 		  defaults are:
 * 		  memory to memory
 * 		  channel is secured DMA_CHANNEL_TYPE_SECURED
 * 		  not privileged DMA_CHANNEL_TYPE_NON_PRIV
 * 		  restart - none, CHANNEL_RESTART_ONE_TIME
 * 		  priority - lowest
 * 		  1D
 *
 * @param config  OUT -- set defaults here
 *
 * @param source  source memory address
 * @param dest    destination memory address
 * @param cb_func callback function
 */
static inline void	dma_set_default_cnfg_m2m(dma_channel_cnfg_t *config, uint32_t source, uint32_t dest, dma_interrupt_cb_f cb_func, uint32_t size)
{
	config->dma_callback = cb_func;
	config->src.address = (uint32_t)source;
	config->dst.address =   (uint32_t)dest;
	config->enable_int = CHANNEL_STATE_INTERRUPT_ENALBE;
	config->cmd_restart_inf = CHANNEL_RESTART_ONE_TIME;
	config->priority = 0; 	  // lowest priority
	config->transfer_size = 0; // byte
	config->src_x_size = size;
	config->dst_x_size = size;
	config->xtype = 1; // 001: �continue� - Copy data in a continuous manner
	config->ytype = 0; // 000: �disable� - Only do 1D transfers
	config->src_x_addr_inc = 1;
	config->dst_x_addr_inc = 1;
	config->src_max_burst_size = 0xf;
	config->dst_max_burst_size = 0xf;
}


#ifdef __cplusplus
}
#endif

#endif // _DMA_H_
