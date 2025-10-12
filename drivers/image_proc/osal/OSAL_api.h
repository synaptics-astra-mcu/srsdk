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

#ifndef _OSAL_API_H_
#define _OSAL_API_H_

#include "com_type.h"

typedef void *MV_OSAL_HANDLE;
typedef MV_OSAL_HANDLE MV_OSAL_HANDLE_MUTEX_t;
typedef MV_OSAL_HANDLE MV_OSAL_HANDLE_SEM_t;
typedef MV_OSAL_HANDLE MV_OSAL_HANDLE_TASK_t;
typedef MV_OSAL_HANDLE  MV_HANDLE_Timer_t;

typedef void *MV_CC_HANDLE;
typedef MV_CC_HANDLE MV_CC_HANDLE_MsgQ_t;

typedef enum _MV_CC_MsgQType {
        MV_CC_MsgQType_None             = 0,    /* Message Queue (None) */
        MV_CC_MsgQType_ICC              = 1,    /* Message Queue (Inter-CPU) */
        MV_CC_MsgQType_ITC              = 2,    /* Message Queue (Inter-Task) */
        MV_CC_MsgQType_ExICC    = 3,    /* Message Queue (Inter-CPU) Extension */
        MV_CC_MsgQType_ExITC    = 4,    /* Message Queue (Inter-Task)Extension */
} MV_CC_MsgQType_t;
typedef struct {
        //! Message ID
        UINT32 m_MsgID;

        //! Message 1st Parameter
        UINT32 m_Param1;

        //! Message 2nd Parameter
        UINT32 m_Param2;

} MV_CC_MSG_t, *pMV_CC_MSG_t;

extern HRESULT dummy_func();
#define MV_Timer_Stop(...)              dummy_func()
#define MV_OSAL_Mutex_Lock(...)         
//HRESULT MV_OSAL_Mutex_Lock(MV_OSAL_HANDLE_MUTEX_t Handle);
#define MV_OSAL_Mutex_Unlock(...)       
//HRESULT MV_OSAL_Mutex_Unlock(MV_OSAL_HANDLE_MUTEX_t Handle);
#define MV_OSAL_Sem_Post(...)           dummy_func()
#define MV_OSAL_Mutex_Create(...)        
//HRESULT  MV_OSAL_Mutex_Create(MV_OSAL_HANDLE_MUTEX_t    *pHandle);
#define MV_OSAL_Sem_Create(...)         dummy_func()
#define MV_OSAL_Task_Create(...)        dummy_func()
#define MV_Timer_Create(...)            dummy_func()
#define MV_OSAL_Mutex_Destroy(...)      
//HRESULT  MV_OSAL_Mutex_Destroy(MV_OSAL_HANDLE_MUTEX_t   *pHandle);
#define MV_OSAL_Sem_Destroy(...)        dummy_func()
#define MV_Timer_Destroy(...)           dummy_func()
#define MV_OSAL_Task_Join(...)          dummy_func()
#define MV_OSAL_Sem_Wait(...)           dummy_func()
#define MV_Timer_Start(...)             dummy_func()
#define MV_OSAL_Task_Exit(...)          dummy_func()
#define MV_OSAL_Task_Sleep(...)
#define MV_CC_MsgQ_Create(...)          dummy_func()
#define MV_OSAL_Task_Create_Detailed(...)       dummy_func()
#define MV_CC_MsgQ_Destroy(...)         dummy_func()

#endif
