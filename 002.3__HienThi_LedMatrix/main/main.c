#include <18F4520.h>
#use delay(crystal=20MHz)
#include "Lib_MAX7219_LedMatrix.c"

void main() {
   delay_ms(500);
   MAX7219_init();
   MAX7219_ClearAll();
   delay_ms(500);
   while (TRUE) {
      MAX7219_Show(1, 'Y');
      MAX7219_Show(2, 'Z');
      MAX7219_Show(3, 'X');
      delay_ms(2000);
      MAX7219_ClearAll();
      delay_ms(500);
   }
}
