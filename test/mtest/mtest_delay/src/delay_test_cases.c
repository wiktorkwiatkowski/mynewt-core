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
#include "mtest_delay/mtest_delay.h"

static uint32_t
ticks_to_us(os_time_t ticks)
{
    return (uint64_t)ticks * 1000000 / OS_TICKS_PER_SEC;
}

static void
test_delay(os_time_t ticks)
{
    uint32_t min_us = ticks_to_us(ticks - 1);
    uint32_t max_us = ticks_to_us(ticks);
    uint32_t start;
    uint32_t act_us;

    start = os_cputime_get32();
    os_time_delay(ticks);
    act_us = os_cputime_ticks_to_usecs(os_cputime_get32() - start);

    printf("ticks=%lu, actual=%lu us, min=%lu us, max=%lu us\n", ticks, act_us, min_us, max_us);

    MTEST_CASE_ASSERT(act_us >= min_us, "delay too short: ticks=%lu, act=%lu us", ticks, act_us);
    MTEST_CASE_ASSERT(act_us <= max_us, "delay too long: ticks=%lu, act=%lu us", ticks, act_us);
}

MTEST_CASE(delay_test_case_1)
{
    test_delay(1);
}

MTEST_CASE(delay_test_case_2)
{
    test_delay(2);
}

MTEST_CASE(delay_test_case_3)
{
    test_delay(10);
}

MTEST_CASE(delay_test_case_4)
{
    test_delay(OS_TICKS_PER_SEC);
}
