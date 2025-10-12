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

/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2019 William D. Jones
 * Copyright (c) 2019 Ha Thach (tinyusb.org)
 * Copyright (c) 2020 Jan Duempelmann
 * Copyright (c) 2020 Reinhard Panhuber
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 * This file is part of the TinyUSB stack.
 */

#include "tusb_option.h"

#if CFG_TUD_ENABLED && defined(TUP_USBIP_DWC2)

#include "device/dcd.h"
#include "dwc2_type.h"

// Following symbols must be defined by port header
// - _dwc2_controller[]: array of controllers
// - DWC2_EP_MAX: largest EP counts of all controllers
// - dwc2_phy_init/dwc2_phy_update: phy init called before and after core reset
// - dwc2_dcd_int_enable/dwc2_dcd_int_disable
// - dwc2_remote_wakeup_delay

#include "dwc2_sr100.h"
#include "hw_reg_macro.h"
#include "timer.h"
#include "fw_error.h"

// DWC2 registers

#define DWC2_REG(_port)       ((dwc2_regs_t*) _dwc2_controller[_port].reg_base)


bool dwc2_check_if_alive(uint8_t rhport)
{
	dwc2_regs_t * dwc2 = DWC2_REG(rhport);

	// Check Synopsys ID register, failed if controller clock/power is not enabled

	{ // busy wait here for usb //timer_wait_us(1000);
		volatile int x;
		for(x=0; x<1000; x++)
			__asm("nop");
	}

	uint32_t const gsnpsid = dwc2->gsnpsid & GSNPSID_ID_MASK;

    if (gsnpsid != DWC2_OTG_ID && gsnpsid != DWC2_FS_IOT_ID && gsnpsid != DWC2_HS_IOT_ID) {
        TU_LOG_HEX(2, dwc2->gsnpsid);
		return false;
	}

	return true;
}

/**
 * dwc2_wait_bit_set - Waits for bit to be set.
 * @reg_addr: Pointer to Register's address where bit/bits must be set.
 * @mask: Mask of the bit/bits which must be set.
 * @timeout: Timeout to wait.
 *
 * Return: 0 if bit/bits are set or -ETIMEDOUT in case of timeout.
 */
int dwc2_wait_bit_set(volatile uint32_t *reg_addr, uint32_t mask, uint32_t timeout)
{
	uint32_t i;

	for (i = 0; i < timeout; i++) {
		if ((*reg_addr) & mask)
			return 0;
		timer_wait_us(1);
	}

	return -FW_ERR_TIMEOUT;
}

/**
 * dwc2_wait_bit_clear - Waits for bit to be clear.
 * @reg_addr: Pointer to Register's address where bit/bits must be set.
 * @mask: Mask of the bit/bits which must be set.
 * @timeout: Timeout to wait.
 *
 * Return: 0 if bit/bits are set or -ETIMEDOUT in case of timeout.
 */
int dwc2_wait_bit_clear(volatile uint32_t *reg_addr, uint32_t mask, uint32_t timeout)
{
	uint32_t i;

	for (i = 0; i < timeout; i++) {
		if (!((*reg_addr) & mask))
			return 0;
		timer_wait_us(1);
	}

	return -FW_ERR_TIMEOUT;
}

/**
 * dwc2_hsotg_en_gsint - enable one or more of the general interrupt
 * @rhport: The device index
 * @ints: A bitmask of the interrupts to enable
 */
void dwc2_en_gsint(uint8_t rhport, uint32_t ints)
{
	dwc2_regs_t * dwc2 = DWC2_REG(rhport);
	uint32_t gsintmsk = dwc2->gintmsk;
	uint32_t new_gsintmsk;

	new_gsintmsk = gsintmsk | ints;

	if (new_gsintmsk != gsintmsk) {
		dwc2->gintmsk = new_gsintmsk;
	}
}

/**
 * dwc2_hsotg_disable_gsint - disable one or more of the general interrupt
 * @rhport: The device index
 * @ints: A bitmask of the interrupts to enable
 */
void dwc2_disable_gsint(uint8_t rhport, uint32_t ints)
{
	dwc2_regs_t * dwc2 = DWC2_REG(rhport);

	uint32_t gsintmsk = dwc2->gintmsk;
	uint32_t new_gsintmsk;

	new_gsintmsk = gsintmsk & ~ints;

	if (new_gsintmsk != gsintmsk)
		dwc2->gintmsk = new_gsintmsk;
}




int dwc2_dump_status(uint8_t rhport, int level)
{
#if CFG_TUSB_DEBUG
	int i;
	uint32_t data;

	// Programming model begins in the last section of the chapter on the USB
    // peripheral in each Reference Manual.
	dwc2_regs_t * dwc2 = DWC2_REG(rhport);

	// Check Synopsys ID register, failed if controller clock/power is not enabled
	//	TU_VERIFY(check_dwc2(dwc2), );

	switch(level){
		case 100:

			data = dwc2->gintsts;

			TU_LOG1("[%08lx]gintsts=0x%08x\n", (unsigned long)&(dwc2->gintsts), data);

			TU_LOG1("31:WkUpInt:-------%d\n",data&GINTSTS_WKUINT?1:0);
			TU_LOG1("30:SessReqInt:----%d\n",data&GINTSTS_SRQINT?1:0);
			TU_LOG1("29:DisconnectInt:-%d\n",data&GINTSTS_DISCINT?1:0);
			TU_LOG1("28:ConnIdStsChng:-%d\n",data&GINTSTS_CIDSCHG_Pos?1:0);
			TU_LOG1("27:LPMint:--------%d\n",data&GINTSTS_LPMINT?1:0);
			TU_LOG1("26:PTxFEmp:-------%d\n",data&GINTSTS_PTXFE?1:0);
			TU_LOG1("25:HChInt:--------%d\n",data&GINTSTS_HCINT?1:0);
			TU_LOG1("24:PrtInt:--------%d\n",data&GINTSTS_HPRTINT?1:0);
			TU_LOG1("23:ResetDet:------%d\n",data&GINTSTS_RSTDET?1:0);
			TU_LOG1("22:FedSusp:-------%d\n",data&GINTSTS_DATAFSUSP?1:0);
			TU_LOG1("21:IncompIP:------%d\n",data&GINTSTS_PXFR_INCOMPISOOUT?1:0);
			TU_LOG1("20:IncompISOIN:---%d\n",data&GINTSTS_IISOIXFR?1:0);
			TU_LOG1("19:OEPInt:--------%d\n",data&GINTSTS_OEPINT?1:0);
			TU_LOG1("18:IEPInt:--------%d\n",data&GINTSTS_IEPINT?1:0);
			TU_LOG1("17:EPMis:---------%d\n",data&0x00020000?1:0);
			TU_LOG1("16:RstDoneInt:----%d\n",data&0x00010000?1:0);
			TU_LOG1("15:EOPF:----------%d\n",data&GINTSTS_EOPF?1:0);
			TU_LOG1("14:ISOoutDrop:----%d\n",data&GINTSTS_ISOODRP?1:0);
			TU_LOG1("13:EnumDone:------%d\n",data&GINTSTS_ENUMDNE?1:0);
			TU_LOG1("12:USBRst:--------%d\n",data&GINTSTS_USBRST?1:0);
			TU_LOG1("11:USBSuspend:----%d\n",data&GINTSTS_USBSUSP?1:0);
			TU_LOG1("10:ErlySusp:------%d\n",data&GINTSTS_ESUSP?1:0);
			TU_LOG1("09:I2CInt:--------%d\n",data&0x00000200?1:0);
			TU_LOG1("08:ULPICKINT:-----%d\n",data&0x00000100?1:0);
			TU_LOG1("07:GOUTNAKeff:----%d\n",data&GINTSTS_BOUTNAKEFF?1:0);
			TU_LOG1("06:GINNAKeff:-----%d\n",data&GINTSTS_GINAKEFF?1:0);
			TU_LOG1("05:NPTxFEmp:------%d\n",data&GINTSTS_NPTXFE?1:0);
			TU_LOG1("04:RxFLvl:--------%d\n",data&GINTSTS_RXFLVL?1:0);
			TU_LOG1("03:Sof:-----------%d\n",data&GINTSTS_SOF?1:0);
			TU_LOG1("02:OTGint:--------%d\n",data&GINTSTS_OTGINT?1:0);
			TU_LOG1("01:ModeMis:-------%d\n",data&GINTSTS_MMIS?1:0);
			TU_LOG1("00:CurMod:--------%d\n",data&GINTSTS_CMOD?1:0);

			TU_LOG1("***************** HPRT **************\n");

			data = dwc2->hprt;

			TU_LOG1("[%08lx]hprt0=0x%08x\n", (unsigned long)&(dwc2->hprt), data);

			TU_LOG1("18-17:PrtSpd:-------%d%d\n",(data&HPRT_PSPD_1)?1:0,(data&HPRT_PSPD_0)?1:0);
			TU_LOG1("16-13:PrtTstCtl:----0x%x\n",(data>>13)&0x0F);
			TU_LOG1("12:PrtPwr:----------%d\n",(data&HPRT_PPWR)?1:0);
			TU_LOG1("11-10:PrtLnSts:-----%d%d\n",(data&HPRT_PLSTS_1)?1:0,(data&HPRT_PLSTS_0)?1:0);
			TU_LOG1("08:PrtRst:----------%d\n",(data&HPRT_PRST)?1:0);
			TU_LOG1("07:PrtSusp:---------%d\n",(data&HPRT_PSUSP)?1:0);
			TU_LOG1("06:PrtRes:----------%d\n",(data&HPRT_PRES)?1:0);
			TU_LOG1("05:PrtOvrCurrChng:--%d\n",(data&HPRT_POCCHNG)?1:0);
			TU_LOG1("04:PrtOvrCurrAct:---%d\n",(data&HPRT_POCA)?1:0);
			TU_LOG1("03:PrtEnChng:-------%d\n",(data&HPRT_PENCHNG)?1:0);
			TU_LOG1("02:PrtEna:----------%d\n",(data&HPRT_PENA)?1:0);
			TU_LOG1("01:PrtConnDet:------%d\n",(data&HPRT_PCDET)?1:0);
			TU_LOG1("00:PrtConnSts:------%d\n",(data&HPRT_PCSTS)?1:0);
			return 0;
	case 300:
	return 0;
	default:
		if ((level>=200)&&(level<216)){
			i=level-200;

			data = dwc2->channel[i].hcchar;
			TU_LOG1("[%08lx]channel#%02d.hcchar =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcchar), i, data);
			data = dwc2->channel[i].hcsplt;
			TU_LOG1("[%08lx]channel#%02d.hcsplt =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcsplt), i, data);
			data = dwc2->channel[i].hcint;
			TU_LOG1("[%08lx]channel#%02d.hcint =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcint), i, data);
			data = dwc2->channel[i].hcintmsk;
			TU_LOG1("[%08lx]channel#%02d.hcintmsk =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcintmsk), i, data);
			data = dwc2->channel[i].hctsiz;
			TU_LOG1("[%08lx]channel#%02d.hctsiz =0x%08x\n", (unsigned long)&(dwc2->channel[i].hctsiz), i, data);
			data = dwc2->channel[i].hcdma;
			TU_LOG1("[%08lx]channel#%02d.hcdma =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcdma), i, data);
			data = dwc2->channel[i].hcdmab;
			TU_LOG1("[%08lx]channel#%02d.hcdmab =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcdmab), i, data);
			return 0;
		}
	}

	data = dwc2->gotgctl;
	TU_LOG1("[%08lx]gotgctl=0x%08x\n", (unsigned long)&(dwc2->gotgctl), data);

	data = dwc2->gotgint;
	TU_LOG1("[%08lx]gotgint=0x%08x\n", (unsigned long)&(dwc2->gotgint), data);

	data = dwc2->gahbcfg;
	TU_LOG1("[%08lx]gahbcfg=0x%08x\n", (unsigned long)&(dwc2->gahbcfg), data);

	data = dwc2->gusbcfg;
	TU_LOG1("[%08lx]gusbcfg=0x%08x\n", (unsigned long)&(dwc2->gusbcfg), data);

	data = dwc2->grstctl;
	TU_LOG1("[%08lx]grstctl=0x%08x\n", (unsigned long)&(dwc2->grstctl), data);

	data = dwc2->gintsts;
	TU_LOG1("[%08lx]gintsts=0x%08x\n", (unsigned long)&(dwc2->gintsts), data);

	data = dwc2->gintmsk;
	TU_LOG1("[%08lx]gintmsk=0x%08x\n", (unsigned long)&(dwc2->gintmsk), data);

	data = dwc2->grxstsr;
	TU_LOG1("[%08lx]grxstsr=0x%08x\n", (unsigned long)&(dwc2->grxstsr), data);

	data = dwc2->grxstsp;
	TU_LOG1("[%08lx]grxstsp=0x%08x\n", (unsigned long)&(dwc2->grxstsp), data);

	data = dwc2->grxfsiz;
	TU_LOG1("[%08lx]grxfsiz=0x%08x\n", (unsigned long)&(dwc2->grxfsiz), data);

	data = dwc2->gnptxfsiz;
	TU_LOG1("[%08lx]gnptxfsiz=0x%08x\n", (unsigned long)&(dwc2->gnptxfsiz), data);

	data = dwc2->gnptxsts;
	TU_LOG1("[%08lx]gnptxsts=0x%08x\n", (unsigned long)&(dwc2->gnptxsts), data);

	data = dwc2->gi2cctl;
	TU_LOG1("[%08lx]gi2cctl=0x%08x\n", (unsigned long)&(dwc2->gi2cctl), data);

	data = dwc2->gpvndctl;
	TU_LOG1("[%08lx]gpvndctl=0x%08x\n", (unsigned long)&(dwc2->gpvndctl), data);

	data = dwc2->ggpio;
	TU_LOG1("[%08lx]ggpio=0x%08x\n", (unsigned long)&(dwc2->ggpio), data);

	data = dwc2->guid;
	TU_LOG1("[%08lx]guid=0x%08x\n", (unsigned long)&(dwc2->guid), data);

	data = dwc2->gsnpsid;
	TU_LOG1("[%08lx]gsnpsid=0x%08x\n", (unsigned long)&(dwc2->gsnpsid), data);

	data = dwc2->ghwcfg1;
	TU_LOG1("[%08lx]ghwcfg1=0x%08x\n", (unsigned long)&(dwc2->ghwcfg1), data);

	data = dwc2->ghwcfg2;
	TU_LOG1("[%08lx]ghwcfg2=0x%08x\n", (unsigned long)&(dwc2->ghwcfg2), data);

	data = dwc2->ghwcfg3;
	TU_LOG1("[%08lx]ghwcfg3=0x%08x\n", (unsigned long)&(dwc2->ghwcfg3), data);

	data = dwc2->ghwcfg4;
	TU_LOG1("[%08lx]ghwcfg4=0x%08x\n", (unsigned long)&(dwc2->ghwcfg4), data);

	data = dwc2->glpmcfg;
	TU_LOG1("[%08lx]glpmcfg=0x%08x\n", (unsigned long)&(dwc2->glpmcfg), data);

	data = dwc2->hptxfsiz;
	TU_LOG1("[%08lx]hptxfsiz=0x%08x\n", (unsigned long)&(dwc2->hptxfsiz), data);

	data = dwc2->dieptxf[0];
	TU_LOG1("[%08lx]dptxfsiz_dieptxf=0x%08x\n", (unsigned long)&(dwc2->dieptxf[0]), data);

	data = dwc2->hcfg;
	TU_LOG1("[%08lx]hcfg=0x%08x\n", (unsigned long)&(dwc2->hcfg), data);

	data = dwc2->hfir;
	TU_LOG1("[%08lx]hfir=0x%08x\n", (unsigned long)&(dwc2->hfir), data);

	data = dwc2->hfnum;
	TU_LOG1("[%08lx]hfnum=0x%08x\n", (unsigned long)&(dwc2->hfnum), data);

	data = dwc2->hptxsts;
	TU_LOG1("[%08lx]hptxsts=0x%08x\n", (unsigned long)&(dwc2->hptxsts), data);

	data = dwc2->haint;
	TU_LOG1("[%08lx]haint=0x%08x\n", (unsigned long)&(dwc2->haint), data);

	data = dwc2->haintmsk;
	TU_LOG1("[%08lx]haintmsk=0x%08x\n", (unsigned long)&(dwc2->haintmsk), data);

	data = dwc2->hflbaddr;
	TU_LOG1("[%08lx]hflbaddr=0x%08x\n", (unsigned long)&(dwc2->hflbaddr), data);

	data = dwc2->hprt;
	TU_LOG1("[%08lx]hprt=0x%08x\n", (unsigned long)&(dwc2->hprt), data);

	for(i=0;i<level;i++){
		data = dwc2->channel[i].hcchar;
		TU_LOG1("[%08lx]channel#%02d.hcchar =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcchar), i,  data);
		data = dwc2->channel[i].hcsplt;
		TU_LOG1("[%08lx]channel#%02d.hcsplt =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcsplt), i,  data);
		data = dwc2->channel[i].hcint;
		TU_LOG1("[%08lx]channel#%02d.hcint =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcint), i,  data);
		data = dwc2->channel[i].hcintmsk;
		TU_LOG1("[%08lx]channel#%02d.hcintmsk =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcintmsk), i,  data);
		data = dwc2->channel[i].hctsiz;
		TU_LOG1("[%08lx]channel#%02d.hctsiz =0x%08x\n", (unsigned long)&(dwc2->channel[i].hctsiz), i,  data);
		data = dwc2->channel[i].hcdma;
		TU_LOG1("[%08lx]channel#%02d.hcdma =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcdma), i,  data);
		data = dwc2->channel[i].hcdmab;
		TU_LOG1("[%08lx]channel#%02d.hcdmab =0x%08x\n", (unsigned long)&(dwc2->channel[i].hcdmab), i,  data);
	}

	data = dwc2->pcgctl;
	TU_LOG1("[%08lx]pcgctl=0x%08x\n", (unsigned long)&(dwc2->pcgctl), data);

#endif
    return 0;
}


void dwc2_dev_status(uint8_t rhport, int level)
{
#if CFG_TUSB_DEBUG
	// Programming model begins in the last section of the chapter on the USB
    // peripheral in each Reference Manual.
	dwc2_regs_t * dwc2 = DWC2_REG(rhport);


	if (level==0){
		TU_LOG1("USB_MAC_BASE:%08lx\n", (unsigned long)dwc2);

		TU_LOG1("gotgctl:0x%08x\n",dwc2->gotgctl); /* OTG Control & Status */
		TU_LOG1("gotgint:0x%08x\n",dwc2->gotgint); /* OTG Interrupt */
		TU_LOG1("gahbcfg:0x%08x\n",dwc2->gahbcfg); /* Core AHB Configuration */
		TU_LOG1("gusbcfg:0x%08x\n",dwc2->gusbcfg); /* Core USB Configuration */
		TU_LOG1("grstctl:0x%08x\n",dwc2->grstctl); /* Core Reset */
		TU_LOG1("gintsts:0x%08x\n",dwc2->gintsts); /* Core Interrupt */
		TU_LOG1("gintmsk:0x%08x\n",dwc2->gintmsk); /* Core Interrupt Mask */
		TU_LOG1("grxstsr:0x%08x\n",dwc2->grxstsr); /* Receive Status Debug Read/Status Read */
		TU_LOG1("grxfsiz:0x%08x\n",dwc2->grxfsiz); /* Receive FIFO Size */
		TU_LOG1("gnptxfsiz:0x%08x\n",dwc2->gnptxfsiz); /* Non-Periodic Transmit FIFO Size */
		TU_LOG1("dcfg:   0x%08x\n",dwc2->dcfg); /* Device Configuration Register */
		TU_LOG1("dctl:   0x%08x\n",dwc2->dctl); /* Device Control */
		TU_LOG1("dsts:   0x%08x\n",dwc2->dsts); /* Device Status */
		TU_LOG1("diepmsk:0x%08x\n",dwc2->diepmsk); /* Device IN Endpoint Common Interrupt Mask */
		TU_LOG1("doepmsk:0x%08x\n",dwc2->doepmsk); /* Device OUT Endpoint Common Interrupt Mask */
		TU_LOG1("daint:  0x%08x\n",dwc2->daint); /* Device All Endpoints Interrupt */
		TU_LOG1("daintmsk:0x%08x\n",dwc2->daintmsk); /* Device All Endpoints Interrupt Mask */
	}
	else if (level==1){
		uint32_t data;

		data = dwc2->gintsts;

		TU_LOG1("[%08lx]gintsts=0x%08x\n", (unsigned long)&(dwc2->gintsts), data);

		TU_LOG1("31:WkUpInt:-------%d\n",data&GINTSTS_WKUINT?1:0);
		TU_LOG1("30:SessReqInt:----%d\n",data&GINTSTS_SRQINT?1:0);
		TU_LOG1("29:DisconnectInt:-%d\n",data&GINTSTS_DISCINT?1:0);
		TU_LOG1("28:ConnIdStsChng:-%d\n",data&GINTSTS_CIDSCHG_Pos?1:0);
		TU_LOG1("27:LPMint:--------%d\n",data&GINTSTS_LPMINT?1:0);
		TU_LOG1("26:PTxFEmp:-------%d\n",data&GINTSTS_PTXFE?1:0);
		TU_LOG1("25:HChInt:--------%d\n",data&GINTSTS_HCINT?1:0);
		TU_LOG1("24:PrtInt:--------%d\n",data&GINTSTS_HPRTINT?1:0);
		TU_LOG1("23:ResetDet:------%d\n",data&GINTSTS_RSTDET?1:0);
		TU_LOG1("22:FedSusp:-------%d\n",data&GINTSTS_DATAFSUSP?1:0);
		TU_LOG1("21:IncompIP:------%d\n",data&GINTSTS_PXFR_INCOMPISOOUT?1:0);
		TU_LOG1("20:IncompISOIN:---%d\n",data&GINTSTS_IISOIXFR?1:0);
		TU_LOG1("19:OEPInt:--------%d\n",data&GINTSTS_OEPINT?1:0);
		TU_LOG1("18:IEPInt:--------%d\n",data&GINTSTS_IEPINT?1:0);
		TU_LOG1("17:EPMis:---------%d\n",data&0x00020000?1:0);
		TU_LOG1("16:RstDoneInt:----%d\n",data&0x00010000?1:0);
		TU_LOG1("15:EOPF:----------%d\n",data&GINTSTS_EOPF?1:0);
		TU_LOG1("14:ISOoutDrop:----%d\n",data&GINTSTS_ISOODRP?1:0);
		TU_LOG1("13:EnumDone:------%d\n",data&GINTSTS_ENUMDNE?1:0);
		TU_LOG1("12:USBRst:--------%d\n",data&GINTSTS_USBRST?1:0);
		TU_LOG1("11:USBSuspend:----%d\n",data&GINTSTS_USBSUSP?1:0);
		TU_LOG1("10:ErlySusp:------%d\n",data&GINTSTS_ESUSP?1:0);
		TU_LOG1("09:I2CInt:--------%d\n",data&0x00000200?1:0);
		TU_LOG1("08:ULPICKINT:-----%d\n",data&0x00000100?1:0);
		TU_LOG1("07:GOUTNAKeff:----%d\n",data&GINTSTS_BOUTNAKEFF?1:0);
		TU_LOG1("06:GINNAKeff:-----%d\n",data&GINTSTS_GINAKEFF?1:0);
		TU_LOG1("05:NPTxFEmp:------%d\n",data&GINTSTS_NPTXFE?1:0);
		TU_LOG1("04:RxFLvl:--------%d\n",data&GINTSTS_RXFLVL?1:0);
		TU_LOG1("03:Sof:-----------%d\n",data&GINTSTS_SOF?1:0);
		TU_LOG1("02:OTGint:--------%d\n",data&GINTSTS_OTGINT?1:0);
		TU_LOG1("01:ModeMis:-------%d\n",data&GINTSTS_MMIS?1:0);
		TU_LOG1("00:CurMod:--------%d\n",data&GINTSTS_CMOD?1:0);

	}
	else if (level==2){
	}
	else if ((level>=100) && (level<200)){ // Dump EP registers
		int ep_num;
		ep_num = (level-100);
		TU_LOG1("Dumping EP:%d\n", ep_num);
		TU_LOG1("TX Empty IRQ is %d\n",(dwc2->diepempmsk & (1 << ep_num))?1:0);
		TU_LOG1("diepmsk:0x%08x\n",dwc2->diepmsk); /* Device IN Endpoint Common Interrupt Mask */
		TU_LOG1("doepmsk:0x%08x\n",dwc2->doepmsk); /* Device OUT Endpoint Common Interrupt Mask */
	/* Device Logical IN Endpoint-Specific Registers */
		TU_LOG1("IN EP %d base:0x%08lx\n", ep_num, (unsigned long)&(dwc2->epin[ep_num]));
		TU_LOG1(" diepctl: 0x%08x\n",dwc2->epin[ep_num].diepctl);
		TU_LOG1(" diepint: 0x%08x\n",dwc2->epin[ep_num].diepint);
		TU_LOG1(" dieptsiz:0x%08x\n",dwc2->epin[ep_num].dieptsiz);
		TU_LOG1(" diepdma: 0x%08x\n",dwc2->epin[ep_num].diepdma);
		TU_LOG1(" dtxfsts:0x%08x\n",dwc2->epin[ep_num].dtxfsts);
	/* Device Logical OUT endpoint-Specific Registers */
		TU_LOG1("OUT EP %d base:0x%08lx\n", ep_num, (unsigned long)&(dwc2->epout[ep_num]));
		TU_LOG1(" doepctl: 0x%08x\n",dwc2->epout[ep_num].doepctl);
		TU_LOG1(" doepint: 0x%08x\n",dwc2->epout[ep_num].doepint);
		TU_LOG1(" doeptsiz:0x%08x\n",dwc2->epout[ep_num].doeptsiz);
		TU_LOG1(" doepdma: 0x%08x\n",dwc2->epout[ep_num].doepdma);
	}
	else {
		TU_LOG1("Level:\n"
                   "0:Common Regs\n"
                   "1:INSTS\n"
                   "100~115:EP Status\n");
	}
#endif
}


#endif
