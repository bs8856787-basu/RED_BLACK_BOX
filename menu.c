/*
 * File:   menu.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 9:31 AM
 */

#include <xc.h>
#include "clcd.h"
#include "matrix_keypad.h"

unsigned char menu_index = 0;
extern unsigned char screen_flag;

#define VIEW_LOG       2
#define CLEAR_LOG      3
#define DOWNLOAD_LOG   4
#define SET_TIME       5

void display_main_menu(void)
{
    unsigned char key;

    key = read_switches(STATE_CHANGE);

    if(key == MK_SW1)
    {
        if(menu_index < 3)
        {
            menu_index++;
        }
    }
    else if(key == MK_SW2)
    {
        if(menu_index > 0)
        {
            menu_index--;
        }
    }
    else if(key == MK_SW11)
    {
        screen_flag = menu_index + 2;
    }

    switch(menu_index)
    {
        case 0:

            clcd_print("*View Log", LINE1(0));
            clcd_print(" Clear Log", LINE2(0));

            break;

        case 1:

            clcd_print(" View Log", LINE1(0));
            clcd_print("*Clear Log", LINE2(0));

            break;

        case 2:

            clcd_print(" Clear Log", LINE1(0));
            clcd_print("*Download Log", LINE2(0));

            break;

        case 3:

            clcd_print(" Download Log", LINE1(0));
            clcd_print("*Set Time", LINE2(0));

            break;
    }
}