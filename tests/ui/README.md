# D 界面层隔离测试（包含真实 A 数据层）

本目录是 D（戚姝婷）为界面层准备的隔离/半集成测试。2026-12-27 项目按 A 的提交切换到 C++11（`std::string`、`.cpp` 文件）后，本测试也改为用 g++ 编译：

- **D 的 `main.cpp`、`ui.cpp`、`ui.h` 用真实文件**；
- **A 的 `package.h`、`list.cpp`、`fileio.cpp` 用真实实现**（测试时复制到临时构建目录，用真实 `packages.txt` 验证加载和保存）；
- **只把 B 的 `business.cpp` 和 C 的 `stats.cpp` 替换成桩函数**（`mock/mock_modules.cpp` 只打印调用标记，并用 `MOCK_*_STATUS` 环境变量模拟返回值）。

所以这不是纯 mock 的界面测试：它同时验证 D 的界面代码能否和 A 的真实数据层在 C++ 接口上编译、加载和保存。但 B/C 业务和统计逻辑仍未接入，**不是整机测试**。

## 文件说明

| 文件 | 说明 |
| --- | --- |
| `run_ui_tests.ps1` | 测试脚本：复制 D 的源文件和 A 的真实数据层到临时目录，用 g++ 编译后运行 9 组测试 |
| `mock/mock_modules.cpp` | 只替换 B/C 函数的测试桩；不是正式业务代码，不参与最终程序编译 |

旧的 `mock_package.h` 和旧 C 版 `mock_modules.c` 已随项目改为 C++11 移除/替换。

## 运行方法

需要 PowerShell（Windows PowerShell 5.1 或 PowerShell 7）和 g++（C++11 及以上）。若 `g++` 已在 `PATH` 中：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests\ui\run_ui_tests.ps1
```

若 `g++` 不在 `PATH` 中，用 `-Gxx` 指定 `g++.exe` 的完整路径：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests\ui\run_ui_tests.ps1 -Gxx "C:\mingw64\bin\g++.exe"
```

脚本对 `main.cpp`、`ui.cpp`、`list.cpp`、`fileio.cpp`、`mock_modules.cpp` 使用 `g++ -std=c++11 -Wall -Wextra` 编译。全部通过时退出码为 0，有失败时为 1。脚本运行期间会在 `%TEMP%` 下创建临时目录，结束后删除；不会改写仓库的 `packages.txt`。

## 覆盖的 9 组测试

| 用例 | 验证内容 |
| --- | --- |
| invalid-menu | 输入 `abc`、`1abc`、`-1`、`99` 都提示“输入有误，请重新输入。”，不误入功能；`0` 正常退出并保存 |
| overlong-menu | 超长输入 `1` + 70 个空格 + `2`（超过 64 字节菜单缓冲区）必须被拒绝并重读，不能把截断的前缀 `1` 当成合法编号 |
| eof-exit | 输入 `1` 后直接 EOF：先执行功能，再自动保存并退出 |
| all-menu-dispatch | 走完 1～10 号主菜单及查询/排序子菜单，检查调用了对应的 B/C 桩函数、提示正确；退出后真实 `packages.txt` 仍有 12 条记录 |
| failed-status | B/C 桩返回 `1` 打印“未找到。”，返回 `-1` 打印“操作失败，请检查输入。” |
| query-not-found | 查询返回 1 时提示“未找到。”且不打印“查询完成。” |
| sort-failure | 排序返回 1 时提示“未找到。”，不再调用显示全部 |
| overdue-cancel | 导出询问输入 `maybe` 提示“输入有误，请输入 Y 或 N。”，输入 `N` 取消且不调用导出 |
| missing-data-file | 工作目录没有 `packages.txt` 时提示“未找到数据文件或读取失败，将从空链表开始。”，程序继续可操作；退出保存后生成空的 `packages.txt` |

## 与正式测试的关系

- 这里的隔离结果对应 `docs/测试用例表.md` 第三节 D 的隔离自测；不能代替第二节 TC-01～TC-41 的整机测试。
- 正式编译（`g++ -std=c++11 -Wall -Wextra -o express.exe main.cpp ui.cpp list.cpp fileio.cpp business.cpp stats.cpp`）不包含本目录；请勿把 `tests/ui/mock/mock_modules.cpp` 当成 B/C 的正式实现。
- 等 B 提交 `business.cpp`、C 提交 `stats.cpp` 后，需要重新做整机编译和测试；本测试不能证明 B/C 功能正确。
- 如果 A 在 `package.h` 中补充了 B/C 函数的正式原型，`main.cpp` 中临时的前置声明可以删除；本测试的 `mock_modules.cpp` 也要跟着对齐签名。
