#include <stdio.h>
#include <stdlib.h>
#include "dbg.h"


/**
 * 使用scanf从文件中读取内容到缓冲区
 * @param filename 文件名
 * @param buffer 目标缓冲区
 * @param buffer_size 缓冲区大小
 * @return 成功读取的字符数，失败返回-1
 */
int read_file_with_scanf(const char *filename, char *buffer, size_t buffer_size) {
    // 检查参数有效性
    if (filename == NULL || buffer == NULL || buffer_size == 0) {
        log_err("Invalid parameters.");
        return -1;
    }
    
    // 打开文件
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        log_err("Failed to open file: %s", filename);
        return -1;
    }
    
    // 确保字符串以'\0'结尾
    buffer[0] = '\0';
    
    // 如果缓冲区大小为1，则只能存储终止符
    if (buffer_size == 1) {
        fclose(file);
        return 0;
    }
    
    size_t count = 0;
    char ch;
    
    // 使用fscanf每次读取一个字符，确保不越过缓冲区末尾
    while (count < buffer_size - 1 && fscanf(file, "%c", &ch) == 1) {
        buffer[count] = ch;
        count++;
    }
    
    // 确保字符串以'\0'结尾
    buffer[count] = '\0';
    
    fclose(file);
    return (int)count;
}

// 使用示例

int main(int argc, char *argv[] ) {
    char buffer[10000];
    check(argc == 2, "Usage: ./scanf_f <filename>");
    int result = read_file_with_scanf(argv[1], buffer, sizeof(buffer));
    
    if (result >= 0) {
        printf("读取了 %d 个字符:\n%s\n", result, buffer);
    } else {
        printf("读取文件失败\n");
    }
    
    return 0;

    error:
        return -1;
}
