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

#include "services_unity_test.h"
#include "mailbox_unity_test.h"
#if CONFIG_MODULE_LOGGER_ENABLED
    #include "reg_logger_unity_test.h"
    #include "logger_unity_test.h"
#endif
#if CONFIG_MODULE_DMEM_ENABLED
    #include "dmem_unity_test.h"
#endif

int services_unity_test_main()
{
    mailbox_unity_test_main();

#if	CONFIG_MODULE_LOGGER_ENABLED
    reg_logger_unity_test_main();
    logger_unity_test_main();
#endif

#if CONFIG_MODULE_DMEM_ENABLED
    dmem_unity_test_main();
#endif

    return 0;
}
