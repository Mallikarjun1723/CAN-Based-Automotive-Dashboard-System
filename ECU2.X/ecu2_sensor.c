/*
 * File:   ecu2_sensor.c
 * Author: hp
 *
 * Created on 10 December, 2026, 12:00 AM
 */


#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "main.h"

#define BLINK_COUNT 5

static unsigned char count = 0;
uint16_t get_rpm()
{
    //Implement the rpm function
    unsigned char rpm_read[5];
    unsigned int rpm = (unsigned int)(((unsigned long)read_adc(CHANNEL4) * 586UL) / 100UL);
    rpm_read[0] = (rpm/1000)+'0';
    rpm_read[1] = ((rpm/100)%10)+'0';
    rpm_read[2] = ((rpm/10)%10)+'0';
    rpm_read[3] = (rpm%10)+'0';
    rpm_read[4] = '\0';
    can_transmit(RPM_MSG_ID,rpm_read,5);
    __delay_ms(80);

}



IndicatorStatus process_indicator()
{
    //Implement the indicator function
    static int flag=0;
    unsigned char key = read_digital_keypad(STATE_CHANGE);
    
    
    if(key == SWITCH1 && flag != 1)
    {
        RB0=RB1=RB6=RB7=0;
        flag=1;
        
    }
    else if(key == SWITCH3 && flag != 2)
    {
         RB0=RB1=RB6=RB7=0;
        flag=2;
    }
    else if(key == SWITCH2 &&flag != 0)
    {
        flag = 0;
    }
    ind[0]=flag+'0';
    can_transmit(INDICATOR_MSG_ID,ind,1);
    __delay_ms(80);
    
    return e_success;
}
    

