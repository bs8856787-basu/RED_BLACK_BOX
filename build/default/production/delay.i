# 1 "delay.c"
# 1 "<built-in>" 1
# 1 "<built-in>" 3
# 288 "<built-in>" 3
# 1 "<command line>" 1
# 1 "<built-in>" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v2.31\\pic\\include\\language_support.h" 1 3
# 2 "<built-in>" 2
# 1 "delay.c" 2







# 1 "./delay.h" 1



void delay_ms(unsigned int ms);
void delay_us(unsigned int us);
# 8 "delay.c" 2


void delay_us(unsigned int us)
{
    volatile unsigned int i;

    while(us--)
    {
        for(i = 0; i < 2; i++);
    }
}

void delay_ms(unsigned int ms)
{
    volatile unsigned int i;

    while(ms--)
    {
        for(i = 0; i < 500; i++);
    }
}
