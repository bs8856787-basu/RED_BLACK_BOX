/*
 * File:   clear_log.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 9:40 AM
 */
#include <xc.h>
#include "clcd.h"
#include "delay.h"

#define MAIN_MENU 1

extern unsigned char event_count;
extern unsigned char address;
extern unsigned char read_address;
extern unsigned char screen_flag;

void clear_log(void)
{
    event_count = 0;
    address = 0;
    read_address = 0;

    clcd_print("Logs Cleared", LINE1(0));
    clcd_print("Successfully", LINE2(0));

    delay_ms(1000);

    screen_flag = MAIN_MENU;
}