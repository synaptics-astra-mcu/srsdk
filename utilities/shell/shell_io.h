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



#ifndef __SHELL_IO_H
#define __SHELL_IO_H

struct shell_io {
	char (*get_c)(void);
	void (*put_c)(char c);
	void (*put_s)(char *s);
	char (*get_key)(void);
	void (*init)(uint32_t dev, uint32_t baudrate);
};

#endif
