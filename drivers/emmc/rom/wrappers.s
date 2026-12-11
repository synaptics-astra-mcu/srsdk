/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_HighSpeedSelect
	.globl	SDHC_HighSpeedSelect
SDHC_HighSpeedSelect:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #884
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_DmaSelect
	.globl	SDHC_DmaSelect
SDHC_DmaSelect:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #888
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SD_Host_V4_Enable
	.globl	SD_Host_V4_Enable
SD_Host_V4_Enable:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #892
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_SwitchInternalBusClock
	.globl	SDHC_SwitchInternalBusClock
SDHC_SwitchInternalBusClock:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #896
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_Clock_PLL_enable
	.globl	SDHC_Clock_PLL_enable
SDHC_Clock_PLL_enable:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #900
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_SwitchBusClock
	.globl	SDHC_SwitchBusClock
SDHC_SwitchBusClock:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #904
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_SetBusRate
	.globl	SDHC_SetBusRate
SDHC_SetBusRate:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #908
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_EnableDisableIntSources
	.globl	SDHC_EnableDisableIntSources
SDHC_EnableDisableIntSources:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #912
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_SetDataTimeout
	.globl	SDHC_SetDataTimeout
SDHC_SetDataTimeout:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #916
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_DataSWReset
	.globl	SDHC_DataSWReset
SDHC_DataSWReset:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #920
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_FullSWReset
	.globl	SDHC_FullSWReset
SDHC_FullSWReset:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #924
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_CMDSWReset
	.globl	SDHC_CMDSWReset
SDHC_CMDSWReset:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #928
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_SendCommand
	.globl	SDHC_SendCommand
SDHC_SendCommand:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #932
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_switch_1p8signal
	.globl	SDHC_switch_1p8signal
SDHC_switch_1p8signal:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #936
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_cdInt_enable
	.globl	SDHC_cdInt_enable
SDHC_cdInt_enable:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #940
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_EnableCmdInterrupt
	.globl	SDHC_EnableCmdInterrupt
SDHC_EnableCmdInterrupt:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #944
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_EnableXfrInterrupt
	.globl	SDHC_EnableXfrInterrupt
SDHC_EnableXfrInterrupt:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #948
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.SDHC_EnableInterrupt
	.globl	SDHC_EnableInterrupt
SDHC_EnableInterrupt:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #952
	orr	ip, ip, #1
	bx	ip

/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
	.syntax unified
	.section .text.delay_loops
	.globl	delay_loops
delay_loops:
	ldr	ip, =sdhctbl
	ldr	ip, [ip]
	add	ip, ip, #956
	orr	ip, ip, #1
	bx	ip
