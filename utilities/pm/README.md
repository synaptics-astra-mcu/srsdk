<!--
Copyright (c) 2025 Synaptics Incorporated
SPDX-License-Identifier: Apache-2.0
-->

# Power Management (PM)

## Overview

This folder contains the PM service used to coordinate low-power transitions on SL2610.

SL2610 has two sides involved in PM:
- ASOC/MPU domain
- MCU CM52 domain

The PM service translates an application sleep request into coordinated domain actions (board, ASOC, MCU), then performs suspend and resume sequencing.

## How PM Works

Application-facing sleep requests use:

```c
typedef enum {
	PM_SLEEP_STATE_IDLE = 0,
	PM_SLEEP_STATE_STANDBY,
	PM_SLEEP_STATE_SUSPEND,
	PM_SLEEP_STATE_OFF,
} pm_sleep_state_t;
```

`pm_sleep_state_t` is the low-power target requested by the application. PM then resolves this request into internal PM states and applies board/ASOC/MCU transitions.

## Default Behavior (MPU-focused)

By default:
- `CONFIG_MCU_SLEEP_MODE=0` (`MCU_PM_ACTIVE`)
- MCU remains active
- MPU/ASOC transitions to the requested low-power state

This is the default MPU-focused behavior.

## Enabling MCU Power Management

To use PM service, enable:

```cfg
CONFIG_SERVICE_PM_ENABLED=y
```

To allow MCU CM52 to enter low-power modes, set `CONFIG_MCU_SLEEP_MODE` to a non-active mode (typically `1` to `4`, based on required retention/latency).

Behavior notes:
- `CONFIG_MCU_SLEEP_MODE=0`: only MPU follows low-power transition while MCU stays active.
- `CONFIG_MCU_SLEEP_MODE=2`: both MCU and ASOC move to the selected power path.

## MCU CM52 Power Modes

Permitted MCU low-power modes (`CONFIG_MCU_SLEEP_MODE`) are:
- `0`: `MCU_PM_ACTIVE` (no sleep)
- `1`: `MCU_PM_ACTIVE_SLEEP` (light sleep)
- `2`: `MCU_PM_DS_FRET` (deep sleep with full retention)
- `3`: `MCU_PM_DS_MRET` (deep sleep with memory retention)
- `4`: `MCU_PM_DS_STANDBY` (deep sleep with no retention)

In short:
- `0` keeps MCU running.
- `1` is lighter MCU sleep.
- `2`/`3`/`4` are progressively deeper MCU low-power states with different retention trade-offs.

## Wakeup Sources

PM wakeup manager supports:
- GPIO (`PM_WAKEUP_GPIO`)
- UART (`PM_WAKEUP_UART`)
- Timer (`PM_WAKEUP_TIMER`)
- RTC (`PM_WAKEUP_RTC` type is present in API)

Wakeup sources can be enabled/disabled through PM wakeup APIs:

```c
pm_wakeup_enable(PM_WAKEUP_GPIO);
pm_wakeup_enable(PM_WAKEUP_UART);
pm_wakeup_enable(PM_WAKEUP_TIMER);

pm_wakeup_disable(PM_WAKEUP_GPIO);
pm_wakeup_disable(PM_WAKEUP_UART);
pm_wakeup_disable(PM_WAKEUP_TIMER);
```

Source-specific configuration APIs:

```c
pm_wakeup_enable_gpio_single(gpio_num);
pm_wakeup_enable_gpio_group(gpio_mask);
pm_wakeup_enable_uart(uart_id);
pm_wakeup_config_timer_timeout_s(timeout_ms);
```

At least one wakeup source must be configured for MCU low-power entry.

## Default Wakeup Sources

Default PM wakeup configuration initializes:
- GPIO group wakeup enabled, mask: `GPIO_0 | GPIO_1 | GPIO_26`
- UART wakeup enabled on `UART0` RX
- Timer wakeup enabled (timeout default `0`, backend selected by `PM_WAKEUP_TIMER_AON`)

During MCU-active ASOC suspend/off flows, PM arms GPIO/UART/Timer before suspend and disarms them on resume.

## Test Case

- Issue the command from root:
	- `echo mem > /sys/power/state`
- Wakeup source: UART.
- Press any key to wake up.
- Alternatively, connect GPIO 26 to GND to wake up.

root@sl2619:~# echo mem > /sys/power/state
[   33.175394] PM: suspend entry (deep)
[   33.201113] Filesystems sync: 0.022 seconds
[   33.205939] Freezing user space processes
[   33.212056] Freezing user space processes completed (elapsed 0.001 seconds)
[   33.219142] OOM killer disabled.
[   33.222385] Freezing remaining freezable tasks
[   33.228113] Freezing remaining freezable tasks completed (elapsed 0.001 seconds)
[   33.235540] printk: Suspending console(s) (use no_console_suspend to debug)
0000037563:[0][INF][SYS ]:[IPC_MNG] Action: System Suspend Poweroff Requested
0000047609:[0][INF][SYS ]:D0000047611:[0][INF][SYS ]:
0000047615:[0][INF][SYS ]:[IPC_MNG] Action: System Warmup Requested
0000047615:[0][INF][SYS ]:Resume Time 52ms


## Custom Changes required for Timer Wakeup from Suspend

Support one-shot timer wakeup during ASoC suspend flow from System Manager IPC handling.

- Timer configuration is triggered from SM IPC handling path.
- Apply timer setup only when MCU sleep mode is ACTIVE (`CONFIG_MCU_SLEEP_MODE=0`).
- This timer wakeup is intended for ACORE/ASoC suspend wakeup only, not MCU deep-sleep wakeup.

### SM IPC Guarded Timer Setup

Use guarded configuration in SM IPC suspend handling:

```c
pm_wakeup_config_timer_timeout_s(10);

```

Call `pm_wakeup_config_timer_timeout_s()` in the IPC message handling path where system power commands are processed (for example, in `sys_mng_process_ipc_command()` before `pm_core_suspend(...)` for suspend/off commands).

Reference location:
- `utilities/sys_mng/source/sys_mng.c`

### Timer Backend Selection (Single Config Header)

Timer backend selection uses `PM_WAKEUP_TIMER_AON`:

- `PM_WAKEUP_TIMER_AON = 0`: FreeRTOS timer backend.
- `PM_WAKEUP_TIMER_AON = 1`: AON timer backend.

To keep this configurable in one place, update this macro in a dedicated PM Wakeup config header.

Example:

```c
/* PM timer backend selection */
#define PM_WAKEUP_TIMER_AON 0
```

If CONFIG_MCU_SLEEP_MODE != MCU_PM_ACTIVE, Timer configured will always enable AON Timer. 

### Notes

- For runtime delay tuning, pass delay in seconds to PM wakeup timer configuration API in the corresponding IPC message flow.


## Custom Changes required when adding Extra GPIO Wakeup

To add one more GPIO wake source in PM suspend flow, apply changes in both board wakeup mapping and PM default mask.

### 1) Update board GPIO wakeup table

Add the new GPIO entry in the board wakeup mapping table:
- `gpio_wakeup_cfg_table` in System Manager board HW init.

Common locations:
- `examples/system_manager/hw/SL2610_CORALBOARD/hw_init.c`
- `examples/system_manager/hw/SL2610_RDK/hw_init.c`

Ensure the new GPIO is configured with proper port/pin/trigger settings used by your board.

### 2) Add GPIO bit into PM default group mask

Update PM default GPIO mask directly in `pm_wakeup_init_default_sources()` by editing `gpio_mask`.

Location:
- `utilities/pm/pm_wakeup.c`

Current default behavior:
- GPIO group wakeup mask is configured inline as `GPIO_0 | GPIO_1 | GPIO_26`.
- Add your new GPIO bit(s) to this mask expression.

### Notes

- Keep board table and PM mask in sync; adding only one side can lead to missing wake events.
- If multiple extra GPIOs are required, OR the corresponding GPIO bits into the `gpio_mask` expression.