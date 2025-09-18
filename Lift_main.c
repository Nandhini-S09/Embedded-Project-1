/*
 * File:   Lift_09_09_25.c
 * Author: Nandhini
 *
 * Created on 9 September, 2025, 12:49 PM
 */
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

#include <xc.h>
#define _XTAL_FREQ 4000000

unsigned int Floor=0, sensor=0;
void lcd(char a,char b)
{
    RE0=a;
    PORTD=b;
    RE1=1;
    __delay_ms(10);
    RE1=0;
    __delay_ms(10);
}
void str(char *ptr)
{
    while(*ptr)
    {
        lcd(1,*(ptr++));
    }
}
void main(void)
{
    PORTA=PORTC=TRISC=ANSEL=PORTD=PORTE=TRISD=TRISE=ANSELH=0;
    TRISA=0xFF;
    lcd(0,0x38);
    lcd(0,0x0E);
    while(1)
    {
        if(RA0==1)
        {
            Floor=0;
        }
        if(RA1==1)
        {
            Floor=1;
        }
        if(RA2==1)
        {
            Floor=2;
        }
        if(RA3==1)
        {
            Floor=3;
        }
        if(RA4==1)
        {
            sensor=0;
            lcd(0,0x80);
            str("Floor: 0");
        }
        if(RA5==1)
        {
            sensor=1;
            lcd(0,0x80);
            str("Floor: 1");
        }
        if(RA6==1)
        {
            sensor=2;
            lcd(0,0x80);
            str("Floor: 2");
        }
        if(RA7==1)
        {
            sensor=3;
            lcd(0,0x80);
            str("Floor: 3");
        }
        if(Floor>sensor)
        {
            RC0=1;
            RC1=0;
            lcd(0,0x80);
            str("Lift goes upward");
        }
        if(Floor<sensor)
        {
            RC0=0;
            RC1=1;
            lcd(0,0x80);
            str("Lift goes downward");
        }
        if(Floor==sensor)
        {
            RC0=0;
            RC1=0;
            lcd(0,0x80);
            str("Lift stopped in floor");
        }
    }
    return;
}

