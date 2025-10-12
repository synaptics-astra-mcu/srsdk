/* SPDX-License-Identifier: GPL-2.0

* Copyright (C) 2025 Synaptics Incorporated
*
* Licensed under the GNU General Public License, version 2 (the "License");
* you may not use this file except in compliance with the License.
*/

/**
 * @file mipi_misc_hal.h
 * @brief MIPI CSI HAL driver
 *
 * Copyright (C) 2010 Synopsys, Inc. All rights reserved.
 *
 * @version 1.0 first release
 */

#ifndef _MIPI_MISC_HAL_H_
#define _MIPI_MISC_HAL_H_
#include "stddef.h"
#include "stdint.h"
#include "errno.h"
#include "logger.h"

#define DIAG

#if defined(DIAG) || (PLATFORM == FPGA)
#define LINUX_FB  0

#define IRQ_NONE        0
#define IRQ_HANDLED     1
#define IRQ_WAKE_THREAD 2

#define MODULE_LICENSE(...)
#define MODULE_AUTHOR(...)
#define MODULE_DESCRIPTION(...)
#define MODULE_VERSION(...)
#define MODULE_PARM_DESC(...)
#define MODULE_DEVICE_TABLE(...)

#define copy_from_user memcpy
#define copy_to_user   memcpy

#define mutex_init(A)
#define spin_unlock_irqrestore(A,B)
#define spin_lock_irqsave(A, B)
#define free_irq(irq, dev)

#define __user
#define __iomem

#define alloc_mem  malloc
#define free_all_mem()

#define dev_err(dev, format, ...) LOG_DEBUG(LOG_MOD_CSI, ## __VA_ARGS__)
#define dev_info_ratelimited(...)
#define pr_info_ratelimited(...) LOG_DEBUG(LOG_MOD_CSI, __VA_ARGS__)
#define pr_err(...)   LOG_DEBUG(LOG_MOD_CSI, __VA_ARGS__)
#define pr_debug /*printf*/
#define printk(...)   LOG_DEBUG(LOG_MOD_CSI, __VA_ARGS__)
#define pr_info /*printf*/
#define mdelay(x) delay_us_real(x*1000)
#define udelay(x) delay_us_real(x)

#define PTR_ERR(cond) (cond)?1:0

//#define pid_t       int
//#define ssize_t     int
#define loff_t      unsigned int
#define irqreturn_t int

#define sleep(x) delay_us_real(x*1000)

//TODO: ethan modified

#define v4l2_printk(level, dev, fmt, arg...) LOG_DEBUG(LOG_MOD_CSI, fmt, ## arg)

#define v4l2_dbg(level, debug, dev, fmt, arg...)            \
    do {                                \
        if (debug >= (level))                   \
        v4l2_printk(0, dev, fmt , ## arg);     \
    } while (0)
/*dummy structure*/
struct fb_info
{
    int node;
};

struct platform_device
{
    void *dev;
};

struct fb_ops
{
    void *open;
};

struct device
{
    void *dev;
};

struct list_head
{
    void *head;
};

struct v4l2_subdev
{
    void *dev;
};

#ifdef AARCH64
typedef unsigned long       u64;
typedef long                s64;
//typedef unsigned long       ulong;
typedef unsigned long       lbaint_t;
#else
typedef unsigned long long  u64;
typedef long long  s64;
//typedef unsigned long long  ulong;
typedef unsigned long long  lbaint_t;
#endif

typedef unsigned char   u8;
typedef unsigned short  u16;
typedef unsigned int    u32;
typedef int             wait_queue_head_t;
typedef u8 __u8;
typedef u16 __u16;
typedef u32 __u32;
typedef int __s32;
typedef s64 __s64;
typedef u64 __u64;
typedef u16 __le16;
typedef u32 __le32;
typedef u64 __le64;

typedef struct spinlock {
        volatile unsigned int slock;
} spinlock_t;

struct mutex{
    volatile unsigned int lock;
};

//NOTE: v4l2-fh.h
struct video_device
{
    void *dummy;
};

struct media_pad {
    //struct media_entity *entity;    /* Entity this pad belongs to */
    u16 index;          /* Pad index in the entity pads array */
    unsigned long flags;        /* Pad flags (MEDIA_PAD_FL_*) */
};
/**
 * struct v4l2_mbus_framefmt - frame format on the media bus
 * @width:   frame width
 * @height: frame height
 * @code:  data format code (from enum v4l2_mbus_pixelcode)
 * @field:    used interlacing type (from enum v4l2_field)
 * @colorspace:  colorspace of the data (from enum v4l2_colorspace)
 */
struct v4l2_mbus_framefmt {
    __u32           width;
    __u32           height;
    __u32           code;
    __u32           field;
    __u32           colorspace;
    __u32           reserved[7];
};

/**
 * struct v4l2_subdev_mbus_code_enum - Media bus format enumeration
 * @pad: pad number, as reported by the media API
 * @index: format index during enumeration
 * @code: format code (MEDIA_BUS_FMT_ definitions)
 * @which: format type (from enum v4l2_subdev_format_whence)
 */
struct v4l2_subdev_mbus_code_enum {
    __u32 pad;
    __u32 index;
    __u32 code;
    __u32 which;
    __u32 reserved[8];
};

/**
   * struct v4l2_subdev_format - Pad-level media bus format
    * @which: format type (from enum v4l2_subdev_format_whence)
     * @pad: pad number, as reported by the media API
      * @format: media bus format (format code and frame size)
       */
struct v4l2_subdev_format {
    __u32 which;
    __u32 pad;
    struct v4l2_mbus_framefmt format;
    __u32 reserved[8];
};
#endif
#endif
