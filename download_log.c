/*
 * File:   download_log.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 9:38 AM
 */

#include <xc.h>
#include "UART.h"
#include "clcd.h"
#include "delay.h"

#define MAIN_MENU 1

extern unsigned char event_count;
extern unsigned char screen_flag;
extern unsigned char read_data[15];

void read_data_eeprom(unsigned char index);

void download_log(void)
{
    unsigned char i;

    clcd_print("Downloading", LINE1(0));
    clcd_print("Please Wait", LINE2(0));

    if(event_count == 0)
    {
        puts("No Events\r\n");
    }
    else
    {
        for(i = 0; i < event_count; i++)
        {
            read_data_eeprom(i);

            puts((char *)read_data);
            puts("\r\n");
        }
    }

    delay_ms(1500);

    screen_flag = MAIN_MENU;
}
