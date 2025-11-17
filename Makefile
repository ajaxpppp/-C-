# Makefile for Smart Home System

# 编译器
CC = arm-linux-gcc

# 编译选项
CFLAGS = -Wall -O2

# 公共源文件
COMMON_SRCS = bmp.c lcd.c font.c font_new.c

# 第一页：小组成员展示
PAGE1_TARGET = page1
PAGE1_SRCS = main.c $(COMMON_SRCS)
PAGE1_OBJS = $(PAGE1_SRCS:.c=.o)

# 第二页：传感器数据+开关灯控制
PAGE2_TARGET = page2
PAGE2_SRCS = page2.c $(COMMON_SRCS) gy39.c mq2.c uart.c
PAGE2_OBJS = $(PAGE2_SRCS:.c=.o)
PAGE2_LIBS = -lpthread

# 整合版：两个页面通过滑动切换
APP_TARGET = app
APP_SRCS = app.c $(COMMON_SRCS) gy39.c mq2.c uart.c
APP_OBJS = $(APP_SRCS:.c=.o)
APP_LIBS = -lpthread

# 默认目标：编译整合版
all: $(APP_TARGET)
	@echo "整合版编译完成！"
	@echo "运行整合版: ./$(APP_TARGET)"
	@echo ""
	@echo "如需编译单独页面："
	@echo "  make page1  - 编译第一页"
	@echo "  make page2  - 编译第二页"

# 编译第一页
$(PAGE1_TARGET): main.o bmp.o lcd.o font.o font_new.o
	$(CC) $(CFLAGS) -o $@ $^
	@echo "第一页编译完成: $(PAGE1_TARGET)"

# 编译第二页
$(PAGE2_TARGET): page2.o bmp.o lcd.o font.o font_new.o gy39.o mq2.o uart.o
	$(CC) $(CFLAGS) -o $@ $^ $(PAGE2_LIBS)
	@echo "第二页编译完成: $(PAGE2_TARGET)"

# 编译整合版
$(APP_TARGET): app.o bmp.o lcd.o font.o font_new.o gy39.o mq2.o uart.o
	$(CC) $(CFLAGS) -o $@ $^ $(APP_LIBS)
	@echo "整合版编译完成: $(APP_TARGET)"

# 编译单个目标文件
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 只编译第一页
page1: $(PAGE1_TARGET)

# 只编译第二页
page2: $(PAGE2_TARGET)

# 只编译整合版
app: $(APP_TARGET)

# 清理
clean:
	rm -f *.o $(PAGE1_TARGET) $(PAGE2_TARGET) $(APP_TARGET)
	@echo "清理完成！"

# 清理并重新编译
rebuild: clean all

# 帮助信息
help:
	@echo "可用的make目标："
	@echo "  make          - 编译整合版（推荐）"
	@echo "  make app      - 编译整合版"
	@echo "  make page1    - 只编译第一页"
	@echo "  make page2    - 只编译第二页"
	@echo "  make clean    - 清理编译文件"
	@echo "  make rebuild  - 重新编译"
	@echo "  make help     - 显示此帮助信息"

.PHONY: all page1 page2 app clean rebuild help
