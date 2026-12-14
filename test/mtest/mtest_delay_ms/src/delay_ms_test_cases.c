/**
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
 * KIND, either express or implied.  See the License for the
 * specific language governing permissions and limitations
 * under the License.
 */

#include "os/os.h"
#include "mtest_delay_ms/mtest_delay_ms.h"

#define DELAY_MS_MAX_LATENCY_US 100

static void
test_delay_ms(uint32_t ms)
{
    uint32_t min_us = ms * 1000;
    uint32_t max_us = min_us + DELAY_MS_MAX_LATENCY_US;
    uint32_t start;
    uint32_t act_us;

    start = os_cputime_get32();
    os_time_delay_ms(ms);
    act_us = os_cputime_ticks_to_usecs(os_cputime_get32() - start);

    printf("ms=%lu, actual=%lu us, min=%lu us, max=%lu us\n", ms, act_us, min_us, max_us);

    MTEST_CASE_ASSERT(act_us >= min_us, "delay too short: ms=%lu, act=%lu us", ms, act_us);
    MTEST_CASE_ASSERT(act_us <= max_us, "delay too long: ms=%lu, act=%lu us", ms, act_us);
}

MTEST_CASE(delay_ms_test_case_1)
{
    test_delay_ms(1);
}

MTEST_CASE(delay_ms_test_case_2)
{
    test_delay_ms(5);
}

MTEST_CASE(delay_ms_test_case_3)
{
    test_delay_ms(250);
}

MTEST_CASE(delay_ms_test_case_4)
{
    test_delay_ms(1000);
}
