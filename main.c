#include <stdio.h>
#include <unistd.h>
#include "lcd.h"
#include "bmp.h"
#include "font.h"

/**
 * 智能家居系统 - 小组成员展示页面
 * 功能：展示小组成员照片、编号和姓名
 * 作者：女子学院项目组
 */

int main()
{
    printf("=== 智能家居系统 - 小组成员展示 ===\n");
    printf("初始化LCD显示屏...\n");
    
    // 1. 初始化LCD显示屏
    int lcd_fd = 0;
    unsigned int *plcd = init_lcd(&lcd_fd);
    if(plcd == NULL)
    {
        printf("LCD初始化失败！\n");
        return -1;
    }
    
    printf("LCD初始化成功！\n");
    
    // 2. 清屏（清除之前的内容）
    printf("清除屏幕...\n");
    clear_screen(plcd);
    printf("屏幕清除完成！\n");
    
    // 3. 显示背景图片
    printf("加载背景图片...\n");
    display_bmp("./1.bmp", 0, 0, plcd);
    printf("背景图片加载完成！\n");
    
    // 4. 显示"智能家居"标题 (64x64像素，居中显示)
    printf("显示'智能家居'标题...\n");
    
    // 计算居中显示的起始位置
    // 4个字,每个64像素宽,字间距20像素
    // 总宽度 = 64*4 + 20*3 = 256 + 60 = 316像素
    int total_width = 64 * 4 + 20 * 3;
    int title_x = (800 - total_width) / 2;  // 居中起始X坐标
    int title_y = 20;   // 标题Y坐标
    int spacing = 84;   // 字间距 = 64(字宽) + 20(间隔)
    
    printf("标题起始位置: (%d, %d)\n", title_x, title_y);
    
    // 使用64x64的字体显示标题
    draw_word_outline(title_x, title_y, 64, 64, zhi_text_64, 0xFFFFFFFF, 0xFFFFFF00, plcd);      // 智
    draw_word_outline(title_x + spacing, title_y, 64, 64, neng_text_64, 0xFFFFFFFF, 0xFFFFFF00, plcd); // 能
    draw_word_outline(title_x + spacing * 2, title_y, 64, 64, jia_text_64, 0xFFFFFFFF, 0xFFFFFF00, plcd); // 家
    draw_word_outline(title_x + spacing * 3, title_y, 64, 64, ju_text_64, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 居
    
    printf("标题'智能家居'显示完成！\n");
    
    // 5. 显示三张小组成员照片（150x200px，证件照比例3:4）
    printf("加载小组成员照片...\n");
    
    int photo_width = 150;   // 照片宽度
    int photo_height = 200;  // 照片高度
    int photo_y = 130;       // 照片Y坐标（标题下方约45px）
    
    // 计算三张照片的X坐标，使其均匀分布
    // 总宽度800，三张照片各150，剩余空间800-450=350，分成4份，每份88
    int photo_x1 = 88;       // 第1张照片X坐标
    int photo_x2 = 326;      // 第2张照片X坐标 (88 + 150 + 88)
    int photo_x3 = 564;      // 第3张照片X坐标 (326 + 150 + 88)
    
    // 显示第1张照片 - 安佳杰
    printf("显示安佳杰照片...\n");
    display_bmp("./aj.bmp", photo_x1, photo_y, plcd);
    
    // 显示第2张照片 - 江昌宏
    printf("显示江昌宏照片...\n");
    display_bmp("./jch.bmp", photo_x2, photo_y, plcd);
    
    // 显示第3张照片 - 凌宇翔
    printf("显示凌宇翔照片...\n");
    display_bmp("./lyx.bmp", photo_x3, photo_y, plcd);
    
    printf("小组成员照片加载完成！\n");
    
    // 6. 显示小组成员编号和姓名（48x48像素）
    printf("显示小组成员信息...\n");
    
    int name_y = photo_y + photo_height + 15;  // 姓名Y坐标（照片下方15px）
    int char_spacing = 52;   // 字符间距 (48 + 4)
    
    // 显示 "1. 沈俊" (48x48像素)
    // 计算居中位置：4个字符宽度 = 数字(48) + 点(30) + 两个汉字(48*2) = 174px
    int name1_width = 48 + 30 + 48 * 2;  // 174px
    int name1_x = photo_x1 + (photo_width - name1_width) / 2;  // 在照片下方居中
    
    draw_word_outline(name1_x, name_y, 48, 48, num1_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 1
    draw_word_outline(name1_x + 36, name_y, 48, 48, dot_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // .
    draw_word_outline(name1_x + 78, name_y, 48, 48, an_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);   // 沈
    draw_word_outline(name1_x + 78 + char_spacing, name_y, 48, 48, jia_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 俊
    
    // 显示 "2. 贾俊杰" (48x48像素)
    int name2_width = 48 + 30 + 48 * 3;  // 222px
    int name2_x = photo_x2 + (photo_width - name2_width) / 2;  // 在照片下方居中
    
    draw_word_outline(name2_x, name_y, 48, 48, num2_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 2
    draw_word_outline(name2_x + 36, name_y, 48, 48, dot_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // .
    draw_word_outline(name2_x + 78, name_y, 48, 48, jiang_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 贾
    draw_word_outline(name2_x + 78 + char_spacing, name_y, 48, 48, chang_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 俊
    draw_word_outline(name2_x + 78 + char_spacing * 2, name_y, 48, 48, hong_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 杰
    
    // 显示 "3. 汤武雄" (48x48像素)
    int name3_width = 48 + 30 + 48 * 3;  // 222px
    int name3_x = photo_x3 + (photo_width - name3_width) / 2;  // 在照片下方居中
    
    draw_word_outline(name3_x, name_y, 48, 48, num3_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 3
    draw_word_outline(name3_x + 36, name_y, 48, 48, dot_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // .
    draw_word_outline(name3_x + 78, name_y, 48, 48, ling_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 汤
    draw_word_outline(name3_x + 78 + char_spacing, name_y, 48, 48, yu_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 武
    draw_word_outline(name3_x + 78 + char_spacing * 2, name_y, 48, 48, xiang_text_48, 0xFFFFFFFF, 0xFFFFFF00, plcd);  // 雄
    
    printf("小组成员信息显示完成！\n");
    
    // 7. 保持显示，等待用户操作
    printf("\n=== 小组成员展示页面加载完成 ===\n");
    printf("按Ctrl+C退出程序\n\n");
    
    // 保持程序运行
    while(1)
    {
        sleep(1);
    }
    
    // 8. 程序结束，清理资源
    printf("正在关闭系统...\n");
    close_lcd(plcd, lcd_fd);
    printf("系统已关闭\n");
    
    return 0;
}
