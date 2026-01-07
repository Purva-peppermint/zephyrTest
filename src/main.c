/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */
// #include "wifi.h"
#include <zephyr/kernel.h> 
#include <stdio.h>
#define TIMER_MS 1000

static struct k_timer my_t;

void timer_callback(struct k_timer *timer){

	if(timer==&my_t){
		printk("T!\r\n");
	}

}

void my_thread(void *arg1, void *arg2, void *arg3)
{
    while (1) {
        printf("Hello from my new thread!\n");
        /* Yield control to the scheduler, allowing other threads to run */
        k_msleep(1000); 
    }
}


K_THREAD_DEFINE(my_thread_id, 1024, my_thread, NULL, NULL, NULL, 7, 0, 0);

int main(void)
{
	k_timer_init(&my_t, timer_callback, NULL);

	k_timer_start(&my_t, K_MSEC(TIMER_MS), K_MSEC(TIMER_MS));


	return 0;
}
   