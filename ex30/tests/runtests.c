#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/wait.h>
#include <regex.h>  // 添加正则表达式头文件

#define MAX_PATH 1024

int main(int argc, char *argv[]) {
    char library_path[MAX_PATH];
    char command[MAX_PATH * 2];
    DIR *dir;
    struct dirent *entry;
    regex_t regex;  // 正则表达式结构体
    
    // 编译正则表达式，匹配以 "_tests" 结尾的字符串
    if (regcomp(&regex, "_tests$", REG_EXTENDED) != 0) {
        perror("Failed to compile regex");
        return 1;
    }
    
    // 设置默认库路径，类似 LIBRARY_PATH=${LIBRARY_PATH:-"./build/libex29.so"}
    char *env_library_path = getenv("LIBRARY_PATH");
    if (env_library_path) {
        strncpy(library_path, env_library_path, sizeof(library_path) - 1);
    } else {
        strcpy(library_path, "./build/libex29.so");
    }
    
    printf("Running unit tests:\n");
    
    // 打开tests目录，类似 for i in tests/*_tests
    dir = opendir("tests");
    if (!dir) {
        regfree(&regex);  // 释放正则表达式
        perror("Cannot open tests directory");
        return 1;
    }
    
    // 遍历目录中的文件
    while ((entry = readdir(dir)) != NULL) {
        // 检查文件名是否以_tests结尾，使用正则表达式替换原来的strstr
        if (regexec(&regex, entry->d_name, 0, NULL, 0) == 0) {
            char full_path[MAX_PATH];
            struct stat statbuf;
            
            // 构造完整路径
            snprintf(full_path, sizeof(full_path), "tests/%s", entry->d_name);
            
            // 检查是否为普通文件，类似 test -f $i
            if (stat(full_path, &statbuf) == 0 && S_ISREG(statbuf.st_mode)) {
                // 构造执行命令，类似 $VALGRIND ./$i "$LIBRARY_PATH"
                char *valgrind = getenv("VALGRIND");
                if (valgrind) {
                    snprintf(command, sizeof(command), "%s ./%s \"%s\"", 
                             valgrind, full_path, library_path);
                } else {
                    snprintf(command, sizeof(command), "./%s \"%s\"", 
                             full_path, library_path);
                }
                
                // 执行命令并重定向错误输出到tests/tests.log
                // 类似 2>> tests/tests.log
                strcat(command, " 2>> tests/tests.log");
                
                // 执行命令并检查结果，类似 if $VALGRIND ./$i ...
                int result = system(command);
                
                if (result == 0) {
                    printf("%s PASS\n", full_path);
                } else {
                    printf("ERROR in test %s: here's tests/tests.log\n", full_path);
                    printf("------\n");
                    
                    // 显示tests/tests.log的最后几行，类似 tail tests/tests.log
                    system("tail tests/tests.log");
                    regfree(&regex);  // 释放正则表达式
                    closedir(dir);
                    exit(1);
                }
            }
        }
    }
    
    regfree(&regex);  // 释放正则表达式资源
    closedir(dir);
    printf("\n");
    return 0;
}