# PipeSim Stage Template

一个基于SystemC的通用pipeline stage模板类，支持可配置的pipeline深度和ready/valid握手协议。

## 代码结构

- **`src/Stage.h`** - 完整的Stage模板类，包含：
  - 类声明（第18-56行）
  - 实现代码（第61-196行）
  - 所有方法均为内联函数，支持模板实例化
- **`src/stage_test.cpp`** - 完整的测试程序
- **`Makefile`** - 编译配置

## 特性

- **模板化设计**: 支持任意数据类型
- **可配置深度**: pipeline长度可以在实例化时设置
- **Ready/Valid协议**: 标准的握手信号，支持反压机制
- **时钟同步**: 每个时钟上升沿数据向前移动一拍
- **反压支持**: 当下游不ready时，数据会在pipeline中保持，并反压输入

## 接口定义

### 输入接口
- `sc_in<bool> clk` - 时钟信号
- `sc_in<bool> reset` - 复位信号（高电平有效）
- `sc_in<bool> in_vld` - 输入数据有效信号
- `sc_in<T> in_data` - 输入数据（模板类型T）
- `sc_out<bool> in_rdy` - 输入准备好信号

### 输出接口
- `sc_out<bool> out_vld` - 输出数据有效信号
- `sc_out<T> out_data` - 输出数据（模板类型T）
- `sc_in<bool> out_rdy` - 输出准备好信号

## 工作原理

1. **数据接收**: 当`in_vld && in_rdy`时，数据被接收到pipeline的第一级
2. **数据移动**: 每个时钟上升沿，如果可以移动（下游ready或有空闲空间），数据向后移动一拍
3. **数据输出**: 当最后一级有有效数据且`out_rdy`为真时，数据被输出
4. **反压机制**: 当pipeline满且下游不ready时，`in_rdy`变为假，阻止新数据进入

## 使用示例

```cpp
#include "Stage.h"

// 定义数据类型
struct MyData {
    int value;
    int id;
};

// 创建3级深度的pipeline stage
Stage<MyData> my_stage("stage", 3);

// 连接信号
my_stage.clk(clk_signal);
my_stage.reset(reset_signal);
my_stage.in_vld(input_valid);
my_stage.in_data(input_data);
my_stage.in_rdy(input_ready);
my_stage.out_vld(output_valid);
my_stage.out_data(output_data);
my_stage.out_rdy(output_ready);
```

## 编译和测试

### 前提条件
- SystemC 2.3.1 或更高版本
- C++11 支持的编译器

### 编译测试程序
```bash
cd PipeSim
make
```

### 运行测试
```bash
make test
```

### 清理生成文件
```bash
make clean
```

## 测试程序

`stage_test.cpp` 包含了完整的测试用例，演示了：

1. **基本数据流**: 发送多个数据包并验证输出
2. **反压测试**: 禁用输出ready，测试反压机制
3. **恢复测试**: 重新启用输出ready，验证数据继续流动

## 配置选项

- **Pipeline深度**: 通过构造函数参数设置，例如 `Stage<int>("stage", 5)` 创建5级pipeline
- **数据类型**: 支持任何可复制的C++类型，包括自定义结构体和类

## 时序图

```
Clock  : ___|‾‾‾|___|‾‾‾|___|‾‾‾|___|‾‾‾|___
in_vld : ________‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾_____________
in_rdy : ‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾
in_data: --------<D1><D2><D3>--------------
                 |   |   |
                 v   v   v
Stage0 : --------<D1><D2><D3>--------------
Stage1 : ------------<D1><D2><D3>----------
Stage2 : ----------------<D1><D2><D3>------
out_vld: ____________________‾‾‾‾‾‾‾‾‾‾‾‾‾‾
out_data:--------------------<D1><D2><D3>--
```

## 注意事项

1. 复位期间（reset为高电平），所有pipeline级都会被清空
2. 数据类型T必须支持赋值操作和默认构造
3. **Pipeline深度必须大于0**，否则会触发断言失败
4. 建议为复杂数据类型实现输出流操作符以便调试

## 错误检查

代码中包含以下断言检查：

- **构造函数**: `assert(pipeline_depth > 0)` - 确保pipeline深度有效
- **set_pipeline_depth()**: `assert(depth > 0)` - 确保设置的深度有效

这些检查在debug模式下会自动执行，确保代码的鲁棒性。
