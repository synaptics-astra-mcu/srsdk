Profiler code is taken from ARM ethos ml evaluation kit repo\
Some modifications were done to use the native logging mechanism\
Also some unwanted calls such as systick initialization is commented out as they 
might conflict with the same in the existing project\
All the changes done to the code is protected under flag "SYNA_ADAPTATION"

There are some of the header files which are copied from the ml evaluation kit handling the registers.\
Those need to be replaced when the native project gets added with those.\
Until that the files will be used from the one in ml evaluation kit

Run below git command to download ml evaluation kit

    git clone https://review.mlplatform.org/ml/ethos-u/ml-embedded-evaluation-kit

Below is the commit id from which the code is adopted from 

    commit 1f24b267fc18244cce50197c3949b0ea99983768
    Author: Isabella Gottardi
    <isabella.gottardi@arm.com> Date: Thu Mar 23 23:15:35 2023 +0000

    MLECO-3754: Cmsis pack updates

    Change-Id: Ib041604867e761a006d74cef16a33c27d86648eb
    Signed-off-by: Isabella Gottardi <isabella.gottardi@arm.com>

Licence header of the profiler in ml evaluation kit is provided below

    /*
    * SPDX-FileCopyrightText: Copyright 2022 Arm Limited and/or its affiliates <open-source-office@arm.com>
    * SPDX-License-Identifier: Apache-2.0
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