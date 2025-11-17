#include "gy39.h"
#include "lcd.h"
#include "font.h"
#include "uart.h"
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// 显示位置定义 - 右侧垂直排列（三行数据）
#define DATA_START_X    500     // 数据区域起始X坐标(右半侧)
#define DATA_START_Y    150     // 数据区域起始Y坐标
#define DATA_SPACING    100     // 数据行间距

#define TEMP_X      DATA_START_X      // 温度显示X坐标
#define TEMP_Y      DATA_START_Y      // 温度显示Y坐标（第1行）
#define LIGHT_X     DATA_START_X      // 光照显示X坐标
#define LIGHT_Y     (DATA_START_Y + DATA_SPACING)     // 光照显示Y坐标（第2行）
#define GAS_X       DATA_START_X      // 气体显示X坐标
#define GAS_Y       (DATA_START_Y + DATA_SPACING * 2) // 气体显示Y坐标（第3行）

// 颜色定义
#define COLOR_DATA      0xFFFFFFFF  // 白色 - 数据(在背景图上更清晰)
#define COLOR_BG        0xFFFFFFFF  // 白色 - 背景

/**
 * init_sensor_display: 初始化传感器数据显示界面
 * 注意:标题已在main.c中显示,这里不再重复显示
 */
void init_sensor_display(unsigned int* plcd)
{
    // 不需要清屏,保留main.c中显示的标题
    // 只清除数据显示区域
    printf("传感器显示界面初始化完成\n");
}

/**
 * display_sensor_data: 显示传感器数据到LCD（已废弃，保留用于兼容性）
 * 注意：此函数已被display_temp_data和display_light_data替代
 */
void display_sensor_data(gy39_data_t* data, unsigned int* plcd)
{
    // 此函数已废弃，不再使用
    // 新版本使用display_temp_data和display_light_data分别显示
}

/**
 * parse_data: 解析GY39传感器数据
 */
void parse_data(unsigned char buf[], gy39_data_t* data, unsigned int* plcd)
{
    // buf[0]=0x5a, buf[1]=0x5a
    if(buf[2] == 0x15) // 光照数据模式
    {
        // 解析光照强度
        data->lux = (buf[4]<<24) | (buf[5]<<16) | (buf[6]<<8) | buf[7];
        data->lux = data->lux / 100;
        printf("光照强度: %d lux\n", data->lux);
    }
    else if(buf[2] == 0x45) // 温湿度气压海拔模式
    {
        // 解析温度 (第4-5字节) - 有符号16位整数
        short temp_raw = (short)((buf[4]<<8) | buf[5]);
        data->temperature = temp_raw / 100.0f;
        
        // 解析气压 (第6-9字节) - 传感器返回Pa,转换为kPa
        unsigned int pressure_raw = (buf[6]<<24) | (buf[7]<<16) | (buf[8]<<8) | buf[9];
        data->pressure = pressure_raw / 100000.0f;  // Pa转kPa: 除以100000
        
        // 解析湿度 (第10-11字节)
        int humidity_raw = (buf[10]<<8) | buf[11];
        data->humidity = humidity_raw / 100.0f;
        
        // 解析海拔 (第12-13字节) - 无符号16位整数,单位mm,需要除以1000转为m
        unsigned short altitude_raw = (buf[12]<<8) | buf[13];
        data->altitude = altitude_raw / 1000.0f;
        
        printf("温度: %.1f°C, 气压: %.1f kPa, 湿度: %.1f%%, 海拔: %.0fm\n", 
               data->temperature, data->pressure, data->humidity, data->altitude);
        
        // 显示数据到LCD
        display_sensor_data(data, plcd);
    }
    else
    {
        printf("未知数据类型: %d\n", buf[2]);
    }
}

/**
 * get_gy39_data: 获取GY39传感器数据并显示
 */
void get_gy39_data(unsigned int* plcd)
{
    // 初始化显示界面
    init_sensor_display(plcd);
    
    // 初始化传感器数据结构
    gy39_data_t sensor_data = {0};
    
    // 1.打开串口文件并初始化
    int gy39_fd = init_uart(COM3, 9600);
    if(gy39_fd == -1)
    {
        perror("串口初始化失败");
        return;
    }
    
    printf("GY39传感器初始化成功，开始读取数据...\n");
    
    // 2.循环读取传感器数据
    while(1)
    {
        // 发送获取温湿度气压海拔数据的命令
        unsigned char cmd[3] = {0xa5, 0x82, 0x27}; // 获取温湿度气压海拔
        int wr = write(gy39_fd, cmd, 3);
        if(wr == -1)
        {
            perror("发送命令失败");
            close_uart(gy39_fd);
            return;
        }
        
        // 读取数据
        unsigned char re_gy39_data[32] = {0};
        unsigned char ch = 0;
        
        // 寻找帧头 0x5a 0x5a
        while(1)
        {
            do {
                if(read(gy39_fd, &ch, 1) <= 0) continue;
            } while(ch != 0x5a);
            
            // 读取第二个帧头字节
            if(read(gy39_fd, &ch, 1) <= 0) continue;
            if(ch != 0x5a) continue;
            
            // 找到完整帧头
            re_gy39_data[0] = 0x5a;
            re_gy39_data[1] = 0x5a;
            
            // 读取数据类型
            if(read(gy39_fd, &re_gy39_data[2], 1) <= 0) continue;
            
            // 读取数据长度
            if(read(gy39_fd, &re_gy39_data[3], 1) <= 0) continue;
            
            int len = re_gy39_data[3];
            
            // 读取数据内容
            for(int i = 0; i < len; i++)
            {
                if(read(gy39_fd, &re_gy39_data[4+i], 1) <= 0) break;
            }
            
            // 读取校验和
            if(read(gy39_fd, &re_gy39_data[4+len], 1) <= 0) continue;
            
            // 解析并显示数据
            parse_data(re_gy39_data, &sensor_data, plcd);
            
            // 延时1秒后继续读取
            sleep(1);
            break;
        }
    }
    
    // 关闭串口
    close_uart(gy39_fd);
}

/**
 * display_temp_data: 显示温度数据到LCD（第1行）
 */
void display_temp_data(gy39_data_t* data, unsigned int* plcd)
{
    // 清除温度数值区域
    display_rec(TEMP_X + 10, TEMP_Y, 75, 40, 0xFF000000, plcd);
    
    // 显示温度: "温度" + 数值 + "℃"
    draw_word_outline(TEMP_X - 70, TEMP_Y, 32, 32, wen_text_32, COLOR_DATA, 0xFFFFFF00, plcd);  // 温
    draw_word_outline(TEMP_X - 35, TEMP_Y, 32, 32, du_text_32, COLOR_DATA, 0xFFFFFF00, plcd);   // 度
    show_float(TEMP_X + 10, TEMP_Y, data->temperature, 1, COLOR_DATA, plcd);
    draw_word_outline(TEMP_X + 90, TEMP_Y, 32, 32, celsius_text_32, COLOR_DATA, 0xFFFFFF00, plcd);  // ℃
}

/**
 * display_light_data: 显示光照数据到LCD（第2行）
 */
void display_light_data(gy39_data_t* data, unsigned int* plcd)
{
    // 清除光照数值区域
    display_rec(LIGHT_X + 10, LIGHT_Y, 95, 40, 0xFF000000, plcd);
    
    // 显示光照: "光照" + 数值
    draw_word_outline(LIGHT_X - 70, LIGHT_Y, 32, 32, guang_text_32, COLOR_DATA, 0xFFFFFF00, plcd);  // 光
    draw_word_outline(LIGHT_X - 35, LIGHT_Y, 32, 32, zhao_text_32, COLOR_DATA, 0xFFFFFF00, plcd);   // 照
    show_num(LIGHT_X + 10, LIGHT_Y, data->lux, COLOR_DATA, plcd);
}

/**
 * get_gy39_light: 获取GY39光照强度数据（模式1）
 */
int get_gy39_light(unsigned int* plcd, gy39_data_t* data, int gy39_fd)
{
    printf("[DEBUG] get_gy39_light: 开始获取光照数据, fd=%d\n", gy39_fd);
    
    // 发送获取光照强度的命令（模式1）
    unsigned char cmd[3] = {0xa5, 0x81, 0x26}; // 只获取光照强度
    int wr = write(gy39_fd, cmd, 3);
    if(wr == -1)
    {
        perror("发送光照命令失败");
        printf("[ERROR] get_gy39_light: write失败\n");
        return -1;
    }
    printf("[DEBUG] get_gy39_light: 发送命令成功, 写入%d字节\n", wr);
    
    // 等待传感器响应
    usleep(100000); // 100ms
    
    // 读取数据（9个字节）
    unsigned char buf[9] = {0};
    unsigned char ch = 0;
    
    // 寻找帧头 0x5a 0x5a
    int timeout = 0;
    while(timeout < 100)
    {
        if(read(gy39_fd, &ch, 1) <= 0) 
        {
            timeout++;
            usleep(10000); // 10ms
            continue;
        }
        
        if(ch != 0x5a) continue;
        
        // 读取第二个帧头字节
        if(read(gy39_fd, &ch, 1) <= 0) continue;
        if(ch != 0x5a) continue;
        
        // 找到完整帧头
        buf[0] = 0x5a;
        buf[1] = 0x5a;
        
        // 读取剩余7个字节
        int total_read = 0;
        while(total_read < 7)
        {
            int n = read(gy39_fd, &buf[2 + total_read], 7 - total_read);
            if(n > 0) total_read += n;
        }
        
        // 验证数据类型
        if(buf[2] == 0x15) // 光照数据
        {
            // 解析光照强度
            data->lux = (buf[4]<<24) | (buf[5]<<16) | (buf[6]<<8) | buf[7];
            data->lux = data->lux / 100;
            printf("光照强度: %d lux\n", data->lux);
            
            // 显示光照数据
            display_light_data(data, plcd);
            printf("[DEBUG] get_gy39_light: 成功获取光照数据\n");
            return 0;
        }
        else
        {
            printf("[ERROR] get_gy39_light: 数据类型错误, buf[2]=0x%02x (期望0x15)\n", buf[2]);
        }
    }
    
    printf("[ERROR] get_gy39_light: 超时，未找到有效帧头\n");
    return -1;
}

/**
 * get_gy39_temp: 获取GY39温度数据（模式2）
 */
int get_gy39_temp(unsigned int* plcd, gy39_data_t* data, int gy39_fd)
{
    printf("[DEBUG] get_gy39_temp: 开始获取温度数据, fd=%d\n", gy39_fd);
    
    // 发送获取温湿度气压海拔数据的命令（模式2）
    unsigned char cmd[3] = {0xa5, 0x82, 0x27};
    int wr = write(gy39_fd, cmd, 3);
    if(wr == -1)
    {
        perror("发送温度命令失败");
        printf("[ERROR] get_gy39_temp: write失败\n");
        return -1;
    }
    printf("[DEBUG] get_gy39_temp: 发送命令成功, 写入%d字节\n", wr);
    
    // 等待传感器响应
    usleep(100000); // 100ms
    
    // 读取数据（15个字节）
    unsigned char buf[15] = {0};
    unsigned char ch = 0;
    
    // 寻找帧头 0x5a 0x5a
    int timeout = 0;
    while(timeout < 100)
    {
        if(read(gy39_fd, &ch, 1) <= 0) 
        {
            timeout++;
            usleep(10000); // 10ms
            continue;
        }
        
        if(ch != 0x5a) continue;
        
        // 读取第二个帧头字节
        if(read(gy39_fd, &ch, 1) <= 0) continue;
        if(ch != 0x5a) continue;
        
        // 找到完整帧头
        buf[0] = 0x5a;
        buf[1] = 0x5a;
        
        // 读取剩余13个字节
        int total_read = 0;
        while(total_read < 13)
        {
            int n = read(gy39_fd, &buf[2 + total_read], 13 - total_read);
            if(n > 0) total_read += n;
        }
        
        // 验证数据类型
        if(buf[2] == 0x45) // 温湿度气压海拔数据
        {
            // 解析温度 (第4-5字节)
            short temp_raw = (short)((buf[4]<<8) | buf[5]);
            data->temperature = temp_raw / 100.0f;
            
            printf("温度: %.1f°C\n", data->temperature);
            
            // 显示温度数据
            display_temp_data(data, plcd);
            printf("[DEBUG] get_gy39_temp: 成功获取温度数据\n");
            return 0;
        }
        else
        {
            printf("[ERROR] get_gy39_temp: 数据类型错误, buf[2]=0x%02x (期望0x45)\n", buf[2]);
        }
    }
    
    printf("[ERROR] get_gy39_temp: 超时，未找到有效帧头\n");
    return -1;
}
