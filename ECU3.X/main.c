/*
 Name       : Mallikarjun Bandai

Date        : 08-12-2026

Project     : CAN BASED AUTOMOTIVE DASHBOARD (ECU3).

Description :  Developed a display ECU to receive and process vehicle parameters transmitted over the CAN bus. 
               The system initializes CAN communication and a 16x2 character LCD, continuously processes incoming 
               CAN messages, and displays the received engine RPM, temperature, and indicator status for real-time 
               vehicle monitoring.
 */


#include <xc.h>
#include <stdint.h>
#include "can.h"
#include "clcd.h"
#include "msg_id.h"
#include "message_handler.h"


static void init_config(void) {
    // Initialize CLCD and CANBUS
    init_clcd();
    init_can();
    //init_leds();

    // Enable Interrupts
    PEIE = 1;
    GIE = 1;
   
}

void main(void) {
    // Initialize peripherals
    init_config();

    /* ECU1 main loop */
    while (1) {
        // Read CAN Bus data and handle it
        can_receive(&msg_id,data,&len);
        data[len]='\0';
        clcd_print("SPD",LINE1(0));
        clcd_print("GEAR",LINE1(4));
        clcd_print("RPM",LINE1(8));
        clcd_print("IND",LINE1(12));
        if(msg_id==SPEED_MSG_ID)
        {
            clcd_print(data,LINE2(0));
        }
        else if(msg_id==GEAR_MSG_ID)
        {
            clcd_print(data,LINE2(4));
        }
        else if(msg_id==RPM_MSG_ID)
        {
            clcd_print(data,LINE2(8));
        }
        else if(msg_id==INDICATOR_MSG_ID)
        {
            if(data[0]==1)
            {
                RB0=!RB0;
                RB1 = !RB1;
            
              clcd_print("<--",LINE2(12));
            }
            else if(data[0]==2)
            {
                RB6=!RB6;
                RB7 =!RB7;
            
              clcd_print("-->",LINE2(12));
            }
            else if(data[0]==0)
            {
                RB0=RB1=RB6=RB7=0;
                clcd_print("OFF",LINE2(12));
            }
        }
        
    
    }

    return;
}

