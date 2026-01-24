#include <reg51.h>
#include "lcd.c"


#define lcd_data P2

sbit rs=P0^0;
sbit rw=P0^1;
sbit en=P0^2;



int main()
{
    unsigned int j;
    lcd_init();
    while(1) {
        cmd(0x80);
        show("   Welcome To   ");
        cmd(0xc0);
        show(" EMBETRONICX.COM");

        for(j=0; j<30000; j++);
        cmd(0x01);
        for(j=0; j<30000; j++);
    }
}