#ifndef UI_H
#define UI_H

#include <stddef.h>

/*
 * 界面层（D：戚姝婷）对外提供的函数。
 * 只负责菜单显示、键盘输入校验和统一结果提示，不直接访问链表结点。
 */

/* 显示主菜单、查询子菜单和排序子菜单。 */
void showMenu(void);
void showQueryMenu(void);
void showSortMenu(void);

/*
 * 从标准输入读取一行，去掉行尾换行符。
 * 正常读到一行返回 0；输入结束（EOF）返回 -1；
 * 输入行过长、已被截断并丢弃剩余字符时返回 2（调用者应按非法输入处理）。
 */
int readLineInput(char *buffer, size_t size);

/*
 * 读取 [min, max] 范围内的整数。
 * 非数字、带多余字符或超出范围的输入会提示“输入有误，请重新输入”并重读。
 * 输入结束（EOF）返回 -1。
 */
int readMenuChoice(int min, int max);

/*
 * 询问是/否问题。
 * 返回 1 表示是，0 表示否，-1 表示输入结束。
 */
int readYesNo(const char *prompt);

/*
 * 按业务函数的状态码打印统一提示：
 * 0 成功（打印 successMessage，若为空则打印“操作成功。”）
 * 1 未找到
 * -1 失败
 */
void printResult(int status, const char *successMessage);

#endif
