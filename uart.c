/**
 * @file uart.c
 * @brief 串口通信驱动实现
 * @details 提供串口的初始化、配置和关闭功能
 *          支持多种波特率：9600、19200、115200
 * @author 女子学院项目组
 */

#include "uart.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <stdio.h>
#include <string.h>

/**
 * @brief 初始化串口设备
 * @param com_num 串口设备路径（如"/dev/ttySAC1"）
 * @param baudrate 波特率（支持9600、19200、115200）
 * @return 成功返回串口文件描述符，失败返回-1
 * @note 配置为8数据位、1停止位、无校验、无硬件流控制
 */
int init_uart(const char *com_num, int baudrate)
{
    int uart_fd = -1;
    
    // 以可读可写方式打开相应的串口文件
    uart_fd = open(com_num, O_RDWR);
    if(uart_fd == -1)
    {
        perror("打开串口文件失败");
        return -1;
    }

    // 保存串口信息的结构体
    struct termios myserial;
    // 清空结构体
    memset(&myserial, 0, sizeof(myserial));

    // 设置控制模式状态，本地连接，接收使能
    myserial.c_cflag |= (CLOCAL | CREAD);
    
    // 设置数据位
    myserial.c_cflag &= ~CSIZE;     // 清空数据位
    myserial.c_cflag &= ~CRTSCTS;   // 无硬件流控制
    myserial.c_cflag |= CS8;        // 数据位：8

    myserial.c_cflag &= ~CSTOPB;    // 1位停止位
    myserial.c_cflag &= ~PARENB;    // 不要校验

    // 根据参数设置波特率
    speed_t speed;
    switch (baudrate)
    {
    case 9600:
        speed = B9600;
        break;
    case 19200:
        speed = B19200;
        break;
    case 38400:
        speed = B38400;
        break;
    case 57600:
        speed = B57600;
        break;
    case 115200:
        speed = B115200;
        break;
    default:
        printf("不支持的波特率: %d\n", baudrate);
        close(uart_fd);
        return -1;
    }
    
    // 设置输入输出波特率
    cfsetospeed(&myserial, speed);
    cfsetispeed(&myserial, speed);

    // 刷新输出队列，清除正确接收数据
    tcflush(uart_fd, TCIFLUSH);

    // 更新上述所设置的配置
    if(tcsetattr(uart_fd, TCSANOW, &myserial) != 0)
    {
        perror("串口配置失败");
        close(uart_fd);
        return -1;
    }

    // 返回打开相应串口文件的描述符
    return uart_fd;
}

/**
 * @brief 关闭串口设备
 * @param uart_fd 串口文件描述符
 * @note 会检查文件描述符有效性后再关闭
 */
void close_uart(int uart_fd)
{
    if(uart_fd != -1)
    {
        close(uart_fd);
    }
}
