#include "ui.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int readLineInput(char *buffer, size_t size)
{
    size_t len;

    if (buffer == NULL || size == 0) {
        return -1;
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return -1;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[--len] = '\0';
    } else if (len == size - 1) {
        /* 输入行太长：丢弃本行剩余字符，避免它们被当成下一次菜单输入。 */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* 丢弃 */
        }
        /* 必须告诉调用者这是被截断的无效输入，不能让截断后的前缀侥幸通过校验。 */
        return 2;
    }
    if (len > 0 && buffer[len - 1] == '\r') {
        buffer[--len] = '\0';
    }
    return 0;
}

int readMenuChoice(int min, int max)
{
    char line[64];

    for (;;) {
        char *end = NULL;
        char *p = NULL;
        long value = 0;
        int readStatus;

        printf("请输入功能编号（%d-%d）：", min, max);
        fflush(stdout);
        readStatus = readLineInput(line, sizeof(line));
        if (readStatus == -1) {
            return -1;
        }
        if (readStatus != 0) {
            puts("输入有误，请重新输入。");
            continue;
        }

        errno = 0;
        value = strtol(line, &end, 10);
        p = end;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (end == line || *p != '\0' || errno == ERANGE ||
            value < min || value > max) {
            puts("输入有误，请重新输入。");
            continue;
        }
        return (int)value;
    }
}

static int equalsIgnoreCase(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int readYesNo(const char *prompt)
{
    char line[32];

    for (;;) {
        int readStatus;
        if (prompt != NULL) {
            printf("%s", prompt);
            fflush(stdout);
        }
        readStatus = readLineInput(line, sizeof(line));
        if (readStatus == -1) {
            return -1;
        }
        if (readStatus != 0) {
            puts("输入有误，请输入 Y 或 N。");
            continue;
        }
        if (equalsIgnoreCase(line, "y") || equalsIgnoreCase(line, "yes") ||
            strcmp(line, "1") == 0 || strcmp(line, "是") == 0) {
            return 1;
        }
        if (equalsIgnoreCase(line, "n") || equalsIgnoreCase(line, "no") ||
            strcmp(line, "0") == 0 || strcmp(line, "否") == 0) {
            return 0;
        }
        puts("输入有误，请输入 Y 或 N。");
    }
}

void printResult(int status, const char *successMessage)
{
    if (status == 0) {
        if (successMessage != NULL && successMessage[0] != '\0') {
            puts(successMessage);
        } else {
            puts("操作成功。");
        }
    } else if (status == 1) {
        puts("未找到。");
    } else {
        puts("操作失败，请检查输入。");
    }
    fflush(stdout);
}

void showMenu(void)
{
    puts("");
    puts("============================================================");
    puts("                  快递驿站包裹管理系统");
    puts("============================================================");
    puts("   1. 包裹入库");
    puts("   2. 包裹取件（删除）");
    puts("   3. 修改包裹信息");
    puts("   4. 查询包裹");
    puts("   5. 包裹排序");
    puts("   6. 状态统计");
    puts("   7. 取件码管理");
    puts("   8. 超时滞留提醒");
    puts("   9. 货架空位查询");
    puts("  10. 保存包裹信息");
    puts("   0. 退出系统");
    puts("============================================================");
}

void showQueryMenu(void)
{
    puts("");
    puts("---------------------- 查询包裹 ----------------------");
    puts("   1. 按运单号查询");
    puts("   2. 按手机号查询");
    puts("   3. 按货架位查询");
    puts("   4. 显示全部包裹");
    puts("   0. 返回主菜单");
    puts("------------------------------------------------------");
}

void showSortMenu(void)
{
    puts("");
    puts("---------------------- 包裹排序 ----------------------");
    puts("   1. 按入库日期排序");
    puts("   2. 按货架位排序");
    puts("   0. 返回主菜单");
    puts("------------------------------------------------------");
}
