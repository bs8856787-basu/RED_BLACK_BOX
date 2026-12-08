/*
 * File:   delay.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 10:21 AM
 */

#include "delay.h"

void delay_us(unsigned int us)
{
    volatile unsigned int i;

    while(us--)
    {
        for(i = 0; i < 2; i++);
    }
}

void delay_ms(unsigned int ms)
{
    volatile unsigned int i;

    while(ms--)
    {
        for(i = 0; i < 500; i++);
    }
}