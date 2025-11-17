#include <stdio.h>
#include "uart.h"

#include <sys/types.h> // 此处三个头文件为open函数头文件
#include <sys/stat.h>
#include <fcntl.h>

#include <unistd.h> // write函数头文件

#include "font.h"
#include "lcd.h"

//mq2数据显示的位置（与gy39.c保持一致）
#define MQ2_DATE_X 500
#define MQ2_DATE_Y 350  // 第3行位置
#define COLOR_M  0xFFFFFFFF //mq2数据的颜色（白色）
#define DATE_BJ  0xFF000000 //数据背景板的颜色（黑色）

/**
 * display_gas_data: 显示气体数据到LCD
 */
void display_gas_data(int gas_value, unsigned int *plcd)
{
    // 清除气体数值区域
    display_rec(MQ2_DATE_X + 10, MQ2_DATE_Y, 95, 40, DATE_BJ, plcd);
    
    // 显示气体: "气体" + 数值
    draw_word_outline(MQ2_DATE_X - 70, MQ2_DATE_Y, 32, 32, qi_text_32, COLOR_M, 0xFFFFFF00, plcd);  // 气
    draw_word_outline(MQ2_DATE_X - 35, MQ2_DATE_Y, 32, 32, ti_text_32, COLOR_M, 0xFFFFFF00, plcd);  // 体
    show_num(MQ2_DATE_X + 10, MQ2_DATE_Y, gas_value, COLOR_M, plcd);
}

/**
 * get_mq2_once: 读取一次MQ2气体传感器数据
 * 返回值: 气体浓度值，失败返回-1
 */
int get_mq2_once(int mq2_fd, unsigned int *plcd)
{
    //需要发送的数据包
    unsigned char cmd[9] = {0xff,0x01,0x86,0x00,0x00,0x00,0x00,0x00,0x79};
    // 用于接受返回的数据包
    unsigned char buf[9] = {0};
    
    int wr = write(mq2_fd, cmd, 9);
    if(wr != 9) // 如果发送的不是9个那么再发
    {
        return -1;
    }
    
    //休眠等待响应
    usleep(200000); // 200ms
    
    //接受数据
    int re = read(mq2_fd, buf, 9);
    if(re == 9 && buf[0] == 0xff && buf[1] == 0x86)
    {
        int smoke = (buf[2] & 0xff) << 8 | (buf[3] & 0xff);
        printf("气体浓度 = %d\n", smoke);
        
        // 显示气体数据
        display_gas_data(smoke, plcd);
        
        if(smoke > 800)
        {
            printf("警告：气体浓度过高！\n");
        }
        
        return smoke;
    }
    else if(re != 9)
    {
        printf("MQ2读取错误\n");
    }
    
    return -1;
}

void get_mq2_data(unsigned int *plcd)
{   
    // 初始化蜂鸣器
    //init_beep();

    //初始化串口COM2
    int mq2_fd = init_uart(COM2,9600);
    if(mq2_fd == -1)
    {
        perror("初始化串口失败");
        return ;
    }
    printf("MQ2传感器初始化成功\n");

    while (1)
    {
        get_mq2_once(mq2_fd, plcd);
        sleep(2);
    }
}