#include <stdio.h>
#include "font.h"

/**
 * 测试新字模数据
 * 这个程序用于验证"沈俊"、"贾俊杰"、"汤武雄"的字模数据是否正确加载
 */

int main() {
    printf("=== 字模数据测试程序 ===\n\n");
    
    // 测试字模数据大小
    printf("字模数据大小验证:\n");
    printf("沈字字模大小: %zu 字节 (应为 128 字节)\n", sizeof(shen_text_32));
    printf("俊字字模大小: %zu 字节 (应为 128 字节)\n", sizeof(jun_text_32));
    printf("贾字字模大小: %zu 字节 (应为 128 字节)\n", sizeof(jia2_text_32));
    printf("杰字字模大小: %zu 字节 (应为 128 字节)\n", sizeof(jie2_text_32));
    printf("汤字字模大小: %zu 字节 (应为 128 字节)\n", sizeof(tang_text_32));
    printf("武字字模大小: %zu 字节 (应为 128 字节)\n", sizeof(wu_text_32));
    printf("雄字字模大小: %zu 字节 (应为 128 字节)\n\n", sizeof(xiong_text_32));
    
    // 验证字模数据是否非空
    printf("字模数据非空验证:\n");
    int shen_sum = 0, jun_sum = 0, jia_sum = 0, jie_sum = 0;
    int tang_sum = 0, wu_sum = 0, xiong_sum = 0;
    
    for(int i = 0; i < 128; i++) {
        shen_sum += (unsigned char)shen_text_32[i];
        jun_sum += (unsigned char)jun_text_32[i];
        jia_sum += (unsigned char)jia2_text_32[i];
        jie_sum += (unsigned char)jie2_text_32[i];
        tang_sum += (unsigned char)tang_text_32[i];
        wu_sum += (unsigned char)wu_text_32[i];
        xiong_sum += (unsigned char)xiong_text_32[i];
    }
    
    printf("沈字字模数据校验和: %d %s\n", shen_sum, shen_sum > 0 ? "✓" : "✗");
    printf("俊字字模数据校验和: %d %s\n", jun_sum, jun_sum > 0 ? "✓" : "✗");
    printf("贾字字模数据校验和: %d %s\n", jia_sum, jia_sum > 0 ? "✓" : "✗");
    printf("杰字字模数据校验和: %d %s\n", jie_sum, jie_sum > 0 ? "✓" : "✗");
    printf("汤字字模数据校验和: %d %s\n", tang_sum, tang_sum > 0 ? "✓" : "✗");
    printf("武字字模数据校验和: %d %s\n", wu_sum, wu_sum > 0 ? "✓" : "✗");
    printf("雄字字模数据校验和: %d %s\n\n", xiong_sum, xiong_sum > 0 ? "✓" : "✗");
    
    // 显示前几个字节的数据
    printf("字模数据样本 (前8字节):\n");
    printf("沈: ");
    for(int i = 0; i < 8; i++) printf("0x%02X ", (unsigned char)shen_text_32[i]);
    printf("\n俊: ");
    for(int i = 0; i < 8; i++) printf("0x%02X ", (unsigned char)jun_text_32[i]);
    printf("\n贾: ");
    for(int i = 0; i < 8; i++) printf("0x%02X ", (unsigned char)jia2_text_32[i]);
    printf("\n杰: ");
    for(int i = 0; i < 8; i++) printf("0x%02X ", (unsigned char)jie2_text_32[i]);
    printf("\n汤: ");
    for(int i = 0; i < 8; i++) printf("0x%02X ", (unsigned char)tang_text_32[i]);
    printf("\n武: ");
    for(int i = 0; i < 8; i++) printf("0x%02X ", (unsigned char)wu_text_32[i]);
    printf("\n雄: ");
    for(int i = 0; i < 8; i++) printf("0x%02X ", (unsigned char)xiong_text_32[i]);
    printf("\n\n");
    
    printf("=== 测试完成 ===\n");
    printf("\n使用说明:\n");
    printf("1. 名字 '沈俊' 使用字模: shen_text_32 + jun_text_32\n");
    printf("2. 名字 '贾俊杰' 使用字模: jia2_text_32 + jun_text_32 + jie2_text_32\n");
    printf("3. 名字 '汤武雄' 使用字模: tang_text_32 + wu_text_32 + xiong_text_32\n");
    printf("\n在单片机程序中使用 draw_word() 函数显示这些字模数据。\n");
    
    return 0;
}
