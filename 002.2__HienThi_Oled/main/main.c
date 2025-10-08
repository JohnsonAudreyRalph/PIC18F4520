#include <18F4520.h>
#use delay(crystal=20MHz)

#use I2C(MASTER, SDA=PIN_C4, SCL=PIN_C3, SLOW)
#include "Lib_I2C__Oled.c"

void main(){
   Oled_init();
   Oled_clear();
   Oled_gotoxy(55, 0);
   char label_1[] = "Bo mon";
   Oled_print(label_1);
   Oled_gotoxy(5, 3);
   char label_2[] = "CONG NGHE THONG TIN";
   Oled_print(label_2);
}
