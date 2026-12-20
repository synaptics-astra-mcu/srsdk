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

#ifndef __I2C_BOARD_H__
#define __I2C_BOARD_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "pinmux.h"
#include "logger.h"
#include "syna_device.h"
#include "board.h"
#include "i2c.h"

#define I2CM0_SCL_PIN        I2C0_MS_SCL
#define I2CM0_SCL_PIN_FUNC   I2C0_MS_SCL__I2C0_MS_SCL
#define I2CM0_SDA_PIN        I2C0_MS_SDA
#define I2CM0_SDA_PIN_FUNC   I2C0_MS_SDA__I2C0_MS_SDA
#define I2CM1_SCL_PIN        SPI_MSTR_MOSI
#define I2CM1_SCL_PIN_FUNC   SPI_MSTR_MOSI__I2C1_MS_SCL
#define I2CM1_SDA_PIN        SPI_MSTR_MISO
#define I2CM1_SDA_PIN_FUNC   SPI_MSTR_MISO__I2C1_MS_SDA
#define I2CS_SCL_PIN         I2C_SLV_SCL
#define I2CS_SCL_PIN_FUNC    I2C_SLV_SCL__I2C_SLV_SCL
#define I2CS_SDA_PIN         I2C_SLV_SDA
#define I2CS_SDA_PIN_FUNC    I2C_SLV_SDA__I2C_SLV_SDA

/* Select I2C instance: I2C0, I2C1, I2C2 */
#define I2C_INST_M                           board_get_i2c_instance()
#define I2C_INST_S                           I2C2


#ifdef __cplusplus
}
#endif

#endif /* __I2C_BOARD_H__ */
