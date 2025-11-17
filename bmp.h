/**
 * @file bmp.h
 * @brief BMP图片显示驱动接口
 * @details 支持24位和32位BMP图片的读取和显示
 *          支持正向和倒向存储的BMP图片
 * @author 女子学院项目组
 */

#ifndef __BMP_H__
#define __BMP_H__

/**
 * @brief 在LCD屏幕上显示BMP图片
 * @param bmp_path BMP图片文件路径
 * @param x 图片在屏幕上的起始X坐标
 * @param y 图片在屏幕上的起始Y坐标
 * @param plcd 屏幕映射内存空间的首地址
 * @note 支持24位和32位BMP图片，自动处理4字节对齐
 */
void display_bmp(const char* bmp_path, int x, int y, unsigned int* plcd);

#endif
