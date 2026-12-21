/*
Name       : Mallikarjun Bandai
Date        : 03-12-2026

Project     : CAN BASED AUTOMOTIVE DASHBOARD (ECU1).

Description :  Implemented ECU1 of an automotive embedded system using the CAN protocol for inter-ECU communication. 
               The system reads vehicle speed through the ADC module and detects gear position using a digital keypad. 
               The processed data is periodically transmitted over the CAN bus to the display ECU for real-time monitoring.
 */


#include "can.h"
#include "main.h"
#include "adc.h"
#include "matrix_keypad.h"
#include "msg_id.h"
#include "clcd.h"
#include "uart.h"
#include "can.h"

#include "ecu1_sensor.h"

    

int main()
{
    init_clcd();
    init_adc();
    init_matrix_keypad();
    init_can();
    //Call the functions
    while(1)
    {
        get_speed();
        get_gear_pos();
    }
}