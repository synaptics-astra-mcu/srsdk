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
 * @brief Usage of shell
 *
 * 		  init_shell();
 *
 * 		  register your commands within the shell
 * 		  register_shell_cmd("my_new_func", my_new_func_ptr, "description of cmd\n");
 *
 * 		  loop on input and execute command parsed
 *
 * 		  while(1)
 * 		  	do_shell();
 *
 */

#ifndef __SHELL_H
#define __SHELL_H

#include <stdint.h>
#include <stdarg.h>
#include "shell_io.h"

#define PROMPT					"sr100# "
#define MAX_CMDLINE				40
#define MAX_SHELL_CMDS			30
#define MAX_CMD_ARGS			10
#define MAX_SHELL_IOS			4

typedef int(*t_shell_fn)(int argc, char *argv[]);

struct shell_cmd {
	char 		*name;
	t_shell_fn 	fn;
	char 		*desc;
};

int  register_shell_cmd(char *name, t_shell_fn fn, char *desc);
void do_shell(void);
void init_shell(void);

void shell_puts(char *s);
void shell_putc(char c);
int shell_vprintf(const char *format, va_list ap);
void shell_printf(const char *fmt, ...);
uint8_t shell_kbhit(void);
uint8_t shell_getc(void);
int shell_register_io(struct shell_io *p);
void shell_set_io(int i);
struct shell_io *shell_get_io(int i);
void exec_cmd(int argc, char *argv[]);
int shell_get_cmdline(uint8_t *buffer);
int shell_get_argv_offset(int arg);

#endif
