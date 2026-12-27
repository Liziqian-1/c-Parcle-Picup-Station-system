[CmdletBinding()]
param(
    [string]$Gxx = "g++"
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$utf8 = New-Object System.Text.UTF8Encoding($false)
[Console]::OutputEncoding = $utf8
$OutputEncoding = $utf8

$required = @(
    (Join-Path $repoRoot "main.cpp"),
    (Join-Path $repoRoot "ui.cpp"),
    (Join-Path $repoRoot "ui.h"),
    (Join-Path $repoRoot "package.h"),
    (Join-Path $repoRoot "list.cpp"),
    (Join-Path $repoRoot "fileio.cpp"),
    (Join-Path $repoRoot "packages.txt"),
    (Join-Path $PSScriptRoot "mock\mock_modules.cpp")
)
foreach ($file in $required) {
    if (-not (Test-Path -LiteralPath $file)) {
        Write-Host "缺少文件：$file"
        exit 2
    }
}

$script:tempRoot = Join-Path $env:TEMP ("parcel-ui-tests-" + [Guid]::NewGuid().ToString("N"))
$script:exe = Join-Path $script:tempRoot "ui_tests.exe"
$script:passed = 0
$script:failed = 0

Get-ChildItem Env: | Where-Object { $_.Name -like "MOCK_*" } | ForEach-Object {
    Remove-Item -Path ("Env:" + $_.Name) -ErrorAction SilentlyContinue
}

function Invoke-UiTest {
    param(
        [string]$Name,
        [string]$InputText,
        [string[]]$Expected = @(),
        [string[]]$Forbidden = @(),
        [hashtable]$MockEnv = @{},
        [switch]$NoDataFile,
        [int]$ExpectedDataLines = -1
    )

    $work = Join-Path $script:tempRoot ("work-" + $Name)
    New-Item -ItemType Directory -Path $work -Force | Out-Null
    if (-not $NoDataFile) {
        Copy-Item -LiteralPath (Join-Path $repoRoot "packages.txt") -Destination (Join-Path $work "packages.txt")
    }

    foreach ($key in $MockEnv.Keys) {
        Set-Item -Path ("Env:" + $key) -Value ([string]$MockEnv[$key])
    }

    Push-Location $work
    try {
        $output = $InputText | & $script:exe 2>&1 | Out-String
    }
    finally {
        Pop-Location
        foreach ($key in $MockEnv.Keys) {
            Remove-Item -Path ("Env:" + $key) -ErrorAction SilentlyContinue
        }
    }

    $problems = @()
    foreach ($item in $Expected) {
        if (-not $output.Contains($item)) {
            $problems += "缺少预期输出：$item"
        }
    }
    foreach ($item in $Forbidden) {
        if ($output.Contains($item)) {
            $problems += "出现了不应出现的输出：$item"
        }
    }
    if ($ExpectedDataLines -ge 0) {
        $dataPath = Join-Path $work "packages.txt"
        if (-not (Test-Path -LiteralPath $dataPath)) {
            $problems += "预期数据文件存在，但没有找到 packages.txt"
        }
        else {
            $lineCount = @(Get-Content -LiteralPath $dataPath -ErrorAction SilentlyContinue | Where-Object { $_.Trim() -ne "" }).Count
            if ($lineCount -ne $ExpectedDataLines) {
                $problems += ("packages.txt 行数应为 {0}，实际为 {1}" -f $ExpectedDataLines, $lineCount)
            }
        }
    }

    if ($problems.Count -eq 0) {
        $script:passed++
        Write-Host ("[PASS] " + $Name)
    }
    else {
        $script:failed++
        Write-Host ("[FAIL] " + $Name)
        foreach ($problem in $problems) {
            Write-Host ("  - " + $problem)
        }
        Write-Host "---- 实际输出 ----"
        Write-Host $output
        Write-Host "------------------"
    }
}

try {
    # 复制 D 的界面代码和真实的 A 数据层到临时构建目录，只替换 B/C 的桩函数。
    $build = Join-Path $script:tempRoot "build"
    New-Item -ItemType Directory -Path $build -Force | Out-Null
    foreach ($name in @("main.cpp", "ui.cpp", "ui.h", "package.h", "list.cpp", "fileio.cpp")) {
        Copy-Item -LiteralPath (Join-Path $repoRoot $name) -Destination (Join-Path $build $name)
    }
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot "mock\mock_modules.cpp") -Destination (Join-Path $build "mock_modules.cpp")

    Push-Location $build
    try {
        & $Gxx -std=c++11 -Wall -Wextra -o $script:exe "main.cpp" "ui.cpp" "list.cpp" "fileio.cpp" "mock_modules.cpp"
        if ($LASTEXITCODE -ne 0) {
            Write-Host "g++ 编译失败（退出码 $LASTEXITCODE）。请用 -Gxx 指定 g++.exe 的完整路径。"
            exit 2
        }
    }
    finally {
        Pop-Location
    }

    Write-Host "D 界面层隔离测试（真实 A 数据层 list.cpp/fileio.cpp + B/C 桩，不是整机测试）"
    Write-Host ""

    Invoke-UiTest -Name "invalid-menu" `
        -InputText "abc`n1abc`n-1`n99`n0`n" `
        -Expected @("已从 packages.txt 加载 12 条包裹数据。", "输入有误，请重新输入。", "感谢使用，系统已退出。") `
        -Forbidden @("[MOCK] addPackage", "取件成功") `
        -ExpectedDataLines 12

    $longLine = "1" + (" " * 70) + "2"
    Invoke-UiTest -Name "overlong-menu" `
        -InputText ($longLine + "`n0`n") `
        -Expected @("输入有误，请重新输入。", "感谢使用，系统已退出。") `
        -Forbidden @("[MOCK] addPackage") `
        -ExpectedDataLines 12

    Invoke-UiTest -Name "eof-exit" `
        -InputText "1" `
        -Expected @("[MOCK] addPackage", "输入结束，自动保存并退出。", "感谢使用，系统已退出。") `
        -ExpectedDataLines 12

    $allMenuInput = "1`n2`n3`n4`n1`n4`n2`n4`n3`n4`n4`n5`n1`n5`n2`n6`n7`n8`ny`n9`n10`n0`n"
    Invoke-UiTest -Name "all-menu-dispatch" `
        -InputText $allMenuInput `
        -Expected @(
            "已从 packages.txt 加载 12 条包裹数据。",
            "[MOCK] addPackage", "包裹入库成功。",
            "[MOCK] deletePackage", "取件成功，包裹已从链表中删除。",
            "[MOCK] modifyPackage", "修改成功。",
            "[MOCK] queryByWaybill", "[MOCK] queryByPhone", "[MOCK] queryByShelf", "[MOCK] queryAllPackages",
            "[MOCK] sortByDate", "[MOCK] sortByShelf",
            "[MOCK] countByStatus", "统计完成。",
            "[MOCK] showPickupCodes", "取件码查询完成。",
            "[MOCK] showOverdue", "超时滞留清单显示完成。",
            "[MOCK] exportOverdue -> overdue.txt", "超时滞留清单已导出到 overdue.txt。",
            "[MOCK] checkEmptyShelf", "货架位查询完成。",
            "包裹信息已保存到 packages.txt。",
            "感谢使用，系统已退出。"
        ) `
        -Forbidden @("输入有误", "操作失败，请检查输入。") `
        -ExpectedDataLines 12

    Invoke-UiTest -Name "failed-status" `
        -InputText "1`n2`n4`n1`n8`n0`n" `
        -MockEnv @{ MOCK_ADD_STATUS = "-1"; MOCK_DELETE_STATUS = "1"; MOCK_QUERY_STATUS = "1"; MOCK_OVERDUE_STATUS = "1" } `
        -Expected @("操作失败，请检查输入。", "未找到。", "包裹信息已保存到 packages.txt。") `
        -ExpectedDataLines 12

    Invoke-UiTest -Name "query-not-found" `
        -InputText "4`n1`n0`n" `
        -MockEnv @{ MOCK_QUERY_STATUS = "1" } `
        -Expected @("[MOCK] queryByWaybill data rows", "未找到。") `
        -Forbidden @("查询完成。") `
        -ExpectedDataLines 12

    Invoke-UiTest -Name "sort-failure" `
        -InputText "5`n1`n0`n" `
        -MockEnv @{ MOCK_SORT_STATUS = "1" } `
        -Expected @("[MOCK] sortByDate", "未找到。") `
        -Forbidden @("[MOCK] queryAllPackages data rows") `
        -ExpectedDataLines 12

    Invoke-UiTest -Name "overdue-cancel" `
        -InputText "8`nmaybe`nn`n0`n" `
        -Expected @("输入有误，请输入 Y 或 N。", "已取消导出。") `
        -Forbidden @("[MOCK] exportOverdue") `
        -ExpectedDataLines 12

    Invoke-UiTest -Name "missing-data-file" `
        -NoDataFile -InputText "0`n" `
        -Expected @("未找到数据文件或读取失败，将从空链表开始。", "感谢使用，系统已退出。") `
        -ExpectedDataLines 0

    Write-Host ""
    Write-Host ("结果：通过 {0} 项，失败 {1} 项" -f $script:passed, $script:failed)
    if ($script:failed -gt 0) {
        exit 1
    }
    exit 0
}
finally {
    Remove-Item -LiteralPath $script:tempRoot -Recurse -Force -ErrorAction SilentlyContinue
}
