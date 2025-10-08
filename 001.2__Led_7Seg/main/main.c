#include <18F4520.h>
#fuses HS,NOWDT,NOPROTECT,NOLVP
#use delay(crystal=20MHz)

#define DS_PIN PIN_D2
#define SHCP_PIN PIN_D1
#define STCP_PIN PIN_D0

const unsigned char Code7Seg[] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90};
const unsigned char CodeNumber[] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};
const int32 powers[] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000};

void init(unsigned char data){
   output_low(SHCP_PIN);
   for(int i=0; i<8; i++){
      output_bit(DS_PIN, (data & 0x80) != 0);
      data <<= 1;
      output_high(SHCP_PIN);
      output_low(SHCP_PIN);
   }
}

void output(){
   output_low(SHCP_PIN);
   delay_us(5);
   output_high(STCP_PIN);
   output_low(STCP_PIN);
}

void Show_7Seg(int32 number){
   int8 a[8];
   int32 temp;
   int i;
   if (number > 99999999) number = 99999999;
   for(i = 0; i < 8; i++){
      temp = number / powers[i];
      a[i] = temp % 10;
   }
   for (i = 0; i < 8; i++){
      init(CodeNumber[i]);
      init(Code7Seg[a[7-i]]);
      output();
      delay_ms(1);
   }
}

void main(){
   set_tris_d(0);
   while(TRUE){
      Show_7Seg(92012345);
   }
}
