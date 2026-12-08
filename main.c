/*
 * File:   main.c
 * Author: Basavaraj S
 *
 * Created on 8 December, 2026, 9:25 AM
 */


#include <xc.h>

#include "adc.h"
#include "clcd.h"
#include "i2c.h"
#include "ds1307.h"
#include "eeprom.h"
#include "matrix_keypad.h"
#include "UART.h"
#include "dashboard.h"
#include "menu.h"
#include "view_log.h"
#include "clear_log.h"
#include "download_log.h"
#include "set_time.h"

#pragma config OSC = HS
#pragma config WDT = OFF
#pragma config LVP = OFF
#pragma config PBADEN = OFF

#define DASHBOARD      0
#define MAIN_MENU      1
#define VIEW_LOG       2
#define CLEAR_LOG      3
#define DOWNLOAD_LOG   4
#define SET_TIME       5

unsigned char screen_flag = DASHBOARD;

///* Dashboard */
//void display_dashboard(void);
//
///* Menu */
//void display_main_menu(void);
//
///* View Log */
//void view_log(void);
//
///* Clear Log */
//void clear_log(void);
//
///* Download Log */
//void download_log(void);
//
///* Set Time */
//void set_time(void);

void init_config(void)
{
    init_clcd();
    init_adc();
    init_i2c();
    init_ds1307();
    init_matrix_keypad();
    init_uart();
}

void main(void)
{
    init_config();

    while(1)
    {
        switch(screen_flag)
        {
            case DASHBOARD:
            {
                display_dashboard();
                break;
            }

            case MAIN_MENU:
            {
                display_main_menu();
                break;
            }

            case VIEW_LOG:
            {
                view_log();
                break;
            }

            case CLEAR_LOG:
            {
                clear_log();
                break;
            }

            case DOWNLOAD_LOG:
            {
                download_log();
                break;
            }

            case SET_TIME:
            {
                set_time();
                break;
            }

            default:
            {
                screen_flag = DASHBOARD;
            }
        }
    }
}