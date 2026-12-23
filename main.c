/*
 * main.c —— 程序入口与模块集成（界面/集成层：戚姝婷）
 *
 * 负责主菜单循环、把菜单选择交给 A/B/C 的模块函数、按状态码打印统一提示，
 * 并在退出时保存数据和释放链表。业务函数的具体实现分别位于 list.c、fileio.c、
 * business.c 和 stats.c。
 */

#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <stdio.h>

#include "package.h"
#include "ui.h"

#define DATA_FILE "packages.txt"
#define OVERDUE_FILE "overdue.txt"

/* 在 Windows 控制台中把输入、输出代码页设为 UTF-8，避免中文提示乱码。 */
static void initConsole(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

/* 查询子菜单：按 README 的三种条件查询，或显示全部包裹。 */
static void handleQuery(Package **head)
{
    int choice;
    int status = -1;

    showQueryMenu();
    choice = readMenuChoice(0, 4);
    if (choice <= 0) {
        return;
    }

    switch (choice) {
        case 1:
            status = queryByWaybill(*head);
            break;
        case 2:
            status = queryByPhone(*head);
            break;
        case 3:
            status = queryByShelf(*head);
            break;
        default:
            status = queryAllPackages(*head);
            break;
    }
    printResult(status, "查询完成。");
}

/* 排序子菜单：调用 C 的排序函数，排序只改变内存中的链表顺序，不自动保存。 */
static void handleSort(Package **head)
{
    int choice;
    int status;
    int showStatus;

    showSortMenu();
    choice = readMenuChoice(0, 2);
    if (choice <= 0) {
        return;
    }

    if (choice == 1) {
        status = sortByDate(head);
    } else {
        status = sortByShelf(head);
    }
    if (status != 0) {
        printResult(status, NULL);
        return;
    }

    printResult(0, "排序完成，结果只显示在屏幕上，不自动覆盖文件。");
    showStatus = queryAllPackages(*head);
    if (showStatus != 0) {
        printResult(showStatus, NULL);
    }
}

/* 超时滞留提醒：先显示清单，再由用户决定是否导出到 overdue.txt。 */
static void handleOverdue(Package *head)
{
    int status;
    int answer;
    int exportStatus;

    status = showOverdue(head);
    if (status != 0) {
        printResult(status, NULL);
        return;
    }

    printResult(0, "超时滞留清单显示完成。");
    answer = readYesNo("是否将超时滞留清单导出到 overdue.txt？(Y/N)：");
    if (answer == 1) {
        exportStatus = exportOverdue(head, OVERDUE_FILE);
        printResult(exportStatus, "超时滞留清单已导出到 overdue.txt。");
    } else if (answer == 0) {
        puts("已取消导出。");
    } else {
        puts("输入结束，取消导出。");
    }
}

int main(void)
{
    Package *head = NULL;
    int running = 1;
    int loadStatus;

    initConsole();

    /* 启动时从当前目录的 packages.txt 加载数据。 */
    loadStatus = loadFromFile(&head, DATA_FILE);
    if (loadStatus == 0) {
        printf("已从 %s 加载包裹数据。\n", DATA_FILE);
    } else if (loadStatus == 1) {
        printf("未找到数据文件，将从空链表开始。\n");
    } else {
        printf("数据文件读取失败，将从空链表开始。\n");
    }

    /* 加载失败时清空可能已经建立的链表，保证后续操作从空表开始。 */
    if (loadStatus != 0) {
        if (head != NULL) {
            freeList(&head);
        }
        head = NULL;
    }

    while (running) {
        int choice;
        int status;

        showMenu();
        choice = readMenuChoice(0, 10);
        if (choice == -1) {
            puts("\n输入结束，自动保存并退出。");
            running = 0;
            break;
        }

        switch (choice) {
            case 0:
                running = 0;
                break;
            case 1:
                status = addPackage(&head);
                printResult(status, "包裹入库成功。");
                break;
            case 2:
                status = deletePackage(&head);
                printResult(status, "取件成功，包裹已从链表中删除。");
                break;
            case 3:
                status = modifyPackage(&head);
                printResult(status, "修改成功。");
                break;
            case 4:
                handleQuery(&head);
                break;
            case 5:
                handleSort(&head);
                break;
            case 6:
                status = countByStatus(head);
                printResult(status, "统计完成。");
                break;
            case 7:
                status = showPickupCodes(head);
                printResult(status, "取件码查询完成。");
                break;
            case 8:
                handleOverdue(head);
                break;
            case 9:
                status = checkEmptyShelf(head);
                printResult(status, "货架位查询完成。");
                break;
            case 10:
                status = saveToFile(head, DATA_FILE);
                printResult(status, "包裹信息已保存到 packages.txt。");
                break;
            default:
                break;
        }

        if (running) {
            putchar('\n');
        }
    }

    /* 无论正常选择 0 退出还是输入结束，退出前都保存并释放链表。 */
    {
        int saveStatus = saveToFile(head, DATA_FILE);
        if (saveStatus == 0) {
            printf("包裹信息已保存到 %s。\n", DATA_FILE);
        } else {
            puts("退出前保存数据失败，请检查文件是否可写。");
        }
    }
    freeList(&head);
    puts("感谢使用，系统已退出。");
    return 0;
}
