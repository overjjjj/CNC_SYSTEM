# -*- coding: utf-8 -*-
from datetime import date
from pathlib import Path

from docx import Document
from docx.enum.table import WD_CELL_VERTICAL_ALIGNMENT, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "docs" / "开发计划" / "后续开发资料与硬件支持需求清单.docx"


def set_run_font(run, size=10.5, bold=False):
    run.font.name = "Microsoft YaHei"
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
    run.font.size = Pt(size)
    run.bold = bold


def shade_cell(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:fill"), fill)
    tc_pr.append(shd)


def set_cell_text(cell, text, bold=False):
    cell.text = ""
    paragraph = cell.paragraphs[0]
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER if bold else WD_ALIGN_PARAGRAPH.LEFT
    run = paragraph.add_run(str(text))
    set_run_font(run, 9.5, bold)
    cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER


def add_table(doc, headers, rows, widths=None):
    table = doc.add_table(rows=1, cols=len(headers))
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.style = "Table Grid"
    for i, header in enumerate(headers):
        set_cell_text(table.rows[0].cells[i], header, True)
        shade_cell(table.rows[0].cells[i], "D9EAF7")
        if widths:
            table.rows[0].cells[i].width = Cm(widths[i])

    for row in rows:
        cells = table.add_row().cells
        for i, value in enumerate(row):
            set_cell_text(cells[i], value)
            if widths:
                cells[i].width = Cm(widths[i])

    doc.add_paragraph("")


def add_heading(doc, text, level):
    paragraph = doc.add_heading(level=level)
    run = paragraph.add_run(text)
    set_run_font(run, 16 if level == 1 else 13, True)


def add_para(doc, text):
    paragraph = doc.add_paragraph()
    run = paragraph.add_run(text)
    set_run_font(run, 10.5)


def add_bullets(doc, items):
    for item in items:
        paragraph = doc.add_paragraph(style="List Bullet")
        run = paragraph.add_run(item)
        set_run_font(run, 10.5)


def build_doc():
    OUT.parent.mkdir(parents=True, exist_ok=True)
    doc = Document()
    section = doc.sections[0]
    section.top_margin = Cm(1.8)
    section.bottom_margin = Cm(1.8)
    section.left_margin = Cm(1.8)
    section.right_margin = Cm(1.8)

    doc.styles["Normal"].font.name = "Microsoft YaHei"
    doc.styles["Normal"]._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
    doc.styles["Normal"].font.size = Pt(10.5)

    title = doc.add_paragraph()
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER
    title_run = title.add_run("CNC_SYSTEM 后续开发资料与硬件支持需求清单")
    set_run_font(title_run, 18, True)

    meta = doc.add_paragraph()
    meta.alignment = WD_ALIGN_PARAGRAPH.CENTER
    meta_run = meta.add_run(f"版本：初版    日期：{date.today().isoformat()}")
    set_run_font(meta_run, 10.5)

    add_heading(doc, "一、目的与范围", 1)
    add_para(
        doc,
        "本清单用于指导 CNC_SYSTEM 后续对标 StuderSIM 的磨床软件开发、PC 模拟调试、实物面板接入、"
        "控制器联调和 8-9 月上机测试准备。当前阶段优先完成 PC 端工艺参数、页面、程序和图形预览闭环；"
        "实体面板、PLC/PMAC 地址、硬件安全链路等内容先列为待确认项，等硬件到位后逐项验证。",
    )

    add_heading(doc, "二、后续开发需要的资料", 1)
    add_table(
        doc,
        ["类别", "资料名称", "用途", "当前状态", "优先级"],
        [
            ["工艺资料", "典型工件图纸/型号/尺寸范围", "确定内径、外径、端面等磨削循环字段", "待提供", "P0"],
            ["工艺资料", "粗磨/精磨/光磨工艺卡", "确定进给、切深、火花时间、修整策略", "待提供", "P0"],
            ["工艺资料", "砂轮/修整轮规格表", "确定砂轮直径、宽度、线速度、最小允许尺寸", "待提供", "P0"],
            ["工艺资料", "测量流程和判定标准", "建立测量结果回填工艺参数的规则", "待提供", "P1"],
            ["控制资料", "PMAC P 变量总表最新版本", "确认 P100-P130、P2001-P2005、P2092-P2094 等真实含义", "已有初版，需校对", "P0"],
            ["控制资料", "PLC 程序版本和变量说明", "确认联锁、灯反馈、报警和状态回写", "待提供", "P0"],
            ["面板资料", "实体面板按键原理图/键值表", "接入串口按键和确认原始键码", "已有 Excel，需实物校验", "P1"],
            ["面板资料", "面板灯反馈定义", "确认 P1092/P1093/P1094 是否与 P2092/P2093/P2094 同位", "待实测", "P1"],
            ["硬件资料", "机床轴配置和方向定义", "确认 X/Z/A/B1/B2/C 轴语义和正负方向", "待确认", "P0"],
            ["硬件资料", "IO 地址表和电气图", "确认安全门、卡盘、气缸、冷却、润滑、急停链路", "待提供", "P0"],
            ["调试资料", "上机测试验收表", "形成 8-9 月调试验收依据", "待生成", "P1"],
        ],
        [2.5, 4.6, 6.2, 2.8, 1.8],
    )

    add_heading(doc, "三、需要确认的按键与变量地址", 1)
    add_heading(doc, "3.1 面板输入位 P2092/P2093/P2094", 2)
    add_table(
        doc,
        ["变量", "Bit 范围", "功能范围", "需要确认", "当前处理建议"],
        [
            ["P2092", "0-3", "手动、手轮、回零、寸动", "是否互斥；灯反馈是否同位；模式切换条件", "PC 先模拟显示，实物到位后确认"],
            ["P2092", "4-7", "手轮倍率 x1/x10/x100/x1000", "倍率是否单选；PLC 是否回写灯", "PC 先验证位变化"],
            ["P2092", "8-15", "M01、自动、MDI、单段、复位、超程解除、手轮模拟、跳段", "复位/启动类是脉冲还是保持；运行中哪些允许", "安全相关先不固化最终动作"],
            ["P2092", "16-23", "冷却液、修磨器、MC LOCK", "实际管路和设备对应关系；修磨器1/2 表格歧义", "等待现场确认"],
            ["P2093", "0-4", "工作灯、回参考点、转台、安全门", "安全门是状态输入还是可写控制；转台方向", "安全门不做写控制假设"],
            ["P2093", "5-13", "+/-、X/Z/A/B1/B2/C、RAPID", "轴选择和方向是否正确；B1/B2 现场语义", "PC 先验证组合位"],
            ["P2093", "14-20", "程序启动/停止、卡盘、副顶针、装载机门、测量气缸、修磨气缸", "动作类型、联锁条件、是否受 P2008 等变量约束", "实物联调前只记录显示"],
            ["P2093", "21-23", "K1-K3", "具体功能和是否使用", "待现场定义"],
            ["P2094", "0-3", "K4-K7", "具体功能和是否使用", "待现场定义"],
            ["P2094", "4-10", "主轴定位、正反转、停止、急停、润滑、刀具启停", "主轴互锁、急停硬件链路、刀具/砂轮设备对应", "高风险项只观察不确认"],
            ["P2094", "11-23", "预留/待确认", "是否有隐藏定义", "不迁移、不下发"],
        ],
        [1.6, 1.8, 4.2, 5.8, 4.0],
    )

    add_heading(doc, "3.2 面板灯反馈与状态回读", 2)
    add_table(
        doc,
        ["变量", "预期含义", "需要确认", "验证方式"],
        [
            ["P1092", "面板灯反馈组 1，对应 P2092", "是否完全同位；是否由 PLC 自动回写", "诊断页观察：输入=1 后灯是否变 1"],
            ["P1093", "面板灯反馈组 2，对应 P2093", "是否完全同位；轴选择/程序启动是否回写", "实物/控制器联调"],
            ["P1094", "面板灯反馈组 3，对应 P2094", "主轴、急停、润滑等是否同位", "实物/控制器联调"],
            ["P5230-P5236", "X/Y/Z/A/C/B1/B2 零点状态", "轴名和顺序是否与 07 专项机床一致", "回零测试时观察"],
        ],
        [1.8, 4.0, 5.5, 4.0],
    )

    add_heading(doc, "3.3 工艺/修整相关 P 变量", 2)
    add_table(
        doc,
        ["变量范围", "当前代码用途", "风险点", "需要确认"],
        [
            ["P100-P130", "手动修磨参数", "字段名、单位、范围未完全明确", "逐项建立字段名和允许范围"],
            ["P201-P222", "自动修磨参数", "和页面字段绑定顺序需校验", "确认每个参数含义"],
            ["P212/P215/P216/P217-P222", "自动修整工艺参数", "缺少外部工艺说明", "从 PLC/工艺表确认"],
            ["P240/P241", "自动修整参数", "变量含义待确认", "确认与主轴变量是否冲突"],
            ["P2001-P2005", "修整通用参数", "可能与系统/倍率变量复用", "确认是否允许继续使用"],
            ["P1000-P1028", "机械/绝对/相对坐标", "作为坐标读数，不应被工艺参数随意写入", "确认所有写操作来源"],
            ["P2800-P2831", "坐标系参数", "运动学、前瞻、圆弧误差等高风险", "保持系统参数页管理"],
        ],
        [2.2, 3.8, 4.8, 5.0],
    )

    add_heading(doc, "四、需要提供的硬件支持", 1)
    add_table(
        doc,
        ["硬件/环境", "用途", "最低要求", "责任方/配合"],
        [
            ["开发 PC", "运行 CNC_SYSTEM、PC 模拟调试、日志分析", "Windows + Qt 5.14.2 MinGW 环境", "软件"],
            ["PMAC/控制器", "TCP 通信、P 变量读写、程序下载测试", "可通过固定 IP/端口连接；提供变量表", "电气/控制"],
            ["PLC 程序与下载环境", "联锁、灯反馈、报警、动作状态", "提供版本号、源文件、变量说明", "电气/PLC"],
            ["实体面板", "串口键值、按键灯、长按/连击测试", "完整面板或等效按键板", "硬件/电气"],
            ["串口/USB 转接设备", "采集实体面板帧", "稳定通信，明确波特率和协议", "硬件"],
            ["伺服/轴驱动环境", "X/Z/A/B1/B2/C 点动、回零、限位测试", "可空运行，限位有效", "电气/机械"],
            ["主轴/砂轮主轴", "正转、反转、停止、转速测试", "具备安全互锁和急停链路", "电气/机械"],
            ["冷却/润滑/气缸外设", "冷却液、润滑、卡盘、测量气缸、修磨气缸测试", "可单独安全动作", "机械/电气"],
            ["测量装置", "工件长度/直径/位置测量闭环", "测头参数、校准流程明确", "工艺/机械"],
            ["急停和安全门链路", "安全联锁验证", "硬件急停有效，不依赖软件", "电气/安全"],
            ["网络环境", "控制器连接稳定性测试", "固定 IP、可断网/恢复测试", "电气/IT"],
            ["测试工件和砂轮", "工艺参数验证和上机试磨", "提供规格和安全余量", "工艺/现场"],
        ],
        [2.8, 4.2, 4.5, 3.2],
    )

    add_heading(doc, "五、当前阶段与实物阶段分工", 1)
    add_table(
        doc,
        ["阶段", "当前可做", "暂不确认", "输出物"],
        [
            ["PC 模拟阶段", "工艺参数模型、JSON 保存读取、页面原型、诊断显示、连接状态、低风险变量模拟", "实体键值、真实灯反馈、安全链路、气缸/主轴动作", "参数字段表、PC 模拟清单、页面原型"],
            ["控制器联调阶段", "TCP 通信、P 变量读写、灯反馈、报警状态、程序下载", "实体面板物理键感和硬件损坏风险", "变量确认表、通信日志、联调记录"],
            ["实体面板阶段", "串口键值采集、逐键确认、长按/释放/连击、灯反馈", "最终磨削工艺效果", "面板按键地址确认表"],
            ["上机测试阶段", "空运行、单轴、联动、修整、磨削、测量闭环", "批量生产参数优化", "上机验收记录、问题清单"],
        ],
        [2.2, 6.2, 5.2, 4.2],
    )

    add_heading(doc, "六、优先级开发计划", 1)
    add_table(
        doc,
        ["优先级", "任务", "输入资料", "完成标准"],
        [
            ["P0", "工艺参数本地文件读写", "磨削工艺参数字段表", "可保存/加载 JSON 工艺文件"],
            ["P0", "工艺参数页面原型", "工件、砂轮、修整、磨削字段", "页面可编辑、校验、保存"],
            ["P0", "控制器连接稳定化", "网络和控制器环境", "手动重连、失败显示、日志稳定"],
            ["P1", "图形预览基础", "工件/砂轮/坐标字段", "显示工件、砂轮、起终点、安全位"],
            ["P1", "修整参数与现有页面整合", "现有修磨页字段和 P 变量确认", "不破坏旧页，新增统一模型"],
            ["P1", "面板接入准备", "按键 Excel、P 位定义", "生成实物联调表，等待面板"],
            ["P2", "实体面板串口联调", "实体面板、串口协议", "逐键地址确认"],
            ["P2", "安全联锁验证", "PLC、急停、安全门、IO 图", "高风险动作有记录和确认"],
            ["P3", "上机试磨准备", "测试工件、砂轮、工艺卡", "形成上机测试 checklist"],
        ],
        [1.8, 4.8, 4.4, 5.8],
    )

    add_heading(doc, "七、待确认问题清单", 1)
    add_table(
        doc,
        ["编号", "问题", "影响", "确认方式"],
        [
            ["Q-01", "“刀具”字段是否实际指砂轮", "影响 UI 命名和参数模型", "现场/工艺确认"],
            ["Q-02", "P100-P130 每个变量的真实含义", "影响手动修磨参数下载", "PLC/PMAC 表确认"],
            ["Q-03", "P201-P222、P240/P241 每个变量的真实含义", "影响自动修磨", "PLC/PMAC 表确认"],
            ["Q-04", "P2001-P2005 是否存在复用风险", "影响系统稳定性", "代码+控制器联调"],
            ["Q-05", "P1092/P1093/P1094 是否与输入位完全同位", "影响诊断和灯显示", "控制器联调"],
            ["Q-06", "急停是否只走硬件链路，软件是否仅显示状态", "安全风险", "电气确认"],
            ["Q-07", "安全门是否为只读状态输入", "安全风险", "电气确认"],
            ["Q-08", "B1/B2/C 轴方向和工艺角色", "影响点动和图形预览", "实机空运行"],
            ["Q-09", "卡盘、副顶针、测量气缸、修磨气缸动作类型", "影响保持/脉冲逻辑", "实物联调"],
            ["Q-10", "内径磨削是否作为第一版核心循环", "影响页面优先级", "用户/工艺确认"],
        ],
        [1.4, 5.2, 4.2, 4.8],
    )

    add_heading(doc, "八、建议近期动作", 1)
    add_bullets(
        doc,
        [
            "继续完成工艺参数页面原型，先接入本地 JSON 保存/读取，不做控制器下发。",
            "把现有自动/手动修磨页面字段映射到统一工艺参数模型，保留旧页面功能。",
            "准备 P100-P130、P201-P222、P240/P241 的变量确认表，等 PLC/PMAC 资料到位后逐项填充。",
            "实体面板未到位前，不继续做面板动作迁移，只保留诊断显示和 PC 模拟清单。",
            "控制器环境可用后，优先验证连接状态、P1092/P1093/P1094 灯反馈和低风险 P 位。",
        ],
    )

    footer = section.footer.paragraphs[0]
    footer.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = footer.add_run("CNC_SYSTEM 开发资料清单")
    set_run_font(run, 9)

    doc.save(OUT)
    return OUT


if __name__ == "__main__":
    print(build_doc())
