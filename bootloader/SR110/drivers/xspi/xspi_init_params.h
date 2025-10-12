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

#define INIT_INHIBIT                    0
#define INIT_WP_ENABLE                  1
#define INIT_SW_CTRLED_HW_RST_OPTION    0
#define INIT_RST_DQ3_ENABLE             0
#define INIT_SEQ_TYPE                   0
#define INIT_SEQ_DATA_SWAP              0
#define INIT_SEQ_CRC_EN                 0
#define INIT_SEQ_CRC_OE                 0
#define INIT_SEQ_CRC_CHUNK_SIZE         0
#define INIT_SEQ_CRC_UAL_CHUNK_EN       0
#define INIT_SEQ_CRC_UAL_CHUNK_CHK      0

#define INIT_READ_SEQ_P1_MB_DUMMY_CNT   7
#define INIT_READ_SEQ_P1_MB_EN          0
#define INIT_READ_SEQ_P1_DUMMY_CNT      6
#define INIT_READ_SEQ_P1_CMD_EXT_EN     0
#define INIT_READ_SEQ_P1_CMD_EXT_VAL    0

#define INIT_READ_SEQ_P1_CMD_VAL        0xEB
#define INIT_READ_SEQ_P1_CMD_IOS        0   /*0-1bit, 1-2bit, 2-4bit, 3-8bit */
#define INIT_READ_SEQ_P1_CMD_EDGE       0   /*0-SDR, 1-DDR */
#define INIT_READ_SEQ_P1_ADDR_CNT       3   /*3-3B address, 4-4B address, 0-no address */
#define INIT_READ_SEQ_P1_ADDR_IOS       2   /*0-1bit, 1-2bit, 2-4bit, 3-8bit */
#define INIT_READ_SEQ_P1_ADDR_EDGE      0   /*0-SDR, 1-DDR */
#define INIT_READ_SEQ_P1_DATA_IOS       2   /*0-1bit, 1-2bit, 2-4bit, 3-8bit */
#define INIT_READ_SEQ_P1_DATA_EDGE      0   /*0-SDR, 1-DDR */

#define INIT_RB_VALID_TIME              0x0000000a

#define INIT_PHY_DQ_TIMING_REG        0x80000101
#define INIT_PHY_DQS_TIMING_REG       0x00300404
#define INIT_PHY_GATE_LPBK_CTRL_REG   0x00180030
#define INIT_PHY_DLL_MASTER_CTRL_REG    0x00000013
#define INIT_PHY_DLL_SLAVE_CTRL_REG   0x00000f3f

#define XSPI_STATUS_INIT_COMP     bPERIF_XSPI_STATUS_INIT_COMP  
