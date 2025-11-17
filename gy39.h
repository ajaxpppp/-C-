#ifndef __GY39_H__
#define __GY39_H__

// GY39传感器数据结构
typedef struct {
    float temperature;  // 温度 (°C)
    float pressure;     // 气压 (hPa)
    float humidity;     // 湿度 (%)
    float altitude;     // 海拔 (m)
    int lux;           // 光照强度 (lux)
} gy39_data_t;

/**
 * parse_data: 解析GY39传感器数据
 * @buf: 接收到的数据缓冲区
 * @data: 解析后的数据结构
 * @plcd: 屏幕映射内存空间首地址
 */
void parse_data(unsigned char buf[], gy39_data_t* data, unsigned int* plcd);

/**
 * get_gy39_data: 获取GY39传感器数据并显示
 * @plcd: 屏幕映射内存空间首地址
 */
void get_gy39_data(unsigned int* plcd);

/**
 * display_sensor_data: 显示传感器数据到LCD（已废弃，保留用于兼容性）
 * @data: 传感器数据结构
 * @plcd: 屏幕映射内存空间首地址
 * 注意：此函数已被display_temp_data和display_light_data替代
 */
void display_sensor_data(gy39_data_t* data, unsigned int* plcd);

/**
 * init_sensor_display: 初始化传感器数据显示界面
 * @plcd: 屏幕映射内存空间首地址
 */
void init_sensor_display(unsigned int* plcd);

/**
 * get_gy39_light: 获取GY39光照强度数据（模式1）
 * @plcd: 屏幕映射内存空间首地址
 * @data: 传感器数据结构
 * @gy39_fd: 串口文件描述符
 * 返回值: 0成功，-1失败
 */
int get_gy39_light(unsigned int* plcd, gy39_data_t* data, int gy39_fd);

/**
 * get_gy39_temp: 获取GY39温度数据（模式2）
 * @plcd: 屏幕映射内存空间首地址
 * @data: 传感器数据结构
 * @gy39_fd: 串口文件描述符
 * 返回值: 0成功，-1失败
 */
int get_gy39_temp(unsigned int* plcd, gy39_data_t* data, int gy39_fd);

/**
 * display_light_data: 显示光照数据到LCD
 * @data: 传感器数据结构
 * @plcd: 屏幕映射内存空间首地址
 */
void display_light_data(gy39_data_t* data, unsigned int* plcd);

/**
 * display_temp_data: 显示温度数据到LCD
 * @data: 传感器数据结构
 * @plcd: 屏幕映射内存空间首地址
 */
void display_temp_data(gy39_data_t* data, unsigned int* plcd);

#endif
