#ifndef __MQ2_H__
#define __MQ2_h__

/**
 * mq2烟雾先关的代码
 * @plcd:屏幕文件的映射
 * 返回值
 *      void
 */
void get_mq2_data(unsigned int*plcd);

/**
 * get_mq2_once: 读取一次MQ2气体传感器数据
 * @mq2_fd: MQ2串口文件描述符
 * @plcd: 屏幕文件的映射
 * 返回值: 气体浓度值，失败返回-1
 */
int get_mq2_once(int mq2_fd, unsigned int *plcd);

/**
 * display_gas_data: 显示气体数据到LCD
 * @gas_value: 气体浓度值
 * @plcd: 屏幕文件的映射
 */
void display_gas_data(int gas_value, unsigned int *plcd);

#endif