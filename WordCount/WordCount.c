#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 统计字符数（包括空格、制表符、换行符）
int countCharacters(FILE *file) {
    int count = 0;
    char ch;
    
    while ((ch = fgetc(file)) != EOF) {
        count++;
    }
    
    return count;
}

// 统计单词数（由空格、逗号或换行符分隔）
int countWords(FILE *file) {
    int count = 0;
    char ch;
    int inWord = 0;  // 标记是否正在单词内
    
    while ((ch = fgetc(file)) != EOF) {
        if (ch == ' ' || ch == '\t' || ch == ',' || ch == '\n') {
            if (inWord) {
                count++;
                inWord = 0;
            }
        } else {
            inWord = 1;
        }
    }
    
    // 如果文件非空且最后没有分隔符，需要加上最后一个单词
    if (inWord) {
        count++;
    }
    
    return count;
}

int main(int argc, char *argv[]) {
    // 检查参数数量是否正确
    if (argc != 3) {
        printf("用法: %s [-c|-w] 文件名\n", argv[0]);
        return 1;
    }
    
    // 检查第一个参数是否为有效选项
    if (strcmp(argv[1], "-c") != 0 && strcmp(argv[1], "-w") != 0) {
        printf("错误: 无效参数 '%s'，请使用 -c 或 -w\n", argv[1]);
        return 1;
    }
    
    // 打开文件
    FILE *file = fopen(argv[2], "r");
    if (file == NULL) {
        printf("错误: 无法打开文件 '%s'\n", argv[2]);
        return 1;
    }
    
    int result;
    
    // 根据参数执行相应统计
    if (strcmp(argv[1], "-c") == 0) {
        result = countCharacters(file);
        printf("字符数：%d\n", result);
    } else if (strcmp(argv[1], "-w") == 0) {
        result = countWords(file);
        printf("单词数：%d\n", result);
    }
    
    fclose(file);
    return 0;
}