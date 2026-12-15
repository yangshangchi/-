/*
 * 示例_流水灯.c
 * 51单片机 P1口 8个LED 流水灯（共阴：高电平点亮）
 * 适用：Keil uVision4 / uVision5，C51
 * 用法：新建工程 -> 把本文件加入工程 -> 编译 -> 下载
 * 数据由 LED二进制工具 的 B8 宏模式生成：直接按二进制看亮灭
 */
#include <reg51.h>

/* B8宏：把8位二进制直接写进代码，编译时自动换算成字节
   例：B8(10101010) = 0xAA。必须写满8个0/1。 */
#define B8_OCT(x) ((unsigned char)(((x)&0x1UL)|(((x)>>2)&0x2UL)|(((x)>>4)&0x4UL)|(((x)>>6)&0x8UL)|(((x)>>8)&0x10UL)|(((x)>>10)&0x20UL)|(((x)>>12)&0x40UL)|(((x)>>14)&0x80UL)))
#define B8(x) B8_OCT(0##x##UL)

/* 编译期校验：宏不对会直接编译报错 */
typedef char B8_check_AA[(B8(10101010) == 0xAA) ? 1 : -1];
typedef char B8_check_FF[(B8(11111111) == 0xFF) ? 1 : -1];
typedef char B8_check_81[(B8(10000001) == 0x81) ? 1 : -1];

/* 流水灯数据：1=亮，0=灭，从左到右对应 P1.7 .. P1.0
   共阳开发板请把每一位取反，或用工具选「共阳」重新生成 */
unsigned char code led_table[] = {
    B8(10000000),
    B8(01000000),
    B8(00100000),
    B8(00010000),
    B8(00001000),
    B8(00000100),
    B8(00000010),
    B8(00000001),
    B8(00000010),
    B8(00000100),
    B8(00001000),
    B8(00010000),
    B8(00100000),
    B8(01000000)
};

#define LED_FRAME_COUNT 14

/* 粗略毫秒延时（按11.0592MHz估算，晶振不同请调整循环次数） */
void delay_ms(unsigned int ms)
{
    volatile unsigned int i;
    while (ms != 0)
    {
        ms--;
        for (i = 0; i < 110; i++)
        {
        }
    }
}

void main(void)
{
    unsigned char frame;
    P1 = 0x00; /* 初始全灭（共阴） */
    while (1)
    {
        for (frame = 0; frame < LED_FRAME_COUNT; frame++)
        {
            P1 = led_table[frame];
            delay_ms(150);
        }
    }
}
