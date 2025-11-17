/**
 * @file lcd.c
 * @brief LCD显示屏驱动实现
 * @details 提供LCD屏幕的初始化、关闭和基本绘图功能
 * @author 女子学院项目组
 */

#include "lcd.h"
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

// LCD屏幕参数定义
#define LCD_WIDTH  800
#define LCD_HEIGHT 480
#define LCD_SIZE   (LCD_WIDTH * LCD_HEIGHT * 4)  // 4字节/像素
#define LCD_DEVICE "/dev/fb0"

/**
 * @brief 初始化LCD屏幕
 * @param lcd_fd 指向文件描述符的指针，用于保存LCD设备文件描述符
 * @return 成功返回屏幕映射内存空间的首地址，失败返回NULL
 * @note 调用者需要保存返回的指针用于后续绘图操作
 */
unsigned int* init_lcd(int* lcd_fd)
{
    // 打开LCD屏幕设备文件
    *lcd_fd = open(LCD_DEVICE, O_RDWR);
    if(*lcd_fd == -1)
    {
        perror("打开LCD设备失败");
        return NULL;
    }

    // 将LCD设备文件映射到内存空间，便于直接操作显存
    unsigned int* plcd = (unsigned int*)mmap(NULL, LCD_SIZE, 
                                           PROT_READ | PROT_WRITE, 
                                           MAP_SHARED, *lcd_fd, 0);
    if(plcd == MAP_FAILED)
    {
        perror("内存映射失败");
        close(*lcd_fd);
        return NULL;
    }
    
    return plcd;
}

/**
 * @brief 关闭LCD屏幕并释放资源
 * @param plcd 屏幕映射内存空间的首地址
 * @param lcd_fd LCD设备文件描述符
 * @note 程序退出前必须调用此函数释放资源
 */
void close_lcd(unsigned int* plcd, int lcd_fd)
{
    if(plcd != NULL)
    {
        // 解除内存映射
        munmap(plcd, LCD_SIZE);
    }
    
    if(lcd_fd >= 0)
    {
        // 关闭设备文件
        close(lcd_fd);
    }
}

/**
 * @brief 在屏幕上绘制一个像素点
 * @param x 像素点的X坐标 (0-799)
 * @param y 像素点的Y坐标 (0-479)
 * @param color 像素点的颜色值 (ARGB格式)
 * @param plcd 屏幕映射内存空间的首地址
 * @note 坐标超出范围时不进行绘制
 */
void display_point(int x, int y, unsigned int color, unsigned int* plcd)
{
    // 边界检查，防止越界访问
    if(x >= 0 && x < LCD_WIDTH && y >= 0 && y < LCD_HEIGHT)
    {
        *(plcd + y * LCD_WIDTH + x) = color;
    }
}

/**
 * @brief 将整个屏幕填充为指定颜色
 * @param plcd 屏幕映射内存空间的首地址
 * @param color 填充颜色值 (ARGB格式)
 * @note 使用memset优化性能
 */
void display_all(unsigned int* plcd, unsigned int color)
{
    // 使用循环填充整个屏幕
    int total_pixels = LCD_WIDTH * LCD_HEIGHT;
    for(int i = 0; i < total_pixels; i++)
    {
        plcd[i] = color;
    }
}

/**
 * @brief 绘制实心矩形
 * @param x 矩形左上角X坐标
 * @param y 矩形左上角Y坐标
 * @param w 矩形宽度（像素）
 * @param h 矩形高度（像素）
 * @param color 矩形填充颜色
 * @param plcd 屏幕映射内存空间的首地址
 */
void display_rec(int x, int y, int w, int h, unsigned int color, unsigned int* plcd)
{
    // 遍历矩形区域内的每个像素点
    for(int j = y; j < y + h; j++)
    {
        for(int i = x; i < x + w; i++)
        {
            display_point(i, j, color, plcd);
        }
    }
}

/**
 * @brief 绘制实心圆形
 * @param x 圆心X坐标
 * @param y 圆心Y坐标
 * @param r 圆的半径（像素）
 * @param color 圆的填充颜色
 * @param plcd 屏幕映射内存空间的首地址
 * @note 使用优化算法，只遍历圆的外接矩形区域
 */
void display_circle(int x, int y, int r, unsigned int color, unsigned int* plcd)
{
    // 优化：只遍历圆的外接矩形区域，而不是整个屏幕
    int x_min = (x - r < 0) ? 0 : x - r;
    int x_max = (x + r >= LCD_WIDTH) ? LCD_WIDTH - 1 : x + r;
    int y_min = (y - r < 0) ? 0 : y - r;
    int y_max = (y + r >= LCD_HEIGHT) ? LCD_HEIGHT - 1 : y + r;
    
    int r_squared = r * r;  // 预计算半径平方，避免重复计算
    
    for(int j = y_min; j <= y_max; j++)
    {
        for(int i = x_min; i <= x_max; i++)
        {
            int dx = i - x;
            int dy = j - y;
            if(dx * dx + dy * dy <= r_squared)
            {
                display_point(i, j, color, plcd);
            }
        }
    }
}

/**
 * @brief 清除指定区域（填充为黑色）
 * @param x 区域左上角X坐标
 * @param y 区域左上角Y坐标
 * @param w 区域宽度
 * @param h 区域高度
 * @param plcd 屏幕映射内存空间的首地址
 */
void clear_area(int x, int y, int w, int h, unsigned int* plcd)
{
    display_rec(x, y, w, h, 0x00000000, plcd);
}

/**
 * @brief 清除整个屏幕（填充为黑色）
 * @param plcd 屏幕映射内存空间的首地址
 */
void clear_screen(unsigned int* plcd)
{
    display_all(plcd, 0x00000000);
}
