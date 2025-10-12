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


 // This file has all the interfaces to represent a memory block

#ifndef _PROC_PIPE_H
#define _PROC_PIPE_H

#ifdef __cplusplus
extern "C" {
#endif
    typedef struct src_dest_map
    {
        uint8_t src_out_signal;
        uint8_t dest_in_signal;
    }src_dest_map_t;

    typedef struct proc_pipe_obj* proc_pipe_handle_t;
    proc_pipe_handle_t processing_pipe_init();
    int processing_pipe_deinit(proc_pipe_handle_t pipe);
    int processing_pipe_link(proc_pipe_handle_t pipe, proc_elmnt_handle_t source, void* src_cfg, int num_connections, proc_elmnt_handle_t dest, src_dest_map_t* map);
    int processing_pipe_unlink(proc_pipe_handle_t pipe,int link_id);
    int processing_pipe_setup(proc_pipe_handle_t pipe);
    int processing_pipe_start(proc_pipe_handle_t pipe);
    int processing_pipe_stop(proc_pipe_handle_t pipe);

#ifdef __cplusplus
}
#endif

#endif

