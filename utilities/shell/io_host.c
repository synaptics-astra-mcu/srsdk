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
#include <string.h>
#include <stdio.h>
#include "shell_io.h"
#include <stdio.h>
#include <stdlib.h>

void hinit(uint32_t dev, uint32_t baudrate)
{
	//enable_raw_mode();
}
void hputc(char c)
{
	putc(c, stdout);
	fflush(stdout);
}

char hgetc(void)
{
	return getc(stdin);
}

void hputs(char *s)
{
	printf("%s",s);
	fflush(stdout);
}

char hgetkey(void)
{
	char c;
	//int ret = read(STDIN_FILENO, &c, 1);
	c = getchar();
	if (c > 0) {
		//printf(">%d<",c);
		if (c == '\r')
			c = '\n';
		return c;
	}
	return 0;
}

struct shell_io host_io = {
	hgetc,
	hputc,
	hputs,
	hgetkey,
	hinit,
};
