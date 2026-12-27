/* fileio.cpp —— 文件加载与保存（C++ 语法，每行 7 字段，用 | 分隔） */
#include <cstdlib>   /* atoi */
#include <fstream>   /* ifstream / ofstream */
#include <string>    /* getline */
#include "package.h"

/* 把一行文本按 | 拆成 7 个字段；成功返回 true */
static bool splitFields(const std::string &line, std::string fields[], int maxFields)
{
    std::string::size_type start = 0;

    for (int i = 0; i < maxFields; ++i) {
        std::string::size_type pos = line.find('|', start);
        if (pos == std::string::npos) {
            if (i == maxFields - 1) {          /* 最后一个字段到行尾 */
                fields[i] = line.substr(start);
                return true;
            }
            return false;                     /* 字段不足 */
        }
        fields[i] = line.substr(start, pos - start);
        start = pos + 1;
    }
    return true;
}

static void trimCR(std::string &s)
{
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) {
        s.pop_back();
    }
}

/* 从文件加载包裹数据到链表；返回加载条数，失败返回 STATUS_ERROR */
int loadFromFile(Package *&head, const std::string &path)
{
    std::ifstream fp(path.c_str());
    if (!fp.is_open()) {
        return STATUS_ERROR;   /* 文件不存在时由界面层提示"从空链表开始" */
    }

    std::string line;
    int count = 0;

    while (std::getline(fp, line)) {
        trimCR(line);
        if (line.empty()) {
            continue;          /* 跳过空行 */
        }

        std::string fields[7];
        if (!splitFields(line, fields, 7)) {
            continue;          /* 字段数不对，跳过该行 */
        }

        Package data;
        data.id       = fields[0];
        data.receiver = fields[1];
        data.phone    = fields[2];
        data.shelf    = fields[3];
        data.inDate   = fields[4];
        data.status   = std::atoi(fields[5].c_str());   /* 0 在库 / 1 已取件 */
        data.code     = fields[6];

        if (listInsertTail(head, data) == STATUS_OK) {
            count++;
        }
    }

    fp.close();
    return count;
}

/* 将链表全部写回文件（覆盖方式）；返回写入条数，失败返回 STATUS_ERROR */
int saveToFile(Package *head, const std::string &path)
{
    std::ofstream fp(path.c_str());
    if (!fp.is_open()) {
        return STATUS_ERROR;   /* 工作目录无写权限等情况 */
    }

    int count = 0;
    for (Package *cur = head; cur != nullptr; cur = cur->next) {
        fp << cur->id << '|' << cur->receiver << '|' << cur->phone << '|'
           << cur->shelf << '|' << cur->inDate << '|' << cur->status << '|'
           << cur->code << '\n';
        count++;
    }

    fp.close();
    return count;
}
