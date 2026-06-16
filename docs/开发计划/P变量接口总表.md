# P变量接口总表

版本：初版  
生成日期：2026-06-16  
用途：作为 StuderSIM 对标开发阶段的接口基线，支撑内径研磨、修整、测量补偿、图形预览和上机测试准备。

## 1. 说明

本表基于当前代码、INI 配置和界面逻辑反向整理，属于开发基线文档，不等同于最终控制器协议。

字段说明：

| 字段 | 含义 |
|---|---|
| P变量 | PMAC/控制器侧变量号 |
| 当前推测含义 | 根据代码注释、INI 名称、页面逻辑推断 |
| 方向 | `读` 表示上位机周期回读，`写` 表示上位机下发，`读/写` 表示双向 |
| 当前代码位置 | 当前主要使用位置 |
| 页面/模块 | 对应 HMI 功能 |
| 状态 | `已较明确`、`待确认`、`高风险` |
| 备注 | 风险、待确认项或开发建议 |

## 2. 高优先级风险

| ID | 风险 | 影响 | 建议 |
|---|---|---|---|
| R-01 | `myglobalvaldef.h` 中存在 `P_2903`，注释指向 P2093 点位定义 | 面板位定义和代码命名不一致，后续整理 P2092/P2093/P2094 容易混乱 | P0 阶段确认是否应统一改名为 `P_2093` |
| R-02 | 修整页面当前下发格式为 `输入值 = P变量` | 通常 PMAC 下发应为 `P变量=输入值`，可能导致修整参数无法正确写入 | P1/P3 优先修复为 `P变量 = 输入值` |
| R-03 | `P2001` 同时出现在倍率、系统参数、修整参数列表中 | 可能存在变量复用或上下文冲突 | 上机前必须由控制/PLC 方确认最终含义 |
| R-04 | 代码一次性回读 `P1000..1256`，但界面只明确使用部分范围 | 未使用变量含义不清，可能影响研磨工艺字段映射 | 先冻结已使用变量，未用范围标记待确认 |

## 3. 周期回读与状态变量

当前 `MainWindow::ConnectAndQueryToPMAC()` 周期发送：

```text
CLOSE P1000..1256 M300 M301 M303 M304 M305 M306 M307 M310 M145 M245 M345 M445 M545 P5107 M5175 P2100 P2101 P2300 P2301 P2400 P2401
```

主要解析位置：`mainwindow.cpp::CycleDataAssignment(QStringList cycleData)`。

### 3.1 坐标显示变量

| P变量范围 | 当前推测含义 | 方向 | 当前代码位置 | 页面/模块 | 状态 | 备注 |
|---|---|---|---|---|---|---|
| P1000-P1008 | A/B/C/U/V/W/X/Y/Z 机械坐标 | 读 | `mainwindow.cpp` `CycleDataAssignment` | 位置、偏置、图形 | 已较明确 | X 在直径编程时乘 2 显示 |
| P1010-P1018 | A/B/C/U/V/W/X/Y/Z 绝对坐标 | 读 | `mainwindow.cpp` `CycleDataAssignment` | 位置、偏置、图形 | 已较明确 | X 在直径编程时乘 2 显示 |
| P1020-P1028 | A/B/C/U/V/W/X/Y/Z 相对坐标 | 读 | `mainwindow.cpp` `CycleDataAssignment` | 位置、偏置 | 已较明确 | X 在直径编程时乘 2 显示 |
| P1030-P1038 | A/B/C/U/V/W/X/Y/Z 余程 | 读 | `mainwindow.cpp` `CycleDataAssignment` | 位置 | 已较明确 | 用于剩余移动量显示 |
| P1040-P1045 | X/Y/Z/A/B/C 每毫米脉冲数 | 读/写 | `mainwindow.cpp` 注释、`frm_sys_pitch_compensation.cpp`、`SysAxisProgram.ini` | 轴参数、螺距补偿 | 待确认 | 当前读取逻辑被注释，螺补页会回读 `P1040..1045` |

### 3.2 加工状态与运行信息

| P变量 | 当前推测含义 | 方向 | 当前代码位置 | 页面/模块 | 状态 | 备注 |
|---|---|---|---|---|---|---|
| P1050 | F 进给速度 | 读/写 | `mainwindow.cpp`、`SystemWidghts/frm_system.cpp` | 位置、系统参数 | 已较明确 | 系统页也参与批量下发 |
| P1052 | 实际进给速度或关联运行参数 | 读/写 | `mainwindow.cpp` 下发字符串 | 位置/运行信息 | 待确认 | 代码未见清晰中文注释 |
| P1054 | 主轴转速或关联运行参数 | 读/写 | `mainwindow.cpp` 下发字符串 | 位置/运行信息 | 待确认 | 需与 PLC/PMAC 表确认 |
| P1055 | 主轴实际速度或关联运行参数 | 读/写 | `mainwindow.cpp` 下发字符串 | 位置/运行信息 | 待确认 | 需与 PLC/PMAC 表确认 |
| P1056 | 加工数量/系统参数关联 | 读/写 | `mainwindow.cpp`、`SystemWidghts/frm_system.cpp` | 加工信息/系统参数 | 待确认 | 代码存在下发 |
| P1057 | 刀沿/刀具或运行参数关联 | 读/写 | `mainwindow.cpp` 下发字符串 | 加工信息 | 待确认 | 需确认最终含义 |
| P1067 | 停止按钮确认/响应位 | 写 | `mainwindow.cpp` | 面板/运行控制 | 待确认 | `m_nBtnStopPress` 触发后下发 `CLOSE P1067=...` |
| P1070 起 | 电机状态组 | 读 | `mainwindow.cpp` `CycleDataAssignment` | 系统诊断 | 待确认 | 代码按电机状态 1_1 到 9_2 解析 |
| P1095 | PMAC 系统模式 | 读 | `mainwindow.cpp` | 全局状态 | 已较明确 | `m_nPLC_Model` |
| P1096 | PMAC 系统状态 | 读 | `mainwindow.cpp` | 全局状态 | 已较明确 | `m_nPLC_State` |
| P1097 | PMAC 响应状态/下载响应 | 读/写 | `mainwindow.cpp` | 下载/停止/复位流程 | 已较明确 | 下载请求、停止下载、复位分别写 1/2/3 |

## 4. 面板按键与灯反馈

| P变量 | 当前推测含义 | 方向 | 当前代码位置 | 页面/模块 | 状态 | 备注 |
|---|---|---|---|---|---|---|
| P2092 | 面板按键/灯反馈组 1 | 读/写 | `mainwindow.cpp`、`myglobalvaldef.h` | 实体面板、软按钮 | 已较明确 | 按位表示，0-23 使用，24-31 预留 |
| P2093 | 面板按键/灯反馈组 2 | 读/写 | `mainwindow.cpp`、`myglobalvaldef.h` | 实体面板、软按钮 | 高风险 | 代码结构体命名为 `P_2903`，但注释指向 P2093 |
| P2094 | 面板按键/灯反馈组 3 | 读/写 | `mainwindow.cpp`、`myglobalvaldef.h` | 实体面板、软按钮 | 已较明确 | 注释疑似仍写 P2093 点位定义，需确认 |
| P6473 | 板卡/灯/IO 控制位 | 写 | `mainwindow.cpp` `WriteNumber` | 面板/硬件输出 | 待确认 | 根据位操作下发，需控制侧确认 |

下发位置示例：

```text
CLOSE P2092 = %1 P2093 = %2 P2094 = %3
```

下一步应单独建立：`P2092_P2093_P2094面板位定义.md`。

## 5. 倍率、系统参数与通用下发

| P变量 | 当前推测含义 | 方向 | 当前代码位置 | 页面/模块 | 状态 | 备注 |
|---|---|---|---|---|---|---|
| P2000 | 进给倍率 | 写 | `mainwindow.cpp`、`MyGlobalValDef::FeedRatio` | 位置/倍率 | 已较明确 | `CLOSE P2000 = m_nFeedRate` |
| P2001 | 主轴倍率 / 修整参数复用 | 写 | `mainwindow.cpp`、`MyGlobalValDef::MainAxesRatio`、修整页 | 位置/倍率/修整 | 高风险 | 在修整参数中复用，需确认是否上下文不同 |
| P2002 | X 轴位置环比例因子 / 修整参数复用 | 写 | `SysAxisProgram.ini`、修整页 | 轴参数/修整 | 高风险 | 在轴参数和修整列表均出现 |
| P2003-P2010 | 系统通用参数/轴参数/修整参数复用 | 写 | `SystemWidghts/frm_system.cpp`、`SysAxisProgram.ini`、修整页 | 系统参数、轴参数、修整 | 高风险 | 必须确认不同页面是否写同一变量 |
| P2011 | 电机 X 手动/回零 S 曲线时间 | 写 | `SystemWidghts/frm_system.cpp`、`SysAxisProgram.ini` | 系统/轴参数 | 待确认 | 系统页参与下发 |
| P1433 | 系统参数 | 写 | `SystemWidghts/frm_system.cpp` | 系统参数 | 待确认 | 需确认含义 |
| P5132/P5133 | 系统参数 | 写 | `mainwindow.cpp`、`frm_system.cpp` | 系统参数 | 待确认 | 需确认含义 |

## 6. 轴参数

### 6.1 X 轴

| P变量 | 当前推测含义 | 方向 | 来源 | 状态 |
|---|---|---|---|---|
| P2100 | X 轴交互变量 | 读/写 | `mainwindow.cpp`、`frm_sys_axis_program.cpp` | 已较明确 |
| P2101 | X 轴参数下发/完成交互变量 | 读/写 | `mainwindow.cpp`、`frm_sys_axis_program.cpp` | 已较明确 |
| P2002 | X 轴位置环比例因子 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2003 | X 轴速度环比例因子 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2004 | X 轴致命跟随误差极限 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2005 | X 轴警告跟随误差极限 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2006 | X 轴正向软限位 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2007 | X 轴负向软限位 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2008 | X 轴限位减速度 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2009 | X 轴最大手动/回零加速度 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2010 | X 轴手动/回零加速时间 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2011-P2023 | X 轴回零、PID、快速/手轮速度等参数 | 写 | `SysAxisProgram.ini` | 待确认 |

### 6.2 Z/B1/B2 轴

| P变量范围 | 当前推测含义 | 方向 | 来源 | 状态 |
|---|---|---|---|---|
| P2300/P2301 | Z 轴交互变量/参数下发完成变量 | 读/写 | `mainwindow.cpp`、`frm_sys_axis_program.cpp` | 已较明确 |
| P2102-P2123 | Z 轴位置环、速度环、软限位、回零、PID、速度参数 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2202-P2223 | B1 轴位置环、速度环、软限位、回零、PID、速度参数 | 写 | `SysAxisProgram.ini` | 待确认 |
| P2302-P2323 | B2 轴位置环、速度环、软限位、回零、PID、速度参数 | 写 | `SysAxisProgram.ini` | 待确认 |

备注：当前变量命名中 `P2100/P2300` 与 `SysAxisProgram.ini` 中的轴参数段存在错位感，需结合最终 PLC/PMAC 表确认。

## 7. 主轴与数据采集参数

| P变量范围 | 当前推测含义 | 方向 | 来源 | 状态 |
|---|---|---|---|---|
| P2400/P2401 | 工件主轴交互变量/状态变量 | 读/写 | `mainwindow.cpp`、`frm_sys_data_collection.cpp` | 已较明确 |
| P2402-P2410 | 工件主轴最大/最小速度、使能、PID 参数 | 写 | `SysMainAxisParam.ini` | 待确认 |
| P2500/P2501 | 刀具主轴 1 交互变量/状态变量 | 读/写 | `frm_sys_data_collection.cpp` | 已较明确 |
| P2502-P2510 | 刀具主轴 1 最大/最小速度、使能、PID 参数 | 写 | `SysMainAxisParam.ini` | 待确认 |
| P2600/P2601 | 刀具主轴 2 交互变量/状态变量 | 读/写 | `frm_sys_data_collection.cpp` | 已较明确 |
| P2602-P2610 | 刀具主轴 2 最大/最小速度、使能、PID 参数 | 写 | `SysMainAxisParam.ini` | 待确认 |

## 8. 坐标系参数

| P变量范围 | 当前推测含义 | 方向 | 来源 | 状态 |
|---|---|---|---|---|
| P2800/P2801 | 坐标系交互变量/状态变量 | 读/写 | `mainwindow.cpp`、`frm_sys_coordinates.cpp` | 已较明确 |
| P2802-P2831 | 坐标系 1 运行、前瞻、运动学、进给率、圆弧误差等参数 | 写 | `SysCoordinates.ini`、`frm_sys_coordinates.cpp` | 待确认 |

## 9. 修整参数

当前修整参数主要来自：

- `OffsetWidghts/frm_offset_grind_and_polish.cpp`
- `OffsetWidghts/frm_offset_grind_manual.cpp`

### 9.1 自动修整/复合修整参数列表

| P变量 | 当前推测含义 | 方向 | 当前代码位置 | 状态 | 备注 |
|---|---|---|---|---|---|
| P2001-P2005 | 自动修整通用参数 | 写 | `frm_offset_grind_and_polish.cpp` | 高风险 | 与倍率/系统参数复用，需确认 |
| P1001/P1002 | 自动修整坐标或工艺参数 | 写 | `frm_offset_grind_and_polish.cpp` | 高风险 | 同时是机械坐标 B/C 回读变量 |
| P212/P215/P216 | 自动修整工艺参数 | 写 | `frm_offset_grind_and_polish.cpp` | 待确认 | 需外部工艺表确认 |
| P217-P222 | 自动修整工艺参数 | 写 | `frm_offset_grind_and_polish.cpp` | 待确认 | 需外部工艺表确认 |
| P240/P241 | 自动修整工艺参数 | 写 | `frm_offset_grind_and_polish.cpp` | 待确认 | 需外部工艺表确认 |
| P100/P201-P211/P213/P214 | 自动修整工艺参数 | 写 | `frm_offset_grind_and_polish.cpp` | 待确认 | 需外部工艺表确认 |

### 9.2 手动修整参数列表

| P变量范围 | 当前推测含义 | 方向 | 当前代码位置 | 状态 | 备注 |
|---|---|---|---|---|---|
| P2001-P2005 | 手动修整通用参数 | 写 | `frm_offset_grind_manual.cpp`、`frm_offset_grind_and_polish.cpp` | 高风险 | 与倍率/系统参数复用 |
| P100-P130 | 手动修整工艺参数 | 写 | `frm_offset_grind_manual.cpp`、`frm_offset_grind_and_polish.cpp` | 待确认 | 需要建立字段名称、单位、范围 |

当前下发代码存在方向风险：

```cpp
strDownload = QString("%1 = %2").arg(temp).arg(listTemp[i]);
```

建议修正为：

```cpp
strDownload = QString("%1 = %2").arg(listTemp[i]).arg(temp);
```

## 10. 程序下载与停止前状态记录

| P变量 | 当前推测含义 | 方向 | 当前代码位置 | 状态 | 备注 |
|---|---|---|---|---|---|
| P5102 | PLC 停止前记录状态：主轴设置 | 读/写 | `mainwindow.h`、`mainwindow.cpp` | 待确认 | 与停止/恢复流程相关 |
| P5103 | 主程序/面板相关控制位 | 写 | `MainWidghts/frm_main.cpp` | 待确认 | 下发 `$800000` 等位值 |
| P5107 | 单段状态 | 读 | `mainwindow.cpp`、`mainwindow.h` | 已较明确 | `m_nSingleStage` |
| P5111 | PLC 停止前记录状态：主轴模式 | 读/写 | `mainwindow.h`、`mainwindow.cpp` | 待确认 | 停止前记录/恢复 |
| P5118 | PLC 停止前记录状态：主轴模式按键 | 读/写 | `mainwindow.h`、`mainwindow.cpp` | 待确认 | 停止前记录/恢复 |
| P5119 | PLC 停止前记录状态：主轴速度值 | 读/写 | `mainwindow.h`、`mainwindow.cpp` | 待确认 | 停止前记录/恢复 |
| P5121 | PLC 停止前记录状态：CSS 模式 | 读/写 | `mainwindow.h`、`mainwindow.cpp` | 待确认 | 停止前记录/恢复 |
| P5122 | PLC 停止前记录状态：FPR 模式 | 读/写 | `mainwindow.h`、`mainwindow.cpp` | 待确认 | 停止前记录/恢复 |
| P5123 | PLC 停止前记录状态：主轴时间模式 | 读/写 | `mainwindow.h`、`mainwindow.cpp` | 待确认 | 停止前记录/恢复 |

## 11. P0 后续动作

| 优先级 | 动作 | 输出 |
|---|---|---|
| P0-1 | 与控制/PLC 方确认 `P2092/P2093/P2094` 位定义 | `P2092_P2093_P2094面板位定义.md` |
| P0-2 | 确认 `P_2903` 是否改名为 `P_2093` | 命名修复任务 |
| P0-3 | 确认 `P2001-P2005` 在倍率、轴参数、修整参数中的真实含义 | 变量冲突清单 |
| P0-4 | 给修整 `P100-P130`、`P201-P222`、`P240-P241` 建字段名称、单位、范围 | 修整参数模型 |
| P0-5 | 明确内径研磨第一版需要的 P 变量集合 | 内径研磨参数模型 |

