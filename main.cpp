/*
 * main.cpp —— 程序入口与模块集成（界面/集成层：戚姝婷）
 *
 * 本文件使用 C++11 编写，与 A 的 package.h / list.cpp / fileio.cpp 保持一致：
 * 字符串字段是 std::string，需要修改表头的函数使用 Package *&head。
 * 主菜单循环、子菜单分派、统一结果提示和退出前保存/释放由本文件负责；
 * 业务操作在 business.cpp（B），统计与特色功能在 stats.cpp（C）。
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

#include <cstdio>
#include <string>

#include "package.h"
#include "ui.h"

/*
 * 以下是 D 的 main.cpp 需要调用的 B / C 模块接口。
 * 按分工 public 接口应集中在 A 维护的 package.h；A 目前只提交了数据层声明，
 * 在 A 把这些原型补进 package.h 之前，先在 main.cpp 中临时前置声明，
 * 实现分别在 B 的 business.cpp 和 C 的 stats.cpp（见 docs/接口需求.md）。
 */
int addPackage(Package *&head);
int deletePackage(Package *&head);
int modifyPackage(Package *&head);
int queryByWaybill(Package *head);
int queryByPhone(Package *head);
int queryByShelf(Package *head);
int queryAllPackages(Package *head);
int showPickupCodes(Package *head);

int sortByDate(Package *&head);
int sortByShelf(Package *&head);
int countByStatus(Package *head);
int checkEmptyShelf(Package *head);
int showOverdue(Package *head);
int exportOverdue(Package *head, const std::string &path);

static const std::string OVERDUE_FILE = "overdue.txt";

/* 在 Windows 控制台中把输入、输出代码页设为 UTF-8，避免中文提示乱码。 */
static void initConsole(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

/* 查询子菜单：按 README 的三种条件查询，或显示全部包裹。 */
static void handleQuery(Package *head)
{
    int choice;
    int status = STATUS_ERROR;

    showQueryMenu();
    choice = readMenuChoice(0, 4);
    if (choice <= 0) {
        return;
    }

    switch (choice) {
        case 1:
            status = queryByWaybill(head);
            break;
        case 2:
            status = queryByPhone(head);
            break;
        case 3:
            status = queryByShelf(head);
            break;
        default:
            status = queryAllPackages(head);
            break;
    }
    printResult(status, "查询完成。");
}

/* 排序子菜单：调用 C 的排序函数，排序只改变内存中的链表顺序，不自动保存。 */
static void handleSort(Package *&head)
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
    if (status != STATUS_OK) {
        printResult(status, nullptr);
        return;
    }

    printResult(STATUS_OK, "排序完成，结果只显示在屏幕上，不自动覆盖文件。");
    showStatus = queryAllPackages(head);
    if (showStatus != STATUS_OK) {
        printResult(showStatus, nullptr);
    }
}

/* 超时滞留提醒：先显示清单，再由用户决定是否导出到 overdue.txt。 */
static void handleOverdue(Package *head)
{
    int status;
    int answer;
    int exportStatus;

    status = showOverdue(head);
    if (status != STATUS_OK) {
        printResult(status, nullptr);
        return;
    }

    printResult(STATUS_OK, "超时滞留清单显示完成。");
    answer = readYesNo("是否将超时滞留清单导出到 overdue.txt？(Y/N)：");
    if (answer == 1) {
        exportStatus = exportOverdue(head, OVERDUE_FILE);
        printResult(exportStatus, "超时滞留清单已导出到 overdue.txt。");
    } else if (answer == 0) {
        std::puts("已取消导出。");
    } else {
        std::puts("输入结束，取消导出。");
    }
}

int main(void)
{
    Package *head = nullptr;
    int running = 1;
    int loaded;

    initConsole();

    /* 启动时从当前目录的 packages.txt 加载数据。
       A 的 loadFromFile 返回加载条数（>=0）；打开文件失败返回 STATUS_ERROR。 */
    loaded = loadFromFile(head, DATA_FILE);
    if (loaded >= 0) {
        std::printf("已从 %s 加载 %d 条包裹数据。\n", DATA_FILE, loaded);
    } else {
        std::puts("未找到数据文件或读取失败，将从空链表开始。");
        if (head != nullptr) {
            listDestroy(head);
        }
    }

    while (running) {
        int choice;
        int status;

        showMenu();
        choice = readMenuChoice(0, 10);
        if (choice == -1) {
            std::puts("\n输入结束，自动保存并退出。");
            running = 0;
            break;
        }

        switch (choice) {
            case 0:
                running = 0;
                break;
            case 1:
                status = addPackage(head);
                printResult(status, "包裹入库成功。");
                break;
            case 2:
                status = deletePackage(head);
                printResult(status, "取件成功，包裹已从链表中删除。");
                break;
            case 3:
                status = modifyPackage(head);
                printResult(status, "修改成功。");
                break;
            case 4:
                handleQuery(head);
                break;
            case 5:
                handleSort(head);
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
                if (status >= 0) {
                    printResult(STATUS_OK, "包裹信息已保存到 packages.txt。");
                } else {
                    std::puts("操作失败：无法保存到 packages.txt，请检查文件是否可写。");
                }
                break;
            default:
                break;
        }

        if (running) {
            std::putchar('\n');
        }
    }

    /* 无论正常选择 0 退出还是输入结束，退出前都保存并释放链表。 */
    {
        int saveStatus = saveToFile(head, DATA_FILE);
        if (saveStatus >= 0) {
            printResult(STATUS_OK, "包裹信息已保存到 packages.txt。");
        } else {
            std::puts("退出前保存数据失败，请检查文件是否可写。");
        }
    }
    listDestroy(head);
    std::puts("感谢使用，系统已退出。");
    return 0;
}
