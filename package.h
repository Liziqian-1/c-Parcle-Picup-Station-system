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

#endif /* PACKAGE_H */
