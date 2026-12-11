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
* \file    lcdc_fb.c
*
* \brief   This file contains the frame queue push/pop implementation used
*          by the LCDC driver to submit and recycle display frames.
*
*/

#include "framequeue.h"
#include "lcdc.h"
#include "lcdc_device.h"
#include "lcdc_fb.h"
#include <string.h>

int lcdc_pushframe(lcdc_device_t *dev, void *frame) {
    /* push frame into plane frame queue. */
    if (frmq_push(&(dev->inputq), frame) == 0){
        return (MV_LCDC_EFRAMEQFULL);
    }
    //LOG_INFO(LOG_MOD_LCDC, "lcdc_pushf [0x%x] : 0x%x\r\n", dev, frame);
    return MV_LCDC_OK;
}

void *lcdc_popframe(lcdc_device_t *dev) {
    void *frame = NULL;
    if (frmq_pop(&(dev->outputq), (void **)&frame)){
        frmq_pop_commit(&(dev->outputq));
    }
    //LOG_INFO(LOG_MOD_LCDC, "lcdc_popf [0x%x] : 0x%x\r\n", dev, frame);
    return frame;
}

VBUF_INFO *lcdc_dlr_frameupdate(lcdc_device_t* dev)
{
    VDEC_VID_BUF_DESC *frm_descr = NULL;
    VBUF_INFO *pinfo = NULL;

    //Get frame from queue
    if(dev->previous_frame && dev->previous_frame != dev->current_frame) {
        frmq_push(&dev->outputq, dev->previous_frame);
    }
    dev->previous_frame = dev->current_frame;
    dev->current_frame = NULL;

    /* try to get a new frame descriptor from frame queue */
    while (frmq_pop(&dev->inputq, (void **)&frm_descr)){
        /* new frame descriptor found */
        pinfo = (VBUF_INFO *)frm_descr->user_data;
        /* if new frame has error, discard new frame */
        if (pinfo->m_errflag){
            /* frame has error, discard new frame */
            frmq_pop_commit(&dev->inputq);
            frmq_push(&dev->outputq, frm_descr);
            continue;
        }
        frmq_pop_commit(&dev->inputq);
        /* recycle current frame descriptor */
        if (dev->current_frame){
            frmq_push(&dev->outputq, dev->current_frame);
        }
        /* update current frame descriptor with new frame descriptor */
        dev->current_frame = frm_descr;
        //LOG_INFO(LOG_MOD_LCDC, "New frame received [0x%x]: 0x%x\r\n", dev, frm_descr);
    }

    if(!dev->current_frame) {
        dev->current_frame = dev->previous_frame;
        frm_descr = dev->current_frame;
        pinfo = (VBUF_INFO *)frm_descr->user_data;
    }
    return pinfo;
}
