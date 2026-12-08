/*
 * File:   view_log.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 9:29 AM
 */



#include <xc.h>
#include "clcd.h"
#include "eeprom.h"
#include "matrix_keypad.h"

#define RECORD_SIZE 12
#define MAIN_MENU   1

extern unsigned char event_count;
extern unsigned char screen_flag;

unsigned char read_data[15];
unsigned char log_index = 0;
unsigned char read_address;

void read_data_eeprom(unsigned char index)
{
    unsigned char i;

    read_address = index * RECORD_SIZE;

    for(i = 0; i < 15; i++)
    {
        if(i == 8 || i == 11)
        {
            read_data[i] = ' ';
        }
        else if(i == 14)
        {
            read_data[i] = '\0';
        }
        else
        {
            read_data[i] =
                    read_internal_eeprom(read_address++);
        }
    }
}

void view_log(void)
{
    unsigned char key;

    if(event_count == 0)
    {
        clcd_print("No Logs", LINE1(0));
        clcd_print("Available", LINE2(0));

        if(read_switches(STATE_CHANGE) == MK_SW12)
        {
            screen_flag = MAIN_MENU;
        }

        return;
    }

    read_data_eeprom(log_index);

    clcd_print("VIEW LOG", LINE1(0));
    clcd_print(read_data, LINE2(0));

    key = read_switches(STATE_CHANGE);

    if(key == MK_SW1)
    {
        if(log_index < (event_count - 1))
        {
            log_index++;
        }
    }
    else if(key == MK_SW2)
    {
        if(log_index > 0)
        {
            log_index--;
        }
    }
    else if(key == MK_SW12)
    {
        log_index = 0;
        screen_flag = MAIN_MENU;
    }
}