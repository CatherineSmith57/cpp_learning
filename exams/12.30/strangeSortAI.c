//1. 打开文件（C用FILE*，而非fstream）
// 2. 读取n和原始字符串（C用fscanf/gets，替代cin/getline）
// malloc ?

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 字符串比较函数（qsort的回调函数，升序）
int strCompare(const void* a, const void* b) {
    return strcmp(*(const char**)a, *(const char**)b);
}

// 生成单个循环移位字符串（C没有string，用char数组）
void generateShift(const char* src, char* dest, int n, int i) {
    // 逻辑：src[i...n-1] + src[0...i-1]
    strncpy(dest, src + i, n - i); // 复制src[i]到末尾的字符
    strncpy(dest + n - i, src, i); // 复制src[0]到src[i-1]的字符
    dest[n] = '\0'; // C字符串必须以'\0'结尾
}

int main() {
    // 1. 打开文件（C用FILE*，而非fstream）
    FILE* fin = fopen("filezip.in", "r");
    if (fin == NULL) {
        fprintf(stderr, "无法打开输入文件！\n");
        return 1;
    }
    FILE* fout = fopen("filezip.out", "w");
    if (fout == NULL) {
        fclose(fin);
        fprintf(stderr, "无法打开输出文件！\n");
        return 1;
    }

    // 2. 读取n和原始字符串（C用fscanf/gets，替代cin/getline）
    int n;
    char s[100]; // 假设字符串长度不超过100，按需调整
    fscanf(fin, "%d", &n); // 读取n
    fgetc(fin); // 忽略n后的换行符
    fgets(s, n+1, fin); // 读取字符串（n+1留位置给'\0'）
    s[strcspn(s, "\n")] = '\0'; // 去掉fgets读取的换行符

    // 校验字符串长度
    if (strlen(s) != n) {
        fprintf(stderr, "字符串长度与n不匹配！\n");
        fclose(fin);
        fclose(fout);
        return 1;
    }

    // 3. 生成所有循环移位字符串（C用二维字符数组/char**）
    char** shiftList = (char**)malloc(n * sizeof(char*)); // 分配指针数组
    for (int i = 0; i < n; ++i) {
        shiftList[i] = (char*)malloc((n+1) * sizeof(char)); // 每个字符串分配内存
        generateShift(s, shiftList[i], n, i); // 生成移位字符串
    }

    // 4. 排序（C用qsort，替代C++的sort）
    qsort(shiftList, n, sizeof(char*), strCompare);

    // 5. 提取尾字符组成新字符串
    char tail_str[100] = {0}; // 初始化全0
    for (int i = 0; i < n; ++i) {
        tail_str[i] = shiftList[i][n-1]; // 取每个字符串最后一个字符
    }

    // 6. 找原始字符串首字母在tail_str中的位置
    char first_char = s[0];
    int pos = -1;
    for (int i = 0; i < n; ++i) {
        if (tail_str[i] == first_char) {
            pos = i;
            break;
        }
    }

    // 7. 写入输出文件（C用fprintf，替代cout）
    fprintf(fout, "%s\n", tail_str);
    fprintf(fout, "%d\n", pos);

    // 8. 释放内存（C必须手动释放，否则内存泄漏）
    for (int i = 0; i < n; ++i) {
        free(shiftList[i]); // 释放每个字符串
    }
    free(shiftList); // 释放指针数组

    // 关闭文件
    fclose(fin);
    fclose(fout);

    return 0;
}