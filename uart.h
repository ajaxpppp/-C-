/**
 * @file uart.h
 * @brief 串口通信驱动接口
 * @details 提供串口的初始化、配置和关闭功能
 *          支持多种波特率：9600、19200、38400、57600、115200
 * @author 女子学院项目组
 */

#ifndef __UART_H__
#define __UART_H__

// 开发板串口设备映射
#define COM2 "/dev/ttySAC1"  ///< 串口2设备路径（用于MQ2气体传感器）
#define COM3 "/dev/ttySAC2"  ///< 串口3设备路径（用于GY39温湿度光照传感器）
#define COM4 "/dev/ttySAC3"  ///< 串口4设备路径（备用）

/**
 * @brief 初始化串口设备
 * @param com_num 串口设备路径（如"/dev/ttySAC1"）
 * @param baudrate 波特率（支持9600、19200、38400、57600、115200）
 * @return 成功返回串口文件描述符，失败返回-1
 * @note 配置为8数据位、1停止位、无校验、无硬件流控制
 */
int init_uart(const char *com_num, int baudrate);

/**
 * @brief 关闭串口设备
 * @param uart_fd 串口文件描述符
 */
void close_uart(int uart_fd);

#endif
