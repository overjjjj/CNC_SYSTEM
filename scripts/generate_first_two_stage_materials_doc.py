# -*- coding: utf-8 -*-
from datetime import date
from pathlib import Path

from docx import Document
from docx.enum.section import WD_ORIENT
from docx.enum.table import WD_CELL_VERTICAL_ALIGNMENT, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "docs" / "开发计划" / "CNC_SYSTEM前两个阶段所需资料数据清单.docx"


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


def add_heading(doc, text, level):
    paragraph = doc.add_heading(level=level)
    run = paragraph.add_run(text)
    set_run_font(run, 15 if level == 1 else 12.5, True)


def add_para(doc, text):
    paragraph = doc.add_paragraph()
    run = paragraph.add_run(text)
    set_run_font(run, 10.5)


def add_table(doc, headers, rows, widths):
    table = doc.add_table(rows=1, cols=len(headers))
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.style = "Table Grid"

    for i, header in enumerate(headers):
        set_cell_text(table.rows[0].cells[i], header, True)
        shade_cell(table.rows[0].cells[i], "D9EAF7")
        table.rows[0].cells[i].width = Cm(widths[i])

    for row in rows:
        cells = table.add_row().cells
        for i, value in enumerate(row):
            set_cell_text(cells[i], value)
            cells[i].width = Cm(widths[i])

    doc.add_paragraph("")
    return table


def add_bullets(doc, items):
    for item in items:
        paragraph = doc.add_paragraph(style="List Bullet")
        run = paragraph.add_run(item)
        set_run_font(run, 10.5)


def build_doc():
    OUT.parent.mkdir(parents=True, exist_ok=True)
    doc = Document()
    section = doc.sections[0]
    section.orientation = WD_ORIENT.LANDSCAPE
    section.page_width, section.page_height = section.page_height, section.page_width
    section.top_margin = Cm(1.5)
    section.bottom_margin = Cm(1.5)
    section.left_margin = Cm(1.5)
    section.right_margin = Cm(1.5)

    doc.styles["Normal"].font.name = "Microsoft YaHei"
    doc.styles["Normal"]._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
    doc.styles["Normal"].font.size = Pt(10.5)

    title = doc.add_paragraph()
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = title.add_run("CNC_SYSTEM 前两个阶段所需资料数据清单")
    set_run_font(run, 18, True)

    meta = doc.add_paragraph()
    meta.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = meta.add_run(f"范围：需求分析阶段、软件开发阶段    日期：{date.today().isoformat()}")
    set_run_font(run, 10.5)

    add_heading(doc, "一、文档说明", 1)
    add_para(
        doc,
        "本文档用于收集 CNC_SYSTEM 后续开发前两个阶段必须准备的资料、数据和确认项。"
        "资料状态按当前项目已有文档整理：已存在初版的资料仍需现场或工艺侧校对；涉及硬件、安全、PLC/PMAC 的内容在确认前不得作为最终控制逻辑固化。",
    )

    add_heading(doc, "二、需求分析阶段所需资料数据", 1)
    add_table(
        doc,
        ["类别", "需要的资料/数据", "用途", "当前状态", "优先级"],
        [
            ["工艺资料", "典型工件图纸、型号、尺寸范围", "确认内径、外径、端面、锥面等磨削对象和参数范围", "待提供", "高"],
            ["工艺资料", "粗磨、精磨、光磨工艺卡", "确认进给量、切深、火花时间、退刀方式等工艺参数", "待提供", "高"],
            ["工艺资料", "砂轮规格表", "确认砂轮直径、宽度、线速度、最小允许尺寸", "待提供", "高"],
            ["工艺资料", "修整轮/修整器规格", "确认修整方式、修整路径、修整补偿参数", "待提供", "高"],
            ["测量资料", "测量流程和判定标准", "确认测量结果如何回写、如何形成补偿", "待提供", "中"],
            ["控制资料", "PMAC P 变量总表最新版", "确认 P100-P130、P201-P222、P2092-P2094 等变量含义", "已有初版，需校对", "高"],
            ["控制资料", "PLC 程序版本和变量说明", "确认联锁、灯反馈、报警、状态回读逻辑", "待提供", "高"],
            ["面板资料", "实体面板按键原理图/键值表", "确认按键原始码、按下/释放/长按行为", "待提供或实物确认", "高"],
            ["面板资料", "P2092/P2093/P2094 位定义", "确认上位机写入的面板输入位", "已有初版，需确认", "高"],
            ["面板资料", "P1092/P1093/P1094 灯反馈定义", "确认 PLC/控制器反馈位是否与输入位同位", "待实测", "高"],
            ["机床资料", "X/Z/A/B1/B2/C 轴定义", "确认轴名、方向、零点、限位、回零状态", "待确认", "高"],
            ["电气资料", "IO 地址表", "确认安全门、急停、卡盘、气缸、冷却、润滑等信号", "待提供", "高"],
            ["电气资料", "电气原理图/安全链路图", "确认急停、安全门、主轴互锁等硬件安全边界", "待提供", "高"],
            ["安全资料", "主轴、气缸、卡盘等动作联锁说明", "明确哪些动作软件可控制，哪些必须由 PLC/硬件保护", "待确认", "高"],
        ],
        [2.4, 5.2, 7.0, 3.2, 1.8],
    )

    add_heading(doc, "三、软件开发阶段所需资料数据", 1)
    add_table(
        doc,
        ["类别", "需要的资料/数据", "用途", "当前状态", "优先级"],
        [
            ["参数字段", "内径磨削参数字段表", "开发磨削工艺页面、参数校验、保存加载", "已有初版，需补全", "高"],
            ["参数字段", "工件参数", "包括孔径、长度、余量、安全位、起点/终点等", "待工艺确认", "高"],
            ["参数字段", "砂轮参数", "包括砂轮直径、宽度、线速度、磨损限制等", "待提供", "高"],
            ["参数字段", "修整参数", "包括修整量、修整次数、修整速度、补偿方式等", "需从现有修整页/P 变量整理", "高"],
            ["参数字段", "测量补偿参数", "用于建立测量结果录入和补偿写入逻辑", "待提供", "中"],
            ["数据模板", "默认磨削工艺 JSON 模板", "用于任务保存/加载和后续参数包管理", "已有模板，可继续完善", "高"],
            ["程序资料", "现有 GCode 样例", "用于生成程序格式参考和回归测试", "项目内已有", "中"],
            ["程序规则", "参数生成 NC/内部指令的规则", "决定粗磨、精磨、退刀、修整等步骤如何转为程序", "待定义", "高"],
            ["图形资料", "工件、砂轮、轨迹显示规则", "用于图形预览页面开发", "待定义", "中"],
            ["通信资料", "控制器 IP、端口、连接协议", "用于 TCP 通信、重连、状态显示", "需确认现场环境", "高"],
            ["通信资料", "P 变量读写规则", "用于后续参数下发、状态读取、日志记录", "需校对", "高"],
            ["权限资料", "用户权限等级定义", "用于限制关键参数修改和运行中操作", "待确认", "中"],
            ["测试数据", "3-5 组典型工艺参数", "用于开发期验证保存、生成、预览闭环", "待提供", "高"],
            ["测试数据", "边界参数/异常参数", "用于验证参数校验逻辑", "待提供", "中"],
        ],
        [2.4, 5.2, 7.0, 3.2, 1.8],
    )

    add_heading(doc, "四、优先准备清单", 1)
    add_bullets(
        doc,
        [
            "内径磨削第一版参数字段表。",
            "PMAC/PLC 变量确认表，重点确认 P100-P130、P201-P222、P2092-P2094、P1092-P1094。",
            "典型工件、砂轮、修整轮和工艺参数样例。",
            "参数生成 NC 或内部指令的规则。",
            "控制器连接参数，包括 IP、端口、连接协议和断线恢复要求。",
            "实体面板资料和 P 位/灯反馈对应关系。",
            "IO 地址表、电气原理图和安全链路说明。",
        ],
    )

    add_heading(doc, "五、阶段准入标准", 1)
    add_table(
        doc,
        ["阶段", "进入下一阶段前必须满足的条件"],
        [
            ["需求分析阶段", "工艺字段、P 变量、轴定义、面板位定义、安全边界已有可执行确认表；未确认项明确标记，不作为最终控制逻辑。"],
            ["软件开发阶段", "页面开发所需字段、默认参数模板、程序生成规则、通信参数和测试参数包已具备初版，可支撑保存/加载/校验/生成/预览闭环开发。"],
        ],
        [3.0, 18.5],
    )

    footer = section.footer.paragraphs[0]
    footer.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = footer.add_run("CNC_SYSTEM 前两个阶段资料数据清单")
    set_run_font(run, 9)

    doc.save(OUT)
    return OUT


if __name__ == "__main__":
    print(build_doc())
