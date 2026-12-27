# D 界面层隔离测试（`tests/ui`）

这是 D（戚姝婷）为 `main.c`、`ui.c`、`ui.h` 准备的**界面层隔离测试**。它用一组桩函数模拟 A/B/C 的返回值，检查菜单分派、输入校验、统一提示和退出流程；**不测试真实链表、文件、业务和统计实现**，也**不参与最终程序的编译**。

## 文件说明

| 文件 | 说明 |
| --- | --- |
| `run_ui_tests.ps1` | 测试脚本：复制 D 的源文件到临时目录、编译并执行 9 组测试 |
| `mock/mock_package.h` | 测试用桩头文件；脚本在临时目录中把它复制为 `package.h`。它不是 A 的最终 `package.h` |
| `mock/mock_modules.c` | 测试用桩实现：只打印调用标记，用 `MOCK_*_STATUS` 环境变量模拟返回值 0 / 1 / -1 |

测试时会复制仓库根目录的 `main.c`、`ui.c`、`ui.h` 到临时目录，把 `mock_package.h` 复制为临时目录的 `package.h`。这保证即使以后 A 在仓库根目录提交了真正的 `package.h`，本测试也不会混用真实业务模块和桩实现。临时目录在脚本结束时删除。

## 运行方法

需要 PowerShell（Windows PowerShell 5.1 或 PowerShell 7）和 GCC。若 `gcc` 已经在 `PATH` 中：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests\ui\run_ui_tests.ps1
```

若 `gcc` 不在 `PATH` 中，用 `-Gcc` 指定 `gcc.exe` 的完整路径，例如：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests\ui\run_ui_tests.ps1 -Gcc "C:\mingw64\bin\gcc.exe"
```

脚本对 `main.c`、`ui.c`、`mock_modules.c` 使用 `gcc -std=c99 -Wall -Wextra` 编译；若有编译错误会停止并提示。全部测试通过时退出码为 0，有失败时为 1。

## 覆盖的 9 组测试

| 用例 | 验证内容 |
| --- | --- |
| invalid-menu | 输入 `abc`、`1abc`、`-1`、`99` 都提示“输入有误，请重新输入。”，不误入功能；`0` 正常保存退出 |
| overlong-menu | 超长输入 `1` + 70 个空格 + `2`（超过 64 字节菜单缓冲区）必须被拒绝并重读，不能把截断的前缀 `1` 当成合法编号 |
| eof-exit | 输入 `1` 后直接 EOF：先执行功能，再自动保存、调用 `freeList` 并退出 |
| all-menu-dispatch | 走完 1～10 号主菜单及查询/排序子菜单，检查调用了对应的 A/B/C 桩函数、提示正确 |
| failed-status | 桩返回 `1` 打印“未找到。”，返回 `-1` 打印“操作失败，请检查输入。”；保存失败也有提示 |
| query-not-found | 查询返回 1 时提示“未找到。”且不打印“查询完成。” |
| sort-failure | 排序返回 1 时提示“未找到。”，不再调用显示全部 |
| overdue-cancel | 导出询问输入 `maybe` 提示“输入有误，请输入 Y 或 N。”，输入 `N` 取消且不调用导出 |
| missing-data-file | 工作目录没有 `packages.txt` 时提示“未找到数据文件，将从空链表开始。”，程序继续可操作 |

## 与正式测试的关系

- 这里的结果对应 `docs/测试用例表.md` 第三节的 D 隔离自测（D-01～D-08），可作为 D2 阶段的回归测试。
- `docs/测试用例表.md` 第二节的 TC-01～TC-41 是整机测试用例，必须等 A 的 `package.h`、`list.c`、`fileio.c`，B 的 `business.c`，C 的 `stats.c` 合入后用真实程序执行，不能拿本目录的桩结果代替。
- 正式编译（`gcc -std=c99 -Wall -Wextra -o express.exe main.c ui.c list.c fileio.c business.c stats.c`）不包含 `tests/ui`；请勿把桩头文件当成 `package.h` 提交或使用。
- 等 A 提交正式 `package.h` 后，如果接口名有调整，本目录的桩头文件也要跟着更新；整机联调阶段也可以再补一份按真实接口编写的回归脚本。
