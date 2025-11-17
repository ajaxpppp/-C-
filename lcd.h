/**
 * @file lcd.h
 * @brief LCD显示屏驱动接口
 * @details 提供LCD屏幕的初始化、关闭和基本绘图功能
 *          支持800x480分辨率的LCD屏幕
 * @author 女子学院项目组
 */

#ifndef __LCD_H__
#define __LCD_H__

/**
 * @brief 初始化LCD屏幕
 * @param lcd_fd 指向文件描述符的指针，用于保存LCD设备文件描述符
 * @return 成功返回屏幕映射内存空间的首地址，失败返回NULL
 */
unsigned int* init_lcd(int* lcd_fd);

/**
 * @brief 关闭LCD屏幕并释放资源
 * @param plcd 屏幕映射内存空间的首地址
 * @param lcd_fd LCD设备文件描述符
 */
void close_lcd(unsigned int* plcd, int lcd_fd);

/**
 * @brief 在屏幕上绘制一个像素点
 * @param x 像素点的X坐标 (0-799)
 * @param y 像素点的Y坐标 (0-479)
 * @param color 像素点的颜色值 (ARGB格式)
 * @param plcd 屏幕映射内存空间的首地址
 */
void display_point(int x, int y, unsigned int color, unsigned int* plcd);

/**
 * @brief 将整个屏幕填充为指定颜色
 * @param plcd 屏幕映射内存空间的首地址
 * @param color 填充颜色值 (ARGB格式)
 */
void display_all(unsigned int* plcd, unsigned int color);

/**
 * @brief 绘制实心矩形
 * @param x 矩形左上角X坐标
 * @param y 矩形左上角Y坐标
 * @param w 矩形宽度（像素）
 * @param h 矩形高度（像素）
 * @param color 矩形填充颜色
 * @param plcd 屏幕映射内存空间的首地址
 */
void display_rec(int x, int y, int w, int h, unsigned int color, unsigned int* plcd);

/**
 * @brief 绘制实心圆形
 * @param x 圆心X坐标
 * @param y 圆心Y坐标
 * @param r 圆的半径（像素）
 * @param color 圆的填充颜色
 * @param plcd 屏幕映射内存空间的首地址
 */
void display_circle(int x, int y, int r, unsigned int color, unsigned int* plcd);

/**
 * @brief 清除指定区域（填充为黑色）
 * @param x 区域左上角X坐标
 * @param y 区域左上角Y坐标
 * @param w 区域宽度
 * @param h 区域高度
 * @param plcd 屏幕映射内存空间的首地址
 */
void clear_area(int x, int y, int w, int h, unsigned int* plcd);

/**
 * @brief 清除整个屏幕（填充为黑色）
 * @param plcd 屏幕映射内存空间的首地址
 */
void clear_screen(unsigned int* plcd);

#endif
