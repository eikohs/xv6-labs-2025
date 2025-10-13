#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"
#include "user/user.h"

char *delim = " -\r\t\n./,";

void sixfive(char* file) {
    char buf[512];
    int fd = open(file, O_RDONLY);
    if (fd < 0) {
        fprintf(2, "sixfive: cannot open %s\n", file);
        return;
    }

    int n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        buf[n] = '\0';
        for (int j = 0; j < n; ) {
            // 分隔符处理
            while(j < n && strchr(delim, buf[j])) j++;

            // 获取数字
            int start = j;
            while(j < n && buf[j] >= '0' && buf[j] <= '9') j++;
            if (start == j) {
                // 跳过不是数字与分隔符的特殊字符
                j++;
                continue;
            }

            // 解析数字
            char temp = buf[j];
            buf[j] = '\0';
            int num = atoi(&buf[start]);
            buf[j] = temp;

            // 鉴别数字是否符合规则
            if (num % 5 == 0 || num % 6 == 0) {
                printf("%d\n", num);
            }
        }
    }
    close(fd);
    
    return;
}

int
main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(2, "Usage: sixfive <file1> [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        sixfive(argv[i]);
    }
    return 0;
}