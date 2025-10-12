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

/*******************************************************************************
*                               Include files
*******************************************************************************/

#include "fatfs_sample_app.h"

/*******************************************************************************
*                              Macro definitions
*******************************************************************************/

#define DEFAULT_STACK_DEPTH	                 (8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TASK_PRIORITY             (tskIDLE_PRIORITY + 1)
#define FATFS_PROFILE_START(fatfsProfilingVar)  TickType_t fatfsProfilingVar = xTaskGetTickCount()
#define FATFS_PROFILE_END(fatfsProfilingVar, api) \
    do { \
        TickType_t __end = xTaskGetTickCount(); \
        LOG_INFO(LOG_MOD_SDIO, "Time for %s = %lu msec\n", api, (__end - fatfsProfilingVar)); \
    } while(0)

/* Set to 1 to erase the filesystem before initialization.*/
#define CLEAR_SD_FS_ON_START 0

/*******************************************************************************
*                              Variable Definitions
*******************************************************************************/

StackType_t  fatfs_sample_app_stack[DEFAULT_STACK_DEPTH];
StaticTask_t fatfs_sample_app_taskdef;

StackType_t  fatfs_sample_app_stack_create_app[DEFAULT_STACK_DEPTH];
StaticTask_t fatfs_sample_app_taskdef_create_app;

FATFS fs;
MKFS_PARM opt = {0};
FIL file_main, file_sub;
FRESULT res;
UINT bw, br;
char buffer[64];
BYTE workBuffer[FF_MAX_SS];  


/* Paths */
const char *mainDir        = "MYDIR";
const char *mainFile       = "MYDIR/MAIN.TXT";
const char *subDir         = "MYDIR/MYSUBDIR";
const char *subFile        = "MYDIR/MYSUBDIR/SUBFILE.TXT";
const char *renamedDir     = "MYDIR/CHILDIR";
const char *renamedSubFile = "MYDIR/CHILDIR/SUBFILE.TXT";

/*******************************************************************************
*                              Function definitions
*******************************************************************************/

void list_files(const char *path)
{
    DIR dir;
    FILINFO fno;

    /* Open the directory*/
    res = f_opendir(&dir, path);      /*e.g., path = "/"*/
    if (res == FR_OK) {
        while (1) {
            res = f_readdir(&dir, &fno);                   /*Read a directory item*/
            if (res != FR_OK || fno.fname[0] == 0) {
                break;  /*Break on error or end of dir*/
            }
            if (fno.fattrib & AM_DIR) {
                LOG_INFO(LOG_MOD_SDIO,"[DIR]  %s\n", fno.fname);
            } else {
                LOG_INFO(LOG_MOD_SDIO,"[FILE] %s (%lu bytes)\n", fno.fname, fno.fsize);
            }
        }
        f_closedir(&dir);
    } else {
        LOG_INFO(LOG_MOD_SDIO,"Failed to open directory: %d\n", res);
    }
}

FRESULT clear_directory_recursively(const char* path)
{
    FRESULT res;
    DIR dir;
    FILINFO fno;
    int modified;
    char item_path[256];

#if FF_USE_LFN
    static char lfn[FF_MAX_LFN + 1];
    fno.lfname = lfn;
    fno.lfsize = sizeof(lfn);
#endif

    do {
        modified = 0;
        res = f_opendir(&dir, path);
        if (res != FR_OK) {
            return res;
        }

        while (1) {
            res = f_readdir(&dir, &fno);
            if (res != FR_OK || fno.fname[0] == 0) {
                break; /*End of directory or error*/
            }

#if FF_USE_LFN
            const char* fn = *fno.lfname ? fno.lfname : fno.fname;
#else
            const char* fn = fno.fname;
#endif

            if (strcmp(fn, ".") == 0 || strcmp(fn, "..") == 0) {
                continue; /* Skip special directories*/
            }

            int len = snprintf(item_path, sizeof(item_path), "%s/%s", path, fn);

            /* Check if the path was truncated (i.e., too long for the buffer).*/
            if (len < 0 || len >= sizeof(item_path)) {
                res = FR_INVALID_NAME; /* Or another suitable error code*/
                break;
            }

            if (fno.fattrib & AM_DIR) {
                res = clear_directory_recursively(item_path); /* Recurse for directory*/
            } else {
                res = f_unlink(item_path); /*Delete file*/
            }

            if (res != FR_OK) {
                break; /* Exit on any error*/
            }

            /* A file/dir was deleted, so the directory content has changed.*/
            modified = 1;
            /* We must break and re-scan the directory from the start, as the
            directory stream can become invalid after a deletion.*/
            break;
        }

        f_closedir(&dir);

        if (res != FR_OK) {
            break; /* Exit the do-while loop if an error occurred*/
        }

    /* Continue looping as long as we are successfully deleting items.*/
    } while (modified);

    /* If we finished without errors, delete the now-empty parent directory.*/
    if (res == FR_OK) {
        res = f_unlink(path);
    }

    return res;
}

void fatfs_sample_app_main()
{
#if CLEAR_SD_FS_ON_START
    /* Clean up directories and files from previous runs */
    LOG_INFO(LOG_MOD_SDIO, "Performing cleanup of previous run...\n");
    res = clear_directory_recursively(mainDir);
    if (res == FR_OK) {
        LOG_INFO(LOG_MOD_SDIO, "Cleanup successful.\n");
    } else if (res == FR_NO_PATH || res == FR_NO_FILE) {
        LOG_INFO(LOG_MOD_SDIO, "No previous directories to clean up.\n");
    } else {
        LOG_ERROR(LOG_MOD_SDIO, "Cleanup failed with error code: %d\n", res);
    }
    LOG_INFO(LOG_MOD_SDIO, "Listing root directory after cleanup:\n");
    list_files("/");
#endif

    /*Create dir*/
    FATFS_PROFILE_START(makeDir);
    res = f_mkdir(mainDir);
    FATFS_PROFILE_END(makeDir, "mkdir");
    if (res != FR_OK && res != FR_EXIST) {
        LOG_INFO(LOG_MOD_SDIO,"Failed to create directory: %s\n", mainDir);
    } else {
        LOG_INFO(LOG_MOD_SDIO,"Created directory: %s\n", mainDir);
    }

    res = f_mkdir(subDir);
    if (res != FR_OK && res != FR_EXIST) {
        LOG_INFO(LOG_MOD_SDIO,"Failed to create directory: %s\n", subDir);
    } else {
        LOG_INFO(LOG_MOD_SDIO,"Created directory: %s\n", subDir);
    }

    /*Open main file*/
    FATFS_PROFILE_START(fileOpen);
    res = f_open(&file_main, mainFile, FA_WRITE | FA_CREATE_ALWAYS);
    FATFS_PROFILE_END(fileOpen, "f_open");
    if (res != FR_OK) {
        LOG_ERROR(LOG_MOD_SDIO, "Main file open failed: %d\n", res);
    } else {
        LOG_INFO(LOG_MOD_SDIO,"Main file opened!\n");
    }

    /*Write to main file*/
    FATFS_PROFILE_START(fileWrite);
    res = f_write(&file_main, "Hello from MAIN dir!\n", 22, &bw);
    FATFS_PROFILE_END(fileWrite, "f_write");
    if (res == FR_OK) {
        f_sync(&file_main);
        LOG_INFO(LOG_MOD_SDIO, "Main file written. Bytes: %d\n", bw);
    } else {
        LOG_ERROR(LOG_MOD_SDIO,"Main file not written!\n");
    }
    f_close(&file_main);

    /*Open file in mysubdir*/
    res = f_open(&file_sub, subFile, FA_WRITE | FA_CREATE_ALWAYS);
    if (res != FR_OK) {
        LOG_ERROR(LOG_MOD_SDIO, "Subdir file open failed: %d\n", res);
    } else {
        LOG_INFO(LOG_MOD_SDIO,"Subdir file open completed! \n");
    }

    /*Write to file in mysubdir*/
    res = f_write(&file_sub, "Hello from SUBDIR file!\n", 25, &bw);
    if (res == FR_OK) {
        f_sync(&file_sub);
        LOG_INFO(LOG_MOD_SDIO, "Subdir file written. Bytes: %d\n", bw);
    } else {
        LOG_ERROR(LOG_MOD_SDIO,"Subdir file write failed! \n");
    }
    f_close(&file_sub);

    /* Rename the subdirectory */
    LOG_INFO(LOG_MOD_SDIO, "Renaming directory %s to %s\n", subDir, renamedDir);
    res = f_rename(subDir, renamedDir);
    if (res == FR_OK) {
        LOG_INFO(LOG_MOD_SDIO, "Directory rename successful.\n");
    } else if (res == FR_EXIST) {
        LOG_ERROR(LOG_MOD_SDIO, "Rename failed: Destination directory already exists.\n");
    } else {
        LOG_ERROR(LOG_MOD_SDIO, "Directory rename failed with error code: %d\n", res);
    }

    /*Read main file*/
    res = f_open(&file_main, mainFile, FA_READ);
    if (res == FR_OK) {
        res = f_read(&file_main, buffer, sizeof(buffer) - 1, &br);
        buffer[br] = '\0';
        LOG_INFO(LOG_MOD_SDIO, "Main file read: %s\n", buffer);
        f_close(&file_main);
    }

    /*Read file in renamed mysubdir*/
    res = f_open(&file_sub, renamedSubFile, FA_READ);
    if (res == FR_OK) {
        FATFS_PROFILE_START(fileRead);
        res = f_read(&file_sub, buffer, sizeof(buffer) - 1, &br);
        FATFS_PROFILE_END(fileRead, "f_read");
        buffer[br] = '\0';
        LOG_INFO(LOG_MOD_SDIO, "Subdir file read from renamed directory: %s\n", buffer);
        f_close(&file_sub);
    }

    LOG_INFO(LOG_MOD_SDIO,"List of files in mydir:\n");
    list_files(mainDir);

    f_mount(NULL, "", 0);  /* Unmount the default drive */
    LOG_INFO(LOG_MOD_SDIO,"Unmount complete!\n\n");

    LOG_INFO(LOG_MOD_SDIO,"FATFS Sample App Completed!\n");

    while(1);
}

void fatfs_sample_app_create()
{
    uint32_t rc;
    rc = sdio_init(SDIO0);
    if (rc != SDIO_OK) {
        LOG_ERROR(LOG_MOD_SDIO,"Sdio init failed!\n");
    }

    /*Mount*/
    FATFS_PROFILE_START(fileMount);
    res = f_mount(&fs, "", 1);
    FATFS_PROFILE_END(fileMount, "f_mount");
    if (res == FR_NO_FILESYSTEM) {
        LOG_INFO(LOG_MOD_SDIO,"No file system detected, formatting now...\n");

        /*Step 2: Configure format options*/
        opt.fmt     = FM_FAT32 | FM_SFD;  /*Use FAT32*/
        opt.n_fat   = 1;                  /*Number of FATs (1 or 2)*/
        opt.align   = 0;                  /*Default alignment*/
        opt.n_root  = 0;                  /*Root entries (not used for FAT32)*/
        opt.au_size = 0;                  /*Automatic allocation unit size*/

        /*Step 3: Format the SD card*/
        res = f_mkfs("", &opt, workBuffer, sizeof(workBuffer));
        if (res != FR_OK) {
            LOG_INFO(LOG_MOD_SDIO,"Formatting failed! Error code: %d\n", res);
        }
        LOG_INFO(LOG_MOD_SDIO,"Formatting successful!\n");

        /*Step 4: Try mounting again after formatting*/
        res = f_mount(&fs, "0:", 1);
        if (res != FR_OK) {
            LOG_INFO(LOG_MOD_SDIO,"Mounting failed after formatting! Error code: %d\n", res);
        }
    } else if (res == FR_OK) {
        LOG_INFO(LOG_MOD_SDIO,"File system already exists, mounted successfully!\n");
        LOG_INFO(LOG_MOD_SDIO,"Mounting successful after formatting!\n");
    } else {
        LOG_INFO(LOG_MOD_SDIO,"Unexpected error during mounting! Error code: %d\n", res);
    }
}

void task_create()
{
    fatfs_sample_app_create();
    fatfs_sample_app_main();
}

void fatfs_sample_app_start()
{
    xTaskCreateStatic((void*)task_create,
                            "Fatfs sample app create task",
                            DEFAULT_STACK_DEPTH,                 /*Stack depth (in words)*/
                            NULL,                                /*Task parameter*/
                            UC_MANAGER_TASK_PRIORITY,            /*Task priority*/
                            fatfs_sample_app_stack_create_app,   /*Stack buffer*/
                            &fatfs_sample_app_taskdef_create_app /*Task control block (TCB)*/
                    );
}
