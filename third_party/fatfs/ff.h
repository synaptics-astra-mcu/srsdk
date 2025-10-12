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
 * \file ff.h
 * \brief General FATFS functionalities
 *
 * Contains function declarations, structure definitions and general macro definitions
 * for FATFS
 */

#ifndef _FATFS_H_
#define _FATFS_H_ 80286 /* Revision ID */

#include <stdbool.h>
#include <string.h>
#include "syna_device.h"
#include "sdio.h"
#include "logger.h"
#include "cache.h"

/******************************************************************************
* Macro Definitions
******************************************************************************/

/**
 * \defgroup FatFs_Configuration FatFs Module Configurations
 * \brief Configurations for the FatFs module.
 * \{
 */

#define FFCONF_DEF 80286 /* Revision ID */

/** \}   end of FatFs_Configuration */

/**
 * \defgroup MSDK_Adaptation_Configuration MSDK Adaptation Configuration
 * \brief Configuration options for disk enabling in MSDK.
 * \{
 */

#define MMC_DISK_ENABLE 1
/* Available options are:
 * RAM_DISK_ENABLE 1
 * USB_DISK_ENABLE 1
 * SD_DISK_ENABLE 1
 * MMC_DISK_ENABLE 1
 * SDSPI_DISK_ENABLE 1
 * NAND_DISK_ENABLE 1 */

/* Handle macros required to be defined.
 * If these macros are not defined set them to 0.
 */

#if !defined(RAM_DISK_ENABLE)
#define RAM_DISK_ENABLE 0
#endif

#if !defined(USB_DISK_ENABLE)
#define USB_DISK_ENABLE 0
#endif

#if !defined(SD_DISK_ENABLE)
#define SD_DISK_ENABLE 0
#endif

#if !defined(MMC_DISK_ENABLE)
#define MMC_DISK_ENABLE 0
#endif

#if !defined(SDSPI_DISK_ENABLE)
#define SDSPI_DISK_ENABLE 0
#endif

#if !defined(NAND_DISK_ENABLE)
#define NAND_DISK_ENABLE 0
#endif

/** \}   end of MSDK_Adaptation_Configuration */

/**
 * \defgroup Function_Configurations Function Configurations
 * \brief Options to enable/disable various FatFs functions.
 * \{
 */

#if !defined(FF_FS_READONLY)
#define FF_FS_READONLY 0
#endif
/**
 * \brief This option switches read-only configuration. (0:Read/Write or 1:Read-only)
 * Read-only configuration removes writing API functions, f_write(), f_sync(),
 * f_unlink(), f_mkdir(), f_chmod(), f_rename(), f_truncate(), f_getfree()
 * and optional writing functions as well.
 */


#if !defined(FF_FS_MINIMIZE)
#define FF_FS_MINIMIZE 0
#endif
/**
 * \brief This option defines minimization level to remove some basic API functions.
 *
 * 0: Basic functions are fully enabled.
 * 1: f_stat(), f_getfree(), f_unlink(), f_mkdir(), f_truncate() and f_rename()
 * are removed.
 * 2: f_opendir(), f_readdir() and f_closedir() are removed in addition to 1.
 * 3: f_lseek() function is removed in addition to 2.
 */


#if !defined(FF_USE_FIND)
#define FF_USE_FIND 0
#endif
/**
 * \brief This option switches filtered directory read functions, f_findfirst() and
 * f_findnext(). (0:Disable, 1:Enable 2:Enable with matching altname[] too)
 */


#if !defined(FF_USE_MKFS)
#define FF_USE_MKFS 1
#endif
/**
 * \brief This option switches f_mkfs() function. (0:Disable or 1:Enable)
 */


#if !defined(FF_USE_FASTSEEK)
#define FF_USE_FASTSEEK 0
#endif
/**
 * \brief This option switches fast seek function. (0:Disable or 1:Enable)
 */


#if !defined(FF_USE_EXPAND)
#define FF_USE_EXPAND 0
#endif
/**
 * \brief This option switches f_expand function. (0:Disable or 1:Enable)
 */


#if !defined(FF_USE_CHMOD)
#define FF_USE_CHMOD 0
#endif
/**
 * \brief This option switches attribute manipulation functions, f_chmod() and f_utime().
 * (0:Disable or 1:Enable) Also FF_FS_READONLY needs to be 0 to enable this option.
 */


#if !defined(FF_USE_LABEL)
#define FF_USE_LABEL 0
#endif
/**
 * \brief This option switches volume label functions, f_getlabel() and f_setlabel().
 * (0:Disable or 1:Enable)
 */


#if !defined(FF_USE_FORWARD)
#define FF_USE_FORWARD 0
#endif
/**
 * \brief This option switches f_forward() function. (0:Disable or 1:Enable)
 */


#if !defined(FF_USE_STRFUNC)
#define FF_USE_STRFUNC 0
#endif

#if !defined(FF_PRINT_LLI)
#define FF_PRINT_LLI 0
#endif

#if !defined(FF_PRINT_FLOAT)
#define FF_PRINT_FLOAT 0
#endif

#if !defined(FF_STRF_ENCODE)
#define FF_STRF_ENCODE 0
#endif
/**
 * \brief FF_USE_STRFUNC switches string functions, f_gets(), f_putc(), f_puts() and
 * f_printf().
 *
 * 0: Disable. FF_PRINT_LLI, FF_PRINT_FLOAT and FF_STRF_ENCODE have no effect.
 * 1: Enable without LF-CRLF conversion.
 * 2: Enable with LF-CRLF conversion.
 *
 * FF_PRINT_LLI = 1 makes f_printf() support long long argument and FF_PRINT_FLOAT = 1/2
 * makes f_printf() support floating point argument. These features want C99 or later.
 * When FF_LFN_UNICODE >= 1 with LFN enabled, string functions convert the character
 * encoding in it. FF_STRF_ENCODE selects assumption of character encoding ON THE FILE
 * to be read/written via those functions.
 *
 * 0: ANSI/OEM in current CP
 * 1: Unicode in UTF-16LE
 * 2: Unicode in UTF-16BE
 * 3: Unicode in UTF-8
 */

/** \}  end of Function_Configurations */

/**
 * \defgroup Locale_Namespace_Configurations Locale and Namespace Configurations
 * \brief Options for character encoding, LFN, and path handling.
 * \{
 */

#define FF_CODE_PAGE 437
/**
 * \brief This option specifies the OEM code page to be used on the target system.
 * Incorrect code page setting can cause a file open failure.
 *
 * 437 - U.S.
 * 720 - Arabic
 * 737 - Greek
 * 771 - KBL
 * 775 - Baltic
 * 850 - Latin 1
 * 852 - Latin 2
 * 855 - Cyrillic
 * 857 - Turkish
 * 860 - Portuguese
 * 861 - Icelandic
 * 862 - Hebrew
 * 863 - Canadian French
 * 864 - Arabic
 * 865 - Nordic
 * 866 - Russian
 * 869 - Greek 2
 * 932 - Japanese (DBCS)
 * 936 - Simplified Chinese (DBCS)
 * 949 - Korean (DBCS)
 * 950 - Traditional Chinese (DBCS)
 * 0 - Include all code pages above and configured by f_setcp()
 */


#if !defined(FF_USE_LFN)
#define FF_USE_LFN 0
#endif
#define FF_MAX_LFN 255
/**
 * \brief The FF_USE_LFN switches the support for LFN (long file name).
 *
 * 0: Disable LFN. FF_MAX_LFN has no effect.
 * 1: Enable LFN with static  working buffer on the BSS. Always NOT thread-safe.
 * 2: Enable LFN with dynamic working buffer on the STACK.
 * 3: Enable LFN with dynamic working buffer on the HEAP.
 *
 *
 */


#if !defined(FF_LFN_UNICODE)
#define FF_LFN_UNICODE 0
#endif
/**
 * \brief This option switches the character encoding on the API when LFN is enabled.
 *
 * 0: ANSI/OEM in current CP (TCHAR = char)
 * 1: Unicode in UTF-16 (TCHAR = WCHAR)
 * 2: Unicode in UTF-8 (TCHAR = char)
 * 3: Unicode in UTF-32 (TCHAR = DWORD)
 *
 * Also behavior of string I/O functions will be affected by this option.
 * When LFN is not enabled, this option has no effect.
 */


#define FF_LFN_BUF 255
#define FF_SFN_BUF 12
/**
 * \brief This set of options defines size of file name members in the FILINFO structure
 * which is used to read out directory items. These values should be sufficient for
 * the file names to read. The maximum possible length of the read file name depends
 * on character encoding. When LFN is not enabled, these options have no effect.
 */


#define FF_FS_RPATH 2
/**
 * \brief This option configures support for relative path.
 *
 * 0: Disable relative path and remove related functions.
 * 1: Enable relative path. f_chdir() and f_chdrive() are available.
 * 2: f_getcwd() function is available in addition to 1.
 */

/** \} end of Locale_Namespace_Configurations */

/**
 * \defgroup Drive/Volume Configurations
 * \brief Options for configuring drives and volumes.
 * \{
 */

#define FF_VOLUMES 5
/**
 * \brief Number of volumes (logical drives) to be used. (1-10)
 */


#if !defined(FF_STR_VOLUME_ID)
#define FF_STR_VOLUME_ID 0
#endif
#define FF_VOLUME_STRS "RAM","NAND","CF","SD","SD2","USB","USB2","USB3"
/**
 * \brief FF_STR_VOLUME_ID switches support for volume ID in arbitrary strings.
 * When FF_STR_VOLUME_ID is set to 1 or 2, arbitrary strings can be used as drive
 * number in the path name. FF_VOLUME_STRS defines the volume ID strings for each
 * logical drives. Number of items must not be less than FF_VOLUMES. Valid
 * characters for the volume ID strings are A-Z, a-z and 0-9, however, they are
 * compared in case-insensitive. If FF_STR_VOLUME_ID >= 1 and FF_VOLUME_STRS is
 * not defined, a user defined volume string table is needed as:
 *
 * const char* VolumeStr[FF_VOLUMES] = {"ram","flash","sd","usb",...
 */


#if !defined(FF_MULTI_PARTITION)
#define FF_MULTI_PARTITION 0
#endif
/**
 * \brief This option switches support for multiple volumes on the physical drive.
 * By default (0), each logical drive number is bound to the same physical drive
 * number and only an FAT volume found on the physical drive will be mounted.
 * When this function is enabled (1), each logical drive number can be bound to
 * arbitrary physical drive and partition listed in the VolToPart[]. Also f_fdisk()
 * function will be available.
 */


#define FF_MIN_SS 512
#define FF_MAX_SS 512
/**
 * \brief This set of options configures the range of sector size to be supported. (512,
 * 1024, 2048 or 4096) Always set both 512 for most systems, generic memory card and
 * harddisk, but a larger value may be required for on-board flash memory and some
 * type of optical media. When FF_MAX_SS is larger than FF_MIN_SS, FatFs is configured
 * for variable sector size mode and disk_ioctl() function needs to implement
 * GET_SECTOR_SIZE command.
 */


#if !defined(FF_LBA64)
#define FF_LBA64 0
#endif
/**
 * \brief This option switches support for 64-bit LBA. (0:Disable or 1:Enable)
 * To enable the 64-bit LBA, also exFAT needs to be enabled. (FF_FS_EXFAT == 1)
 */


#define FF_MIN_GPT 0x10000000
/**
 * \brief Minimum number of sectors to switch GPT as partitioning format in f_mkfs and
 * f_fdisk function. 0x100000000 max. This option has no effect when FF_LBA64 == 0.
 */


#if !defined(FF_USE_TRIM)
#define FF_USE_TRIM 0
#endif
/**
 * \brief This option switches support for ATA-TRIM. (0:Disable or 1:Enable)
 * To enable Trim function, also CTRL_TRIM command should be implemented to the
 * disk_ioctl() function.
 */

/** \} end of Drive_Volume_Configurations */


/**
 * \defgroup System Configurations
 * \brief Options for system-level features like tiny buffer, exFAT, RTC, and re-entrancy.
 * \{
 */

#if !defined(FF_FS_TINY)
#define FF_FS_TINY 0
#endif
/**
 * \brief This option switches tiny buffer configuration. (0:Normal or 1:Tiny)
 * At the tiny configuration, size of file object (FIL) is shrinked FF_MAX_SS bytes.
 * Instead of private sector buffer eliminated from the file object, common sector
 * buffer in the filesystem object (FATFS) is used for the file data transfer.
 */


#if !defined(FF_FS_EXFAT)
#define FF_FS_EXFAT 0
#endif
/**
 * \brief This option switches support for exFAT filesystem. (0:Disable or 1:Enable)
 * To enable exFAT, also LFN needs to be enabled. (FF_USE_LFN >= 1)
 * Note that enabling exFAT discards ANSI C (C89) compatibility.
 */


#if !defined(FF_FS_NORTC)
#define FF_FS_NORTC 1
#endif

#if !defined(FF_NORTC_MON)
#define FF_NORTC_MON 1
#endif

#define FF_NORTC_MDAY 1
#define FF_NORTC_YEAR 2022
/**
 * \brief The option FF_FS_NORTC switches timestamp feature. If the system does not have
 * an RTC or valid timestamp is not needed, set FF_FS_NORTC = 1 to disable the
 * timestamp feature. Every object modified by FatFs will have a fixed timestamp
 * defined by FF_NORTC_MON, FF_NORTC_MDAY and FF_NORTC_YEAR in local time.
 * To enable timestamp function (FF_FS_NORTC = 0), get_fattime() function need to be
 * added to the project to read current time form real-time clock. FF_NORTC_MON,
 * FF_NORTC_MDAY and FF_NORTC_YEAR have no effect.
 * These options have no effect in read-only configuration (FF_FS_READONLY = 1).
 */


#define FF_FS_NOFSINFO 0
/**
 * \brief If you need to know correct free space on the FAT32 volume, set bit 0 of this
 * option, and f_getfree() function at the first time after volume mount will force
 * a full FAT scan. Bit 1 controls the use of last allocated cluster number.
 *
 * bit0=0: Use free cluster count in the FSINFO if available.
 * bit0=1: Do not trust free cluster count in the FSINFO.
 * bit1=0: Use last allocated cluster number in the FSINFO if available.
 * bit1=1: Do not trust last allocated cluster number in the FSINFO.
 */


#define FF_FS_LOCK 0
/**
 * \brief The option FF_FS_LOCK switches file lock function to control duplicated file open
 * and illegal operation to open objects. This option must be 0 when FF_FS_READONLY
 * is 1.
 *
 * 0:   Disable file lock function. To avoid volume corruption, application program
 * should avoid illegal open, remove and rename to the open objects.
 * >0: Enable file lock function. The value defines how many files/sub-directories
 * can be opened simultaneously under file lock control. Note that the file
 * lock control is independent of re-entrancy.
 */


#if !defined(FF_FS_REENTRANT)
#define FF_FS_REENTRANT 0
#endif
#define FF_FS_TIMEOUT 1000
/**
 * \brief The option FF_FS_REENTRANT switches the re-entrancy (thread safe) of the FatFs
 * module itself. Note that regardless of this option, file access to different
 * volume is always re-entrant and volume control functions, f_mount(), f_mkfs()
 * and f_fdisk() function, are always not re-entrant. Only file/directory access
 * to the same volume is under control of this featuer.
 *
 * 0: Disable re-entrancy. FF_FS_TIMEOUT have no effect.
 * 1: Enable re-entrancy. Also user provided synchronization handlers,
 * ff_mutex_create(), ff_mutex_delete(), ff_mutex_take() and ff_mutex_give()
 * function, must be added to the project.
 *
 * The FF_FS_TIMEOUT defines timeout period in unit of O/S time tick.
 */

/* FreeRTOS include when FF_FS_REENTRANT is enabled */
#if FF_FS_REENTRANT
#include "semphr.h"
#define FF_SYNC_t SemaphoreHandle_t
#endif

/** \} end of System_Configurations */

/**
 * \defgroup Integer Types
 * \brief Definitions for various integer types used by FatFs.
 * \{
 */

/* Integer types used for FatFs API */

#if defined(_WIN32) /* Windows VC++ (for development only) */
#define FF_INTDEF 2
#include <windows.h>
typedef unsigned __int64 QWORD;
#include <float.h>
#define isnan(v) _isnan(v)
#define isinf(v) (!_finite(v))

#elif (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) || defined(__cplusplus) /* C99 or later */
#define FF_INTDEF 2
#include <stdint.h>
typedef unsigned int UINT;   /* int must be 16-bit or 32-bit */
typedef unsigned char BYTE;  /* char must be 8-bit */
typedef uint16_t WORD;       /* 16-bit unsigned integer */
typedef uint32_t DWORD;      /* 32-bit unsigned integer */
typedef uint64_t QWORD;      /* 64-bit unsigned integer */
typedef WORD WCHAR;          /* UTF-16 character type */

#else /* Earlier than C99 */
#define FF_INTDEF 1
typedef unsigned int UINT;   /* int must be 16-bit or 32-bit */
typedef unsigned char BYTE;  /* char must be 8-bit */
typedef unsigned short WORD; /* 16-bit unsigned integer */
typedef unsigned long DWORD; /* 32-bit unsigned integer */
typedef WORD WCHAR;          /* UTF-16 character type */
#endif

/** \} end of Integer_Types */

/**
 * \defgroup File Size and LBA Types
 * \brief Definitions for file size and LBA variables.
 * \{
 */

/* Type of file size and LBA variables */

#if FF_FS_EXFAT
#if FF_INTDEF != 2
#error exFAT feature wants C99 or later
#endif
typedef QWORD FSIZE_t; /* Type for file size */
#if FF_LBA64
typedef QWORD LBA_t; /* Type for LBA (Logical Block Addressing) in 64-bit */
#else
typedef DWORD LBA_t; /* Type for LBA (Logical Block Addressing) in 32-bit */
#endif
#else
#if FF_LBA64
#error exFAT needs to be enabled when enable 64-bit LBA
#endif
typedef DWORD FSIZE_t; /* Type for file size */
typedef DWORD LBA_t; /* Type for LBA (Logical Block Addressing) */
#endif

/** \} end of File_Size_LBA_Types */

/**
 * \defgroup Path Name String Type
 * \brief Definition for character type used in FatFs API for path names.
 * \{
 */

/* Type of path name strings on FatFs API (TCHAR) */

#if FF_USE_LFN && FF_LFN_UNICODE == 1 /* Unicode in UTF-16 encoding */
typedef WCHAR TCHAR; /* Character type for path names (UTF-16) */
#define _T(x) L ## x
#define _TEXT(x) L ## x

#elif FF_USE_LFN && FF_LFN_UNICODE == 2 /* Unicode in UTF-8 encoding */
typedef char TCHAR; /* Character type for path names (UTF-8) */
#define _T(x) u8 ## x
#define _TEXT(x) u8 ## x

#elif FF_USE_LFN && FF_LFN_UNICODE == 3 /* Unicode in UTF-32 encoding */
typedef DWORD TCHAR; /* Character type for path names (UTF-32) */
#define _T(x) U ## x
#define _TEXT(x) U ## x

#elif FF_USE_LFN && (FF_LFN_UNICODE < 0 || FF_LFN_UNICODE > 3)
#error Wrong FF_LFN_UNICODE setting

#else /* ANSI/OEM code in SBCS/DBCS */

typedef char TCHAR; /* Character type for path names (ANSI/OEM) */
#define _T(x) x
#define _TEXT(x) x
#endif

/** \} end of Path_Name_String_Type */


/**
 * \defgroup Disk Driver Types
 * \brief Typedefs for disk driver status and result codes.
 * \{
 */

/* Status of Disk Functions */
typedef BYTE    DSTATUS; /* Status of Disk Functions */

/* Results of Disk Functions */
typedef enum {
    RES_OK = 0,      /* 0: Successful */
    RES_ERROR,       /* 1: R/W Error */
    RES_WRPRT,       /* 2: Write Protected */
    RES_NOTRDY,      /* 3: Not Ready */
    RES_PARERR       /* 4: Invalid Parameter */
} DRESULT;           /* Results of Disk Functions */

/** \} end of Disk_Driver_Types */


/**
 * \defgroup Disk Driver Macros
 * \brief Macros for physical drive numbers and disk status bits.
 * \{
 */

// /* Disk Status Bits (DSTATUS) */
#define STA_NOINIT      0x01    /* Drive not initialized */
#define STA_NODISK      0x02    /* No medium in the drive */
#define STA_PROTECT     0x04    /* Write protected */
/** \} end of Disk_Driver_Macros */


/****************************************************i****************** 
*Structure Declarations 
*********************************************************************/

/**
 * \defgroup Volume Management Structures
 * \brief Structures related to volume and partition management.
 * \{
 */

/* Definitions of volume management */

#if FF_MULTI_PARTITION /* Multiple partition configuration */
/**
 * \brief Structure for defining a partition.
 */
typedef struct {
    BYTE pd;   /* Physical drive number */
    BYTE pt;   /* Partition: 0:Auto detect, 1-4:Forced partition) */
} PARTITION;
extern PARTITION VolToPart[]; /* Volume - Partition mapping table */
#endif

#if FF_STR_VOLUME_ID
#ifndef FF_VOLUME_STRS
extern const char* VolumeStr[FF_VOLUMES]; /* User defied volume ID */
#endif
#endif

/** \} end of Volume_Management_Structures */

/**
 * \defgroup Filesystem Object Structure (FATFS)
 * \brief Structure representing a filesystem object.
 * \{
 */

/**
 * \brief Filesystem object structure (FATFS).
 */
typedef struct {
    BYTE fs_type;       /* Filesystem type (0:not mounted) */
    BYTE pdrv;          /* Volume hosting physical drive */
    BYTE ldrv;          /* Logical drive number (used only when FF_FS_REENTRANT) */
    BYTE n_fats;        /* Number of FATs (1 or 2) */
    BYTE wflag;         /* win[] status (b0:dirty) */
    BYTE fsi_flag;      /* FSINFO status (b7:disabled, b0:dirty) */
    WORD id;            /* Volume mount ID */
    WORD n_rootdir;     /* Number of root directory entries (FAT12/16) */
    WORD csize;         /* Cluster size [sectors] */
#if FF_MAX_SS != FF_MIN_SS
    WORD ssize;         /* Sector size (512, 1024, 2048 or 4096) */
#endif
#if FF_USE_LFN
    WCHAR* lfnbuf;      /* LFN working buffer */
#endif
#if FF_FS_EXFAT
    BYTE* dirbuf;       /* Directory entry block scratchpad buffer for exFAT */
#endif
#if !FF_FS_READONLY
    DWORD last_clst;    /* Last allocated cluster */
    DWORD free_clst;    /* Number of free clusters */
#endif
#if FF_FS_RPATH
    DWORD cdir;         /* Current directory start cluster (0:root) */
#if FF_FS_EXFAT
    DWORD cdc_scl;      /* Containing directory start cluster (invalid when cdir is 0) */
    DWORD cdc_size;     /* b31-b8:Size of containing directory, b7-b0: Chain status */
    DWORD cdc_ofs;      /* Offset in the containing directory (invalid when cdir is 0) */
#endif
#endif
    DWORD n_fatent;     /* Number of FAT entries (number of clusters + 2) */
    DWORD fsize;        /* Number of sectors per FAT */
    LBA_t volbase;      /* Volume base sector */
    LBA_t fatbase;      /* FAT base sector */
    LBA_t dirbase;      /* Root directory base sector (FAT12/16) or cluster (FAT32/exFAT) */
    LBA_t database;     /* Data base sector */
#if FF_FS_EXFAT
    LBA_t bitbase;      /* Allocation bitmap base sector */
#endif
    LBA_t winsect;      /* Current sector appearing in the win[] */
    BYTE win[FF_MAX_SS]; /* Disk access window for Directory, FAT (and file data at tiny cfg) */
} FATFS;

/** \} end of Filesystem_Object_Structure */

/**
 * \defgroup  Object ID and Allocation Information (FFOBJID)
 * \brief Structure for object identification and allocation.
 * \{
 */

/**
 * \brief Object ID and allocation information (FFOBJID).
 */
typedef struct {
    FATFS* fs;      /* Pointer to the hosting volume of this object */
    WORD id;        /* Hosting volume's mount ID */
    BYTE attr;      /* Object attribute */
    BYTE stat;      /* Object chain status (b1-0: =0:not contiguous, =2:contiguous, =3:fragmented in this session, b2:sub-directory stretched) */
    DWORD sclust;   /* Object data start cluster (0:no cluster or root directory) */
    FSIZE_t objsize; /* Object size (valid when sclust != 0) */
#if FF_FS_EXFAT
    DWORD n_cont;   /* Size of first fragment - 1 (valid when stat == 3) */
    DWORD n_frag;   /* Size of last fragment needs to be written to FAT (valid when not zero) */
    DWORD c_scl;    /* Containing directory start cluster (valid when sclust != 0) */
    DWORD c_size;   /* b31-b8:Size of containing directory, b7-b0: Chain status (valid when c_scl != 0) */
    DWORD c_ofs;    /* Offset in the containing directory (valid when file object and sclust != 0) */
#endif
#if FF_FS_LOCK
    UINT lockid;    /* File lock ID origin from 1 (index of file semaphore table Files[]) */
#endif
} FFOBJID;

/** \}  end of Object_ID_Allocation_Information */

/**
 * \defgroup File_Object_Structure File Object Structure (FIL)
 * \brief Structure representing a file object.
 * \{
 */

/**
 * \brief File object structure (FIL).
 */
typedef struct {
    FFOBJID obj;        /* Object identifier (must be the 1st member to detect invalid object pointer) */
    BYTE flag;          /* File status flags */
    BYTE err;           /* Abort flag (error code) */
    FSIZE_t fptr;       /* File read/write pointer (Zeroed on file open) */
    DWORD clust;        /* Current cluster of fpter (invalid when fptr is 0) */
    LBA_t sect;         /* Sector number appearing in buf[] (0:invalid) */
#if !FF_FS_READONLY
    LBA_t dir_sect;     /* Sector number containing the directory entry (not used at exFAT) */
    BYTE* dir_ptr;      /* Pointer to the directory entry in the win[] (not used at exFAT) */
#endif
#if FF_USE_FASTSEEK
    DWORD* cltbl;       /* Pointer to the cluster link map table (nulled on open, set by application) */
#endif
#if !FF_FS_TINY
    BYTE buf[FF_MAX_SS]; /* File private data read/write window */
#endif
} FIL;

/** \} end of File_Object_Structure */

/**
 * \defgroup Directory_Object_Structure Directory Object Structure (DIR)
 * \brief Structure representing a directory object.
 * \{
 */

/**
 * \brief Directory object structure (DIR).
 */
typedef struct {
    FFOBJID obj;        /* Object identifier */
    DWORD dptr;         /* Current read/write offset */
    DWORD clust;        /* Current cluster */
    LBA_t sect;         /* Current sector (0:Read operation has terminated) */
    BYTE* dir;          /* Pointer to the directory item in the win[] */
    BYTE fn[12];        /* SFN (in/out) {body[8],ext[3],status[1]} */
#if FF_USE_LFN
    DWORD blk_ofs;      /* Offset of current entry block being processed (0xFFFFFFFF:Invalid) */
#endif
#if FF_USE_FIND
    const TCHAR* pat;   /* Pointer to the name matching pattern */
#endif
} DIR;

/** \} end of Directory_Object_Structure */

/**
 * \defgroup File_Information_Structure File Information Structure (FILINFO)
 * \brief Structure for file information.
 * \{
 */

/**
 * \brief File information structure (FILINFO).
 */
typedef struct {
    FSIZE_t fsize;      /* File size */
    WORD fdate;         /* Modified date */
    WORD ftime;         /* Modified time */
    BYTE fattrib;       /* File attribute */
#if FF_USE_LFN
    TCHAR altname[FF_SFN_BUF + 1]; /* Alternative file name */
    TCHAR fname[FF_LFN_BUF + 1];   /* Primary file name */
#else
    TCHAR fname[12 + 1]; /* File name */
#endif
} FILINFO;

/** \} end of File_Information_Structure */

/**
 * \defgroup Format_Parameter_Structure Format Parameter Structure (MKFS_PARM)
 * \brief Structure for format parameters used by f_mkfs.
 * \{
 */

/**
 * \brief Format parameter structure (MKFS_PARM).
 */
typedef struct {
    BYTE fmt;       /* Format option (FM_FAT, FM_FAT32, FM_EXFAT and FM_SFD) */
    BYTE n_fat;     /* Number of FATs */
    UINT align;     /* Data area alignment (sector) */
    UINT n_root;    /* Number of root directory entries */
    DWORD au_size;  /* Cluster size (byte) */
} MKFS_PARM;

/** \}  end of Format_Parameter_Structure */

/**
 * \defgroup File Function Return Code (FRESULT)
 * \brief Enum for return codes of file functions.
 * \{
 */

/**
 * \brief File function return code (FRESULT).
 */
typedef enum {
    FR_OK = 0,             /* (0) Succeeded */
    FR_DISK_ERR,           /* (1) A hard error occurred in the low level disk I/O layer */
    FR_INT_ERR,            /* (2) Assertion failed */
    FR_NOT_READY,          /* (3) The physical drive cannot work */
    FR_NO_FILE,            /* (4) Could not find the file */
    FR_NO_PATH,            /* (5) Could not find the path */
    FR_INVALID_NAME,       /* (6) The path name format is invalid */
    FR_DENIED,             /* (7) Access denied due to prohibited access or directory full */
    FR_EXIST,              /* (8) Access denied due to prohibited access */
    FR_INVALID_OBJECT,     /* (9) The file/directory object is invalid */
    FR_WRITE_PROTECTED,    /* (10) The physical drive is write protected */
    FR_INVALID_DRIVE,      /* (11) The logical drive number is invalid */
    FR_NOT_ENABLED,        /* (12) The volume has no work area */
    FR_NO_FILESYSTEM,      /* (13) There is no valid FAT volume */
    FR_MKFS_ABORTED,       /* (14) The f_mkfs() aborted due to any problem */
    FR_TIMEOUT,            /* (15) Could not get a grant to access the volume within defined period */
    FR_LOCKED,             /* (16) The operation is rejected according to the file sharing policy */
    FR_NOT_ENOUGH_CORE,    /* (17) LFN working buffer could not be allocated */
    FR_TOO_MANY_OPEN_FILES,/* (18) Number of open files > FF_FS_LOCK */
    FR_INVALID_PARAMETER   /* (19) Given parameter is invalid */
} FRESULT;

/** \} end of File_Function_Return_Code */


/******************************************************************************
* Function Declarations
******************************************************************************/

/**
 * \defgroup File_System_API File System API
 * \brief Functions for file and directory operations.
 * \{
 */

FRESULT f_open (FIL* fp, const TCHAR* path, BYTE mode);                 /* Open or create a file */
FRESULT f_close (FIL* fp);                                              /* Close an open file object */
FRESULT f_read (FIL* fp, void* buff, UINT btr, UINT* br);               /* Read data from the file */
FRESULT f_write (FIL* fp, const void* buff, UINT btw, UINT* bw);        /* Write data to the file */
FRESULT f_lseek (FIL* fp, FSIZE_t ofs);                                 /* Move file pointer of the file object */
FRESULT f_truncate (FIL* fp);                                           /* Truncate the file */
FRESULT f_sync (FIL* fp);                                               /* Flush cached data of the writing file */
FRESULT f_opendir (DIR* dp, const TCHAR* path);                         /* Open a directory */
FRESULT f_closedir (DIR* dp);                                           /* Close an open directory */
FRESULT f_readdir (DIR* dp, FILINFO* fno);                              /* Read a directory item */
FRESULT f_findfirst (DIR* dp, FILINFO* fno, const TCHAR* path, const TCHAR* pattern); /* Find first file */
FRESULT f_findnext (DIR* dp, FILINFO* fno);                             /* Find next file */
FRESULT f_mkdir (const TCHAR* path);                                    /* Create a sub directory */
FRESULT f_unlink (const TCHAR* path);                                   /* Delete an existing file or directory */
FRESULT f_rename (const TCHAR* path_old, const TCHAR* path_new);        /* Rename/Move a file or directory */
FRESULT f_stat (const TCHAR* path, FILINFO* fno);                       /* Get file status */
FRESULT f_chmod (const TCHAR* path, BYTE attr, BYTE mask);              /* Change attribute of a file/dir */
FRESULT f_utime (const TCHAR* path, const FILINFO* fno);                /* Change timestamp of a file/dir */
FRESULT f_chdir (const TCHAR* path);                                    /* Change current directory */
FRESULT f_chdrive (const TCHAR* path);                                  /* Change current drive */
FRESULT f_getcwd (TCHAR* buff, UINT len);                               /* Get current directory */
FRESULT f_getfree (const TCHAR* path, DWORD* nclst, FATFS** fatfs);     /* Get number of free clusters on the drive */
FRESULT f_getlabel (const TCHAR* path, TCHAR* label, DWORD* vsn);       /* Get volume label */
FRESULT f_setlabel (const TCHAR* label);                                /* Set volume label */
FRESULT f_forward (FIL* fp, UINT(*func)(const BYTE*,UINT), UINT btf, UINT* bf); /* Forward data to the stream */
FRESULT f_expand (FIL* fp, FSIZE_t fsz, BYTE opt);                      /* Allocate a contiguous block to the file */
FRESULT f_mount (FATFS* fs, const TCHAR* path, BYTE opt);               /* Mount/Unmount a logical drive */
FRESULT f_mkfs (const TCHAR* path, const MKFS_PARM* opt, void* work, UINT len); /* Create a FAT volume */
FRESULT f_fdisk (BYTE pdrv, const LBA_t ptbl[], void* work);            /* Divide a physical drive into some partitions */
FRESULT f_setcp (WORD cp);                                              /* Set current code page */
int f_putc (TCHAR c, FIL* fp);                                          /* Put a character to the file */
int f_puts (const TCHAR* str, FIL* cp);                                 /* Put a string to the file */
int f_printf (FIL* fp, const TCHAR* str, ...);                          /* Put a formatted string to the file */
TCHAR* f_gets (TCHAR* buff, int len, FIL* fp);                          /* Get a string from the file */

/** \} end of File_System_API */

/**
 * \defgroup Macro_API_Functions Macro API Functions
 * \brief File system API functions implemented as macros.
 * \{
 */

#define f_eof(fp) ((int)((fp)->fptr == (fp)->obj.objsize)) /* Check if end of file is reached */
#define f_error(fp) ((fp)->err)                             /* Get the last error code */
#define f_tell(fp) ((fp)->fptr)                             /* Get the current file read/write pointer */
#define f_size(fp) ((fp)->obj.objsize)                      /* Get the file size */
#define f_rewind(fp) f_lseek((fp), 0)                       /* Rewind file pointer to the beginning */
#define f_rewinddir(dp) f_readdir((dp), 0)                  /* Rewind directory read pointer to the beginning */
#define f_rmdir(path) f_unlink(path)                        /* Remove a directory (macro for f_unlink) */
#define f_unmount(path) f_mount(0, path, 0)                 /* Unmount a logical drive (macro for f_mount) */

/** \} end of Macro_API_Functions */

/*--------------------------------------------------------------*
* Additional Functions                                         *
*--------------------------------------------------------------*/

/**
 * \defgroup Additional_Functions
 * \brief User-provided and support functions.
 * \{
 */

/* RTC function (provided by user) */
#if !FF_FS_READONLY && !FF_FS_NORTC
DWORD get_fattime (void); /* Get current time from RTC */
#endif


/* LFN support functions */

#if FF_USE_LFN >= 1
WCHAR ff_oem2uni (WCHAR oem, WORD cp);  /* OEM code to Unicode conversion */
WCHAR ff_uni2oem (DWORD uni, WORD cp);  /* Unicode to OEM code conversion */
DWORD ff_wtoupper (DWORD uni);          /* Unicode upper-case conversion */
#endif


/* O/S dependent functions */

#if FF_USE_LFN == 3     /* Dynamic memory allocation */
void* ff_memalloc (UINT msize);    /* Allocate memory block */
void ff_memfree (void* mblock);    /* Free memory block */
#endif
#if FF_FS_REENTRANT /* Sync functions */
int ff_mutex_create (int vol);      /* Create a sync object */
void ff_mutex_delete (int vol);     /* Delete a sync object */
int ff_mutex_take (int vol);        /* Lock sync object */
void ff_mutex_give (int vol);       /* Unlock sync object */
#endif

/** \} end of Additional_Functions */

/*--------------------------------------------------------------*/
/* Flags and Offset Address                                     */
/*--------------------------------------------------------------*/

/**
 * \defgroup Flags and Offset Address
 * \brief Definitions for file access modes, format options, and file attributes.
 * \{
 */

/* File access mode and open method flags (3rd argument of f_open) */
#define FA_READ         0x01 /* Open for reading */
#define FA_WRITE        0x02 /* Open for writing */
#define FA_OPEN_EXISTING 0x00 /* Open an existing file */
#define FA_CREATE_NEW   0x04 /* Create a new file, fails if exists */
#define FA_CREATE_ALWAYS 0x08 /* Create a new file, overwrites if exists */
#define FA_OPEN_ALWAYS  0x10 /* Open existing file, creates if not exists */
#define FA_OPEN_APPEND  0x30 /* Open existing file, append mode */

/* Fast seek controls (2nd argument of f_lseek) */
#define CREATE_LINKMAP  ((FSIZE_t)0 - 1) /* Control value to create a cluster link map for fast seek */

/* Format options (2nd argument of f_mkfs) */
#define FM_FAT      0x01 /* Format as FAT12/FAT16 */
#define FM_FAT32    0x02 /* Format as FAT32 */
#define FM_EXFAT    0x04 /* Format as exFAT */
#define FM_ANY      0x07 /* Auto-detect FAT type */
#define FM_SFD      0x08 /* Create single partition without MBR */

/* Filesystem type (FATFS.fs_type) */
#define FS_FAT12    1 /* FAT12 filesystem type */
#define FS_FAT16    2 /* FAT16 filesystem type */
#define FS_FAT32    3 /* FAT32 filesystem type */
#define FS_EXFAT    4 /* exFAT filesystem type */

/* File attribute bits for directory entry (FILINFO.fattrib) */
#define AM_RDO  0x01    /*Read only */
#define AM_HID  0x02    /*Hidden */
#define AM_SYS  0x04    /*System */
#define AM_DIR  0x10    /*Directory */
#define AM_ARC  0x20    /*Archive */

/** \} end of Flags_Offset_Address */

#endif /* _FATFS_H_ */