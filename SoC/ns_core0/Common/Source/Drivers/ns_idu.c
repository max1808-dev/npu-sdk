/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "ns_idu.h"

uint32_t IDU_GetHartNum(uint32_t base)
{
    return REG32(base + IDU_HART_NUM_OFFSET);
}

uint32_t IDU_GetProcessNum(uint32_t base)
{
    return REG32(base + IDU_CPU_NUM_OFFSET);
}

uint32_t IDU_GetSemaphoreNum(uint32_t base)
{
    return REG32(base + IDU_SEMAPHORE_NUM_OFFSET);
}

uint32_t IDU_GetProcessxICI_Info(uint32_t base, uint32_t receive_core_id)
{
    return ((REG32(base + receive_core_id*4) & BITS(24,31))>>24);
}

uint32_t IDU_GetProcessxICI_Status(uint32_t base, uint32_t receive_core_id)
{
    return (REG32(base + receive_core_id*4) & BITS(0,24));
}

void IDU_ProcessxClearICI(uint32_t base, uint32_t core_id, uint32_t val)
{
    REG32(base + core_id *4) = val;
}

void IDU_SendICI(uint32_t base, uint32_t send_core_id, uint32_t receive_core_id)
{
    REG32(base + IDU_IRQ_SEND_RECEIVE_CORE_ID_OFFSET) = (send_core_id | receive_core_id);
}

/* int distribution fcfc mode*/
uint32_t IDU_IsFirstClaim(uint32_t base, uint32_t int_id, uint32_t core_id)
{
    uint32_t reg;
    REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4) = BIT(core_id);
    if(BIT(core_id) != REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4))
    {
        return 0;
    }
    return 1;
}

uint32_t IDU_GetClaim(uint32_t base, uint32_t int_id)
{
    return REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4);
}

void IDU_SetClaim(uint32_t base, uint32_t int_id, uint32_t val)
{
    REG32(base + IDU_SOC_INT_INDICATOR_OFFSET + (int_id) * 4)= val;
}

/* event */
void IDU_SetEventSel(uint32_t base,uint32_t core_id, uint32_t val)
{
    REG32(base + IDU_IRQ_HART0_EVENT_SEL + core_id *4) = val;
}

void IDU_SetIrqAsEvent(uint32_t base, uint32_t int_id)
{
    REG32(base + IDU_SOC_IRQ_AS_EVENT_EN_GRP0 + (int_id/32)*4)=BIT(int_id%32);
}

/* semaphore */
void IDU_SetSemaphoreStatus(uint32_t base, uint32_t id,uint32_t val)
{
    REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4)=val;
}

uint32_t IDU_GetSemaphoreStatus(uint32_t base, uint32_t id)
{
    return REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4);
}

uint32_t IDU_CheckSemaphoreStatus(uint32_t base, uint32_t id,uint32_t val)
{
    REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4) = val; 
    if(REG32(base + IDU_SEMAPHORE_STATUS_OFFSET + id * 4) == val)
    {
        return 1;
    }else{
        return 0;
    }
}

/* lock idu*/
void IDU_LockNMI(uint32_t base)
{
    REG32(base + IDU_NMI_LOCK_OFFSET)=0x12345678;
    REG32(base + IDU_NMI_LOCK_OFFSET)=0x90CDEFAB;
}

void IDU_SetNMISel(uint32_t base,uint32_t core_id,uint32_t val)
{
    REG32(base + IDU_NMI_SEL_OFFSET + core_id * 4)=val;
}

uint32_t IDU_GetLockNMI(uint32_t base,uint32_t core_id)
{
    return REG32(base + IDU_NMI_SEL_OFFSET + core_id * 4);
}
