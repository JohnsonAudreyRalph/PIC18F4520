#include <18F4520.h>
#use delay(crystal=20MHz)

#define SH_CP(x)     output_bit(PIN_D1, x)
#define ST_CP(x)     output_bit(PIN_D0, x)
#define DS(x)        output_bit(PIN_D2, x)
#define XungDich     {SH_CP(0); SH_CP(1);}
#define XungChot     {ST_CP(0); ST_CP(1);}

void HC595_Init(void){
   output_low(PIN_C0);
    output_low(PIN_C1);
    output_low(PIN_C2);
   set_tris_c(0b00000000);
}

void HC595_Outs(unsigned char Data[], unsigned char size){
    for (unsigned char i = 0; i < size; i++) {
        for (unsigned char j = 0; j < 8; j++) {
            DS((Data[i] >> (7 - j)) & 1);
            XungDich;
        }
    }
    XungChot;
}

void LED_SangDan_TraiSangPhai(unsigned int delay_ms){
   unsigned char Data[2] = {0x00, 0x00};
   for (int i = 0; i < 16; i++) {
      if (i < 8) {
         Data[1] |= (1 << i);
      } else {
         Data[0] |= (1 << (i - 8));
      }
      HC595_Outs(Data, 2);
      delay_ms(delay_ms);
   }
}

void LED_SangDan_PhaiSangTrai(unsigned int delay_ms){
   unsigned char Data[2] = {0x00, 0x00};
   for (int i = 0; i < 16; i++) {
      if (i < 8) {
         Data[0] |= (1 << (7 - i));
      } else {
         Data[1] |= (1 << (15 - i));
      }
      HC595_Outs(Data, 2);
      delay_ms(delay_ms);
   }
}

void main(){
   HC595_Init();
   while(TRUE)
   {
      LED_SangDan_PhaiSangTrai(200);
      unsigned char Data[2] = {0x00, 0x00};
      HC595_Outs(Data, 2);
      delay_ms(500);
   }
}
