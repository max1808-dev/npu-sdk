/**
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

#include <stdio.h>
#include "ns_sdk_hal.h"

#define I2C0_SLAVE_ADDRESS7    (0x62)
#define I3_SLAVE_ADDRESS7    (0x72)

uint8_t i2c_transmitter[16] = {0};
uint8_t i2c_receiver[16] = {0};
ErrStatus state = ERROR;
uint8_t i2c_receive_addr = 0;

/**
  * \brief memory compare function
  *
  * \param src: source data pointer
  * \param dst: destination data pointer
  * \param length: the compare data length
  *
  * \retval ErrStatus: ERROR or SUCCESS
  */
ErrStatus MemoryCompare(uint8_t* src, uint8_t* dst, uint16_t length)
{
    while (length--) {
        if(*src++ != *dst++) {
            return ERROR;
        }
    }
    return SUCCESS;
}

/*!
    \brief      cofigure the iomux ports.
    \param[in]  none
    \param[out] none
    \retval     none
*/

/**
  * \brief cofigure the I2C0 and I3 interfaces
  */
void I2C_Config(void)
{
    I2C_InitTypeDef init = {0};
    init.duty = I2C_50_DUTY;
    init.clk = 100000;
    init.mode = I2C_MASTER_MODE;
    init.scl_pull = ENABLE;
    init.sda_pull = ENABLE;
    I2C_Init(I2C0, &init);

    init.mode = I2C_SLAVE_MODE;
    init.slave_addr = I3_SLAVE_ADDRESS7;
    I2C_Init(I3, &init);
}

/**
  * \brief main
  *
  * \return int
  */
int main(void)
{
    printf("test start\n\r");
    int i;
    uint32_t timeout = 0xFFFFFFFF;

    #ifdef MISC_HAS_I2C0_HAS_CLK
    i2c0_clk_en(ENABLE);
    #endif
    #ifdef MISC_HAS_I2C0_RST
    i2c0_set_rst(DISABLE);
    i2c0_set_rst(ENABLE);
    #endif
    
    I2C_Config();
    for (i = 0; i < 16; i++) {
        i2c_transmitter[i] = i + 0x80;
    }
    I2C_MasterSendSlaveRecv_Test(I2C0, I3, I3_SLAVE_ADDRESS7, i2c_transmitter, i2c_receiver, 16);
    state = MemoryCompare(i2c_transmitter, i2c_receiver, 16);
    if (SUCCESS == state) {
        simulation_pass();
    } else {
        simulation_fail();
    }
    while (1) {}
}
