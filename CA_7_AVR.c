#define F_CPU 1000000UL
#include<avr/io.h>
#include<util/delay.h>
void main()
{
    int count = 0;
    DDRD = 0XFF; // ALL PINS OUTPUT
    PORTD = 0X00; // INITIALLY LOW    
    DDRC = 0XFF; // ALL PINS OUTPUT
    PORTC = 0X00; // INITIALLY LOW
    DDRB = 0X10; // PB4 OUTPUT LED , PB0-PB3 INPUT
    PORTB = 0X00; // PORTB INITIALLY LOW
    char display[]={0XC0,0XF9,0XA4,0XB0,0X99,0X92,0X82,0XF8,0X80,0X90};
    while(1){
        int tens = count/10;
        int units = count%10;
        PORTC = display[tens];
        PORTD = display[units];
        if(PINB&(1<<PB0)){ // INCREMENT BUTTON
            _delay_ms(50);
            if(PINB&(1<<PB0)){
                count++;
                if(count>99){
                    count = 0;
                }
            }
        }
        if(PINB&(1<<PB1)){ // DECREMENT BUTTON
            _delay_ms(50);
            if(PINB&(1<<PB1)){
                count--;
                if(count<0){
                    count = 99;
                }
            }
        }
        if(PINB&(1<<PB2)){ // RESET BUTTON
            _delay_ms(50);
            if(PINB&(1<<PB2)){
                count = 0;
                PORTB &=~(1<<PB4);
            }
        }
        if(PINB&(1<<PB3)){ // REVERSE BUTTON
            _delay_ms(50);
            if(PINB&(1<<PB3)){
                while(count>0){
                count--;
                PORTC = display[count/10];
                PORTD = display[count%10];
                 if(count == 0){
                    PORTB = 0X10;
                }
                _delay_ms(1000);
            }
        }
        }
        while(PINB&(1<<PB0));
        while(PINB&(1<<PB1));
        while(PINB&(1<<PB2));
        while(PINB&(1<<PB3));
        _delay_ms(50);
    }
}