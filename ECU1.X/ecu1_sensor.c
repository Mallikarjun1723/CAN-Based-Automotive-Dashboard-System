/*
 * File:   ecu1_sensor.c
 * Author: hp
 *
 * Created on 9 December, 2026, 11:52 PM
 */
#define _XTAL_FREQ 20000000
#include <xc.h>
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "matrix_keypad.h"
#include "adc.h"
#include "clcd.h"
#include "ecu1_sensor.h"

unsigned char gear[9][3]={"ON","GN","G1","G2","G3","G4","G5","GR","C_"};
unsigned int idx =0;
uint16_t get_speed()
{
    // Implement the speed function
     unsigned char speed[3];
    unsigned int sp=(read_adc(SPEED_ADC_CHANNEL)*100UL)/1024 ;
    speed[0]=sp/10 + '0';
    speed[1]=sp%10 + '0';
    speed[2] = '\0';
    //clcd_print(speed,LINE2(11));
    
    can_transmit(SPEED_MSG_ID,speed,2);
    __delay_ms(80);
  
    return sp;
}

unsigned char get_gear_pos()
{
    // Implement the gear function
     unsigned char key = read_switches(STATE_CHANGE);
    if (key == MK_SW1)              // gear up
    {
        if (idx == 8)               // coming out of collision
            idx = 2;                // back to G1
        else if (idx < 7)           // up to GR
            idx++;
    }
    else if (key == MK_SW2)         // gear down
    {
        if (idx == 8)
            idx = 2;
        else if (idx > 0)
            idx--;
    }
    else if (key == MK_SW3)         // collision
    {
        idx = 8;
    }
    //clcd_print(gear[idx],LINE2(6));
    
    can_transmit(GEAR_MSG_ID,&gear[idx],2);
    __delay_ms(80);

}
