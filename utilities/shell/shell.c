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


#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <shell.h>
#include "io_host.h"

#define HOST
#define CMD_HISTORY_DEPTH		8

#ifdef HOST
static struct shell_io *io = &host_io;
#else
static struct shell_io *io = &uart_io;
#endif

struct cmd_history_node {
	char cmd[MAX_CMDLINE];
};

static struct cmd_history_node history[CMD_HISTORY_DEPTH];
static uint32_t history_in;
static uint32_t history_out;
static uint32_t history_out_old;
static uint32_t escape_sequence_active;
static struct shell_cmd cmds[MAX_SHELL_CMDS];
static char cmdline[MAX_CMDLINE];
static char *argv[MAX_CMD_ARGS];
static int argc;
static int pos;

static int show_cmd(int argc, char *argv[]);
static int history_cmd(int argc, char *argv[]);
static int quit_cmd(int argc, char *argv[]);


static int show_cmd(int argc, char *argv[])
{
	int i;

	shell_printf("known commands:\n\r---------------\n\r");
	for (i = 0; i < MAX_SHELL_CMDS; i++) {
		if (cmds[i].fn != (t_shell_fn)0)
			shell_printf("  %s:\t%s\n\r", cmds[i].name, cmds[i].desc);
	}

	return 0;
}

static int history_cmd(int argc, char *argv[])
{
	int i;

	for (i = 0; i < CMD_HISTORY_DEPTH; i++) {
		if (strlen(history[i].cmd) != 0)
			shell_printf("%4.4u %s\n", i, history[i].cmd);
	}

	return 0;
}

static int quit_cmd(int argc, char *argv[])
{
	exit(0);
}


void shell_puts(char *s)
{
	if (io != (struct shell_io *)0)
		io->put_s(s);
}

void shell_putc(char c)
{
	if (io != (struct shell_io *)0)
		io->put_c(c);
}

int shell_vprintf(const char *format, va_list ap)
{
	int ret;
	char buffer[150];

	ret = vsnprintf(buffer, 150, format, ap);
	shell_puts(buffer);
	return ret;
}

void shell_printf(const char *fmt, ...)
{
	va_list ap;

	va_start(ap, fmt);
	shell_vprintf(fmt, ap);
	va_end(ap);
}

uint8_t shell_kbhit(void)
{
	uint8_t byte = 0;
	if (io != (struct shell_io *)0)
		byte = io->get_key();
	return byte;
}

uint8_t shell_getc(void)
{
	uint8_t byte;
	do {
		byte = shell_kbhit();
	} while (byte == 0);
	return byte;
}

int shell_get_argv_offset(int arg)
{
	return argv[arg] - &cmdline[0];
}

static uint8_t raw_getc(void)
{
	uint8_t byte;

	byte = shell_kbhit();
	if (byte == 0x0d)
		byte = 0x0a;

	return byte;
}

void shell_welcome(void)
{
	shell_printf("\n\r-------------------------------------");
	shell_printf("\n\r           saber test shell\n\r");
	shell_printf("\n\r -> enter: show for list of commands");
	shell_printf("\n\r-------------------------------------\n\r");
	shell_puts(PROMPT);
}

void init_shell(void)
{
	pos = 0;
	memset(cmdline, 0, MAX_CMDLINE);
	memset(cmds,
	       0,
	       sizeof(struct shell_cmd *) * MAX_SHELL_CMDS);

	shell_welcome();

	/* register buildins */
	register_shell_cmd("show", show_cmd, "\tshow available commands");
	register_shell_cmd("help", show_cmd, "\tshow available commands");
	register_shell_cmd("history", history_cmd, "shows history");
	register_shell_cmd("quit", quit_cmd, "\tquit executable");
}

int register_shell_cmd(char *name, t_shell_fn fn, char *desc)
{
	int i;
	int ret = -1;

	for (i = 0; i < MAX_SHELL_CMDS; i++) {
		if (cmds[i].fn == (t_shell_fn)0) {
			cmds[i].name = name;
			cmds[i].fn = fn;
			cmds[i].desc = desc;
			ret = 0;
			break;
		}
	}
	return ret;
}

static void newline(void)
{
	shell_putc('\n');
	shell_putc('\r');
	shell_puts(PROMPT);
	pos = 0;
}

static void clearline(uint32_t pos)
{
	int i;
	shell_putc('\r');
	for (i = 0; i < sizeof(PROMPT) + pos; i++)
		shell_putc(' ');
}

static void prepare_args(void)
{
	char *s = &cmdline[0];

	memset(argv, 0, sizeof(argv));
	argc = 0;
	while (*s != '\0') {
		/* skip spaces */
		while (*s != '\0' && *s == ' ')
			s++;
		if (argc == MAX_CMD_ARGS)
			break;
		argv[argc++] = s;
		/* find end of argument */
		while (*s != '\0' && *s != ' ')
			s++;
		/* terminate string */
		if (*s != '\0')
			*s++ = '\0';
	}
}

void exec_cmd(int argc, char *argv[])
{
	int i, ret = 0;

	shell_putc('\n');
	shell_putc('\r');

	for (i = 0; i < MAX_SHELL_CMDS; i++) {
		if (cmds[i].fn != (t_shell_fn)0) {
			if (strcmp(cmds[i].name,
				(const char *)argv[0]) == 0) {
				ret = cmds[i].fn(argc, argv);
				break;
			}
		}
	}
	if (i == MAX_SHELL_CMDS) {
		shell_printf("unknown command: \"%s\"\n", cmdline);
	}
	if (ret < 0) {
		shell_printf("not enough or invalid arguments\n");
	}
}

static void add_to_history(char *cmd)
{
	struct cmd_history_node *node;

	history_in = (history_in + 1) % CMD_HISTORY_DEPTH;
	history_out = history_in;
	history_out_old = history_out;
	node = &history[history_in];

	strncpy(node->cmd, cmd, MAX_CMDLINE);

	if (strlen(cmd) >= MAX_CMDLINE)
		node->cmd[MAX_CMDLINE - 1] = '\0';
}

static void display_history_node(void)
{
	if (strlen(history[history_out].cmd) != 0) {
		memset(cmdline, 0, MAX_CMDLINE);
		strcpy(cmdline, history[history_out].cmd);
		clearline(MAX_CMDLINE);
		shell_putc('\r');
		shell_puts(PROMPT);
		shell_puts(cmdline);
		pos = strlen(cmdline);
	}
}

void do_shell(void)
{
	uint32_t i;
	uint8_t c;

	c = raw_getc();

	if (c == 0)
		return;

	if (c == 0x1b) {
		if (escape_sequence_active == 0) {
			escape_sequence_active = 1;
			return;
		} else {
			escape_sequence_active = 0;
		}
	}

	if (escape_sequence_active != 0) {
		if (escape_sequence_active == 1) {
			if (c != '[') {
				escape_sequence_active = 0;
			} else {
				escape_sequence_active = 2;
				return;
			}
		} else {
			switch(c) {
			case 'A':
				/* up arrow */
				display_history_node();
				history_out_old = history_out;
				history_out = (history_out_old - 1) % CMD_HISTORY_DEPTH;
				break;
			case 'B':
				/* down arrow */
				history_out_old = history_out;
				history_out = (history_out_old + 1) % CMD_HISTORY_DEPTH;
				display_history_node();
				break;
			default:
				/* will not be handled */
				break;
			}
			escape_sequence_active = 0;
			return;
		}
	}

	switch (c) {
	case '\n':
		if (strlen(cmdline) != 0) {
			add_to_history(cmdline);
			prepare_args();
			exec_cmd(argc, argv);
		}
		newline();
		memset(cmdline, 0, MAX_CMDLINE);
		break;
	case 3:		/* ctrl-c */
		newline();
		memset(cmdline, 0, MAX_CMDLINE);
		break;
	case 8:		/* backspace */
	case 127:	/* backspace on Linux */
		if (pos != 0) {
			clearline(pos);
			cmdline[--pos] = 0;
		}
		shell_putc('\r');
		shell_puts(PROMPT);
		shell_puts(cmdline);
		break;
	case 9:
		for (i = 0; i < MAX_SHELL_CMDS; i++) {
			if (cmds[i].fn == (t_shell_fn)0)
				break;
			else {
				if (strncmp(cmds[i].name, cmdline, strlen(cmdline)) == 0) {
					strcpy(cmdline, cmds[i].name);
					shell_putc('\r');
					shell_puts(PROMPT);
					shell_puts(cmdline);
					pos = strlen(cmdline);
				}
			}
		}
		break;
	default:
		/* check for printable character */
		if (c >= 32 && c < 127) {
			if (pos != MAX_CMDLINE - 1) {
				shell_putc(c);
				cmdline[pos++] = c;
			}
		}
		break;
	}
}

