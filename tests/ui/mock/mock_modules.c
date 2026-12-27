/*
 * 仅用于 D 的界面层隔离测试的桩实现，不提交为正式业务代码。
 *
 * 这些函数不读写真实链表，也不实现业务/统计逻辑；只打印调用标记，
 * 并允许测试脚本通过 MOCK_*_STATUS 环境变量指定返回值（0 / 1 / -1），
 * 用来验证 main.c 的菜单分派和 ui.c 的状态码提示是否正确。
 */
#include "package.h"

#include <stdio.h>
#include <stdlib.h>

static int envStatus(const char *name, int def)
{
    const char *value = getenv(name);
    if (value == NULL) {
        return def;
    }
    return atoi(value);
}

int loadFromFile(Package **head, const char *path)
{
    FILE *fp;
    if (head == NULL) {
        return -1;
    }
    *head = NULL;
    fp = fopen(path, "r");
    if (fp == NULL) {
        return 1;
    }
    fclose(fp);
    return envStatus("MOCK_LOAD_STATUS", 0);
}

int saveToFile(Package *head, const char *path)
{
    (void)head;
    printf("[MOCK] saveToFile(%s)\n", path);
    return envStatus("MOCK_SAVE_STATUS", 0);
}

void freeList(Package **head)
{
    if (head != NULL) {
        *head = NULL;
    }
    puts("[MOCK] freeList called");
}

int addPackage(Package **head)
{
    (void)head;
    puts("[MOCK] addPackage");
    return envStatus("MOCK_ADD_STATUS", 0);
}

int deletePackage(Package **head)
{
    (void)head;
    puts("[MOCK] deletePackage");
    return envStatus("MOCK_DELETE_STATUS", 0);
}

int modifyPackage(Package **head)
{
    (void)head;
    puts("[MOCK] modifyPackage");
    return envStatus("MOCK_MODIFY_STATUS", 0);
}

int queryByWaybill(Package *head)
{
    (void)head;
    puts("[MOCK] queryByWaybill data rows");
    return envStatus("MOCK_QUERY_STATUS", 0);
}

int queryByPhone(Package *head)
{
    (void)head;
    puts("[MOCK] queryByPhone data rows");
    return envStatus("MOCK_QUERY_STATUS", 0);
}

int queryByShelf(Package *head)
{
    (void)head;
    puts("[MOCK] queryByShelf data rows");
    return envStatus("MOCK_QUERY_STATUS", 0);
}

int queryAllPackages(Package *head)
{
    (void)head;
    puts("[MOCK] queryAllPackages data rows");
    return envStatus("MOCK_QUERYALL_STATUS", 0);
}

int showPickupCodes(Package *head)
{
    (void)head;
    puts("[MOCK] showPickupCodes rows");
    return envStatus("MOCK_CODES_STATUS", 0);
}

int sortByDate(Package **head)
{
    (void)head;
    puts("[MOCK] sortByDate");
    return envStatus("MOCK_SORT_STATUS", 0);
}

int sortByShelf(Package **head)
{
    (void)head;
    puts("[MOCK] sortByShelf");
    return envStatus("MOCK_SORT_STATUS", 0);
}

int countByStatus(Package *head)
{
    (void)head;
    puts("[MOCK] countByStatus output");
    return envStatus("MOCK_COUNT_STATUS", 0);
}

int checkEmptyShelf(Package *head)
{
    (void)head;
    puts("[MOCK] checkEmptyShelf output");
    return envStatus("MOCK_SHELF_STATUS", 0);
}

int showOverdue(Package *head)
{
    (void)head;
    puts("[MOCK] showOverdue list");
    return envStatus("MOCK_OVERDUE_STATUS", 0);
}

int exportOverdue(Package *head, const char *path)
{
    (void)head;
    printf("[MOCK] exportOverdue -> %s\n", path);
    return envStatus("MOCK_EXPORT_STATUS", 0);
}

int daysBetween(const char *a, const char *b)
{
    (void)a;
    (void)b;
    return 0;
}
