/*
 * 仅用于 D 的界面层隔离测试的桩头文件，不是最终程序的 package.h。
 * 正式程序必须使用 A（李梓芊）维护的 package.h、list.c、fileio.c 和
 * B（张墨妍）的 business.c、C（丁小西）的 stats.c。
 * 测试脚本会把本文件复制为临时构建目录里的 package.h，再编译 main.c / ui.c。
 */
#ifndef MOCK_PACKAGE_H
#define MOCK_PACKAGE_H

#define MOCK_STATUS_IN_STOCK 0
#define MOCK_STATUS_PICKED_UP 1

typedef struct Package {
    char waybill[32];
    char recipient[32];
    char phone[20];
    char shelf[16];
    char inDate[12];
    int status;
    char pickupCode[8];
    struct Package *next;
} Package;

int loadFromFile(Package **head, const char *path);
int saveToFile(Package *head, const char *path);
void freeList(Package **head);

int addPackage(Package **head);
int deletePackage(Package **head);
int modifyPackage(Package **head);
int queryByWaybill(Package *head);
int queryByPhone(Package *head);
int queryByShelf(Package *head);
int queryAllPackages(Package *head);
int showPickupCodes(Package *head);

int sortByDate(Package **head);
int sortByShelf(Package **head);
int countByStatus(Package *head);
int checkEmptyShelf(Package *head);
int showOverdue(Package *head);
int exportOverdue(Package *head, const char *path);
int daysBetween(const char *a, const char *b);

#endif
