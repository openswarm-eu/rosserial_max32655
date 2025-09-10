/*
 * Software License Agreement (BSD License)
 *
 * Copyright (c) 2025, Analog Devices, Inc.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  * Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *  * Redistributions in binary form must reproduce the above
 *    copyright notice, this list of conditions and the following
 *    disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 *  * Neither the name of Analog Devices, Inc. nor the names of its
 *    contributors may be used to endorse or promote prducts derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef ROS_MAX32655_HARDWARE_H_
#define ROS_MAX32655_HARDWARE_H_

#include "max32655.h"
#include "uart.h"

#define ROS_MAX32655_UART MXC_UART1
#define ROS_MAX32655_UART_IRQ MXC_UART_GET_IRQ(MXC_UART_GET_IDX(ROS_MAX32655_UART))

class MAX32655Hardware {
private:
    static const size_t BUFFER_SIZE = 128;
    volatile uint32_t uwTick_;
    volatile uint8_t rd_;
    volatile uint8_t wr_;
    uint8_t buf[BUFFER_SIZE];
public:
    MAX32655Hardware():
        uwTick_(0), rd_(0), wr_(0)
    {

    }

    void init()
    {
        NVIC_DisableIRQ(ROS_MAX32655_UART_IRQ);
        NVIC_ClearPendingIRQ(ROS_MAX32655_UART_IRQ);
        NVIC_EnableIRQ(ROS_MAX32655_UART_IRQ);
        
        MXC_UART_Init(ROS_MAX32655_UART, 57600, MXC_UART_IBRO_CLK);
        MXC_UART_EnableInt(ROS_MAX32655_UART, MXC_F_UART_INT_EN_RX_THD);

        SysTick_Config(SystemCoreClock / 1000);
    }

    int read()
    {
        uint8_t local_rd = rd_;
        uint8_t local_wr = wr_;

        if (local_rd == local_wr) {
            return -1;
        }

        int c = buf[local_rd];
        local_rd = (local_rd + 1) & (BUFFER_SIZE - 1);

        rd_ = local_rd;

        return c;
    }

    void write(uint8_t* data, int length)
    {
        int count = 0;

        int numToWrite = MXC_UART_GetTXFIFOAvailable(ROS_MAX32655_UART);
        numToWrite = numToWrite > (length - count) ? length - count : numToWrite;
        count += MXC_UART_WriteTXFIFO(ROS_MAX32655_UART, &data[count],
                                           numToWrite);

        while (count < length) {
            while (!(MXC_UART_GetFlags(ROS_MAX32655_UART) &
                     (MXC_F_UART_INT_FL_TX_HE | MXC_F_UART_INT_FL_TX_OB)) &&
                   !(ROS_MAX32655_UART->status & MXC_F_UART_STATUS_TX_EM)) {}

            numToWrite = MXC_UART_GetTXFIFOAvailable(ROS_MAX32655_UART);
            numToWrite = numToWrite > (length - count) ? length - count :
                                                                  numToWrite;
            count += MXC_UART_WriteTXFIFO(ROS_MAX32655_UART,
                                               &data[count], numToWrite);
            MXC_UART_ClearFlags(ROS_MAX32655_UART,
                                (MXC_F_UART_INT_FL_TX_HE | MXC_F_UART_INT_FL_TX_OB));
        }
    }

    unsigned long time()
    {
        return uwTick_;
    }

    void tick(void)
    {
        uwTick_++;
    }

    void receive(void)
    {
        if (MXC_UART_GetFlags(ROS_MAX32655_UART) & MXC_F_UART_INT_FL_RX_THD) {
            uint8_t local_rd = rd_;
            uint8_t local_wr = wr_;
            
            uint8_t next_wr = (local_wr + 1) & (BUFFER_SIZE - 1);
            if (next_wr == local_rd) {
                // puts("[FATAL] Increase buffer size or reduce baud rate!");
                while(1);
            }
            
            MXC_UART_ReadRXFIFO(ROS_MAX32655_UART, &buf[local_wr], 1);
            wr_ = next_wr;

            MXC_UART_ClearFlags(ROS_MAX32655_UART, MXC_F_UART_INT_FL_RX_THD);
        }
    }
};

#endif
