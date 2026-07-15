# -*- coding: utf-8 -*-
from pathlib import Path

from docx import Document
from docx.enum.section import WD_ORIENT
from docx.enum.table import WD_CELL_VERTICAL_ALIGNMENT, WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Pt, RGBColor


ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "docs" / "开发计划" / "CNC_SYSTEM现阶段纯软件开发确认事项清单_2026-07-15.docx"


def font(run, size=10.2, bold=False, color=None):
    run.font.name = "Microsoft YaHei"
    run._element.get_or_add_rPr().rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
    run.font.size = Pt(size)
    run.bold = bold
    if color:
        run.font.color.rgb = RGBColor(*color)


def shade(cell, fill):
    props = cell._tc.get_or_add_tcPr()
    node = OxmlElement("w:shd")
    node.set(qn("w:fill"), fill)
    props.append(node)


def cell_text(cell, value, bold=False, center=False, fill=None):
    cell.text = ""
    paragraph = cell.paragraphs[0]
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER if center else WD_ALIGN_PARAGRAPH.LEFT
    font(paragraph.add_run(str(value)), 8.8, bold)
    cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER
    if fill:
        shade(cell, fill)


def table(doc, headers, rows, widths):
    result = doc.add_table(rows=1, cols=len(headers))
    result.style = "Table Grid"
    result.alignment = WD_TABLE_ALIGNMENT.CENTER
    result.autofit = False
    for i, value in enumerate(headers):
        cell_text(result.rows[0].cells[i], value, True, True, "D9EAF7")
        result.rows[0].cells[i].width = Cm(widths[i])
    for row in rows:
        cells = result.add_row().cells
        for i, value in enumerate(row):
            cell_text(cells[i], value, False, i == 0)
            cells[i].width = Cm(widths[i])
    doc.add_paragraph()
    return result


def heading(doc, value, level=1):
    paragraph = doc.add_heading(level=level)
    font(paragraph.add_run(value), 15 if level == 1 else 12, True, (31, 78, 121))


def para(doc, value, bold=False):
    paragraph = doc.add_paragraph()
    font(paragraph.add_run(value), 10.5, bold)
    paragraph.paragraph_format.space_after = Pt(5)


def bullets(doc, values):
    for value in values:
        paragraph = doc.add_paragraph(style="List Bullet")
        font(paragraph.add_run(value), 10.2)
        paragraph.paragraph_format.space_after = Pt(2)


doc = Document()
section = doc.sections[0]
section.orientation = WD_ORIENT.LANDSCAPE
section.page_width, section.page_height = section.page_height, section.page_width
section.top_margin = Cm(1.5)
section.bottom_margin = Cm(1.5)
section.left_margin = Cm(1.5)
section.right_margin = Cm(1.5)

normal = doc.styles["Normal"]
normal.font.name = "Microsoft YaHei"
normal._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
normal.font.size = Pt(10.2)

title = doc.add_paragraph()
title.alignment = WD_ALIGN_PARAGRAPH.CENTER
font(title.add_run("CNC_SYSTEM现阶段纯软件开发确认事项清单"), 20, True, (31, 78, 121))
subtitle = doc.add_paragraph()
subtitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
font(subtitle.add_run("仅用于PC端软件功能范围、交互、数据、测试和阶段验收确认"), 11.5, False, (90, 90, 90))

table(doc, ["项目", "日期", "状态", "确认范围"], [["CNC_SYSTEM", "2026-07-15", "待甲方确认", "现阶段PC端软件开发"]], [5, 4, 5, 13])

heading(doc, "一、范围说明")
para(doc, "本文件只列出现阶段PC端软件开发环节需要甲方确认的内容，不讨论机床加工环境和实机控制参数。")
para(doc, "本阶段明确排除：CQ8真实通讯与写入、PLC、IO、主轴、伺服、机械坐标、实机运动、加工安全联锁和真实加工结果。上述内容在后续专项联调阶段另行确认。")
para(doc, "当前软件安全边界：参数下载入口只允许生成本地预览或仿真资料；测量补偿只允许人工确认并保存到本地工艺任务，不自动应用到运动参数。")

heading(doc, "二、软件功能范围确认")
scope = [
    ["D-01", "当前阶段演示范围", "工艺任务、修磨参数、测量参数、测量结果、程序草案、图形预览、本地仿真。", "决定阶段完成边界"],
    ["D-02", "明确暂不实现范围", "真实下载、实机运动和外部控制联动不进入本阶段验收。", "防止范围持续扩大"],
    ["D-03", "第一版主流程", "新建/加载任务→填写参数→校验→预览→确认→本地仿真。", "决定页面和按钮顺序"],
    ["D-04", "页面入口位置", "确认工艺任务、测量结果、程序预览从哪个菜单或软键进入。", "影响导航和软键布局"],
    ["D-05", "自动/手动修磨页面关系", "建议组合页只保留自动修磨，手动修磨进入独立页面。", "避免两套入口行为混乱"],
    ["D-06", "参数下载按钮名称", "建议现阶段改为“参数预览”或“生成预览”。", "避免误认为已真实下发"],
    ["D-07", "阶段验收方式", "以PC端完整演示、输出文件和测试报告作为当前验收标准。", "决定交付标准"],
]
table(doc, ["编号", "确认事项", "建议方案", "影响"], scope, [2.2, 5, 13, 7])

heading(doc, "三、工艺任务管理确认")
tasks = [
    ["T-01", "新建任务", "支持"], ["T-02", "复制任务", "支持，用于相似任务快速建立"],
    ["T-03", "重命名", "支持并校验重名"], ["T-04", "删除", "支持，删除前二次确认"],
    ["T-05", "另存为", "支持"], ["T-06", "恢复默认", "支持，恢复前提示"],
    ["T-07", "任务状态", "显示草稿、校验通过、已预览、已确认、已仿真"],
    ["T-08", "参数修改后的状态", "自动退回草稿，旧预览标记失效"],
    ["T-09", "任务版本", "建议增加R1、R2等修订号"],
    ["T-10", "时间信息", "显示创建时间和最后修改时间"],
    ["T-11", "文件命名", "建议采用工件名称_工艺名称_版本"],
    ["T-12", "导入导出", "现阶段先支持JSON导入导出"],
]
table(doc, ["编号", "确认事项", "建议方案"], tasks, [2.2, 8, 17])

heading(doc, "四、测量结果本地功能确认")
measurement = [
    ["M-01", "记录字段", "理论值、实测值、偏差、人工补偿值、时间、来源"],
    ["M-02", "偏差显示规则", "暂按实测值-理论值显示"],
    ["M-03", "人工补偿值", "允许填写，但必须二次确认"],
    ["M-04", "多次测量历史", "建议全部保存，不覆盖旧记录"],
    ["M-05", "历史显示顺序", "按时间倒序，最新记录在最上方"],
    ["M-06", "删除历史", "建议仅管理员允许删除并记录日志"],
    ["M-07", "修改已确认记录", "不直接修改，改为新增修订记录"],
    ["M-08", "参数变化后的历史", "历史保留，但标记相关工艺参数已经变化"],
    ["M-09", "进入预览的结果", "已确认结果进入预览，未确认输入不进入"],
    ["M-10", "结果导出", "建议支持Markdown或CSV"],
]
table(doc, ["编号", "确认事项", "建议方案"], measurement, [2.2, 8, 17])

heading(doc, "五、参数输入和校验确认")
validation = [
    ["V-01", "空输入", "关键字段提示必填；普通字段暂按0处理"],
    ["V-02", "小数精度", "跟随系统精度设置"],
    ["V-03", "负数输入", "坐标、偏置、补偿允许；尺寸、速度、距离不允许"],
    ["V-04", "错误提示", "明确显示字段名称和错误值"],
    ["V-05", "校验失败保存", "允许保存草稿，但不能生成通过状态的预览"],
    ["V-06", "校验失败生成草案", "不允许"],
    ["V-07", "默认值", "建议直接显示，避免空白含义不清"],
    ["V-08", "参数帮助", "点击字段后显示名称、单位和说明"],
    ["V-09", "未确认字段", "标记待确认，但不影响本地草稿保存"],
    ["V-10", "未保存提示", "参数变化后显示未保存状态"],
]
table(doc, ["编号", "确认事项", "建议方案"], validation, [2.2, 8, 17])

heading(doc, "六、内部工艺步骤和程序草案确认")
program = [
    ["G-01", "内部步骤模型", "先生成内部步骤，作为程序草案和图形预览共同数据源"],
    ["G-02", "第一版步骤", "准备、接近、粗磨、精磨、光磨、退刀、修整、测量、结束"],
    ["G-03", "调整顺序", "第一版不允许任意拖动，只按规则生成"],
    ["G-04", "禁用步骤", "建议允许，但必须重新校验"],
    ["G-05", "参数来源", "每个步骤显示来源字段"],
    ["G-06", "文本草案", "生成明确标注不可执行的内部指令文本"],
    ["G-07", "草案目录", "保存到process/previews"],
    ["G-08", "直接编辑", "第一版只读，避免参数和文本不一致"],
    ["G-09", "程序管理页集成", "先独立预览，稳定后再接现有程序页"],
    ["G-10", "历史草案", "保留带时间戳的历史文件"],
]
table(doc, ["编号", "确认事项", "建议方案"], program, [2.2, 8, 17])

heading(doc, "七、图形预览确认")
graphics = [
    ["P-01", "图形目标", "只做工件、砂轮和路径示意，不声明碰撞检查能力"],
    ["P-02", "起点和终点", "显示"], ["P-03", "路径分类", "快移、磨削、退刀、修整、测量使用不同颜色"],
    ["P-04", "参数变化", "重新校验后刷新图形"],
    ["P-05", "校验失败", "不显示正常轨迹，突出错误字段"],
    ["P-06", "缩放和平移", "建议支持"], ["P-07", "步骤定位", "点击步骤定位对应路径"],
    ["P-08", "尺寸标注", "第一版显示关键尺寸"],
    ["P-09", "图片导出", "建议支持PNG，便于测试记录"],
    ["P-10", "验收边界", "仅用于路径核对，不作为加工安全证明"],
]
table(doc, ["编号", "确认事项", "建议方案"], graphics, [2.2, 8, 17])

heading(doc, "八、权限、日志和测试验收确认")
ops = [
    ["L-01", "用户等级", "建议操作员、工艺员、管理员三级"],
    ["L-02", "关键参数修改", "工艺员和管理员"], ["L-03", "补偿确认", "工艺员和管理员"],
    ["L-04", "删除任务/历史", "管理员"], ["L-05", "修改日志", "记录参数修改前后值"],
    ["L-06", "预览/仿真日志", "记录"], ["L-07", "日志保留", "建议至少一年"],
    ["L-08", "日志导出", "建议CSV"], ["L-09", "日志删除", "普通用户不允许"],
    ["L-10", "无用户系统", "暂时统一记录为本地用户"],
    ["Q-01", "专项测试表", "采用现有GP-DL和MP-PV测试表"],
    ["Q-02", "功能修改同步测试", "每次新增、删除、修改必须更新测试用例"],
    ["Q-03", "测试截图", "关键流程保存截图"], ["Q-04", "典型演示数据", "共同确定3～5组PC端演示数据"],
    ["Q-05", "异常输入", "必须验收"], ["Q-06", "保存恢复", "必须验收"],
    ["Q-07", "历史记录", "必须验收"], ["Q-08", "程序/图形一致性", "必须验收"],
    ["Q-09", "阶段报告", "每个里程碑形成测试报告"],
    ["Q-10", "实机结果", "当前阶段不要求，只验收PC端闭环"],
]
table(doc, ["编号", "确认事项", "建议方案"], ops, [2.2, 8, 17])

heading(doc, "九、开发团队内部需要确定的技术问题")
bullets(doc, [
    "工艺JSON是否增加schemaVersion，以及旧JSON升级和缺字段补全规则。",
    "测量历史保存在任务JSON还是独立历史文件。",
    "任务修改后如何判断旧预览和已确认测量结果失效。",
    "内部工艺步骤的数据结构，以及程序草案和图形预览如何共用同一数据源。",
    "操作日志统一使用哪个现有日志模块。",
    "现有乱码和问号文案的修复顺序。",
    "大量lineEdit_XX字段如何通过规则表和测试降低映射错误。",
    "GUI测试自动化范围、文件写入失败恢复和历史文件清理策略。",
    "工艺任务修订号递增、任务状态保存和输出文件统一索引方式。",
])

heading(doc, "十、现阶段优先请甲方确认的10项")
priority = [
    ["1", "当前阶段PC端必须演示哪些功能", ""],
    ["2", "是否统一把“参数下载”改名为“参数预览”", ""],
    ["3", "自动修磨和手动修磨是否保持两个独立页面", ""],
    ["4", "工艺任务是否需要新建、复制、重命名和删除", ""],
    ["5", "是否启用任务状态和修订号", ""],
    ["6", "测量结果是否保存全部历史", ""],
    ["7", "已确认测量记录是否禁止直接修改", ""],
    ["8", "是否先生成只读内部程序草案", ""],
    ["9", "图形预览是否只按示意和路径核对验收", ""],
    ["10", "当前阶段是否只验收PC端闭环，不要求实机功能", ""],
]
table(doc, ["序号", "优先确认事项", "甲方结论/备注"], priority, [2.2, 16, 9])

heading(doc, "十一、确认结论与签字")
para(doc, "总体结论：□ 同意按建议方案执行    □ 修改后执行    □ 暂不确认")
table(doc, ["角色", "姓名", "意见", "签字/日期"], [
    ["甲方项目负责人", "", "", ""],
    ["甲方使用/工艺代表", "", "", ""],
    ["软件开发负责人", "", "", ""],
], [6, 5, 13, 6])
para(doc, "未决事项、责任人和完成日期：________________________________________________________________________________")

footer = section.footer.paragraphs[0]
footer.alignment = WD_ALIGN_PARAGRAPH.CENTER
font(footer.add_run("CNC_SYSTEM现阶段纯软件开发确认事项清单  |  2026-07-15"), 8.5, False, (100, 100, 100))

OUT.parent.mkdir(parents=True, exist_ok=True)
doc.save(OUT)
print(OUT)
