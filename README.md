# CsvTable (v0.1)

轻量级 C++17 CSV 读取与按 `step` 分组统计小工具（用于仿真反力/位移结果表快速汇总）。

## 1. 输入格式

- 逗号分隔（CSV），第一行为表头，后续每行为等列数的数值数据（支持 `\r\n` 与空行跳过）。
- 默认统计必需列：`step`、`RF2`（示例见 `data.txt`、`data_var.txt`）。
- 异常输入（文件不存在、空文件、列数不匹配、非法数字、缺失必需列）会抛出带行号/列名的异常并在 `main` 中优雅报错退出（返回码 `1`）。

## 2. 构建与运行（CMake + CTest）

在 `Project1/` 目录下（以 MSVC + Ninja 为例，需先加载 VS 编译环境与 Windows SDK）：

```bat
cmake -S . -B build26 -G Ninja
cmake --build build26
ctest --test-dir build26 --output-on-failure
```

运行主程序（默认读取 `data.txt`，也可传入其他 CSV 路径）：

```bat
build26\CsvTable.exe data.txt
build26\CsvTable.exe data_var.txt
```

## 3. 目录说明

- `CsvTable.h` / `CsvTableImpl.cpp`：`CsvTable` 类声明与实现（`split` 置于匿名命名空间）
- `CsvTable.cpp`：命令行入口，按 `step >= 2` 分组输出 `count / min / max / mean / peak_abs`
- `test_csv.cpp` + `tests/`：3 个 `ctest` 自动化测试（`test_normal`、`test_empty`、`test_bad_row`）
- `CMakeLists.txt`：C++17，MSVC 启用 `/W4 /utf-8`（0 警告）

## 4. 已知限制

- `CsvTable.h` 目前仍保留 `using namespace std;`，计划后续清理并改为显式 `std::` 前缀。
- 当前未开启 AddressSanitizer（本工程全由 `std::map` / `std::vector` 自动管理内存，无手写裸 `new/delete`）。
- 仅支持简单逗号分隔，不支持带双引号转义的复杂 CSV 字段。

## 5. CHANGELOG

- **v0.1 (2026-11-26)**：拆分 `CsvTable.h` / `CsvTableImpl.cpp`，补齐带行号/列名的异常处理与 3 个 `ctest` 用例，MSVC `/W4` 0 警告通过。
