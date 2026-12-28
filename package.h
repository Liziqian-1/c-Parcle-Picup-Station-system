#ifndef PACKAGE_H
#define PACKAGE_H
#include <string>
#define STATUS_OK        0    /* 操作成功 */
#define STATUS_NOTFOUND  1    /* 未找到 */
#define STATUS_ERROR    (-1)  /* 参数非法或操作失败 */

#define DATA_FILE "packages.txt"
struct Package {
    std::string id;         /* 运单号，唯一，查重主键 */
    std::string receiver;   /* 收件人 */
    std::string phone;      /* 手机号 */
    std::string shelf;      /* 货架位，格式 区-排-位 */
    std::string inDate;     /* 入库时间 YYYY-MM-DD */
    int  status;            /* 0 在库待取，1 已取件 */
    std::string code;       /* 4 位取件码 */
    Package *next;          /* 指向下一个结点 */
    Package() : status(0), next(nullptr) {}
};

/* ---------- 链表操作 ---------- */

/* 尾插一个包裹结点；成功返回 STATUS_OK */
int      listInsertTail(Package *&head, const Package &data);
/* 按运单号查找；找到返回结点指针，否则返回 nullptr */
Package *listFindById(Package *head, const std::string &id);
/* 按运单号删除结点；成功 STATUS_OK，未找到 STATUS_NOTFOUND */
int      listDeleteById(Package *&head, const std::string &id);
/* 统计链表结点个数 */
int      listLength(Package *head);
/* 释放整条链表，并把头指针置为 nullptr */
void     listDestroy(Package *&head);
/* ---------- 文件操作 ---------- */
/* 从文件加载包裹数据（每行 7 字段，用 | 分隔）；返回加载条数，失败返回 STATUS_ERROR */
int      loadFromFile(Package *&head, const std::string &path);

/* 将链表全部写回文件（覆盖方式）；返回写入条数，失败返回 STATUS_ERROR */
int      saveToFile(Package *head, const std::string &path);

/* ---------- 业务层操作（由 B 在 business.cpp 中实现） ---------- */

/* 菜单1：包裹入库（查重+生成4位唯一取件码+尾插）；成功 STATUS_OK，重复或非法输入 STATUS_ERROR */
int      addPackage(Package *&head);
/* 菜单2：包裹取件（按运单号删除）；成功 STATUS_OK，未找到 STATUS_NOTFOUND，其他失败 STATUS_ERROR */
int      deletePackage(Package *&head);
/* 菜单3：修改包裹信息（取件码不可改）；成功 STATUS_OK，未找到 STATUS_NOTFOUND，失败 STATUS_ERROR */
int      modifyPackage(Package *&head);
/* 菜单4-1：按运单号查询并打印；有结果 STATUS_OK，无结果 STATUS_NOTFOUND */
int      queryByWaybill(Package *head);
/* 菜单4-2：按手机号查询并打印；有结果 STATUS_OK，无结果 STATUS_NOTFOUND */
int      queryByPhone(Package *head);
/* 菜单4-3：按货架位查询并打印；有结果 STATUS_OK，无结果 STATUS_NOTFOUND */
int      queryByShelf(Package *head);
/* 菜单4-4：显示全部包裹；有记录 STATUS_OK，空链表 STATUS_NOTFOUND */
int      queryAllPackages(Package *head);
/* 菜单7：显示各包裹的运单号与取件码；有记录 STATUS_OK，空链表 STATUS_NOTFOUND */
int      showPickupCodes(Package *head);

/* ---------- 统计与特色功能（由 C 在 stats.cpp 中实现） ---------- */

/* 菜单5-1：按入库日期排序（只改内存链表顺序）；成功 STATUS_OK，空链表 STATUS_NOTFOUND */
int      sortByDate(Package *&head);
/* 菜单5-2：按货架位排序（只改内存链表顺序）；返回值同 sortByDate */
int      sortByShelf(Package *&head);
/* 菜单6：按取件状态统计并打印数量与占比；成功 STATUS_OK（空链表也正常输出） */
int      countByStatus(Package *head);
/* 菜单9：货架空位查询；完成 STATUS_OK，输入非法或失败 STATUS_ERROR */
int      checkEmptyShelf(Package *head);
/* 菜单8：打印入库超过3天且未取件的包裹；有超时 STATUS_OK，无超时 STATUS_NOTFOUND */
int      showOverdue(Package *head);
/* 超时清单导出到 path；成功 STATUS_OK，失败 STATUS_ERROR */
int      exportOverdue(Package *head, const std::string &path);
/* 计算两个 YYYY-MM-DD 日期之间的天数差（供超时判断使用） */
int      daysBetween(const std::string &a, const std::string &b);

#endif /* PACKAGE_H */
