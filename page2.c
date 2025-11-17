#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <linux/input.h>
#include "lcd.h"
#include "bmp.h"
#include "font.h"
#include "gy39.h"
#include "mq2.h"
#include "uart.h"

/**
 * 智能家居系统 - 第二页：传感器数据显示+开关灯控制
 * 功能：
 * 1. 左侧显示开关灯图片（可点击切换）
 * 2. 右侧显示传感器数据（温度、光照、气体）
 * 作者：女子学院项目组
 */

// 全局变量
unsigned int *g_plcd = NULL;  // LCD屏幕指针
bool light_on = false;        // 灯的状态：false=关，true=开
pthread_mutex_t light_mutex = PTHREAD_MUTEX_INITIALIZER;  // 互斥锁

// 开关灯图片位置
#define LIGHT_IMG_X 80
#define LIGHT_IMG_Y 110
#define LIGHT_IMG_WIDTH 300
#define LIGHT_IMG_HEIGHT 300

/**
 * 显示开关灯图片
 */
void display_light_image()
{
    pthread_mutex_lock(&light_mutex);
    
    if(light_on)
    {
        printf("显示开灯图片...\n");
        display_bmp("./on.bmp", LIGHT_IMG_X, LIGHT_IMG_Y, g_plcd);
    }
    else
    {
        printf("显示关灯图片...\n");
        display_bmp("./off.bmp", LIGHT_IMG_X, LIGHT_IMG_Y, g_plcd);
    }
    
    pthread_mutex_unlock(&light_mutex);
}

/**
 * 触摸事件处理线程
 */
void* touch_thread(void* arg)
{
    printf("触摸事件处理线程启动...\n");
    
    // 打开触摸屏设备
    int touch_fd = open("/dev/input/event0", O_RDONLY);
    if(touch_fd == -1)
    {
        perror("打开触摸屏设备失败");
        return NULL;
    }
    
    struct input_event ev;
    int touch_x = -1, touch_y = -1;
    bool touch_pressed = false;
    
    while(1)
    {
        // 读取触摸事件
        if(read(touch_fd, &ev, sizeof(ev)) != sizeof(ev))
        {
            continue;
        }
        
        // 获取触摸坐标
        if(ev.type == EV_ABS)
        {
            if(ev.code == ABS_X)
            {
                touch_x = ev.value * 800 / 1024;  // 转换为LCD坐标
            }
            else if(ev.code == ABS_Y)
            {
                touch_y = ev.value * 480 / 600;   // 转换为LCD坐标
            }
        }
        
        // 检测触摸按下和释放
        if(ev.type == EV_KEY && ev.code == BTN_TOUCH)
        {
            if(ev.value == 1)  // 按下
            {
                touch_pressed = true;
            }
            else if(ev.value == 0 && touch_pressed)  // 释放
            {
                touch_pressed = false;
                
                // 检查是否点击了开关灯图片区域
                if(touch_x >= LIGHT_IMG_X && touch_x <= LIGHT_IMG_X + LIGHT_IMG_WIDTH &&
                   touch_y >= LIGHT_IMG_Y && touch_y <= LIGHT_IMG_Y + LIGHT_IMG_HEIGHT)
                {
                    printf("检测到点击开关灯区域: (%d, %d)\n", touch_x, touch_y);
                    
                    // 切换灯的状态
                    pthread_mutex_lock(&light_mutex);
                    light_on = !light_on;
                    pthread_mutex_unlock(&light_mutex);
                    
                    // 更新显示
                    display_light_image();
                    
                    printf("灯的状态: %s\n", light_on ? "开" : "关");
                }
                
                touch_x = -1;
                touch_y = -1;
            }
        }
    }
    
    close(touch_fd);
    return NULL;
}

/**
 * 传感器数据采集线程
 */
void* sensor_thread(void* arg)
{
    printf("传感器数据采集线程启动...\n");
    
    // 初始化GY39传感器（COM3）
    printf("初始化GY39传感器...\n");
    int gy39_fd = init_uart(COM3, 9600);
    if(gy39_fd == -1)
    {
        perror("GY39传感器初始化失败");
        return NULL;
    }
    printf("GY39传感器初始化成功！\n");
    
    // 初始化MQ2传感器（COM2）
    printf("初始化MQ2气体传感器...\n");
    int mq2_fd = init_uart(COM2, 9600);
    if(mq2_fd == -1)
    {
        perror("MQ2传感器初始化失败");
        close_uart(gy39_fd);
        return NULL;
    }
    printf("MQ2传感器初始化成功！\n");
    
    // 初始化传感器数据结构
    gy39_data_t sensor_data = {0};
    
    // 数据采集循环
    int cycle = 0;
    while(1)
    {
        cycle++;
        printf("\n--- 采集周期 %d ---\n", cycle);
        
        // 读取温度数据（GY39模式2）
        printf("读取温度数据...\n");
        if(get_gy39_temp(g_plcd, &sensor_data, gy39_fd) == 0)
        {
            printf("温度读取成功: %.1f°C\n", sensor_data.temperature);
        }
        else
        {
            printf("温度读取失败\n");
        }
        
        sleep(1);
        
        // 读取光照数据（GY39模式1）
        printf("读取光照数据...\n");
        if(get_gy39_light(g_plcd, &sensor_data, gy39_fd) == 0)
        {
            printf("光照读取成功: %d lux\n", sensor_data.lux);
        }
        else
        {
            printf("光照读取失败\n");
        }
        
        sleep(1);
        
        // 读取气体数据（MQ2）
        printf("读取气体数据...\n");
        int gas_value = get_mq2_once(mq2_fd, g_plcd);
        if(gas_value >= 0)
        {
            printf("气体读取成功: %d\n", gas_value);
        }
        else
        {
            printf("气体读取失败\n");
        }
        
        sleep(2);
    }
    
    // 清理资源
    close_uart(gy39_fd);
    close_uart(mq2_fd);
    return NULL;
}

int main()
{
    printf("=== 智能家居系统 - 第二页 ===\n");
    printf("初始化LCD显示屏...\n");
    
    // 1. 初始化LCD显示屏
    int lcd_fd = 0;
    g_plcd = init_lcd(&lcd_fd);
    if(g_plcd == NULL)
    {
        printf("LCD初始化失败！\n");
        return -1;
    }
    
    printf("LCD初始化成功！\n");
    
    // 2. 清屏
    printf("清除屏幕...\n");
    clear_screen(g_plcd);
    printf("屏幕清除完成！\n");
    
    // 3. 显示背景图片
    printf("加载背景图片...\n");
    display_bmp("./1.bmp", 0, 0, g_plcd);
    printf("背景图片加载完成！\n");
    
    // 4. 显示"智能家居"标题 (64x64像素，居中显示)
    printf("显示'智能家居'标题...\n");
    
    int total_width = 64 * 4 + 20 * 3;
    int title_x = (800 - total_width) / 2;
    int title_y = 20;
    int spacing = 84;
    
    draw_word_outline(title_x, title_y, 64, 64, zhi_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(title_x + spacing, title_y, 64, 64, neng_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(title_x + spacing * 2, title_y, 64, 64, jia_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(title_x + spacing * 3, title_y, 64, 64, ju_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    
    printf("标题'智能家居'显示完成！\n");
    
    // 5. 初始化传感器显示界面
    init_sensor_display(g_plcd);
    
    // 6. 显示初始的关灯图片
    light_on = false;
    display_light_image();
    
    // 7. 创建触摸事件处理线程
    pthread_t touch_tid;
    if(pthread_create(&touch_tid, NULL, touch_thread, NULL) != 0)
    {
        perror("创建触摸线程失败");
        close_lcd(g_plcd, lcd_fd);
        return -1;
    }
    
    // 8. 创建传感器数据采集线程
    pthread_t sensor_tid;
    if(pthread_create(&sensor_tid, NULL, sensor_thread, NULL) != 0)
    {
        perror("创建传感器线程失败");
        pthread_cancel(touch_tid);
        close_lcd(g_plcd, lcd_fd);
        return -1;
    }
    
    printf("\n=== 系统启动成功 ===\n");
    printf("功能说明：\n");
    printf("- 点击左侧图片可以开关灯\n");
    printf("- 右侧实时显示传感器数据\n");
    printf("按Ctrl+C退出程序\n\n");
    
    // 9. 等待线程结束（实际上会一直运行）
    pthread_join(touch_tid, NULL);
    pthread_join(sensor_tid, NULL);
    
    // 10. 清理资源
    printf("正在关闭系统...\n");
    close_lcd(g_plcd, lcd_fd);
    printf("系统已关闭\n");
    
    return 0;
}
