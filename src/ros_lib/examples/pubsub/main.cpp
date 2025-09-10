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

#include <ros.h>
#include <std_msgs/String.h>
#include <std_msgs/UInt8.h>

#include "mxc_delay.h"
#include "gpio.h"

ros::NodeHandle nh;

static const char hello[] = "Hello world from MAX32655!";
std_msgs::String str_msg;
ros::Publisher pub("chatter", &str_msg);

mxc_gpio_cfg_t led = {
    .port = MXC_GPIO0,
    .mask = MXC_GPIO_PIN_19,
    .func = MXC_GPIO_FUNC_OUT,
    .pad = MXC_GPIO_PAD_NONE,
    .vssel = MXC_GPIO_VSSEL_VDDIO,
};
void led_cb(const std_msgs::UInt8& msg)
{
    if (msg.data) {
        MXC_GPIO_OutClr(led.port, led.mask);
    } else {
        MXC_GPIO_OutSet(led.port, led.mask);
    }
}
ros::Subscriber<std_msgs::UInt8> sub("led", &led_cb);

extern "C" {
    void SysTick_Handler(void)
    {
        nh.getHardware()->tick();
    }

    void UART1_IRQHandler(void)
    {
        nh.getHardware()->receive();
    }
}

int main(void)
{
    MXC_GPIO_Config(&led);

    nh.initNode();
    nh.advertise(pub);
    nh.subscribe(sub);

    while(1) {
      str_msg.data = hello;
      pub.publish(&str_msg);
      nh.spinOnce();
      
      MXC_Delay(MXC_DELAY_SEC(1));
    }
}