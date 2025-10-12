/* SPDX-License-Identifier: GPL-2.0

* Copyright (C) 2025 Synaptics Incorporated
*
* Licensed under the GNU General Public License, version 2 (the "License");
* you may not use this file except in compliance with the License.
*/

/*
* Media Bus API header
*
* Copyright (C) 2009, Guennadi Liakhovetski <g.liakhovetski@gmx.de>
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License version 2 as
* published by the Free Software Foundation.
*/

#ifndef _V4L2_WRAPPER_H_
#define _V4L2_WRAPPER_H_ 
#include "v4l2-dv-timings.h"
#include "mipi_misc_hal.h"

/*
 * These pixel codes uniquely identify data formats on the media bus. Mostly
 * they correspond to similarly named V4L2_PIX_FMT_* formats, format 0 is
 * reserved, V4L2_MBUS_FMT_FIXED shall be used by host-client pairs, where the
 * data format is fixed. Additionally, "2X8" means that one pixel is transferred
 * in two 8-bit samples, "BE" or "LE" specify in which order those samples are
 * transferred over the bus: "LE" means that the least significant bits are
 * transferred first, "BE" means that the most significant bits are transferred
 * first, and "PADHI" and "PADLO" define which bits - low or high, in the
 * incomplete high byte, are filled with padding bits.
 *
 * The pixel codes are grouped by type, bus_width, bits per component, samples
 * per pixel and order of subsamples. Numerical values are sorted using generic
 * numerical sort order (8 thus comes before 10).
 *
 * As their value can't change when a new pixel code is inserted in the
 * enumeration, the pixel codes are explicitly given a numerical value. The next
 * free values for each category are listed below, update them when inserting
 * new pixel codes.
 */
enum v4l2_mbus_pixelcode {
    V4L2_MBUS_FMT_FIXED = 0x0001,

    /* RGB - next is 0x100e */
    V4L2_MBUS_FMT_RGB444_2X8_PADHI_BE = 0x1001,
    V4L2_MBUS_FMT_RGB444_2X8_PADHI_LE = 0x1002,
    V4L2_MBUS_FMT_RGB555_2X8_PADHI_BE = 0x1003,
    V4L2_MBUS_FMT_RGB555_2X8_PADHI_LE = 0x1004,
    V4L2_MBUS_FMT_BGR565_2X8_BE = 0x1005,
    V4L2_MBUS_FMT_BGR565_2X8_LE = 0x1006,
    V4L2_MBUS_FMT_RGB565_2X8_BE = 0x1007,
    V4L2_MBUS_FMT_RGB565_2X8_LE = 0x1008,
    V4L2_MBUS_FMT_RGB666_1X18 = 0x1009,
    V4L2_MBUS_FMT_RGB888_1X24 = 0x100a,
    V4L2_MBUS_FMT_RGB888_2X12_BE = 0x100b,
    V4L2_MBUS_FMT_RGB888_2X12_LE = 0x100c,
    V4L2_MBUS_FMT_ARGB8888_1X32 = 0x100d,

    /* YUV (including grey) - next is 0x2024 */
    V4L2_MBUS_FMT_Y8_1X8 = 0x2001,
    V4L2_MBUS_FMT_UV8_1X8 = 0x2015,
    V4L2_MBUS_FMT_UYVY8_1_5X8 = 0x2002,
    V4L2_MBUS_FMT_VYUY8_1_5X8 = 0x2003,
    V4L2_MBUS_FMT_YUYV8_1_5X8 = 0x2004,
    V4L2_MBUS_FMT_YVYU8_1_5X8 = 0x2005,
    V4L2_MBUS_FMT_UYVY8_2X8 = 0x2006,
    V4L2_MBUS_FMT_VYUY8_2X8 = 0x2007,
    V4L2_MBUS_FMT_YUYV8_2X8 = 0x2008,
    V4L2_MBUS_FMT_YVYU8_2X8 = 0x2009,
    V4L2_MBUS_FMT_Y10_1X10 = 0x200a,
    V4L2_MBUS_FMT_UYVY10_2X10 = 0x2018,
    V4L2_MBUS_FMT_VYUY10_2X10 = 0x2019,
    V4L2_MBUS_FMT_YUYV10_2X10 = 0x200b,
    V4L2_MBUS_FMT_YVYU10_2X10 = 0x200c,
    V4L2_MBUS_FMT_Y12_1X12 = 0x2013,
    V4L2_MBUS_FMT_UYVY8_1X16 = 0x200f,
    V4L2_MBUS_FMT_VYUY8_1X16 = 0x2010,
    V4L2_MBUS_FMT_YUYV8_1X16 = 0x2011,
    V4L2_MBUS_FMT_YVYU8_1X16 = 0x2012,
    V4L2_MBUS_FMT_YDYUYDYV8_1X16 = 0x2014,
    V4L2_MBUS_FMT_UYVY10_1X20 = 0x201a,
    V4L2_MBUS_FMT_VYUY10_1X20 = 0x201b,
    V4L2_MBUS_FMT_YUYV10_1X20 = 0x200d,
    V4L2_MBUS_FMT_YVYU10_1X20 = 0x200e,
    V4L2_MBUS_FMT_YUV10_1X30 = 0x2016,
    V4L2_MBUS_FMT_AYUV8_1X32 = 0x2017,
    V4L2_MBUS_FMT_UYVY12_2X12 = 0x201c,
    V4L2_MBUS_FMT_VYUY12_2X12 = 0x201d,
    V4L2_MBUS_FMT_YUYV12_2X12 = 0x201e,
    V4L2_MBUS_FMT_YVYU12_2X12 = 0x201f,
    V4L2_MBUS_FMT_UYVY12_1X24 = 0x2020,
    V4L2_MBUS_FMT_VYUY12_1X24 = 0x2021,
    V4L2_MBUS_FMT_YUYV12_1X24 = 0x2022,
    V4L2_MBUS_FMT_YVYU12_1X24 = 0x2023,

    /* Bayer - next is 0x3019 */
    V4L2_MBUS_FMT_SBGGR8_1X8 = 0x3001,
    V4L2_MBUS_FMT_SGBRG8_1X8 = 0x3013,
    V4L2_MBUS_FMT_SGRBG8_1X8 = 0x3002,
    V4L2_MBUS_FMT_SRGGB8_1X8 = 0x3014,
    V4L2_MBUS_FMT_SBGGR10_ALAW8_1X8 = 0x3015,
    V4L2_MBUS_FMT_SGBRG10_ALAW8_1X8 = 0x3016,
    V4L2_MBUS_FMT_SGRBG10_ALAW8_1X8 = 0x3017,
    V4L2_MBUS_FMT_SRGGB10_ALAW8_1X8 = 0x3018,
    V4L2_MBUS_FMT_SBGGR10_DPCM8_1X8 = 0x300b,
    V4L2_MBUS_FMT_SGBRG10_DPCM8_1X8 = 0x300c,
    V4L2_MBUS_FMT_SGRBG10_DPCM8_1X8 = 0x3009,
    V4L2_MBUS_FMT_SRGGB10_DPCM8_1X8 = 0x300d,
    V4L2_MBUS_FMT_SBGGR10_2X8_PADHI_BE = 0x3003,
    V4L2_MBUS_FMT_SBGGR10_2X8_PADHI_LE = 0x3004,
    V4L2_MBUS_FMT_SBGGR10_2X8_PADLO_BE = 0x3005,
    V4L2_MBUS_FMT_SBGGR10_2X8_PADLO_LE = 0x3006,
    V4L2_MBUS_FMT_SBGGR10_1X10 = 0x3007,
    V4L2_MBUS_FMT_SGBRG10_1X10 = 0x300e,
    V4L2_MBUS_FMT_SGRBG10_1X10 = 0x300a,
    V4L2_MBUS_FMT_SRGGB10_1X10 = 0x300f,
    V4L2_MBUS_FMT_SBGGR12_1X12 = 0x3008,
    V4L2_MBUS_FMT_SGBRG12_1X12 = 0x3010,
    V4L2_MBUS_FMT_SGRBG12_1X12 = 0x3011,
    V4L2_MBUS_FMT_SRGGB12_1X12 = 0x3012,
    V4L2_MBUS_FMT_SRGGB14_1X14 = 0x3019,
    V4L2_MBUS_FMT_SRGGB16_1X16 = 0x301a,

    /* JPEG compressed formats - next is 0x4002 */
    V4L2_MBUS_FMT_JPEG_1X8 = 0x4001,

    /* Vendor specific formats - next is 0x5002 */

    /* S5C73M3 sensor specific interleaved UYVY and JPEG */
    V4L2_MBUS_FMT_S5C_UYVY_JPEG_1X8 = 0x5001,

    /* HSV - next is 0x6002 */
    V4L2_MBUS_FMT_AHSV8888_1X32 = 0x6001,
};

/**
 * enum v4l2_subdev_format_whence - Media bus format type
 * @V4L2_SUBDEV_FORMAT_TRY: try format, for negotiation only
 * @V4L2_SUBDEV_FORMAT_ACTIVE: active format, applied to the device
 */
enum v4l2_subdev_format_whence {
    V4L2_SUBDEV_FORMAT_TRY = 0,
    V4L2_SUBDEV_FORMAT_ACTIVE = 1,
};

/* Values for the type field */
#define V4L2_DV_BT_656_1120 0   /* BT.656/1120 timing type */

/* Timings standards */
#define V4L2_DV_BT_STD_CEA861   (1 << 0)  /* CEA-861 Digital TV Profile */
#define V4L2_DV_BT_STD_DMT  (1 << 1)  /* VESA Discrete Monitor Timings */
#define V4L2_DV_BT_STD_CVT  (1 << 2)  /* VESA Coordinated Video Timings */
#define V4L2_DV_BT_STD_GTF  (1 << 3)  /* VESA Generalized Timings Formula */
#define V4L2_DV_BT_STD_SDI  (1 << 4)  /* SDI Timings */

/*
 * CVT/GTF specific: timing uses reduced blanking (CVT) or the 'Secondary
 * GTF' curve (GTF). In both cases the horizontal and/or vertical blanking
 * intervals are reduced, allowing a higher resolution over the same
 * bandwidth. This is a read-only flag.
 */
#define V4L2_DV_FL_REDUCED_BLANKING     (1 << 0)
/*
 * CEA-861 specific: set for CEA-861 formats with a framerate of a multiple
 * of six. These formats can be optionally played at 1 / 1.001 speed.
 * This is a read-only flag.
 */
#define V4L2_DV_FL_CAN_REDUCE_FPS       (1 << 1)
/*
 * CEA-861 specific: only valid for video transmitters, the flag is cleared
 * by receivers.
 * If the framerate of the format is a multiple of six, then the pixelclock
 * used to set up the transmitter is divided by 1.001 to make it compatible
 * with 60 Hz based standards such as NTSC and PAL-M that use a framerate of
 * 29.97 Hz. Otherwise this flag is cleared. If the transmitter can't generate
 * such frequencies, then the flag will also be cleared.
 */
#define V4L2_DV_FL_REDUCED_FPS          (1 << 2)
/*
 * Specific to interlaced formats: if set, then field 1 is really one half-line
 * longer and field 2 is really one half-line shorter, so each field has
 * exactly the same number of half-lines. Whether half-lines can be detected
 * or used depends on the hardware.
 */
#define V4L2_DV_FL_HALF_LINE            (1 << 3)
/*
 * If set, then this is a Consumer Electronics (CE) video format. Such formats
 * differ from other formats (commonly called IT formats) in that if RGB
 * encoding is used then by default the RGB values use limited range (i.e.
 * use the range 16-235) as opposed to 0-255. All formats defined in CEA-861
 * except for the 640x480 format are CE formats.
 */
#define V4L2_DV_FL_IS_CE_VIDEO          (1 << 4)
/* Some formats like SMPTE-125M have an interlaced signal with a odd
 * total height. For these formats, if this flag is set, the first
 * field has the extra line. If not, it is the second field.
 */
#define V4L2_DV_FL_FIRST_FIELD_EXTRA_LINE   (1 << 5)
/*
 * If set, then the picture_aspect field is valid. Otherwise assume that the
 * pixels are square, so the picture aspect ratio is the same as the width to
 * height ratio.
 */
#define V4L2_DV_FL_HAS_PICTURE_ASPECT       (1 << 6)
/*
 * If set, then the cea861_vic field is valid and contains the Video
 * Identification Code as per the CEA-861 standard.
 */
#define V4L2_DV_FL_HAS_CEA861_VIC       (1 << 7)
/*
 * If set, then the hdmi_vic field is valid and contains the Video
 * Identification Code as per the HDMI standard (HDMI Vendor Specific
 * InfoFrame).
 */
#define V4L2_DV_FL_HAS_HDMI_VIC         (1 << 8)
/*
 * CEA-861 specific: only valid for video receivers.
 * If set, then HW can detect the difference between regular FPS and
 * 1000/1001 FPS. Note: This flag is only valid for HDMI VIC codes with
 * the V4L2_DV_FL_CAN_REDUCE_FPS flag set.
 */
#define V4L2_DV_FL_CAN_DETECT_REDUCED_FPS   (1 << 9)

/* A few useful defines to calculate the total blanking and frame sizes */
#define V4L2_DV_BT_BLANKING_WIDTH(bt) \
    ((bt)->hfrontporch + (bt)->hsync + (bt)->hbackporch)
#define V4L2_DV_BT_FRAME_WIDTH(bt) \
    ((bt)->width + V4L2_DV_BT_BLANKING_WIDTH(bt))
#define V4L2_DV_BT_BLANKING_HEIGHT(bt) \
    ((bt)->vfrontporch + (bt)->vsync + (bt)->vbackporch + \
     (bt)->il_vfrontporch + (bt)->il_vsync + (bt)->il_vbackporch)
#define V4L2_DV_BT_FRAME_HEIGHT(bt) \
    ((bt)->height + V4L2_DV_BT_BLANKING_HEIGHT(bt))

/* Polarities. If bit is not set, it is assumed to be negative polarity */
#define V4L2_DV_VSYNC_POS_POL   0x00000001
#define V4L2_DV_HSYNC_POS_POL   0x00000002

struct v4l2_fract {
    unsigned int   numerator;
    unsigned int   denominator;
};
/** struct v4l2_bt_timings - BT.656/BT.1120 timing data
 * @width:    total width of the active video in pixels
 * @height:  total height of the active video in lines
 * @interlaced: Interlaced or progressive
 * @polarities:    Positive or negative polarities
 * @pixelclock:   Pixel clock in HZ. Ex. 74.25MHz->74250000
 * @hfrontporch:Horizontal front porch in pixels
 * @hsync:  Horizontal Sync length in pixels
 * @hbackporch:    Horizontal back porch in pixels
 * @vfrontporch:Vertical front porch in lines
 * @vsync:   Vertical Sync length in lines
 * @vbackporch: Vertical back porch in lines
 * @il_vfrontporch:Vertical front porch for the even field
 *        (aka field 2) of interlaced field formats
 * @il_vsync:    Vertical Sync length for the even field
 *      (aka field 2) of interlaced field formats
 * @il_vbackporch:Vertical back porch for the even field
 *        (aka field 2) of interlaced field formats
 * @standards:   Standards the timing belongs to
 * @flags:  Flags
 * @picture_aspect: The picture aspect ratio (hor/vert).
 * @cea861_vic:   VIC code as per the CEA-861 standard.
 * @hdmi_vic:    VIC code as per the HDMI standard.
 * @reserved:   Reserved fields, must be zeroed.
 *
 * A note regarding vertical interlaced timings: height refers to the total
 * height of the active video frame (= two fields). The blanking timings refer
 * to the blanking of each field. So the height of the total frame is
 * calculated as follows:
 *
 * tot_height = height + vfrontporch + vsync + vbackporch +
 *                       il_vfrontporch + il_vsync + il_vbackporch
 *
 * The active height of each field is height / 2.
 */
struct v4l2_bt_timings {
    unsigned int   width;
    unsigned int   height;
    unsigned int   interlaced;
    unsigned int   polarities;
    __u64   pixelclock;
    unsigned int   hfrontporch;
    unsigned int   hsync;
    unsigned int   hbackporch;
    unsigned int   vfrontporch;
    unsigned int   vsync;
    unsigned int   vbackporch;
    unsigned int   il_vfrontporch;
    unsigned int   il_vsync;
    unsigned int   il_vbackporch;
    unsigned int   standards;
    unsigned int   flags;
    struct v4l2_fract picture_aspect;
    __u8    cea861_vic;
    __u8    hdmi_vic;
    __u8    reserved[46];
} __attribute__ ((packed));

/** struct v4l2_dv_timings - DV timings
 * @type: the type of the timings
 * @bt:  BT656/1120 timings
 */
struct v4l2_dv_timings {
    unsigned int type;
    union {
        struct v4l2_bt_timings  bt;
        unsigned int   reserved[32];
    };
} __attribute__ ((packed));

struct v4l2_ctrl_handler;

#endif
