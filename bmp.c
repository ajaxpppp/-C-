/**
 * @file bmp.c
 * @brief BMP图片显示驱动实现
 * @details 支持24位和32位BMP图片的读取和显示
 *          支持正向和倒向存储的BMP图片
 * @author 女子学院项目组
 */

#include "bmp.h"
#include "lcd.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// BMP文件头信息偏移量
#define BMP_WIDTH_OFFSET  0x12  ///< 图片宽度在文件中的偏移
#define BMP_HEIGHT_OFFSET 0x16  ///< 图片高度在文件中的偏移
#define BMP_DEPTH_OFFSET  0x1C  ///< 色深在文件中的偏移
#define BMP_DATA_OFFSET   0x36  ///< 像素数据在文件中的偏移

/**
 * @brief 在LCD屏幕上显示BMP图片
 * @param bmp_path BMP图片文件路径
 * @param x 图片在屏幕上的起始X坐标
 * @param y 图片在屏幕上的起始Y坐标
 * @param plcd 屏幕映射内存空间的首地址
 * @note 支持24位和32位BMP图片，自动处理4字节对齐
 */
void display_bmp(const char* bmp_path, int x, int y, unsigned int* plcd)
{
    // 1. 打开BMP图片文件
    int bmp_fd = open(bmp_path, O_RDONLY);
    if(bmp_fd == -1)
    {
        perror("打开BMP文件失败");
        return;
    }
    
    // 2. 读取BMP文件头信息：宽度、高度、色深
    int width = 0;
    lseek(bmp_fd, BMP_WIDTH_OFFSET, SEEK_SET);
    read(bmp_fd, &width, 4);
    
    int height = 0;
    lseek(bmp_fd, BMP_HEIGHT_OFFSET, SEEK_SET);
    read(bmp_fd, &height, 4);
    
    short depth = 0;
    lseek(bmp_fd, BMP_DEPTH_OFFSET, SEEK_SET);
    read(bmp_fd, &depth, 2);
    // 3. 计算像素数据大小（BMP格式要求4字节对齐）
    int line_valid_bytes = abs(width) * depth / 8;  // 每行有效字节数
    int padding = 0;  // 填充字节数
    if(line_valid_bytes % 4)
    {
        padding = 4 - (line_valid_bytes % 4);
    }
    int line_bytes = line_valid_bytes + padding;  // 每行实际字节数
    int total_bytes = line_bytes * abs(height);   // 总字节数
    // 4. 分配内存并读取像素数据
    unsigned char *pixel_data = (unsigned char*)malloc(total_bytes);
    if(pixel_data == NULL)
    {
        perror("内存分配失败");
        close(bmp_fd);
        return;
    }
    
    lseek(bmp_fd, BMP_DATA_OFFSET, SEEK_SET);
    read(bmp_fd, pixel_data, total_bytes);
    // 5. 解析像素数据并显示到屏幕
    unsigned char a, r, g, b;  // ARGB颜色分量
    unsigned int color;        // 组合后的颜色值
    int byte_index = 0;        // 像素数据索引
    
    for(int cy = 0; cy < abs(height); cy++)
    {
        for(int cx = 0; cx < abs(width); cx++)
        {
            // 读取BGR(A)颜色分量（BMP格式为BGR顺序）
            b = pixel_data[byte_index++];
            g = pixel_data[byte_index++];
            r = pixel_data[byte_index++];
            
            if(depth == 32)
            {
                a = pixel_data[byte_index++];  // 32位图片有透明度
            }
            else
            {
                a = 0x00;  // 24位图片无透明度
            }
            
            // 组合成ARGB格式的颜色值
            color = b | (g << 8) | (r << 16) | (a << 24);
            
            // 根据BMP存储方向计算屏幕坐标
            int screen_x, screen_y;
            if(width > 0 && height > 0)
            {
                // 正向宽度，正向高度（倒序存储）
                screen_x = cx;
                screen_y = abs(height) - cy - 1;
            }
            else if(width > 0 && height < 0)
            {
                // 正向宽度，负向高度（正序存储）
                screen_x = cx;
                screen_y = cy;
            }
            else if(width < 0 && height > 0)
            {
                // 负向宽度，正向高度
                screen_x = abs(width) - 1 - cx;
                screen_y = abs(height) - 1 - cy;
            }
            else  // width < 0 && height < 0
            {
                // 负向宽度，负向高度
                screen_x = abs(width) - 1 - cx;
                screen_y = cy;
            }
            
            // 加上偏移量并显示像素
            display_point(screen_x + x, screen_y + y, color, plcd);
        }
        // 跳过每行的填充字节
        byte_index += padding;
    }
    
    // 6. 清理资源
    free(pixel_data);
    close(bmp_fd);
}
