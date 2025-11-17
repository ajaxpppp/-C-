#ifndef __FONT_H__
#define __FONT_H__

// 字体显示模块头文件

// 汉字字体数据（女子学院）
extern char text[4][56/8*53];

// 汉字字体数据（智）- 64x72像素
extern char zhi_text[64/8*72];

// 汉字字体数据（智）- 32x32像素
extern char zhi_text_32[32/8*32];

// 汉字字体数据（智能家居）- 64x64像素
extern char zhi_text_64[64/8*64];
extern char neng_text_64[64/8*64];
extern char jia_text_64[64/8*64];
extern char ju_text_64[64/8*64];

// 汉字字体数据（温度气压湿度海拔）- 32x32像素
extern char wen_text_32[32/8*32];   // 温
extern char du_text_32[32/8*32];    // 度
extern char qi_text_32[32/8*32];    // 气
extern char ya_text_32[32/8*32];    // 压
extern char shi_text_32[32/8*32];   // 湿
extern char hai_text_32[32/8*32];   // 海
extern char ba_text_32[32/8*32];    // 拔
extern char guang_text_32[32/8*32]; // 光
extern char zhao_text_32[32/8*32];  // 照
extern char ti_text_32[32/8*32];    // 体

// 数字字体数据（0-9）
extern char numbers[10][24/8*37];

// 48x48像素字体数据
extern char num1_text_48[48/8*48];      // 数字1
extern char num2_text_48[48/8*48];      // 数字2
extern char num3_text_48[48/8*48];      // 数字3
extern char dot_text_48[48/8*48];       // 点号
extern char an_text_48[48/8*48];        // 安
extern char jia_text_48[48/8*48];       // 佳
extern char jie_text_48[48/8*48];       // 杰
extern char jiang_text_48[48/8*48];     // 江
extern char chang_text_48[48/8*48];     // 昌
extern char hong_text_48[48/8*48];      // 宏
extern char ling_text_48[48/8*48];      // 凌
extern char yu_text_48[48/8*48];        // 宇
extern char xiang_text_48[48/8*48];     // 翔

// 32x32像素单位字体数据
extern char celsius_text_32[32/8*32];   // ℃
extern char kpa_k_text_32[32/8*32];     // k
extern char kpa_p_text_32[32/8*32];     // P
extern char kpa_a_text_32[32/8*32];     // a
extern char percent_text_32[32/8*32];   // %
extern char meter_text_32[32/8*32];     // m

// 新增字模数据 - 32x32像素
extern char shen_text_32[32/8*32];      // 沈
extern char jun_text_32[32/8*32];       // 俊
extern char jia2_text_32[32/8*32];      // 贾
extern char jie2_text_32[32/8*32];      // 杰
extern char tang_text_32[32/8*32];      // 汤
extern char wu_text_32[32/8*32];        // 武
extern char xiong_text_32[32/8*32];     // 雄

/**
 * draw_word: 显示汉字
 * @x, y: 显示位置
 * @w, h: 字符宽高
 * @word_array: 存储字符的数组
 * @color: 字符颜色
 * @plcd: 屏幕映射内存空间首地址
 */
void draw_word(int x, int y, int w, int h, char* word_array, unsigned int color, unsigned int* plcd);

/**
 * draw_word_outline: 显示带描边的汉字
 * @x, y: 显示位置
 * @w, h: 字符宽高
 * @word_array: 存储字符的数组
 * @color: 字符颜色
 * @outline_color: 描边颜色
 * @plcd: 屏幕映射内存空间首地址
 */
void draw_word_outline(int x, int y, int w, int h, char* word_array, unsigned int color, unsigned int outline_color, unsigned int* plcd);

/**
 * show_num: 显示数字
 * @x, y: 显示位置
 * @number: 要显示的数字
 * @color: 字体颜色
 * @plcd: 屏幕映射内存空间首地址
 */
void show_num(int x, int y, int number, unsigned int color, unsigned int* plcd);

/**
 * show_float: 显示浮点数
 * @x, y: 显示位置
 * @value: 要显示的浮点数
 * @decimal_places: 小数位数
 * @color: 字体颜色
 * @plcd: 屏幕映射内存空间首地址
 */
void show_float(int x, int y, float value, int decimal_places, unsigned int color, unsigned int* plcd);

/**
 * show_text: 显示文本标签
 * @x, y: 显示位置
 * @text: 文本内容
 * @color: 字体颜色
 * @plcd: 屏幕映射内存空间首地址
 */
void show_text(int x, int y, const char* text, unsigned int color, unsigned int* plcd);

#endif
