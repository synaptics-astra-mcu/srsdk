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
* \file    lcdc_dhub_hal.c
*
* \brief   This file contains the low-level dHub and HBO
*          semaphore/queue register access implementation used by the LCDC
*          DMA engine.
*
*/

#include "com_type.h"
#include "dhub_hal.h"
#include <stdint.h>
#include <stdio.h>
#include "logger.h"

/* DRV_IO definitions copied from drv_io.h to avoid header dependency */
#define DRV_IO_RD32(a_)                 ((*((volatile UNSG32 *)(uintptr_t)(a_))))
#define DRV_IO_WR32(a_,d_)              (*((volatile UNSG32 *)(uintptr_t)(a_)) = (UNSG32)(d_))

#undef IO32CFG
#ifndef IO32CFG
#define IO32CFG(cfgQ, i, a, d)  do{ if(cfgQ) { (cfgQ)[i][0] = (d); (cfgQ)[i][1] = (a); } \
    else IO32WR(d, a); \
    (i) ++; \
}while(0)
#endif

#define IMPROVE_PSRAM_PERF  1
//#define DHUB_DBG 1

#ifdef DHUB_DBG
#define xdbg(fmt, ...) LOG_INFO(LOG_MOD_LCDC, fmt, ##__VA_ARGS__)
#else
#define xdbg(fmt, ...) do {} while(0)
#endif


/******************************************************************************************************************
 *    Function: hbo_queue_cfg
 *    Description: Configurate a FIFO's base, depth & reset pointers.
 *    Return:            UNSG32                        -    Number of (adr,pair) added to cfgQ
 ******************************************************************************************************************/
UNSG32    hbo_queue_cfg(
        void        *hdl,                /*!    Handle to HDL_hbo !*/
        SIGN32        id,                    /*!    Queue ID in $HBO !*/
        UNSG32        base,                /*!    Channel FIFO base address (byte address) !*/
        SIGN32        depth,                /*!    Channel FIFO depth, in 64b word !*/
        SIGN32        enable,                /*!    0 to disable, 1 to enable !*/
        T64b        cfgQ[]                /*!    Pass NULL to directly init HBO, or
                                Pass non-zero to receive programming sequence
                                in (adr,data) pairs
                                !*/
        )
{
    HDL_hbo                *hbo = (HDL_hbo*)hdl;
    HDL_semaphore        *fifoCtl = &(hbo->fifoCtl);
    T32FiFo_CFG            cfg;
    UNSG32 i = 0, a;
    a = hbo->ra + RA_HBO_ARR + id*sizeof(SIE_FiFo);
    IO32CFG(cfgQ, i, a + RA_FiFo_START, 0);

    cfg.u32 = 0; cfg.uCFG_BASE = hbo->base[id] = base;
    IO32CFG(cfgQ, i, a + RA_FiFo_CFG, cfg.u32);

    i += semaphore_cfg(fifoCtl, id, depth, cfgQ ? (cfgQ + i) : NULL);
    IO32CFG(cfgQ, i, a + RA_FiFo_START, enable);

    return i;
    /**    ENDOFFUNCTION: hbo_queue_cfg **/
}

/******************************************************************************************************************
 *    Function: hbo_queue_enable
 *    Description: HBO FIFO enable/disable.
 *    Return:            UNSG32                        -    Number of (adr,pair) added to cfgQ
 ******************************************************************************************************************/
UNSG32    hbo_queue_enable(
        void        *hdl,                /*!    Handle to HDL_hbo !*/
        SIGN32        id,                    /*!    Queue ID in $HBO !*/
        SIGN32        enable,                /*!    0 to disable, 1 to enable !*/
        T64b        cfgQ[]                /*!    Pass NULL to directly init HBO, or
                                Pass non-zero to receive programming sequence
                                in (adr,data) pairs
                                !*/
        )
{
    HDL_hbo                *hbo = (HDL_hbo*)hdl;
    UNSG32 i = 0, a;
    a = hbo->ra + RA_HBO_ARR + id*sizeof(SIE_FiFo);

    IO32CFG(cfgQ, i, a + RA_FiFo_START, enable);
    return i;
    /**    ENDOFFUNCTION: hbo_queue_enable **/
}

/******************************************************************************************************************
 *    Function: hbo_queue_clear
 *    Description: Issue HBO FIFO clear (will NOT wait for finish).
 ******************************************************************************************************************/
void    hbo_queue_clear(
        void        *hdl,                /*!    Handle to HDL_hbo !*/
        SIGN32        id                    /*!    Queue ID in $HBO !*/
        )
{
    HDL_hbo                *hbo = (HDL_hbo*)hdl;
    UNSG32 a;
    a = hbo->ra + RA_HBO_ARR + id*sizeof(SIE_FiFo);

    IO32WR(1, a + RA_FiFo_CLEAR);
    /**    ENDOFFUNCTION: hbo_queue_enable **/
}

/******************************************************************************************************************
 *    Function: hbo_queue_clear_done
 *    Description: Wait for a given channel or all channels to be cleared.
 ******************************************************************************************************************/
void    hbo_queue_clear_done(
        void        *hdl,                /*!    Handle to HDL_hbo !*/
        SIGN32        id                    /*!    Queue ID in $HBO
                                -1 to wait for all channel clear done
                                !*/
        )
{
    UNSG32 d;
    do{
        d = hbo_queue_busy(hdl);
        if(id >= 0) d = bTST(d, id);
    } while(d);

    /**    ENDOFFUNCTION: hbo_queue_clear_done **/
}

/******************************************************************************************************************
 *    Function: dhub_channel_enable
 *    Description: dHub channel enable/disable.
 *    Return:            UNSG32                        -    Number of (adr,pair) added to cfgQ
 ******************************************************************************************************************/
UNSG32    dhub_channel_enable(
        void        *hdl,                /*!    Handle to HDL_dhub !*/
        SIGN32        id,                    /*!    Channel ID in $dHubReg !*/
        SIGN32        enable,                /*!    0 to disable, 1 to enable !*/
        T64b        cfgQ[]                /*!    Pass NULL to directly init dHub, or
                                Pass non-zero to receive programming sequence
                                in (adr,data) pairs
                                !*/
        )
{
    HDL_dhub            *dhub = (HDL_dhub*)hdl;
    UNSG32 i = 0, a;
    a = dhub->ra + RA_dHubReg_ARR + id*sizeof(SIE_dHubChannel);

    IO32CFG(cfgQ, i, a + RA_dHubChannel_START, enable);
    return i;
    /**    ENDOFFUNCTION: dhub_channel_enable **/
}

/******************************************************************************************************************
 *    Function: dhub_channel_clear
 *    Description: Issue dHub channel clear (will NOT wait for finish).
 ******************************************************************************************************************/
void    dhub_channel_clear(
        void        *hdl,                /*!    Handle to HDL_dhub !*/
        SIGN32        id                    /*!    Channel ID in $dHubReg !*/
        )
{
    HDL_dhub            *dhub = (HDL_dhub*)hdl;
    UNSG32 a;
    a = dhub->ra + RA_dHubReg_ARR + id*sizeof(SIE_dHubChannel);

    IO32WR(1, a + RA_dHubChannel_CLEAR);
    /**    ENDOFFUNCTION: dhub_channel_clear **/
}

/******************************************************************************************************************
 *    Function: dhub_channel_clear_done
 *    Description: Wait for a given channel or all channels to be cleared.
 ******************************************************************************************************************/
void    dhub_channel_clear_done(
        void        *hdl,                /*!    Handle to HDL_dhub !*/
        SIGN32        id                    /*!    Channel ID in $dHubReg
                                -1 to wait for all channel clear done
                                !*/
        )
{
    UNSG32 d;
    do{
        d = dhub_channel_busy(hdl);
        d |= dhub_channel_pending(hdl);
        if(id >= 0) d = bTST(d, id);
    } while(d);

    /**    ENDOFFUNCTION: dhub_channel_clear_done **/
}

/******************************************************************************************************************
 *    Function: dhub_channel_flush
 *    Description: Issue dHub channel (H2M only) flush (will NOT wait for finish).
 ******************************************************************************************************************/
void    dhub_channel_flush(
        void        *hdl,                /*!    Handle to HDL_dhub !*/
        SIGN32        id                    /*!    Channel ID in $dHubReg !*/
        )
{
    UNSG32 a;
    HDL_dhub            *dhub = (HDL_dhub*)hdl;
    a = dhub->ra + RA_dHubReg_ARR + id*sizeof(SIE_dHubChannel);

    IO32WR(1, a + RA_dHubChannel_FLUSH);
    /**    ENDOFFUNCTION: dhub_channel_flush **/
}

/******************************************************************************************************************
 *    Function: semaphore_cfg
 *    Description: Configurate a semaphore's depth & reset pointers.
 *    Return:            UNSG32                        -    Number of (adr,pair) added to cfgQ
 ******************************************************************************************************************/
UNSG32    semaphore_cfg(
        void        *hdl,                /*!    Handle to HDL_semaphore !*/
        SIGN32        id,                    /*!    Semaphore ID in $SemaHub !*/
        SIGN32        depth,                /*!    Semaphore (virtual FIFO) depth !*/
        T64b        cfgQ[]                /*!    Pass NULL to directly init SemaHub, or
                                Pass non-zero to receive programming sequence
                                in (adr,data) pairs
                                !*/
        )
{
    HDL_semaphore        *sem = (HDL_semaphore*)hdl;

    T32Semaphore_CFG    cfg;
    UNSG32 i = 0, a;
    a = sem->ra + RA_SemaHub_ARR + id*sizeof(SIE_Semaphore);

    cfg.u32 = 0; cfg.uCFG_DEPTH = sem->depth[id] = depth;
    IO32CFG(cfgQ, i, a + RA_Semaphore_CFG, cfg.u32);

    return i;
    /**    ENDOFFUNCTION: semaphore_cfg **/
}

/******************************************************************************************************************
 *    Function: semaphore_intr_enable
 *    Description: Configurate interrupt enable bits of a semaphore.
 ******************************************************************************************************************/
void    semaphore_intr_enable(
        void        *hdl,                /*!    Handle to HDL_semaphore !*/
        SIGN32        id,                    /*!    Semaphore ID in $SemaHub !*/
        SIGN32        empty,                /*!    Interrupt enable for CPU at condition 'empty' !*/
        SIGN32        full,                /*!    Interrupt enable for CPU at condition 'full' !*/
        SIGN32        almostEmpty,        /*!    Interrupt enable for CPU at condition 'almostEmpty' !*/
        SIGN32        almostFull,            /*!    Interrupt enable for CPU at condition 'almostFull' !*/
        SIGN32        cpu                    /*!    CPU ID (0/1/2) !*/
        )
{
    HDL_semaphore        *sem = (HDL_semaphore*)hdl;
    T32SemaINTR_mask    mask;
    UNSG32 a;
    a = sem->ra + RA_SemaHub_ARR + id*sizeof(SIE_Semaphore);

    mask.u32 = 0;
    mask.umask_empty = empty;
    mask.umask_full = full;
    mask.umask_almostEmpty = almostEmpty;
    mask.umask_almostFull = almostFull;

    IO32WR(mask.u32, a + RA_Semaphore_INTR + cpu*sizeof(SIE_SemaINTR));
    /**    ENDOFFUNCTION: semaphore_intr_enable **/
}

/******************************************************************************************************************
 *    Function: semaphore_push
 *    Description: Consumer semaphore pop.
 ******************************************************************************************************************/
void    semaphore_pop(
        void        *hdl,                /*!    Handle to HDL_semaphore !*/
        SIGN32        id,                    /*!    Semaphore ID in $SemaHub !*/
        SIGN32        delta                /*!    Delta to pop as a consumer !*/
        )
{
    HDL_semaphore        *sem = (HDL_semaphore*)hdl;
    T32SemaHub_POP        pop;

    pop.u32 = 0; pop.uPOP_ID = id; pop.uPOP_delta = delta;
    IO32WR(pop.u32, sem->ra + RA_SemaHub_POP);
    /**    ENDOFFUNCTION: semaphore_pop **/
}

/******************************************************************************************************************
 *    Function: semaphore_chk_full
 *    Description: Check 'full' status of a semaphore (or all semaphores).
 *    Return:            UNSG32                        -    status bit of given semaphore, or
 *                                                    status bits of all semaphores if id==-1
 ******************************************************************************************************************/
UNSG32    semaphore_chk_full(
        void        *hdl,                /*!    Handle to HDL_semaphore !*/
        SIGN32        id                    /*!    Semaphore ID in $SemaHub
                                -1 to return all 32b of the interrupt status
                                !*/
        )
{
    HDL_semaphore        *sem = (HDL_semaphore*)hdl;
    UNSG32 d;

    IO32RD(d, sem->ra + RA_SemaHub_full);
    return (id < 0) ? d : bTST(d, id);
    /**    ENDOFFUNCTION: semaphore_chk_full **/
}

/******************************************************************************************************************
 *    Function: semaphore_clr_full
 *    Description: Clear 'full' status of a semaphore.
 ******************************************************************************************************************/
void    semaphore_clr_full(
        void        *hdl,                /*!    Handle to HDL_semaphore !*/
        SIGN32        id                    /*!    Semaphore ID in $SemaHub !*/
        )
{
    HDL_semaphore        *sem = (HDL_semaphore*)hdl;

    IO32WR(1<<id, sem->ra + RA_SemaHub_full);
    /**    ENDOFFUNCTION: semaphore_clr_full **/
}

/**    SECTION - API definitions for $dHubReg2D
 */
/******************************************************************************************************************
 *    Function: dhub2d_hdl
 *    Description: Initialize HDL_dhub2d with a $dHub2D BIU instance.
 ******************************************************************************************************************/
void    dhub2d_hdl(    UNSG32        mem,                /*!    Base address of dHub2D.dHub.HBO SRAM !*/
        UNSG32        ra,                    /*!    Base address of a BIU instance of $dHub2D !*/
        void        *hdl                /*!    Handle to HDL_dhub2d !*/
        )
{
    HDL_dhub2d            *dhub2d = (HDL_dhub2d*)hdl;
    HDL_dhub            *dhub = &(dhub2d->dhub);

    dhub2d->ra = ra;
    dhub_hdl(mem, ra + RA_dHubReg2D_dHub, dhub);
    /**    ENDOFFUNCTION: dhub2d_hdl **/
}

/******************************************************************************************************************
 *    Function: dhub_semaphore
 *    Description: Get HDL_semaphore pointer from a dHub instance.
 *    Return:            void*                        -    Handle for dHub.SemaHub
 ******************************************************************************************************************/
void*    dhub_semaphore(
        void        *hdl                /*!    Handle to HDL_dhub !*/
        )
{
    HDL_dhub            *dhub = (HDL_dhub*)hdl;
    HDL_semaphore        *semaHub = &(dhub->semaHub);

    return semaHub;
    /**    ENDOFFUNCTION: dhub_semaphore **/
}

/******************************************************************************************************************
 *    Function: dhub_channel_cfg
 *    Description: Configurate a dHub channel.
 *    Return:            UNSG32                        -    Number of (adr,pair) added to cfgQ, or (when cfgQ==NULL)
 *                                                    0 if either cmdQ or dataQ in HBO is still busy
 ******************************************************************************************************************/
UNSG32    dhub_channel_cfg(
        void        *hdl,                /*!    Handle to HDL_dhub !*/
        SIGN32        id,                    /*!    Channel ID in $dHubReg !*/
        UNSG32        baseCmd,            /*!    Channel FIFO base address (byte address) for cmdQ !*/
        UNSG32        baseData,            /*!    Channel FIFO base address (byte address) for dataQ !*/
        SIGN32        depthCmd,            /*!    Channel FIFO depth for cmdQ, in 64b word !*/
        SIGN32        depthData,            /*!    Channel FIFO depth for dataQ, in 64b word !*/
        SIGN32        MTU,                /*!    See 'dHubChannel.CFG.MTU' !*/
        SIGN32        QoS,                /*!    See 'dHubChannel.CFG.QoS' !*/
        SIGN32        selfLoop,            /*!    See 'dHubChannel.CFG.selfLoop' !*/
        SIGN32        enable,                /*!    0 to disable, 1 to enable !*/
        T64b        cfgQ[],                /*!    Pass NULL to directly init dHub, or
                                Pass non-zero to receive programming sequence
                                in (adr,data) pairs
                                !*/
        UNSG32 chanInit         /* 1 - H/W init Channel, 0 - S/W init channel */
        )
{
    HDL_dhub            *dhub = (HDL_dhub*)hdl;
    HDL_hbo                *hbo = &(dhub->hbo);
    T32dHubChannel_CFG    cfg;
    UNSG32 i = 0, a, busyStatus, cmdID = dhub_id2hbo_cmdQ(id), dataID = dhub_id2hbo_data(id);

    UNUSED(busyStatus);

    switch(MTU) {
        case dHubChannel_CFG_MTU_8byte    : dhub->MTUb[id] = 3; break;
        case dHubChannel_CFG_MTU_32byte    : dhub->MTUb[id] = 5; break;
        case dHubChannel_CFG_MTU_128byte: dhub->MTUb[id] = 7; break;
        case dHubChannel_CFG_MTU_256byte: dhub->MTUb[id] = 8; break;
        case dHubChannel_CFG_MTU_1024byte : dhub->MTUb[id] = 10; break;
        case dHubChannel_CFG_MTU_2048byte : dhub->MTUb[id] = 11; break;
        case dHubChannel_CFG_MTU_4096byte : dhub->MTUb[id] = 12; break;
    }

    if (chanInit) {
#ifdef DHUB_DBG
    xdbg("hal_dhub:: value of id is %d\r\n", id); // Correct usage
    xdbg ("hal_dhub::  value of baseCmd   is %0d \r\n" , baseCmd ) ;
    xdbg ("hal_dhub::  value of baseData  is %0d \r\n" , baseData ) ;
    xdbg ("hal_dhub::  value of depthCmd  is %0d \r\n" , depthCmd ) ;
    xdbg ("hal_dhub::  value of depthData is %0d \r\n" , depthData ) ;
    xdbg ("hal_dhub::  value of MTU       is %0d \r\n" , MTU ) ;
    xdbg ("hal_dhub::  value of QOS       is %0d \r\n" , QoS ) ;
    xdbg ("hal_dhub::  value of SelfLoop  is %0d \r\n" , selfLoop ) ;
    xdbg ("hal_dhub::  value of Enable    is %0d \r\n" , enable ) ;
#endif

    if(!cfgQ) {
        hbo_queue_enable(hbo,  cmdID, 0, NULL);
        hbo_queue_clear(hbo,  cmdID);
        hbo_queue_enable(hbo, dataID, 0, NULL);
        hbo_queue_clear(hbo, dataID);
        busyStatus = hbo_queue_busy(hbo);
        //if(bTST(busyStatus, cmdID) || bTST(busyStatus, dataID))
        //    return 0;
    }
    a = dhub->ra + RA_dHubReg_ARR + id*sizeof(SIE_dHubChannel);
#ifdef DHUB_DBG
    xdbg ("hal_dhub::  value of Channel Addr    is %0x busyStatus=%d:913 \r\n" , a ,busyStatus) ;
#endif
    IO32CFG(cfgQ, i, a + RA_dHubChannel_START, 0);

    cfg.u32 = 0; cfg.uCFG_MTU = MTU; cfg.uCFG_QoS = QoS; cfg.uCFG_selfLoop = selfLoop;

#ifdef DHUB_DBG    
    xdbg ("hal_dhub::  addr of ChannelCFG is %0x data is %0x \r\n" , a + RA_dHubChannel_CFG , cfg.u32  ) ;
#endif
    IO32CFG(cfgQ, i, a + RA_dHubChannel_CFG, cfg.u32);

#ifdef IMPROVE_PSRAM_PERF
    /* Set AVIO dHub BF_dHubChannel_uARPARAMS_CACHE = 'h2 */
    IO32CFG(cfgQ, i, a + RA_dHubChannel_ARPARAMS, 0x1000);
    printf("hal_dhub::  addr of ARPARAMS %0x \n" , a + RA_dHubChannel_ARPARAMS );
#endif

    i += hbo_queue_cfg(hbo,  cmdID, baseCmd , depthCmd , enable, cfgQ ? (cfgQ + i) : NULL);
    i += hbo_queue_cfg(hbo, dataID, baseData, depthData, enable, cfgQ ? (cfgQ + i) : NULL);
#ifdef DHUB_DBG    
    xdbg ("hal_dhub::  addr of ChannelEN is %0x data is %0x \r\n" , a + RA_dHubChannel_START , enable  ) ;
#endif
    IO32CFG(cfgQ, i, a + RA_dHubChannel_START, enable);
    }

    return i;
    /**    ENDOFFUNCTION: dhub_channel_cfg **/
}

/******************************************************************************************************************
 *    Function: dhub2nd_channel_cfg
 *    Description: Configurate a dHub2ND channel.
 *    Return:            UNSG32                        -    Number of (adr,pair) added to cfgQ
 ******************************************************************************************************************/
UNSG32    dhub2nd_channel_cfg(
        void        *hdl,                /*!    Handle to HDL_dhub2d !*/
        SIGN32        id,                    /*!    Channel ID in $dHubReg2D !*/
        UNSG32        addr,                /*!    CMD: 2ND-buffer address !*/
        SIGN32        burst,                /*!    CMD: line stride size in bytes !*/
        SIGN32        step1,                /*!    CMD: buffer width in bytes !*/
        SIGN32        size1,                /*!    CMD: buffer height in lines !*/
        SIGN32        step2,                /*!    CMD: loop size (1~4) of semaphore operations !*/
        SIGN32        size2,                /*!    CMD: semaphore operation at CMD/MTU (0/1) !*/
        SIGN32        chkSemId,            /*!    CMD: semaphore loop pattern - non-zero to check !*/
        SIGN32        updSemId,            /*!    CMD: semaphore loop pattern - non-zero to update !*/
        SIGN32        interrupt,            /*!    CMD: raise interrupt at CMD finish !*/
        SIGN32        enable,                /*!    0 to disable, 1 to enable !*/
        T64b        cfgQ[]                /*!    Pass NULL to directly init dHub2ND, or
                                Pass non-zero to receive programming sequence
                                in (adr,data) pairs
                                !*/
        )
{
    HDL_dhub2d            *dhub2d = (HDL_dhub2d*)hdl;
    HDL_dhub            *dhub = &(dhub2d->dhub);
    SIE_dHubCmd2ND        cmd;
    SIGN32 semId_enable = 0;

    SIGN32 i;
    UNSG32 a, j = 0;
    UNUSED(dhub);
    UNUSED(semId_enable);
    UNUSED(i);

    a = dhub2d->ra + RA_dHubReg2D_ARR_2ND + id*sizeof(SIE_dHubCmd2ND);
    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_START, 0);

#ifdef VPP_MTR_AXIMULTIID_EN
    T32dHubReg_axiMultiIdEn stdHubReg_axiMultiIdEn;
    stdHubReg_axiMultiIdEn.u32 = 0;
    if(0 != updSemId)
    {
        stdHubReg_axiMultiIdEn.uaxiMultiIdEn_reg = 1;
    }
    else
    {
        stdHubReg_axiMultiIdEn.uaxiMultiIdEn_reg = 0;
    }
    a = dhub2d->ra + RA_dHubReg2D_dHub;
    IO32CFG(cfgQ, j, a + RA_dHubReg_axiMultiIdEn, stdHubReg_axiMultiIdEn.u32);
#else
    T32dHubChannel_ROB_MAP stdHubChannelRob_Map;
    stdHubChannelRob_Map.u32 =0;
    if(0 != updSemId)
    {
        if(chkSemId & 0x1)/*Assuming all Luma channel will be odd and chroma will be even */
            stdHubChannelRob_Map.uROB_MAP_ID = 2;
        else
            stdHubChannelRob_Map.uROB_MAP_ID = 1;
    }
    else
    {
        stdHubChannelRob_Map.uROB_MAP_ID = 0;
    }
    a = dhub2d->ra + RA_dHubReg2D_dHub + RA_dHubReg_ARR + id*sizeof(SIE_dHubChannel) + RA_dHubChannel_ROB_MAP;
    IO32CFG(cfgQ, j, a , stdHubChannelRob_Map.u32);
#endif

    a = dhub2d->ra + RA_dHubReg2D_ARR_2ND + id*sizeof(SIE_dHubCmd2ND);

    cmd.uMEM_addr = addr;
    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_MEM, cmd.u32dHubCmd2ND_MEM);

    if(0== updSemId)
        semId_enable = 0;
    else
        semId_enable = 1;

    cmd.u32dHubCmd2ND_DESC = 0;
    cmd.uDESC_burst = burst;
    cmd.uDESC_interrupt = interrupt;
    cmd.uDESC_chkSemId = chkSemId;
    cmd.uDESC_updSemId = updSemId;
    if(0 != updSemId)
    {
        cmd.uDESC_ovrdQos = 1;
        cmd.uDESC_disSem  = 1;
        cmd.uDESC_qosSel  = 1;
    }
    else
    {
        cmd.uDESC_ovrdQos = AVIO_DHUB_DESC_OVRDQOS;
        cmd.uDESC_disSem  = 0;
        cmd.uDESC_qosSel  = AVIO_DHUB_DESC_QOSSEL;
    }
    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_DESC, cmd.u32dHubCmd2ND_DESC);

    cmd.uDESC_1D_ST_step = step1;
    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_DESC_1D_ST, cmd.u32dHubCmd2ND_DESC_1D_ST);
    cmd.uDESC_1D_SZ_size = size1;
    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_DESC_1D_SZ, cmd.u32dHubCmd2ND_DESC_1D_SZ);

    cmd.uDESC_2D_ST_step = step2;
    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_DESC_2D_ST, cmd.u32dHubCmd2ND_DESC_2D_ST);
    cmd.uDESC_2D_SZ_size = size2;
    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_DESC_2D_SZ, cmd.u32dHubCmd2ND_DESC_2D_SZ);

    IO32CFG(cfgQ, j, a + RA_dHubCmd2ND_START, enable);

    return j;
    /**    ENDOFFUNCTION: dhub2nd_channel_cfg **/
}

void    dhub_channel_generate_cmd(
        void        *hdl,                /*!    Handle to HDL_dhub !*/
        SIGN32        id,                    /*!    Channel ID in $dHubReg !*/
        UNSG32        addr,                /*!    CMD: buffer address !*/
        SIGN32        size,                /*!    CMD: number of bytes to transfer !*/
        SIGN32        semOnMTU,            /*!    CMD: semaphore operation at CMD/MTU (0/1) !*/
        SIGN32        chkSemId,            /*!    CMD: non-zero to check semaphore !*/
        SIGN32        updSemId,            /*!    CMD: non-zero to update semaphore !*/
        SIGN32        interrupt,            /*!    CMD: raise interrupt at CMD finish !*/
        SIGN32          *pData
        )
{
    HDL_dhub            *dhub = (HDL_dhub*)hdl;
    HDL_hbo                *hbo = &(dhub->hbo);
    SIE_dHubCmd            cmd;
    SIGN32 i, *pcmd;

    UNUSED(hbo);
    cmd.ie_HDR.u32dHubCmdHDR_DESC = 0;
    i = size >> dhub->MTUb[id];
    if((i << dhub->MTUb[id]) < size)
        cmd.ie_HDR.uDESC_size = size;
    else {
        cmd.ie_HDR.uDESC_sizeMTU = 1;
        cmd.ie_HDR.uDESC_size = i;
    }
    cmd.ie_HDR.uDESC_ovrdQos  = AVIO_DHUB_DESC_OVRDQOS;
    cmd.ie_HDR.uDESC_qosSel   = AVIO_DHUB_DESC_QOSSEL;
    cmd.ie_HDR.uDESC_chkSemId = chkSemId; cmd.ie_HDR.uDESC_updSemId = updSemId;
    cmd.ie_HDR.uDESC_semOpMTU = semOnMTU; cmd.ie_HDR.uDESC_interrupt = interrupt;
    cmd.uMEM_addr = addr;

    pcmd = (SIGN32 *)(&cmd);
    pData[0] = pcmd[0];
    pData[1] = pcmd[1];
    /**    ENDOFFUNCTION: dhub_channel_write_cmd **/
}

/******************************************************************************************************************
 *    Function: DhubInitialization
 *    Description: Initialize DHUB .
 *    Parameter : cpuId ------------- cpu ID
 *             dHubBaseAddr -------------  dHub Base address.
 *             hboSramAddr ----- Sram Address for HBO.
 *             pdhubHandle ----- pointer to 2D dhubHandle
 *             dhub_config ----- configuration of AG
 *             numOfChans     ----- number of channels
 *    Return:        void
******************************************************************************************************************/
void DhubInitialization(SIGN32 cpuId, UNSG32 dHubBaseAddr, UNSG32 hboSramAddr, HDL_dhub2d *pdhubHandle, DHUB_channel_config *dhub_config,SIGN32 numOfChans, DHUB_TYPE dHubType, UNSG32 channelInit)
{
    HDL_semaphore *pSemHandle;
    SIGN32 i;
    SIGN32 chanId;
    SIGN32 cmdDiv = 8;
    UNUSED(cpuId);

    if(dHubType==DHUB_TYPE_128BIT)
        cmdDiv = 16;
    else
        cmdDiv = 8;

    //Initialize HDL_dhub with a $dHub BIU instance.
    dhub2d_hdl(    hboSramAddr,            /*!    Base address of dHub.HBO SRAM !*/
                 dHubBaseAddr,            /*!    Base address of a BIU instance of $dHub !*/
                 pdhubHandle                /*!    Handle to HDL_dhub2d !*/
            );
    //set up semaphore to trigger cmd done interrupt
    //note that this set of semaphores are different from the HBO semaphores
    //the ID must match the dhub ID because they are hardwired.
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);

    for (i = 0; i< numOfChans; i++) {
        //Configurate a dHub channel
        //note that in this function, it also configured right HBO channels(cmdQ and dataQ) and semaphores
        chanId = dhub_config[i].chanId;

        AVIO_DHUB_INITCHANNELAXQOS(pdhubHandle, dhub_config, chanId, i, 0);

        dhub_channel_cfg(
                &pdhubHandle->dhub,                    /*!    Handle to HDL_dhub !*/
                chanId,                        /*!    Channel ID in $dHubReg !*/
                dhub_config[i].chanCmdBase,        //UNSG32 baseCmd,    /*!    Channel FIFO base address (byte address) for cmdQ !*/
                dhub_config[i].chanDataBase,        //UNSG32 baseData,    /*!    Channel FIFO base address (byte address) for dataQ !*/
                dhub_config[i].chanCmdSize/cmdDiv,    //SIGN32        depthCmd,            /*!    Channel FIFO depth for cmdQ, in 64b word !*/
                dhub_config[i].chanDataSize/cmdDiv,    //SIGN32        depthData,            /*!    Channel FIFO depth for dataQ, in 64b word !*/
                dhub_config[i].chanMtuSize,                        /*!    See 'dHubChannel.CFG.MTU', 0/1/2 for 8/32/128 bytes !*/
                dhub_config[i].chanQos,                                /*!    See 'dHubChannel.CFG.QoS' !*/
                dhub_config[i].chanSelfLoop,                                /*!    See 'dHubChannel.CFG.selfLoop' !*/
                dhub_config[i].chanEnable,                                /*!    0 to disable, 1 to enable !*/
                0,                                /*!    Pass NULL to directly init dHub, or
                                                   Pass non-zero to receive programming sequence
                                                   in (adr,data) pairs
                                                   !*/
                channelInit
                );
        // setup interrupt for channel chanId
        //configure the semaphore depth to be 1
        if (channelInit)
            semaphore_cfg(pSemHandle, chanId, 1, 0);
    }
}

/******************************************************************************************************************
 *    Function: dhub2nd_channel_clear
 *    Description: Issue dHub2ND channel clear (will NOT wait for finish).
 ******************************************************************************************************************/
void    dhub2nd_channel_clear(
        void        *hdl,                /*!    Handle to HDL_dhub2d !*/
        SIGN32        id                    /*!    Channel ID in $dHubReg2D !*/
        )
{
    HDL_dhub2d            *dhub2d = (HDL_dhub2d*)hdl;
    UNSG32 i = 0, a;
    UNUSED(i);
    a = dhub2d->ra + RA_dHubReg2D_ARR_2ND + id*sizeof(SIE_dHubCmd2ND);

    IO32WR( 1, a + RA_dHubCmd2ND_CLEAR);
    return ;
    /**    ENDOFFUNCTION: dhub2nd_channel_clear **/
}

/******************************************************************************************************************
 *    Function: dhub2d_channel_clear_done
 *    Description: Wait for a given channel or all channels to be cleared.
 ******************************************************************************************************************/
void    dhub2d_channel_clear_done(
        void        *hdl,                /*!    Handle to HDL_dhub2d !*/
        SIGN32        id                    /*!    Channel ID in $dHubReg2D
                                !*/
        )
{
    UNSG32 d;
    do{
        d = dhub2d_channel_busy(hdl);
        if(id >= 0) d = bTST(d, id);
    } while(d);

    /**    ENDOFFUNCTION: dhub2d_channel_clear_done **/
}

void dhub2nd_channel_clear_seq(void *hdl, SIGN32 id)
{
    dhub2nd_channel_clear((HDL_dhub2d *)hdl, id);
    dhub2d_channel_clear_done((HDL_dhub2d *)hdl, id);
}

/******************************************************************************************************************
 *    Function: DhubChannelClear
 *    Description: Clear corresponding DHUB channel.
 *    Parameter:    hdl  ---------- handle to HDL_dhub
 *            id   ---------- channel ID in dHubReg
 *            cfgQ ---------- pass null to directly init dhub, or pass non-zero to receive programming
 *                    sequence in (adr, data) pairs
 *    Return:        void
******************************************************************************************************************/
void DhubChannelClear(void *hdl, SIGN32 id, T64b cfgQ[])
{
    UNSG32    cmdID = dhub_id2hbo_cmdQ(id);
    UNSG32    dataID = dhub_id2hbo_data(id);
    HDL_dhub *dhub = (HDL_dhub *)hdl;
    HDL_hbo *hbo = &(dhub->hbo);

    /* 1.Software stops the command queue in HBO (please refer to HBO.sxw for details) */
    hbo_queue_enable(hbo, cmdID, 0, cfgQ);
    /* 2.Software stops the channel in dHub by writing zero to  dHubChannel.START.EN */
    dhub_channel_enable(dhub, id, 0, cfgQ);
    /* 3.Software clears the channel in dHub by writing one to  dHubChannel.CLEAR.EN */
    dhub_channel_clear(dhub, id);
    /* 4.Software waits for the register bits dHubChannel.PENDING.ST and dHubChannel.BUSY.ST to be 0 */
    dhub_channel_clear_done(dhub, id);
    /* 5.Software stops and clears the command queue */
    hbo_queue_enable(hbo, cmdID, 0, cfgQ);
    hbo_queue_clear(hbo, cmdID);
    /* 6.Software wait for the corresponding busy bit to be 0 */
    hbo_queue_clear_done(hbo, cmdID);
    /* 7.Software stops and clears the data queue */
    hbo_queue_enable(hbo, dataID, 0, cfgQ);
    hbo_queue_clear(hbo, dataID);
    /* 8.Software wait for the corresponding data Q busy bit to be 0 */
    hbo_queue_clear_done(hbo, dataID);
    /* 9.Software enable dHub and HBO */
    dhub_channel_enable(dhub, id, 1, cfgQ);
    hbo_queue_enable(hbo, cmdID, 1, cfgQ);
    hbo_queue_enable(hbo, dataID, 1, cfgQ);
}

void DhubChannelFlush(void *hdl, SIGN32 id, T64b cfgQ[])
{
    UNSG32    cmdID = dhub_id2hbo_cmdQ(id);
    UNSG32    dataID = dhub_id2hbo_data(id);
    HDL_dhub *dhub = (HDL_dhub *)hdl;
    HDL_hbo *hbo = &(dhub->hbo);

    /* 1.Software stops the command queue in HBO (please refer to HBO.sxw for details) */
    hbo_queue_enable(hbo, cmdID, 0, cfgQ);
    /* 2.Software stops the channel in dHub by writing zero to  dHubChannel.START.EN */
    dhub_channel_enable(dhub, id, 0, cfgQ);
    /* 3.Software clears the channel in dHub by writing one to  dHubChannel.FLUSH.EN */
    dhub_channel_flush(dhub, id);
    /* 4.Software waits for the register bits dHubChannel.PENDING.ST and dHubChannel.BUSY.ST to be 0 */
    dhub_channel_clear_done(dhub, id);
    /* 5.Software stops and clears the command queue */
    hbo_queue_enable(hbo, cmdID, 0, cfgQ);
    hbo_queue_clear(hbo, cmdID);
    /* 6.Software wait for the corresponding busy bit to be 0 */
    hbo_queue_clear_done(hbo, cmdID);
     /* 9.Software enable dHub and HBO */
    dhub_channel_enable(dhub, id, 1, cfgQ);
    hbo_queue_enable(hbo, cmdID, 1, cfgQ);
    hbo_queue_enable(hbo, dataID, 1, cfgQ);
}

#ifdef RA_dHubChannel_AWQOS
/******************************************************************************************************************
 *   Function: dhub_channel_axqos
 *   Description: Configurate ax QoS channel.
 *   Return:         UNSG32                      -   Number of (adr,pair) added to cfgQ, or (when cfgQ==NULL)
 *                                                   0 if either cmdQ or dataQ in HBO is still busy
 ******************************************************************************************************************/
UNSG32  dhub_channel_axqos(
        void        *hdl,               /*! Handle to HDL_dhub !*/
        SIGN32      id,                 /*! Channel ID in $dHubReg !*/
        UNSG32      awQosLO,            /*! AWQOS value when low priority !*/
        UNSG32      awQosHI,            /*! AWQOS value when high priority !*/
        UNSG32      arQosLO,            /*! ARQOS value when low priority !*/
        UNSG32      arQosHI,            /*! ARQOS value when high priority !*/
        T64b        cfgQ[]              /*! Pass NULL to directly init dHub, or
                                          Pass non-zero to receive programming sequence
                                          in (adr,data) pairs
                                          !*/
        )
{
    HDL_dhub         *dhub = (HDL_dhub*)hdl;
    T32dHubChannel_AWQOS awQos;
    T32dHubChannel_ARQOS arQos;
    UNSG32 i = 0, a ;
#ifdef DHUB_DBG
    xdbg ("hal_dhub::  value of id is %0d \r\n" , id ) ;
#endif
    a = dhub->ra + RA_dHubReg_ARR + id*sizeof(SIE_dHubChannel);
#ifdef DHUB_DBG
    xdbg ("hal_dhub::  value of Channel Addr    is %0x \r\n" , a ) ;
#endif
    awQos.u32 = 0; awQos.uAWQOS_LO = awQosLO; awQos.uAWQOS_HI = awQosHI;
#ifdef DHUB_DBG
    xdbg ("hal_dhub::  addr of ChannelCFG is %0x data is %0x \r\n" , a + RA_dHubChannel_AWQOS , awQos.u32  ) ;
#endif
    IO32CFG(cfgQ, i, a + RA_dHubChannel_AWQOS, awQos.u32);

    arQos.u32 = 0; arQos.uARQOS_LO = arQosLO; arQos.uARQOS_HI = arQosHI;
#ifdef DHUB_DBG
    xdbg ("hal_dhub::  addr of ChannelCFG is %0x data is %0x \r\n" , a + RA_dHubChannel_ARQOS , arQos.u32  ) ;
#endif
    IO32CFG(cfgQ, i, a + RA_dHubChannel_ARQOS, arQos.u32);

    return i;
    /** ENDOFFUNCTION: dhub_channel_axqos **/
}
#endif

/******************************************************************************************************************
 *    Function: dhub_hdl
 *    Description: Initialize HDL_dhub with a $dHub BIU instance.
 ******************************************************************************************************************/
void dhub_hdl(UNSG32 mem, UNSG32 ra, void *hdl)
{
    HDL_dhub            *dhub = (HDL_dhub*)hdl;
    HDL_hbo                *hbo = &(dhub->hbo);
    HDL_semaphore        *semaHub = &(dhub->semaHub);

    dhub->ra = ra;
    semaphore_hdl(ra + RA_dHubReg_SemaHub, semaHub);
    hbo_hdl(mem, ra + RA_dHubReg_HBO, hbo );
}

/******************************************************************************************************************
 *    Function: hbo_queue_busy
 *    Description: Read HBO 'BUSY' status for all channel FIFOs.
 *    Return:            UNSG32                        -    'BUSY' status bits of all channels
 ******************************************************************************************************************/
UNSG32 hbo_queue_busy(void *hdl)
{
    HDL_hbo                *hbo = (HDL_hbo*)hdl;
    UNSG32 d;

    IO32RD(d, hbo->ra + RA_HBO_BUSY);
    return d;
}

/******************************************************************************************************************
 *    Function: semaphore_hdl
 *    Description: Initialize HDL_semaphore with a $SemaHub BIU instance.
 ******************************************************************************************************************/
void semaphore_hdl(
        UNSG32        ra,                    /*!    Base address of a BIU instance of $SemaHub !*/
        void        *hdl                /*!    Handle to HDL_semaphore !*/
        )
{
    HDL_semaphore        *sem = (HDL_semaphore*)hdl;

    sem->ra = ra;
    /**    ENDOFFUNCTION: semaphore_hdl **/
}

/******************************************************************************************************************
 *    Function: hbo_hdl
 *    Description: Initialize HDL_hbo with a $HBO BIU instance.
 ******************************************************************************************************************/
void hbo_hdl(    UNSG32        mem,                /*!    Base address of HBO SRAM !*/
        UNSG32        ra,                    /*!    Base address of a BIU instance of $HBO !*/
        void        *hdl                /*!    Handle to HDL_hbo !*/
        )
{
    HDL_hbo                *hbo = (HDL_hbo*)hdl;
    HDL_semaphore        *fifoCtl = &(hbo->fifoCtl);

    hbo->mem = mem; hbo->ra = ra;
    semaphore_hdl(ra + RA_HBO_FiFoCtl, fifoCtl);
    /**    ENDOFFUNCTION: hbo_hdl **/
}

