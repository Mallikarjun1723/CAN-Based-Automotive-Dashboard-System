/*
 Name       : Mallikarjun Bandai

Date        : 05-12-2026

Project     : CAN BASED AUTOMOTIVE DASHBOARD (ECU2).

Description :  Implemented ECU2 of an automotive embedded system to monitor engine and vehicle parameters using the CAN protocol. 
               The system reads engine RPM and temperature through the ADC module and processes indicator status using a digital 
               input interface. The processed RPM, temperature, and indicator data are periodically transmitted over the CAN bus 
               to the display ECU for real-time monitoring.
 */

#include <xc.h>
#include "can.h"
#include "main.h"
#include "adc.h"
#include "uart.h"
#include "digital_keypad.h"
#include "ssd_display.h"
#include "msg_id.h"
#include "ecu2_sensor.h"


static unsigned char ssd[MAX_SSD_CNT];
static unsigned char digit[] = {ZERO, ONE,TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};
static unsigned char ind_mask = 0;      /* 0 = none, 0x03 = left, 0xC0 = right */
static unsigned int  count = 0;
void init_config(void)
{
    init_digital_keypad();
    init_adc();
    TRISB &= 0x3C;          /*set RB0,RB1,RB6,RB7 as outputs*/
    PORTB &= 0x3C;
	init_ssd_control();
}


int main() {
    
    init_config();                      /* SSD init, once */
    
     
    while(1)
    {
        get_rpm();
        process_indicator();
        
    }
}
