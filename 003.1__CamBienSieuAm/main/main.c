#include <18F4520.h>
#device ADC=10
#use delay(crystal=20MHz)

#use i2c(Master, Fast=100000, sda=PIN_C4, scl=PIN_C3)
#include <Lib_I2C__LCD.c>
#define TRIG PIN_B0
#define ECHO PIN_B1

unsigned long pulse_in_high(int1 pin){
    unsigned long time = 0;
    while(!input(pin));
    set_timer1(0);
    while(input(pin));
    time = get_timer1();
    return time;
}

unsigned long get_distance_cm(){
    unsigned long t_count;
    unsigned long time_us;
    unsigned long distance;
    output_low(TRIG);
    delay_us(2);
    output_high(TRIG);
    delay_us(10);
    output_low(TRIG);
    t_count = pulse_in_high(ECHO);
    time_us = t_count * 0.2;
    distance = time_us / 58;
    return distance;
}

void main(){
    unsigned long dist;
    setup_timer_1(T1_INTERNAL);
    i2c_start();
    lcd_init(0x4E,20,4);
    lcd_backlight_led(ON);
    output_low(TRIG);
    while(TRUE){
        dist = get_distance_cm();
        lcd_gotoxy(1,1);
        printf(lcd_putc,"Dist=%lu cm   ", dist);
        delay_ms(200);
    }
}
