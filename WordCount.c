#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // 检查命令行参数个数
    if (argc != 3) {
        fprintf(stderr, "用法: %s [-c | -w] 输入文件名\n", argv[0]);
        return 1;
    }

    char *param = argv[1];
    char *filename = argv[2];

    // 检查参数合法性
    if (strcmp(param, "-c") != 0 && strcmp(param, "-w") != 0) {
        fprintf(stderr, "无效参数，请使用 -c 或 -w\n");
        return 1;
    }

    // 打开文件
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("打开文件失败");
        return 1;
    }

    int count = 0;

    if (strcmp(param, "-c") == 0) {
        // 统计字符数：所有字符（包括空格、制表符、换行符）都计数
        int ch;
        while ((ch = fgetc(fp)) != EOF) {
            count++;
        }
        printf("字符数: %d\n", count);
    } else {
        // 统计单词数：只以空格和逗号作为分隔符
        int in_word = 0;
        int ch;
        while ((ch = fgetc(fp)) != EOF) {
            if (ch == ' ' || ch == ',') {
                // 遇到分隔符，如果当前在单词内，则单词数+1
                if (in_word) {
                    count++;
                    in_word = 0;
                }
            } else {
                // 非分隔符，进入单词状态
                if (!in_word) {
                    in_word = 1;
                }
            }
        }
        // 处理文件末尾可能存在的单词
        if (in_word) {
            count++;
        }
        printf("单词数: %d\n", count);
    }

    fclose(fp);
    return 0;
}