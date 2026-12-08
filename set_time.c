/*
 * File:   set_time.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 9:30 AM
 */
#define _XTAL_FREQ 20000000UL
#include <xc.h>
#include "clcd.h"
#include "ds1307.h"
#include "matrix_keypad.h"
#include "delay.h"

#define MAIN_MENU 1

extern unsigned char screen_flag;
extern unsigned char time[9];

static unsigned char once = 1;
static unsigned char field = 0;

unsigned char hour;
unsigned char minute;
unsigned char second;

void set_time(void)
{
    unsigned char key;

    if(once)
    {
        hour = ((time[0] - 48) * 10) + (time[1] - 48);

        minute = ((time[3] - 48) * 10) + (time[4] - 48);

        second = ((time[6] - 48) * 10) + (time[7] - 48);

        once = 0;
    }

    clcd_print("HH:MM:SS", LINE1(0));

    time[0] = (hour / 10) + '0';
    time[1] = (hour % 10) + '0';
    time[2] = ':';

    time[3] = (minute / 10) + '0';
    time[4] = (minute % 10) + '0';
    time[5] = ':';

    time[6] = (second / 10) + '0';
    time[7] = (second % 10) + '0';
    time[8] = '\0';

    clcd_print(time, LINE2(0));

    key = read_switches(STATE_CHANGE);

    if(key == MK_SW1)
    {
        if(field == 0)
        {
            hour++;

            if(hour == 24)
                hour = 0;
        }
        else if(field == 1)
        {
            minute++;

            if(minute == 60)
                minute = 0;
        }
        else if(field == 2)
        {
            second++;

            if(second == 60)
                second = 0;
        }
    }
    else if(key == MK_SW2)
    {
        field++;

        if(field == 3)
        {
            field = 0;
        }
    }
    else if(key == MK_SW12)
    {
        write_ds1307(HOUR_ADDR,
                ((hour / 10) << 4) | (hour % 10));

        write_ds1307(MIN_ADDR,
                ((minute / 10) << 4) | (minute % 10));

        write_ds1307(SEC_ADDR,
                ((second / 10) << 4) | (second % 10));

        clcd_print("Time Modified", LINE1(0));
        clcd_print("Successfully", LINE2(0));

        delay_ms(1000);

        once = 1;
        field = 0;

        screen_flag = MAIN_MENU;
    }
}