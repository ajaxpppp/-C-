#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <linux/input.h>
#include <stdlib.h>
#include "lcd.h"
#include "bmp.h"
#include "font.h"
#include "gy39.h"
#include "mq2.h"
#include "uart.h"

/**
 * 智能家居系统 - 主程序
 * 功能：整合两个页面，通过上下滑动切换
 * - 第一页：小组成员展示
 * - 第二页：传感器数据+开关灯控制
 * 作者：女子学院项目组
 */

// 页面枚举
typedef enum {
    PAGE_1 = 1,  // 第一页：小组成员展示
    PAGE_2 = 2   // 第二页：传感器数据+开关灯
} PageType;

// 全局变量
unsigned int *g_plcd = NULL;      // LCD屏幕指针
int g_lcd_fd = 0;                 // LCD文件描述符
PageType current_page = PAGE_1;   // 当前页面
bool light_on = false;            // 灯的状态
pthread_mutex_t page_mutex = PTHREAD_MUTEX_INITIALIZER;  // 页面切换互斥锁
pthread_mutex_t light_mutex = PTHREAD_MUTEX_INITIALIZER; // 灯状态互斥锁
pthread_cond_t page_cond = PTHREAD_COND_INITIALIZER;     // 页面切换条件变量

// 传感器相关
int gy39_fd = -1;
int mq2_fd = -1;
bool sensor_running = false;
volatile bool stop_sensor_now = false;  // 立即停止传感器采集标志

// 开关灯图片位置
#define LIGHT_IMG_X 80
#define LIGHT_IMG_Y 110
#define LIGHT_IMG_WIDTH 300
#define LIGHT_IMG_HEIGHT 300

/**
 * 显示标题"智能家居"
 */
void display_title()
{
    int total_width = 64 * 4 + 20 * 3;
    int title_x = (800 - total_width) / 2;
    int title_y = 20;
    int spacing = 84;
    
    draw_word_outline(title_x, title_y, 64, 64, zhi_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(title_x + spacing, title_y, 64, 64, neng_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(title_x + spacing * 2, title_y, 64, 64, jia_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(title_x + spacing * 3, title_y, 64, 64, ju_text_64, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
}

/**
 * 清除传感器数据显示区域
 * 用于切换到第一页时清除第二页的传感器数据残留
 */
void clear_sensor_area()
{
    // 清除右侧传感器数据显示区域（X=400-800, Y=100-400）
    for(int y = 100; y < 400; y++)
    {
        for(int x = 400; x < 800; x++)
        {
            *(g_plcd + y * 800 + x) = 0x00000000;  // 黑色
        }
    }
}

/**
 * 显示第一页：小组成员展示
 */
void display_page1()
{
    printf("\n=== 切换到第一页：小组成员展示 ===\n");
    
    // 立即停止传感器采集
    pthread_mutex_lock(&page_mutex);
    stop_sensor_now = true;
    pthread_cond_broadcast(&page_cond);  // 唤醒所有等待的传感器线程
    pthread_mutex_unlock(&page_mutex);
    
    // 短暂延迟，让传感器线程有时间停止
    usleep(100000);  // 0.1秒
    
    // 清屏
    clear_screen(g_plcd);
    
    // 清除传感器数据显示区域（防止第二页数据残留）
    clear_sensor_area();
    
    // 显示背景
    display_bmp("./1.bmp", 0, 0, g_plcd);
    
    // 显示标题
    display_title();
    
    // 显示三张小组成员照片
    int photo_width = 150;
    int photo_height = 200;
    int photo_y = 130;
    
    int photo_x1 = 88;
    int photo_x2 = 326;
    int photo_x3 = 564;
    
    display_bmp("./aj.bmp", photo_x1, photo_y, g_plcd);
    display_bmp("./jch.bmp", photo_x2, photo_y, g_plcd);
    display_bmp("./lyx.bmp", photo_x3, photo_y, g_plcd);
    
    // 显示小组成员编号和姓名
    int name_y = photo_y + photo_height + 15;
    int char_spacing = 52;
    
    // 1. 沈俊
    int name1_width = 48 + 30 + 48 * 2;  // 174px (只有2个汉字)
    int name1_x = photo_x1 + (photo_width - name1_width) / 2;
    
    draw_word_outline(name1_x, name_y, 48, 48, num1_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(name1_x + 36, name_y, 48, 48, dot_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(name1_x + 78, name_y, 48, 48, an_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 沈
    draw_word_outline(name1_x + 78 + char_spacing, name_y, 48, 48, jia_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 俊
    
    // 2. 贾俊杰
    int name2_width = 48 + 30 + 48 * 3;
    int name2_x = photo_x2 + (photo_width - name2_width) / 2;
    
    draw_word_outline(name2_x, name_y, 48, 48, num2_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(name2_x + 36, name_y, 48, 48, dot_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(name2_x + 78, name_y, 48, 48, jiang_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 贾
    draw_word_outline(name2_x + 78 + char_spacing, name_y, 48, 48, chang_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 俊
    draw_word_outline(name2_x + 78 + char_spacing * 2, name_y, 48, 48, hong_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 杰
    
    // 3. 汤武雄
    int name3_width = 48 + 30 + 48 * 3;
    int name3_x = photo_x3 + (photo_width - name3_width) / 2;
    
    draw_word_outline(name3_x, name_y, 48, 48, num3_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(name3_x + 36, name_y, 48, 48, dot_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);
    draw_word_outline(name3_x + 78, name_y, 48, 48, ling_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 汤
    draw_word_outline(name3_x + 78 + char_spacing, name_y, 48, 48, yu_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 武
    draw_word_outline(name3_x + 78 + char_spacing * 2, name_y, 48, 48, xiang_text_48, 0xFFFFFFFF, 0xFFFFFF00, g_plcd);  // 雄
    
    printf("第一页显示完成！\n");
}

/**
 * 显示开关灯图片
 */
void display_light_image()
{
    pthread_mutex_lock(&light_mutex);
    
    if(light_on)
    {
        display_bmp("./on.bmp", LIGHT_IMG_X, LIGHT_IMG_Y, g_plcd);
    }
    else
    {
        display_bmp("./off.bmp", LIGHT_IMG_X, LIGHT_IMG_Y, g_plcd);
    }
    
    pthread_mutex_unlock(&light_mutex);
}

/**
 * 显示第二页：传感器数据+开关灯控制
 */
void display_page2()
{
    printf("\n=== 切换到第二页：传感器数据+开关灯控制 ===\n");
    
    // 清除停止标志，允许传感器采集
    pthread_mutex_lock(&page_mutex);
    stop_sensor_now = false;
    pthread_cond_broadcast(&page_cond);  // 唤醒传感器线程
    pthread_mutex_unlock(&page_mutex);
    
    // 清屏
    clear_screen(g_plcd);
    
    // 显示背景
    display_bmp("./1.bmp", 0, 0, g_plcd);
    
    // 显示标题
    display_title();
    
    // 初始化传感器显示界面
    init_sensor_display(g_plcd);
    
    // 显示开关灯图片
    display_light_image();
    
    printf("第二页显示完成！\n");
}

/**
 * GY39传感器数据采集线程（温度+光照）
 * 温度和光照使用同一个传感器的不同模式，必须顺序采集
 */
void* gy39_thread(void* arg)
{
    printf("GY39传感器数据采集线程启动...\n");
    
    gy39_data_t sensor_data = {0};
    
    while(sensor_running)
    {
        pthread_mutex_lock(&page_mutex);
        PageType page = current_page;
        bool should_stop = stop_sensor_now;
        pthread_mutex_unlock(&page_mutex);
        
        // 如果收到停止信号，立即休眠
        if(should_stop)
        {
            usleep(100000);  // 0.1秒
            continue;
        }
        
        // 只在第二页时采集数据
        if(page == PAGE_2 && gy39_fd != -1)
        {
            printf("[DEBUG] GY39线程: 开始采集数据, gy39_fd=%d\n", gy39_fd);
            
            // 先采集温度数据（模式2）
            pthread_mutex_lock(&page_mutex);
            if(current_page == PAGE_2 && !stop_sensor_now)
            {
                pthread_mutex_unlock(&page_mutex);
                printf("[DEBUG] GY39线程: 调用get_gy39_temp\n");
                int ret = get_gy39_temp(g_plcd, &sensor_data, gy39_fd);
                if(ret != 0)
                {
                    printf("[ERROR] GY39线程: get_gy39_temp失败, ret=%d\n", ret);
                }
            }
            else
            {
                pthread_mutex_unlock(&page_mutex);
                continue;
            }
            
            // 检查是否需要停止
            pthread_mutex_lock(&page_mutex);
            should_stop = stop_sensor_now;
            pthread_mutex_unlock(&page_mutex);
            if(should_stop) continue;
            
            sleep(1);  // 等待1秒
            
            // 再采集光照数据（模式1）
            pthread_mutex_lock(&page_mutex);
            if(current_page == PAGE_2 && !stop_sensor_now)
            {
                pthread_mutex_unlock(&page_mutex);
                printf("[DEBUG] GY39线程: 调用get_gy39_light\n");
                int ret = get_gy39_light(g_plcd, &sensor_data, gy39_fd);
                if(ret != 0)
                {
                    printf("[ERROR] GY39线程: get_gy39_light失败, ret=%d\n", ret);
                }
            }
            else
            {
                pthread_mutex_unlock(&page_mutex);
                continue;
            }
            
            sleep(3);  // 等待3秒后进入下一轮循环（总周期约5秒）
        }
        else
        {
            usleep(100000);  // 第一页时短暂休眠，快速响应页面切换
        }
    }
    
    return NULL;
}

/**
 * 气体数据采集线程
 */
void* gas_thread(void* arg)
{
    printf("气体数据采集线程启动...\n");
    
    // 延迟启动，避免与其他线程冲突
    sleep(1);
    
    while(sensor_running)
    {
        pthread_mutex_lock(&page_mutex);
        PageType page = current_page;
        bool should_stop = stop_sensor_now;
        pthread_mutex_unlock(&page_mutex);
        
        // 如果收到停止信号，立即休眠
        if(should_stop)
        {
            usleep(100000);  // 0.1秒
            continue;
        }
        
        // 只在第二页时采集数据
        if(page == PAGE_2 && mq2_fd != -1)
        {
            // 采集前检查页面状态和停止标志
            pthread_mutex_lock(&page_mutex);
            if(current_page == PAGE_2 && !stop_sensor_now)
            {
                pthread_mutex_unlock(&page_mutex);
                get_mq2_once(mq2_fd, g_plcd);
            }
            else
            {
                pthread_mutex_unlock(&page_mutex);
                continue;
            }
            
            sleep(5);  // 每5秒更新一次
        }
        else
        {
            usleep(100000);  // 第一页时短暂休眠，快速响应页面切换
        }
    }
    
    return NULL;
}

/**
 * 触摸事件处理线程
 */
void* touch_thread(void* arg)
{
    printf("触摸事件处理线程启动...\n");
    
    int touch_fd = open("/dev/input/event0", O_RDONLY);
    if(touch_fd == -1)
    {
        perror("打开触摸屏设备失败");
        return NULL;
    }
    
    struct input_event ev;
    int start_x = -1, start_y = -1;
    int end_x = -1, end_y = -1;
    bool touch_pressed = false;
    
    while(1)
    {
        if(read(touch_fd, &ev, sizeof(ev)) != sizeof(ev))
        {
            continue;
        }
        
        // 获取触摸坐标
        if(ev.type == EV_ABS)
        {
            if(ev.code == ABS_X)
            {
                end_x = ev.value * 800 / 1024;
            }
            else if(ev.code == ABS_Y)
            {
                end_y = ev.value * 480 / 600;
            }
        }
        
        // 检测触摸按下和释放
        if(ev.type == EV_KEY && ev.code == BTN_TOUCH)
        {
            if(ev.value == 1)  // 按下
            {
                touch_pressed = true;
                start_x = end_x;
                start_y = end_y;
            }
            else if(ev.value == 0 && touch_pressed)  // 释放
            {
                touch_pressed = false;
                
                if(start_y != -1 && end_y != -1)
                {
                    int dy = end_y - start_y;
                    
                    pthread_mutex_lock(&page_mutex);
                    PageType page = current_page;
                    pthread_mutex_unlock(&page_mutex);
                    
                    // 向上滑动（dy < -50）：切换到第二页
                    if(dy < -50 && page == PAGE_1)
                    {
                        printf("检测到向上滑动，切换到第二页\n");
                        pthread_mutex_lock(&page_mutex);
                        current_page = PAGE_2;
                        pthread_mutex_unlock(&page_mutex);
                        display_page2();
                    }
                    // 向下滑动（dy > 50）：切换到第一页
                    else if(dy > 50 && page == PAGE_2)
                    {
                        printf("检测到向下滑动，切换到第一页\n");
                        pthread_mutex_lock(&page_mutex);
                        current_page = PAGE_1;
                        pthread_mutex_unlock(&page_mutex);
                        display_page1();
                    }
                    // 在第二页点击开关灯区域
                    else if(page == PAGE_2 && abs(dy) < 30 &&
                            end_x >= LIGHT_IMG_X && end_x <= LIGHT_IMG_X + LIGHT_IMG_WIDTH &&
                            end_y >= LIGHT_IMG_Y && end_y <= LIGHT_IMG_Y + LIGHT_IMG_HEIGHT)
                    {
                        printf("检测到点击开关灯区域\n");
                        pthread_mutex_lock(&light_mutex);
                        light_on = !light_on;
                        pthread_mutex_unlock(&light_mutex);
                        display_light_image();
                        printf("灯的状态: %s\n", light_on ? "开" : "关");
                    }
                }
                
                start_x = -1;
                start_y = -1;
                end_x = -1;
                end_y = -1;
            }
        }
    }
    
    close(touch_fd);
    return NULL;
}

int main()
{
    printf("=== 智能家居系统 ===\n");
    printf("初始化LCD显示屏...\n");
    
    // 1. 初始化LCD显示屏
    g_plcd = init_lcd(&g_lcd_fd);
    if(g_plcd == NULL)
    {
        printf("LCD初始化失败！\n");
        return -1;
    }
    
    printf("LCD初始化成功！\n");
    
    // 2. 初始化传感器
    printf("初始化传感器...\n");
    printf("[DEBUG] 尝试打开GY39传感器: %s\n", COM3);
    gy39_fd = init_uart(COM3, 9600);
    if(gy39_fd == -1)
    {
        printf("警告：GY39传感器初始化失败\n");
        printf("[ERROR] GY39 fd = -1\n");
    }
    else
    {
        printf("GY39传感器初始化成功！fd = %d\n", gy39_fd);
    }
    
    printf("[DEBUG] 尝试打开MQ2传感器: %s\n", COM2);
    mq2_fd = init_uart(COM2, 9600);
    if(mq2_fd == -1)
    {
        printf("警告：MQ2传感器初始化失败\n");
        printf("[ERROR] MQ2 fd = -1\n");
    }
    else
    {
        printf("MQ2传感器初始化成功！fd = %d\n", mq2_fd);
    }
    
    sensor_running = true;
    
    // 3. 显示第一页
    current_page = PAGE_1;
    display_page1();
    
    // 4. 创建触摸事件处理线程
    pthread_t touch_tid;
    if(pthread_create(&touch_tid, NULL, touch_thread, NULL) != 0)
    {
        perror("创建触摸线程失败");
        close_lcd(g_plcd, g_lcd_fd);
        return -1;
    }
    
    // 5. 创建GY39传感器数据采集线程（温度+光照）
    pthread_t gy39_tid;
    if(pthread_create(&gy39_tid, NULL, gy39_thread, NULL) != 0)
    {
        perror("创建GY39线程失败");
        pthread_cancel(touch_tid);
        close_lcd(g_plcd, g_lcd_fd);
        return -1;
    }
    
    // 6. 创建气体数据采集线程
    pthread_t gas_tid;
    if(pthread_create(&gas_tid, NULL, gas_thread, NULL) != 0)
    {
        perror("创建气体线程失败");
        pthread_cancel(touch_tid);
        pthread_cancel(gy39_tid);
        close_lcd(g_plcd, g_lcd_fd);
        return -1;
    }
    
    printf("\n=== 系统启动成功 ===\n");
    printf("功能说明：\n");
    printf("- 向上滑动：切换到第二页（传感器数据+开关灯）\n");
    printf("- 向下滑动：切换到第一页（小组成员展示）\n");
    printf("- 第二页点击左侧图片：开关灯\n");
    printf("按Ctrl+C退出程序\n\n");
    
    // 7. 等待线程结束
    pthread_join(touch_tid, NULL);
    pthread_join(gy39_tid, NULL);
    pthread_join(gas_tid, NULL);
    
    // 8. 清理资源
    printf("正在关闭系统...\n");
    sensor_running = false;
    
    // 关闭传感器
    if(gy39_fd != -1) close_uart(gy39_fd);
    if(mq2_fd != -1) close_uart(mq2_fd);
    
    close_lcd(g_plcd, g_lcd_fd);
    printf("系统已关闭\n");
    
    return 0;
}
