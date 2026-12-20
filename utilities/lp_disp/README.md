<!--
Copyright (c) 2025 Synaptics Incorporated
SPDX-License-Identifier: Apache-2.0
-->

# LP_DISP Module

The LP_DISP module provides high-level display management and synchronization services for display operations across multiple processors in the SoC.

## Features

- Display initialization and readiness tracking
- Boot mode management (cold, warm, resume)
- Display/LCDC synchronization handshake
- ISR-safe synchronization primitives
- Power domain management integration

## Documentation

For detailed information on the LP_DISP module API, refer to the HTML documents present in [Astra MCU SDK Developer Guide](../../docs/developer-guide/html)

> Note: To render the document, open index.html in a web browser.

## Structure

- **source/**: Implementation files:
  - `lp_disp.c`: LP_DISP task, boot/power-domain handling, and ISR-safe resume sync
  - `lp_disp_lcdc.c`: LP_DISP LCDC wrapper functions
  - `lp_disp_rpmsg.c`: Display RPMsg handler (receives panel timing-generator config from Linux)
  - `lp_disp_frame.c`: Boot/test pattern generation used by the LCDC wrapper
- **include/**: Header files:
  - `lp_disp.h`: Public LP_DISP API definitions
  - `lp_disp_lcdc.h`: LP_DISP LCDC wrapper API
  - `lp_disp_rpmsg.h`: Display RPMsg integration API
  - `lp_disp_frame.h`: Boot/test pattern generation API

## Integration

The LP_DISP module is part of the system manager and provides the display subsystem interface for:
- System boot and initialization
- Power management and suspend/resume operations
- Inter-processor synchronization for display operations
