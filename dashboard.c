/*
 * File:   dashboard.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 9:39 AM
 */


#include <xc.h>
#include "adc.h"
#include "clcd.h"
#include "ds1307.h"
#include "eeprom.h"
#include "matrix_keypad.h"

#define RECORD_SIZE    12
#define MAX_RECORDS    10

unsigned char time[9];

const unsigned char *gear[] =
{
    (const unsigned char *)"ON",
    (const unsigned char *)"GN",
    (const unsigned char *)"G1",
    (const unsigned char *)"G2",
    (const unsigned char *)"G3",
    (const unsigned char *)"G4",
    (const unsigned char *)"GR",
    (const unsigned char *)"_C"
};

unsigned char gear_index = 0;
unsigned char event_count = 0;
unsigned char address = 0;

unsigned short adc_reg_val;
unsigned char speed;
unsigned char key;

unsigned char speed_buf[3];

/* RTC Time */
void get_time(void)
{
    unsigned char hour;
    unsigned char min;
    unsigned char sec;

    hour = read_ds1307(HOUR_ADDR);
    min  = read_ds1307(MIN_ADDR);
    sec  = read_ds1307(SEC_ADDR);

    time[0] = ((hour >> 4) & 0x03) + '0';
    time[1] = (hour & 0x0F) + '0';
    time[2] = ':';

    time[3] = ((min >> 4) & 0x0F) + '0';
    time[4] = (min & 0x0F) + '0';
    time[5] = ':';

    time[6] = ((sec >> 4) & 0x07) + '0';
    time[7] = (sec & 0x0F) + '0';

    time[8] = '\0';
}

/* Shift Existing Records Down */
void shift_events_down(void)
{
    unsigned char data;
    int i;

    for(i = ((MAX_RECORDS - 1) * RECORD_SIZE) - 1; i >= 0; i--)
    {
        data = read_internal_eeprom((unsigned char)i);

        write_internal_eeprom
        (
            (unsigned char)(i + RECORD_SIZE),
            data
        );
    }
}

/* Store Latest Event at Record 0 */
void store_event(void)
{
    unsigned char i;

    shift_events_down();

    address = 0;

    /* Time */
    for(i = 0; i < 8; i++)
    {
        write_internal_eeprom(address++, time[i]);
    }

    /* Event */
    for(i = 0; i < 2; i++)
    {
        write_internal_eeprom(address++, gear[gear_index][i]);
    }

    /* Speed */
    for(i = 0; i < 2; i++)
    {
        write_internal_eeprom(address++, speed_buf[i]);
    }

    if(event_count < MAX_RECORDS)
    {
        event_count++;
    }
}

/* Dashboard Screen */
void display_dashboard(void)
{
    static unsigned char power_on = 1;
    unsigned char display_index;

    get_time();

    adc_reg_val = read_adc(CHANNEL4);

    speed = (unsigned char)(adc_reg_val / 10);

    speed_buf[0] = (speed / 10) + '0';
    speed_buf[1] = (speed % 10) + '0';
    speed_buf[2] = '\0';

    if(power_on)
    {
        speed_buf[0] = '0';
        speed_buf[1] = '0';
        speed_buf[2] = '\0';

        store_event();      /* Store ON Event */

        power_on = 0;
        gear_index = 1;     /* Move to GN */
    }

    if(event_count == 0)
    {
        display_index = 0;
    }
    else if(event_count < MAX_RECORDS)
    {
        display_index = event_count - 1;
    }
    else
    {
        display_index = 9;
    }

    clcd_print((const unsigned char *)"# TIME EV SP", LINE1(0));

    clcd_putch(display_index + '0', LINE2(0));

    clcd_putch(' ', LINE2(1));

    clcd_print(time, LINE2(2));

    clcd_putch(' ', LINE2(10));

    clcd_print(gear[gear_index], LINE2(11));

    clcd_putch(speed_buf[0], LINE2(14));
    clcd_putch(speed_buf[1], LINE2(15));

    key = read_switches(STATE_CHANGE);

    /* Gear Up */
    if(key == MK_SW1)
    {
        if(gear_index < 6)
        {
            gear_index++;
            store_event();
        }
    }
    /* Gear Down */
    else if(key == MK_SW2)
    {
        if(gear_index > 1)
        {
            gear_index--;
            store_event();
        }
    }
    /* Collision */
    else if(key == MK_SW3)
    {
        gear_index = 7;     /* _C */

        store_event();

        gear_index = 1;     /* Back to GN */
    }
}