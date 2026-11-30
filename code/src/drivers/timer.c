#include "../../main.h"

uint8_t counter = 0;

uint16_t mask = 0x000F;
uint8_t displayNum = 0;

void initTimer(void) { 
    //Timer1 für errordisplay f-int ~1HZ
    TCCR1B = 0; //PS 256 set when needet
    OCR1AH = 0x7A; //OCR1A = 31249
    OCR1AL = 0x11;
    TCCR1B |= 1<<WGM12; //CTC Mode
    TIMSK1 |= 1<<OCIE1A; //Interrupt on compare
    
    //Timer3 für stepper f-int 1kHz
    TCCR3B = 1<<CS31; //PS 8
    OCR3AH = 0x03; //OCR2A = 999
    OCR3AL = 0x3F;
    TCCR3B |= 1<<WGM32; //Reset on compare
    TIMSK3 = 1<<OCIE3A; //Interrupt on compare

    sei();
}

//Errordisplay
ISR(TIMER1_COMPA_vect) {
    error((displayNum & mask) >> (4* counter));

    counter++;
    mask = mask << 4;

    if (counter == 4) {
        counter = 0;
        mask = 0x000F;
        TCCR1B &= ~TIMER1_PS;
    }
}

ISR(TIMER3_COMPA_vect) {
    switch (moveDir) {
        case STAND:
            break;

        case FORWARD:
            nStep(&sStepperRight);
            pStep(&sStepperLeft);
            break;

        case BACKWARD:
            pStep(&sStepperRight);
            nStep(&sStepperLeft);
            break;

        case ROTATE_CW:
            pStep(&sStepperRight);
            pStep(&sStepperLeft);
            break;

        case ROTATE_CCW:
            nStep(&sStepperRight);
            nStep(&sStepperLeft);
            break;
    }
}
