# Win-Cpp-Judger：一个轻量级C++代码测评工具

## 简介

**Win-Cpp-Judger** 是一个基于Windowsx64平台的简易 ~~（简陋） ~~的C++代码测评工具 ~~（其实就是一个 cpp ） ~~，主要用于批量测试多个C++程序在不同测试数据下的表现。它能够自动完成编译、运行、输出对比的全过程，并生成清晰的测评报告。

（在此更推荐强大的[你谷](https://www.luogu.com.cn)）

## 特点

| |高情商|低情商|
|---|---|
|自动化测评|一键完成编译、运行、对比全流程|**unOnline** Judge|
|批量处理|支持多个代码文件和测试点的连续测试|`for` 循环|
|详细报告|支持多个代码文件和测试点的连续测试|`cout`|
|简单配置|最小化的设置要求，开箱即用|只有 140 的代码|

## 环境要求

~~其实各位 OIer 都有罢~~

### 系统配置
- **操作系统**：Windows 10 64位（不确保其他系统的兼容性）
- **编译器**：GCC/G++（推荐MinGW或TDM-GCC）
- **磁盘空间**：至少100MB可用空间

### 编译器安装
1. 下载MinGW-w64或TDM-GCC
2. 安装时选择添加至PATH环境变量
3. 命令行输入 `g++ --version`以确保安装妥当

## 项目结构

```
项目根目录/
├── judge.exe  	# 测评程序
├── textpoint/ 	# 测试数据目录
│   ├── 1.in   	# 测试点1输入
│   ├── 1.out  	# 测试点1预期输出
│   ├── 2.in   	# 测试点2输入
│   └── 2.out  	# 测试点2预期输出
└── cpps/      	# 待测评代码目录
    ├── 1.cpp  	# 代码文件1
    └── 2.cpp  	# 代码文件2
```

## 核心代码解析

### 编译模块
```cpp
bool compileProgram(const string& cppFile) {
    string command = "g++ -std=c++11 -O2 -o " + TEMP_EXE + " " + cppFile;
    int result = system(command.c_str());
    return result == 0;
}
```
使用`-O2`优化等级确保运行效率，`-std=c++11`保证代码规范。

### 执行模块
```cpp
string runProgram(const string& inputFile) {
    string command = TEMP_EXE + " < " + inputFile + " > temp_output.txt";
    system(command.c_str());
    // 读取并处理输出文件
}
```
通过重定向实现输入输出，确保测试环境一致性。

### 结果对比
```cpp
if (actualOutput == expectedOutput) {
    passedTests.push_back(j);
    score += 10;
} else {
    failedTests.push_back(j);
}
```
严格对比实际输出和预期输出。

## 使用教程

### 第一步：准备测试数据
在`textpoint`目录下放置测试点文件，命名规则为：
- `1.in`, `1.out`
- `2.in`, `2.out`
- ...（数字**从1开始**连续编号）

### 第二步：放置待测代码
在`cpps`目录下放置代码文件：
- `1.cpp`
- `2.cpp`
- ...（数字从**1开始**连续编号）

### 第三步：运行测评
```
# 通过命令行运行
judge.exe
```
~~或直接按F11~~

### 第四步：输入参数
```
请输入需测试代码数和测试点数: 2 3
```
表示测试**2**个代码文件，使用**3**个测试点

## 测评报告示例

```
正在编译 cpps/1.cpp...
正在编译 cpps/2.cpp...

目前测试代码名: cpps/1.cpp
通过测试点: 1 2 3 
未通过测试点: 无
得分: 30/30


目前测试代码名: cpps/2.cpp
通过测试点: 1 3
未通过测试点: 2
得分: 20/30
```

## 细节

### 文件处理
```cpp
void checkAndCreateDir(const string& dirName) {
    if (_access(dirName.c_str(), 0) == -1) {
        _mkdir(dirName.c_str());
    }
}
```
自动检查并创建所需目录，避免因目录缺失导致的运行错误。

### 输出标准化
```cpp
while (!output.empty() && 
       (output.back() == '\n' || output.back() == '\r' || output.back() == ' ')) {
    output.pop_back();
}
```
去除末尾空白字符，确保对比的准确性 ~~（效仿某些测评机）~~  。

## 常见问题排查

### Q1: 编译失败
**现象**：显示"编译失败"
**解决**：
1. 检查G++是否正确安装
2. 确认代码文件语法正确

### Q2: 测试点找不到
**现象**：显示"测试点X的文件不存在"
**解决**：
1. 检查文件命名是否符合规则
2. 确认文件放置在正确目录

### Q3: 输出对比错误
**现象**：实际输出与预期输出不一致
**解决**：
1. 检查文件编码（**推荐UTF-8**）
2. 统一换行符格式（**推荐LF**）

## 扩展

你以为我会帮你拓展？ ~~（还真能）~~

但由于大家各自需要，不在源码中统一添加。各位大佬可以试着加些拓展，下为本蒟蒻示例。

### 添加时间限制
```cpp
// 可使用Windows API添加超时检测
DWORD waitResult = WaitForSingleObject(pi.hProcess, timeout);
if (waitResult == WAIT_TIMEOUT) {
    TerminateProcess(pi.hProcess, 1);
}
```

### 内存使用监控
```cpp
PROCESS_MEMORY_COUNTERS pmc;
GetProcessMemoryInfo(processHandle, &pmc, sizeof(pmc));
size_t memoryUsed = pmc.PeakWorkingSetSize;
```

## 总结

Win-Cpp-Judger虽然功能简单 ~~（简陋）~~ ，但完整实现了自动化测评的基本需求。

但实质上对于大佬们而言只是一个简陋的小玩具，但是对于编程竞赛训练和算法学习来说，这是一个简单实用的工具。希望它能够帮助大家提高代码测试的效率！

（再次在此更推荐强大的[你谷](https://www.luogu.com.cn)）

---

**相关资源**：
- [MinGW-w64下载](https://sourceforge.net/projects/mingw-w64/)


~~本文采用CC BY-NC-SA 4.0协议授权，转载请注明出处~~
