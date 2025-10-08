#include <18F4520.h>
#use delay(crystal=20MHz)

#use i2c(Master, Fast=100000, sda=PIN_C4, scl=PIN_C3)
#include "Lib_I2C__LCD.c"

void main(){
   i2c_start();
   lcd_init(0x4E,20,4);
   lcd_backlight_led(ON);
   while(TRUE){
      lcd_gotoxy(9, 1);
      printf(lcd_putc, "TNUT");
      lcd_gotoxy(5, 2);
      printf(lcd_putc, "Khoa DIEN TU");
      lcd_gotoxy(8, 3);
      printf(lcd_putc, "Bo mon");
      lcd_gotoxy(1, 4);
      printf(lcd_putc, "CONG NGHE THONG TIN");
   }
}
