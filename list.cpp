/* list.cpp —— 单链表基础操作（C++ 语法，手写结点，不使用 STL 容器） */
#include "package.h"

/* 尾插一个包裹结点；成功返回 STATUS_OK */
int listInsertTail(Package *&head, const Package &data)
{
    Package *node = new Package(data);   /* 复制数据域；构造函数会把 next 置 nullptr */
    if (node == nullptr) {
        return STATUS_ERROR;             /* 内存分配失败 */
    }
    node->next = nullptr;                /* 新结点一定是链尾 */

    if (head == nullptr) {               /* 空链表：新结点即为头结点 */
        head = node;
        return STATUS_OK;
    }

    Package *cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;                 /* 走到链尾 */
    }
    cur->next = node;
    return STATUS_OK;
}

/* 按运单号查找；找到返回结点指针，否则返回 nullptr */
Package *listFindById(Package *head, const std::string &id)
{
    for (Package *cur = head; cur != nullptr; cur = cur->next) {
        if (cur->id == id) {
            return cur;
        }
    }
    return nullptr;
}

/* 按运单号删除结点；成功 STATUS_OK，未找到 STATUS_NOTFOUND */
int listDeleteById(Package *&head, const std::string &id)
{
    Package *cur = head;
    Package *prev = nullptr;

    while (cur != nullptr && cur->id != id) {
        prev = cur;                      /* prev 始终跟在 cur 前面 */
        cur = cur->next;
    }

    if (cur == nullptr) {                /* 遍历完没找到 */
        return STATUS_NOTFOUND;
    }

    if (prev == nullptr) {               /* 删除的是头结点 */
        head = cur->next;
    } else {
        prev->next = cur->next;          /* 前驱跳过待删结点 */
    }
    delete cur;                          /* 释放内存，避免泄漏 */
    return STATUS_OK;
}

/* 统计链表结点个数 */
int listLength(Package *head)
{
    int n = 0;
    for (Package *cur = head; cur != nullptr; cur = cur->next) {
        n++;
    }
    return n;
}

/* 释放整条链表，并把头指针置为 nullptr（防止野指针） */
void listDestroy(Package *&head)
{
    while (head != nullptr) {
        Package *next = head->next;      /* 先保存后继，再释放当前 */
        delete head;
        head = next;
    }
    head = nullptr;
}
