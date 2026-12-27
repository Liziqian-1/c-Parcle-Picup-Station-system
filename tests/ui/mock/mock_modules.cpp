/*
 * D 的界面层隔离测试中只替换 B / C 的模块实现。
 * A 的 list.cpp、fileio.cpp 是真实的（用真实 packages.txt 验证加载和保存）；
 * 这里的 B / C 桩只打印调用标记，并用 MOCK_*_STATUS 环境变量模拟 0 / 1 / -1。
 * 它们不是正式业务代码，不参与最终程序的编译。
 */
#include "package.h"

#include <cstdio>
#include <cstdlib>
#include <string>

static int envStatus(const char *name, int def)
{
    const char *value = std::getenv(name);
    if (value == nullptr) {
        return def;
    }
    return std::atoi(value);
}

int addPackage(Package *&head)
{
    (void)head;
    std::puts("[MOCK] addPackage");
    return envStatus("MOCK_ADD_STATUS", STATUS_OK);
}

int deletePackage(Package *&head)
{
    (void)head;
    std::puts("[MOCK] deletePackage");
    return envStatus("MOCK_DELETE_STATUS", STATUS_OK);
}

int modifyPackage(Package *&head)
{
    (void)head;
    std::puts("[MOCK] modifyPackage");
    return envStatus("MOCK_MODIFY_STATUS", STATUS_OK);
}

int queryByWaybill(Package *head)
{
    (void)head;
    std::puts("[MOCK] queryByWaybill data rows");
    return envStatus("MOCK_QUERY_STATUS", STATUS_OK);
}

int queryByPhone(Package *head)
{
    (void)head;
    std::puts("[MOCK] queryByPhone data rows");
    return envStatus("MOCK_QUERY_STATUS", STATUS_OK);
}

int queryByShelf(Package *head)
{
    (void)head;
    std::puts("[MOCK] queryByShelf data rows");
    return envStatus("MOCK_QUERY_STATUS", STATUS_OK);
}

int queryAllPackages(Package *head)
{
    (void)head;
    std::puts("[MOCK] queryAllPackages data rows");
    return envStatus("MOCK_QUERYALL_STATUS", STATUS_OK);
}

int showPickupCodes(Package *head)
{
    (void)head;
    std::puts("[MOCK] showPickupCodes rows");
    return envStatus("MOCK_CODES_STATUS", STATUS_OK);
}

int sortByDate(Package *&head)
{
    (void)head;
    std::puts("[MOCK] sortByDate");
    return envStatus("MOCK_SORT_STATUS", STATUS_OK);
}

int sortByShelf(Package *&head)
{
    (void)head;
    std::puts("[MOCK] sortByShelf");
    return envStatus("MOCK_SORT_STATUS", STATUS_OK);
}

int countByStatus(Package *head)
{
    (void)head;
    std::puts("[MOCK] countByStatus output");
    return envStatus("MOCK_COUNT_STATUS", STATUS_OK);
}

int checkEmptyShelf(Package *head)
{
    (void)head;
    std::puts("[MOCK] checkEmptyShelf output");
    return envStatus("MOCK_SHELF_STATUS", STATUS_OK);
}

int showOverdue(Package *head)
{
    (void)head;
    std::puts("[MOCK] showOverdue list");
    return envStatus("MOCK_OVERDUE_STATUS", STATUS_OK);
}

int exportOverdue(Package *head, const std::string &path)
{
    (void)head;
    std::printf("[MOCK] exportOverdue -> %s\n", path.c_str());
    return envStatus("MOCK_EXPORT_STATUS", STATUS_OK);
}

int daysBetween(const std::string &a, const std::string &b)
{
    (void)a;
    (void)b;
    return 0;
}
