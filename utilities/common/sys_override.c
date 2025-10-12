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

/*
 * Copyright (c) 2017-2018 Arm Limited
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
 *  @brief  Override functions to semihosting / non semihosting support
 *
 *	see explanation here
 *	https://developer.arm.com/documentation/101754/0620/armlink-Reference/Accessing-and-Managing-Symbols-with-armlink/Use-of--Super---and--Sub---to-patch-symbol-definitions
 *
 *
 */

#if REMOVE_SEMIHOSTING_USAGE

#if defined(__ARMCC_VERSION)
#include <rt_sys.h>
#include <rt_misc.h>


FILEHANDLE $Sub$$_sys_open(const char *name, int openmode){
    return 1;
}

int $Sub$$_sys_close(FILEHANDLE fh){
    return 0;
}

int $Sub$$_sys_write(FILEHANDLE fh, const unsigned char *buf, unsigned len, int mode){
    return 0;
}

int $Sub$$_sys_read(FILEHANDLE fh, unsigned char *buf, unsigned len, int mode){
    return -1;
}

void $Sub$$_ttywrch(int ch){
}

int $Sub$$_sys_seek(FILEHANDLE fh, long pos){
    return -1;
}

void $Sub$$_sys_exit(int return_code) {
    while (1)
        ;
}
#else
#include <sys/stat.h>
int _close(int file) { return -1; }
int _fstat(int file, struct stat *st) { st->st_mode = S_IFCHR;return 0; }
int _isatty(int file) { return 1; }
int _lseek(int file, int ptr, int dir) { return 0; }
int _read(int file, char *ptr, int len) { return 0; }
int _write(int file, char *ptr, int len) { return 0; }
int _getpid() { return  1; }
int _kill(int pid, int sig) { return 0; }
#endif // __ARMCC_VERSION
#endif // #if REMOVE_SEMIHOSTING_USAGE