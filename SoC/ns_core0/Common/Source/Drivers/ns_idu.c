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

void IDU_Distribute_Int(uint32_t per_ofs,uint32_t core_num)
{
    REG32((IDU_BASE + IDU_END_POINTER_REG_OFS +per_ofs)) |= BIT(core_num) ;
}

void IDU_Distribute_Int_Clear(uint32_t per_ofs)
{
    REG32((IDU_BASE + IDU_END_POINTER_REG_OFS +per_ofs)) &= ~BITS(0,31) ;
}

void IDU_Distribute_Mask_Int(uint32_t per_ofs,uint32_t core_num)
{
    REG32((IDU_BASE + IDU_END_POINTER_MASK_REG_OFS +per_ofs)) |= BIT(core_num) ;
}

void IDU_Distribute_Mask_Int_Clear(uint32_t per_ofs)
{
    REG32((IDU_BASE + IDU_END_POINTER_MASK_REG_OFS +per_ofs)) &= ~BITS(0,31) ;
}

uint32_t IDU_Get_Internuclear_State(uint32_t core_num)
{
    return REG32((IDU_BASE +core_num *0x4 ));
}

uint32_t IDU_Clear_Internuclear_flag(uint32_t receive_core_num,uint32_t generate_core_num)
{
    REG32((IDU_BASE +receive_core_num *0x4 )) |= BIT(generate_core_num);
}
