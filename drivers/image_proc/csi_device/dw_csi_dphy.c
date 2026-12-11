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

#include "dw_csi_device.h"
#include "dw_csi_dphy.h"
#include "csidev.h"
#include "logger.h"

extern void delay_us(int n); // ethan
extern unsigned int csi2_readl(unsigned long address);

/************ Static*************/
static int modifyBit(int, int, int);

#define SET_BIT(n, setBit, k) modifyBit(n, setBit, k)


//#define SET_BIT(a,b,x) \
//                 (b==0) ? (a &= ~(((~b) & 0x1) << x)) : (a |= ((b & 0x1) << x))
//#define SET_BIT(n, setBit, k) modifyBit(n, setBit, k)
static void dphy_write_part(unsigned int reg_address, unsigned int data, unsigned char shift, unsigned char width)
{
    unsigned int mask = 0;
    unsigned int temp = 0;

    mask = (1 << width) - 1;
    temp = csi2_readl(reg_address);
    temp &= ~(mask << shift);
    temp |= (data & mask) << shift;
    csi2_writel(reg_address, temp);
}

static int modifyBit(int n, int setBit, int k) {
    if (setBit) {
        // Set the k-th bit (change it from 0 to 1)
        return (n | (1 << (k)));
    } else {
        // Clear the k-th bit (change it from 1 to 0)
        return (n & (~(1 << (k))));
    }
}


/*  Not used
static unsigned int dphy_read_part(unsigned int reg_address, unsigned char shift, unsigned char  width)
{
    return (csi2_readl(reg_address) >> shift) & ((1 << width) - 1);
}
*/
static void dphy_shutdown(struct dw_csi_device *dev, int shutdown)
{
    dphy_write_part(dev->base_address + CSI2_DEVICE_PHY_INIT_CTRL_OS, shutdown, 0, 1);
}

static void dphy_rstz(struct dw_csi_device *dev, int reset)
{
    dphy_write_part(dev->base_address + CSI2_DEVICE_PHY_INIT_CTRL_OS, reset, 1, 1);
}

static void dphy_enable_clk(struct dw_csi_device *dev, int enable)
{
    dphy_write_part(dev->base_address + CSI2_DEVICE_PHY_INIT_CTRL_OS, enable, 2, 1);
}
/* function not used
static void dphy_force_pll(struct dw_csi_device *dev, int force)
{
    dphy_write_part(dev->base_address + CSI2_DEVICE_PHY_INIT_CTRL_OS, force, 3, 1);
}
*/
static void dphy_test_clock(struct dw_csi_device *dev, int value)
{
    unsigned int data = 0;

    data = SET_BIT(data, value, 1);
    csi2_writel(dev->base_address + CSI2_DEVICE_PHY0_TEST_CTRL0_OS, data);
}

static void dphy_test_clear(struct dw_csi_device *dev, int value)
{
    dphy_write_part(dev->base_address + CSI2_DEVICE_PHY0_TEST_CTRL0_OS, value, 0, 1);
}

static int dphy_set_testen(struct dw_csi_device *dev, unsigned char on_falling_edge)
{
    int data = csi2_readl(dev->base_address + CSI2_DEVICE_PHY0_TEST_CTRL1_OS);
    data = SET_BIT(data, on_falling_edge, 16);

    csi2_writel(dev->base_address + CSI2_DEVICE_PHY0_TEST_CTRL1_OS, data);

    return on_falling_edge;
}
/* function not used
static unsigned char dphy_test_data_out(struct dw_csi_device *dev)
{
    return dphy_read_part(dev->base_address + CSI2_DEVICE_PHY0_TEST_CTRL1_OS, 8, 8);
}

static void dphy_test_data_in(struct dw_csi_device *dev, unsigned char test_data)
{
    dphy_write_part(dev->base_address + CSI2_DEVICE_PHY0_TEST_CTRL1_OS, test_data, 0, 8);
}
*/
static void mipi_csid_dphy_set_data(struct dw_csi_device *dev, unsigned char test_din)
{
    unsigned int wdata_ctrl1 = 0x0;
    int test_en;

    /* PHY0 test interface operation selector:
     * 0: the data write operation is set on the rising edge of
     * the testclk signal. */

    /* Place the 8-bit word corresponding to the page offset in testdin  */
    test_en = dphy_set_testen (dev, 0);
    wdata_ctrl1 = (0x0<<17)| (test_en<<16)| (0x0<<8)| (test_din & 0xFF);

    /* start writing MSB first */
    csi2_writel(dev->base_address + CSI2_DEVICE_PHY0_TEST_CTRL1_OS,
            wdata_ctrl1);
    delay_us(1); // ethan
    /* b. Set testclk to high (test data is programmed internally) */
    dphy_test_clock (dev, 1);
    dphy_test_clock (dev, 0);
}

static void mipi_csid_dphy_set_addr(struct dw_csi_device *dev, unsigned short test_din)
{
    unsigned int wdata_ctrl1 = 0x0;
    unsigned short MSB=0xFF00, LSB=0x00FF;
    unsigned char testen;

    /* set TESTEN input high
     * PHY0 test interface operation selector:
     * 1: the address write operation is set on the falling edge of the
     * testclk signal. */

    /* b. Set testen to high */
    testen = dphy_set_testen (dev, 1);
    /* c. Set testclk to high */
    dphy_test_clock(dev, 1);

    /* d. Place 0x00 in testdin */
    wdata_ctrl1 = 0;
    wdata_ctrl1 = (0x00<<17)| (testen<<16);
    csi2_writel (dev->base_address+CSI2_DEVICE_PHY0_TEST_CTRL1_OS,
            wdata_ctrl1);

    /* e. Set testclk to low (with the falling edge on testclk, the testdin
       signal content is latched internally) */
    dphy_test_clock(dev, 0);
    delay_us(1);

    /* f. Set testen to low */
    testen = dphy_set_testen(dev, 0);
    wdata_ctrl1 = 0;
    /* g. Place the 8-bit word corresponding to the testcode MSBs in
     * testdin */
    wdata_ctrl1 = (0x00<<17)| (testen<<16)| (0x0<<8)| ( (test_din & MSB) >> 8);
    csi2_writel (dev->base_address+CSI2_DEVICE_PHY0_TEST_CTRL1_OS,
            wdata_ctrl1);

    /* h. Set testclk to high */
    dphy_test_clock(dev, 1);
    delay_us(1);

    /* 2. For writing the 8-bit testcode LSBs: */
    /* a. Set testclk to low */
    dphy_test_clock(dev, 0);

    /* b. Set testen to high */
    testen = dphy_set_testen(dev, 1);

    /* c. Set testclk to high */
    dphy_test_clock(dev, 1);
    wdata_ctrl1=0;

    /* d. Place the 8-bit word test data in testdin */
    wdata_ctrl1 = (0x00<<17)| (testen<<16)|(0x0<<8)|(test_din & LSB);
    csi2_writel (dev->base_address+CSI2_DEVICE_PHY0_TEST_CTRL1_OS,
            wdata_ctrl1);

    /* e. Set testclk to low (with the falling edge on testclk, the testdin
     * signal content is latched internally) */
    dphy_test_clock(dev, 0);
    delay_us(1);

    /* f. Set testen to low */
    testen = dphy_set_testen(dev, 0);
}

void mipi_csid_dphy_write(struct dw_csi_device *dev, unsigned short testcode, unsigned char testdata)
{
    //LOG_DEBUG(LOG_MOD_CSI,"write: addr: 0x%x val: 0x%x\r\n", testcode, testdata);
    dphy_test_clock(dev, 0);
    dphy_set_testen(dev, 0);

    csi2_readl(dev->base_address + CSI2_DEVICE_PHY_INIT_CTRL_OS);

    mipi_csid_dphy_set_addr(dev, testcode);
    mipi_csid_dphy_set_data(dev, testdata);
}

static void dphy_stopstate_wait(struct dw_csi_device *dev, int lanes)
{
    unsigned int wait = 0xF000;
    unsigned int data, condition;

    condition = (1 << 4) | (1 << 6); //TxStopState_L1 + TxStopState_Clk
    if(lanes == 2) {
        condition |= (1 << 8); //TxStopState_L2
    }
    
    do {
    	delay_us(1);
        data = csi2_readl(dev->base_address + CSI2_DEVICE_PHY_STATUS_ALL_OS);
        data = data & condition;

        --wait;
        if(!wait)
            break;
    }while(data != condition);

    //LOG_DEBUG(LOG_MOD_CSI,"DPHY configure done: [0x%x] timeout: %d\r\n", data, wait);
}

void dw_mipi_csi_dphy_calc_pll_dividers(unsigned int datarate, unsigned int *input_div, unsigned int *loop_div)
{
    unsigned int output_freq = datarate * 1000;
    unsigned int tmp_freq = output_freq;
    unsigned int loop_divider, tmp_loop_divider, input_divider;
    unsigned int delta;
    int flag = 0, step = 0;

    loop_divider = ((tmp_freq * (DPHY_REF_CLK /DPHY_DIV_LWR_LIMIT)) / DPHY_REF_CLK );

    delta = ((loop_divider * DPHY_REF_CLK)/(DPHY_REF_CLK / DPHY_DIV_LWR_LIMIT)) - tmp_freq;

    for (input_divider = 3 + (DPHY_REF_CLK / DPHY_DIV_UPPR_LIMIT ); \
            ((DPHY_REF_CLK / (input_divider) >= DPHY_DIV_LWR_LIMIT)) && (!flag) && (input_divider <=12); \
            input_divider++) {
        tmp_loop_divider = ((tmp_freq * input_divider) / (DPHY_REF_CLK));

        if ( tmp_loop_divider < 625  ) {
            if ( ((tmp_loop_divider % 2) == 0) ) {
                /* if even */
                if ((tmp_freq  ) == (tmp_loop_divider * (DPHY_REF_CLK /input_divider))) {
                    /* exact values found */
                    flag = 1;
                    loop_divider = tmp_loop_divider;
                    delta = ( tmp_freq ) - (tmp_loop_divider * (DPHY_REF_CLK /(input_divider )));
                    /* variable was incremented before exiting the loop */
                    input_divider--;
                }
                if (( tmp_freq  - (tmp_loop_divider * (DPHY_REF_CLK / input_divider))) < delta) {
                    /* values found with smaller delta */
                    loop_divider = tmp_loop_divider;
                    delta = ( tmp_freq ) - (tmp_loop_divider * (DPHY_REF_CLK / (input_divider )));
                    step = 1;
                }
            } else {

                tmp_loop_divider += 1;
                if ( tmp_freq  == (tmp_loop_divider * (DPHY_REF_CLK /(input_divider )))) {
                    /* exact values found */
                    flag = 1;
                    loop_divider = tmp_loop_divider;
                    delta = (tmp_loop_divider * ((DPHY_REF_CLK /(input_divider ))) - tmp_freq );
                    /* variable was incremented before exiting the loop */
                    input_divider--;
                }
                if ( (tmp_loop_divider * (DPHY_REF_CLK /(input_divider)) - tmp_freq ) < delta) {
                    /* values found with smaller delta */
                    loop_divider = tmp_loop_divider;
                    delta = (tmp_loop_divider * (DPHY_REF_CLK /input_divider)) -  tmp_freq ;
                    step = 0;
                }
            }
        } else {
            if (tmp_loop_divider < 625)
                loop_divider = tmp_loop_divider;
            break;
        }
    }

    if (!flag) {
        input_divider = step + (loop_divider * DPHY_REF_CLK) /  tmp_freq ;
    }
    if((loop_divider % 2) != 0)
        loop_divider -= 1;

    *loop_div = loop_divider;
    *input_div = input_divider;

    return;
}

int dw_csi_dphy_get_config(unsigned int datarate, unsigned int *hsfreqrange, unsigned int *vco_range, unsigned int *ready_dly, float *min_range, float *max_range)
{
    int range;
    int j, tmp;
/* YN : verlapping comparisons always evaluate to false
    if((datarate < 80) && (datarate > 2500)) {
        return 1;
    }
*/
    *min_range = 0.0;
    *max_range = 2500.0;
    /* find ranges */
    for ( j=0; j< (sizeof (freqrange_gen3_118)/sizeof (freqrange_gen3_118[0])); j++) {

#if AUTOFREQRANGE
        if (datarate == freqrange_gen3_118[j].default_mbps)
            *hsfreqrange = freqrange_gen3_118[j].hex ;

#elif !AUTOFREQRANGE
        if (datarate == freqrange_gen3_118[j].default_mbps ) {
            *hsfreqrange = freqrange_gen3_118[j].hex;
            *min_range = freqrange_gen3_118[j].min_range;
            *max_range = freqrange_gen3_118[j].max_range;
            tmp = j;
            break;
        } else {
            if ((datarate > freqrange_gen3_118[j].min_range)
                    && ( freqrange_gen3_118[j].min_range > *min_range ) ) {

                if ((datarate < freqrange_gen3_118[j].max_range)
                        && (freqrange_gen3_118[j].max_range < *max_range) ) {
                    *min_range = freqrange_gen3_118[j].min_range;
                    *max_range = freqrange_gen3_118[j].max_range;
                    tmp = j;
                }
            }
        }
#endif
    }

    for (range = 0; (range < (sizeof (freqrange_gen3_118)/sizeof (freqrange_gen3_118[0]))) &&
            ((datarate) > freqrange_gen3_118[range].default_mbps); range++) {
        ;
    }

    if (range >= (sizeof(freqrange_gen3_118)/sizeof(freqrange_gen3_118[0])))
    {
        return 1;
    }

    for (j=0; j< (sizeof (range_gen3_118)/sizeof (range_gen3_118[0])); j++) {
        if (datarate == range_gen3_118[j].default_mbps ) {
            *vco_range = range_gen3_118[j].vco_range;
            *ready_dly = range_gen3_118[j].ready_dly;
            break;
        }
#if !AUTOFREQRANGE
        else if ((range_gen3_118[j].default_mbps > *min_range)
                && (range_gen3_118[j].default_mbps < *max_range)) {
            *vco_range = range_gen3_118[j].vco_range;
            *ready_dly = range_gen3_118[j].ready_dly;
        }
        *hsfreqrange = freqrange_gen3_118[tmp].hex;
#endif
    }

    LOG_DEBUG(LOG_MOD_CSI,"hsfreqrange: %d vco: %d \r\n", *hsfreqrange, *vco_range);
    return 0;
}

static unsigned int dw_mipi_csi_dphy_getphydatahs2lp(unsigned int datarate)
{
    int j; // , size; Not used
    unsigned int data_hs2lp = 0;

    // size = sizeof(timing_gen3_118)/sizeof(timing_gen3_118[0]); YN Not used

    for(j = 0; timing_gen3_118[j].mbps <= datarate; j++) {
        data_hs2lp = timing_gen3_118[j].phy_data_hs2lp;
    }
    return data_hs2lp;
}

static void dphy_lanes_cfg (struct dw_csi_device *dev, int nlane)
{
    unsigned int wdata;
    unsigned int phy_stop_wait = 1;

    /* This register configures the number of active lanes.
     *
     * Bits    Name               Memory   Access Description
     * 31:16                               Reserved for future use.
     * 15:8    phy_stop_wait_time R/W      This field configures the
     *                      minimum wait period to request a
     *                      highspeed transmission after
     *                      the Stop State.
     *
     * 7:3                                 Reserved for future use.
     * 2:0     lane_en_num        R/W      This field configures the number
     *                      of active data lanes:
     *                                     000: 1 data lane   (lane 0)
     *                                     001: 2 data lanes (lanes 0 - 1)
     *                                     010: 3 data lanes (lanes 0 - 2)
     *                                  011: 4 data lanes (lanes 0 - 3)
     *                                  100: 5 data lanes (lanes 0 - 4)
     *                                  101: 6 data lanes (lanes 0 - 5)
     *                                  110: 7 data lanes (lanes 0 - 6)
     *                                  111: 8 data lanes (lanes 0 - 7)
     * Can only be updated when phy_shutdownz and phy_rstz are both low. */

    if(nlane) {
        //phy_stop_wait = 1 for 1-lane output
        phy_stop_wait = dw_mipi_csi_dphy_getphydatahs2lp(dev->datarate) & 0xFF;
    }
    wdata= (0x0000<<16)| (phy_stop_wait<<8)| (0x00<<3)| (nlane & 0x7);

    csi2_writel (dev->base_address + CSI2_DEVICE_PHY_IF_CFG_OS, wdata);

    /* If continuous clock is ON the TxStopState_Clk
     * of lane 0 reports PLL unlocked */
    csi2_writel (dev->base_address + CSI2_DEVICE_PHY_TXREQCLKHS_CON_OS, dev->continuous_clock_mode);

    LOG_DEBUG(LOG_MOD_CSI, "\nConfigured Stop/Wait Time and Active data Lanes.\n");
}

static int dw_mipi_csi_getEscClkDiv(int datarate)
{
    int div = 1;
    int esc_clk;

    esc_clk = (datarate * 1000)/div;

    while(esc_clk > 20000) {
        ++div;
        esc_clk = (datarate * 1000)/div;
    }
    return div;
}

void dw_mipi_csi_dphy_configure(struct dw_csi_device *dev)
{
//    int range, j, count = 0;
    unsigned int input_divider, loop_divider; // YN changed from int
    unsigned char data[2];
    float min_range, max_range;
    unsigned int vco_range,ready_dly;
    unsigned int datarate, hsfreqrange; // fout;
    int lanes, div;
    T32GEND_PHYCTRL phyctrl;
    //T32GEND_PHYCTRL phyctrl1;
    T32DPHYTX_PLL_CTRL1 pll_ctrl1;
    T32DPHYTX_PPI_CTRL2 ppi_ctrl2;

    datarate = dev->datarate;
    lanes = dev->lanes;

    LOG_DEBUG(LOG_MOD_CSI,"dw_mipi_csi_dphy_configure: rate: %d lanes: %d\r\n", datarate, lanes);

    /* find ranges */
    if(dw_csi_dphy_get_config(datarate, &hsfreqrange, &vco_range, &ready_dly, &min_range, &max_range)) {
        LOG_DEBUG(LOG_MOD_CSI,"datarate[%d] is out of range...!!!\r\n", datarate);
        return;
    }

    /*find pll dividers*/
    switch((vco_range & 0x30) >> 4) {
        case 3:
            dw_mipi_csi_dphy_calc_pll_dividers(4*datarate, &input_divider, &loop_divider);
            break;
        case 2:
            dw_mipi_csi_dphy_calc_pll_dividers(2*datarate, &input_divider, &loop_divider);
            break;
        case 1:
            dw_mipi_csi_dphy_calc_pll_dividers(datarate, &input_divider, &loop_divider);
            break;
        default:
            dw_mipi_csi_dphy_calc_pll_dividers(datarate/2, &input_divider, &loop_divider);
            break;
    }
    LOG_DEBUG(LOG_MOD_CSI,"lanes: %d datarate: %d hs_freq: 0x%x vco_range: 0x%x\r\n", lanes, datarate, hsfreqrange, vco_range);

    LOG_DEBUG(LOG_MOD_CSI,"dividers: input_div: %d loop_div: %d\r\n", input_divider, loop_divider);
    phyctrl.u32 = csi2_readl(dev->base_address + RA_CSIDEV_GEND + RA_GEND_PHYCTRL);
    SET32GEND_PHYCTRL_wakeuppll(phyctrl.u32, 1);
    csi2_writel(dev->base_address + RA_CSIDEV_GEND + RA_GEND_PHYCTRL, phyctrl.u32);

    /* Description: This register configures the factor for internal
     * dividers to divide lanebyteclk for timeout purposes */
    div = dw_mipi_csi_getEscClkDiv(datarate);
    csi2_writel(dev->base_address + CSI2_DEVICE_CLKMGR_CFG_OS, div);

    csi2_writel(dev->base_address + CSI2_DEVICE_CSI2_RESETN_OS,0x01);

    phyctrl.u32 = csi2_readl(dev->base_address + RA_CSIDEV_GEND + RA_GEND_PHYCTRL);
    SET32GEND_PHYCTRL_cfg_clk_off(phyctrl.u32, 1);
    csi2_writel(dev->base_address + RA_CSIDEV_GEND + RA_GEND_PHYCTRL, phyctrl.u32);

    dphy_lanes_cfg(dev, lanes - 1);

    /*1. Set rstz = 1'b0;*/
    dphy_rstz(dev, 0);

    /*2. Set shutdownz= 1'b0;*/
    dphy_shutdown (dev, 0);

    /*3. Set testclr = 1'b1;*/
    dphy_test_clear(dev, 1);

    /*4. Wait for 15 ns;*/
    delay_us(15);

    /*5. Set testclr to low;*/
    dphy_test_clear(dev, 0);

    /*6. Set hsfreqrange[6:0]*/
    mipi_csid_dphy_write(dev, 0x02, hsfreqrange);
    mipi_csid_dphy_write(dev, 0x01, (1 << 5));

    /*FIXME: To reduce dead time between burst*/
#if 1
    /*dphy2txtester_DIG_RDWR_TX_SYSTIMERS_20: hstxthsrqst_datalanes_ovr_en_rw set to 1*/
    mipi_csid_dphy_write(dev, 0x62, 0x80);
    /*dphy2txtester_DIG_RDWR_TX_SYSTIMERS_21: hstxthsrqstdatalanes_ovr_rw set to 9*/
    mipi_csid_dphy_write(dev, 0x63, 0x09);
    /*dphy2txtester_DIG_RDWR_TX_SYSTIMERS_14: hstxthsrqst_clklane_ovr_en_rw set to 1*/
    mipi_csid_dphy_write(dev, 0x5C, 0x80);
    /*dphy2txtester_DIG_RDWR_TX_SYSTIMERS_15: hstxthsrqst_clklane_ovr_rw set to 9*/
    mipi_csid_dphy_write(dev, 0x5D, 0x09);
#endif

    /*7.Supported Rise/Fall Time Limits*/
    if(datarate >= 1500) {
    }
    else if(datarate > 1000) {
        //sr_osc_freq_target[11:0] = 12’d920 sr_range = 0
        mipi_csid_dphy_write(dev, 0x270, 0x98);
        mipi_csid_dphy_write(dev, 0x271, 0x03);
        /*8. Set bits [5:4] of test control register with address 0x272 to 2'b01 to enable slew rate calibration*/
        mipi_csid_dphy_write(dev, 0x272, (0x1 << 4)| 0x0);
    }
    else {
        //sr_range = 1 sr_osc_freq_target[11:0] = 12’d657
        mipi_csid_dphy_write(dev, 0x270, 0x91);
        mipi_csid_dphy_write(dev, 0x271, 0x02);
        /*8. Set bits [5:4] of test control register with address 0x272 to 2'b01 to enable slew rate calibration*/
        mipi_csid_dphy_write(dev, 0x272, (0x1 << 4) | 0x1);
    }
    //Slew rate control off
    /*NOTE: Case: 01575692*/
    mipi_csid_dphy_write(dev, 0x272, 0x0);
    //sr_bypass
    mipi_csid_dphy_write(dev, 0x26b,0x42);

    /*For frequencies below 450Mbps clkdiv_clk_en must be enabled*/
    if(datarate > 450) {
        mipi_csid_dphy_write(dev, 0x1AC, (0 << 4));
    }
    else {
        mipi_csid_dphy_write(dev, 0x1AC, (1 << 4));
    }

    /*9. Set cfgclkfreqrange[7:0] = round[(Fcfg_clk(MHz)-17)*4] = 28*/
    /*cfgclk = (24 - 17) * 4 = 28MHz*/
    SET32GEND_PHYCTRL_cfgclkfreqrange(phyctrl.u32, 0x1C);
    csi2_writel(dev->base_address + RA_CSIDEV_GEND + RA_GEND_PHYCTRL, phyctrl.u32);

    /*10. Apply cfg_clk signal with the appropriate frequency with 24Mhz frequency; clksel = 1*/
    SET32GEND_PHYCTRL_cfg_clk_off(phyctrl.u32, 0);
    csi2_writel(dev->base_address + RA_CSIDEV_GEND + RA_GEND_PHYCTRL, phyctrl.u32);

    /*11. Configure PLL operating frequency through D-PHY test control registers or through PLL SoC; shadow_control = DPHY test*/
    pll_ctrl1.u32 = csi2_readl(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1);
    SET32DPHYTX_PLL_CTRL1_pll_shadow_control(pll_ctrl1.u32, 1);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);
    SET32DPHYTX_PLL_CTRL1_clksel(pll_ctrl1.u32, 1);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);

    SET32DPHYTX_PLL_CTRL1_shadow_clear(pll_ctrl1.u32, 0);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);
    SET32DPHYTX_PLL_CTRL1_shadow_clear(pll_ctrl1.u32, 1);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);
    SET32DPHYTX_PLL_CTRL1_shadow_clear(pll_ctrl1.u32, 0);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);

    loop_divider = loop_divider - 2;
    data[0] = loop_divider & 0xFF;
    data[1] = (loop_divider >> 8) & 0x3;
    mipi_csid_dphy_write(dev, 0x179, data[0]);
    mipi_csid_dphy_write(dev, 0x17a, data[1]);
    mipi_csid_dphy_write(dev, 0x17b, 1);
    mipi_csid_dphy_write(dev, 0x178, (unsigned char)(1<<7) | ((input_divider - 1) & 0xF ) << 3);

    data[0] = ((1 << 7) | (vco_range << 1)| (1 << 0));
    mipi_csid_dphy_write(dev, 0x17b, data[0]);

    mipi_csid_dphy_write(dev, 0x15e, 0x10);

    mipi_csid_dphy_write(dev, 0x162, 0x00);

    mipi_csid_dphy_write(dev, 0x162, 0x08);

    //pll_pwron
    mipi_csid_dphy_write(dev, 0x16e, 0x0A);

    SET32DPHYTX_PLL_CTRL1_updatepll(pll_ctrl1.u32, 0);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);
    SET32DPHYTX_PLL_CTRL1_updatepll(pll_ctrl1.u32, 1);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);
    SET32DPHYTX_PLL_CTRL1_updatepll(pll_ctrl1.u32, 0);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PLL + RA_DPHYTX_PLL_CTRL1, pll_ctrl1.u32);

    mipi_csid_dphy_write(dev, 0x16e, 0xCA);

    mipi_csid_dphy_write(dev, 0x16f, 0x03);

    mipi_csid_dphy_write(dev, 0x15f, 0x06);

    //Table 3-3: PLL Lock Configurations
    mipi_csid_dphy_write(dev, 0x173, 0x02);
    mipi_csid_dphy_write(dev, 0x174, 0x00);
    mipi_csid_dphy_write(dev, 0x175, 0x96);
    mipi_csid_dphy_write(dev, 0x176, 0x03);
    mipi_csid_dphy_write(dev, 0x166, 0x04);

    /*12. Set basedir_0 = 1'b0;*/
    dphy_write_part(dev->base_address + RA_CSIDEV_DPHYTX_PPI + RA_DPHYTX_PPI_CTRL0, 0, 0, 1);

    /*13. Set all requests inputs to zero;*/

    /*14. Wait for 15 ns;*/
    delay_us(15);

    /*15. Set enable_n and enableclk=1'b1;*/
    ppi_ctrl2.u32 = csi2_readl(dev->base_address + RA_CSIDEV_DPHYTX_PPI + RA_DPHYTX_PPI_CTRL2);
    SET32DPHYTX_PPI_CTRL2_enableclk(ppi_ctrl2.u32, 1);
    SET32DPHYTX_PPI_CTRL2_enable_N(ppi_ctrl2.u32, 3);
    csi2_writel(dev->base_address + RA_CSIDEV_DPHYTX_PPI + RA_DPHYTX_PPI_CTRL2, ppi_ctrl2.u32);

    dphy_enable_clk(dev, 1);

    /*16. Wait 5 ns;*/
    delay_us(5);

    /*17. Set shutdownz=1'b1;*/
    dphy_shutdown (dev, 1);

    /*18. Wait 5 ns;*/
    delay_us(5);

    /*19. Set rstz=1'b1;*/
    dphy_rstz (dev, 1);

    //pll_reset
    mipi_csid_dphy_write(dev, 0x16f, 0x01);
    //gear shift
    mipi_csid_dphy_write(dev, 0x15f, 0x02);

    /*20. Wait until stopstatedata_n and stopstateclk outputs are asserted indicating PHY is driving LP11 in enabled datalanes and clocklane.*/
    /** Only after the PLL is locked (bit 3 of the PHY_STATUS register) and clock lane is in the Stop state, D-PHY
      drives the correct low power sequence to configure the receiver end for high speed. */

    dphy_stopstate_wait(dev, lanes);
}

void dw_mipi_csi_dphy_init()
{
    /**3. Perform the necessary operations to initialize the PHY, as described in the PHY documentation.*/
}

void csi_dphy_phy_off(struct dw_csi_device *dev)
{
	csi2_writel(dev->base_address + CSI2_DEVICE_PHY_INIT_CTRL_OS, 0);

}
