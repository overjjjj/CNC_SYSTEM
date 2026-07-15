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
OUT = ROOT / "docs" / "开发计划" / "CNC_SYSTEM现阶段甲方确认事项与开发不确定项清单_2026-07-15.docx"


def set_font(run, size=10.5, bold=False, color=None):
    run.font.name = "Microsoft YaHei"
    run._element.get_or_add_rPr().rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
    run.font.size = Pt(size)
    run.bold = bold
    if color:
        run.font.color.rgb = RGBColor(*color)


def shade(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:fill"), fill)
    tc_pr.append(shd)


def set_cell(cell, value, bold=False, center=False, fill=None, size=8.8):
    cell.text = ""
    paragraph = cell.paragraphs[0]
    paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER if center else WD_ALIGN_PARAGRAPH.LEFT
    run = paragraph.add_run(str(value))
    set_font(run, size, bold)
    cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER
    if fill:
        shade(cell, fill)


def add_table(doc, headers, rows, widths=None):
    table = doc.add_table(rows=1, cols=len(headers))
    table.style = "Table Grid"
    table.alignment = WD_TABLE_ALIGNMENT.CENTER
    table.autofit = False
    for index, header in enumerate(headers):
        set_cell(table.rows[0].cells[index], header, True, True, "D9EAF7", 9)
        if widths:
            table.rows[0].cells[index].width = Cm(widths[index])
    for row in rows:
        cells = table.add_row().cells
        for index, value in enumerate(row):
            center = index == 0 or (len(headers) > 3 and index == len(headers) - 1)
            set_cell(cells[index], value, False, center)
            if widths:
                cells[index].width = Cm(widths[index])
    doc.add_paragraph()
    return table


def add_heading(doc, text, level=1):
    paragraph = doc.add_heading(level=level)
    run = paragraph.add_run(text)
    set_font(run, 15 if level == 1 else 12, True, (31, 78, 121))
    return paragraph


def add_para(doc, text, bold_prefix=None):
    paragraph = doc.add_paragraph()
    if bold_prefix and text.startswith(bold_prefix):
        run = paragraph.add_run(bold_prefix)
        set_font(run, 10.5, True)
        run = paragraph.add_run(text[len(bold_prefix):])
        set_font(run, 10.5)
    else:
        run = paragraph.add_run(text)
        set_font(run, 10.5)
    paragraph.paragraph_format.space_after = Pt(5)
    return paragraph


def add_bullets(doc, items):
    for item in items:
        paragraph = doc.add_paragraph(style="List Bullet")
        set_font(paragraph.add_run(item), 10.2)
        paragraph.paragraph_format.space_after = Pt(2)


def add_numbered(doc, items):
    for item in items:
        paragraph = doc.add_paragraph(style="List Number")
        set_font(paragraph.add_run(item), 10.2)
        paragraph.paragraph_format.space_after = Pt(2)


doc = Document()
section = doc.sections[0]
section.orientation = WD_ORIENT.LANDSCAPE
section.page_width, section.page_height = section.page_height, section.page_width
section.top_margin = Cm(1.5)
section.bottom_margin = Cm(1.5)
section.left_margin = Cm(1.5)
section.right_margin = Cm(1.5)

styles = doc.styles
styles["Normal"].font.name = "Microsoft YaHei"
styles["Normal"]._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft YaHei")
styles["Normal"].font.size = Pt(10.5)

title = doc.add_paragraph()
title.alignment = WD_ALIGN_PARAGRAPH.CENTER
set_font(title.add_run("CNC_SYSTEM现阶段甲方确认事项与开发不确定项清单"), 20, True, (31, 78, 121))
subtitle = doc.add_paragraph()
subtitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
set_font(subtitle.add_run("适用于07专项五轴磨床软件后续开发、模拟上机和测试上机准备"), 11.5, False, (90, 90, 90))

meta = add_table(
    doc,
    ["项目", "文档日期", "文档状态", "用途"],
    [["CNC_SYSTEM", "2026-07-15", "待双方讨论/会签", "冻结业务、工艺、面板和后续技术实施基线"]],
    [4, 4, 5, 12],
)

add_heading(doc, "一、文档目的与当前结论", 1)
add_para(doc, "本文用于集中列出现阶段仍需甲方确认的事项，以及开发过程中已经识别但尚未冻结的技术不确定项。确认结果将作为软件、工艺、电气、PLC和控制器相关工作的共同执行基线。")
add_para(doc, "当前已明确：控制卡主路径为CQ8；参数下载页面当前仅生成本地预览和仿真记录；测量补偿当前只允许人工确认并记录到本地工艺任务，不自动应用到运动参数，也不向控制器下发。")
add_para(doc, "以下内容不再作为开放问题反复讨论：CQ8作为主控制卡的选择；机械结构确定后按行业和机床约定执行的轴正方向；现有五轴面板上明显保留的常规按键。若实际机械、软件显示或标杆产品存在冲突，再作为异常项单独处理。")

add_heading(doc, "二、甲方当前必须确认的业务和工艺问题", 1)
party_a_rows = [
    ["A-01", "第一版验收标杆", "确定3～5组典型工件，并明确第一版以内孔磨削、修整、测量中的哪些流程作为验收主线。", "无统一样件和验收口径，无法判断工艺功能是否可用。", "最高"],
    ["A-02", "第一版工艺循环", "确认粗磨、精磨、光磨、退刀、修整、测量等哪些循环必须进入第一版。", "内部工艺步骤和程序模板无法冻结。", "最高"],
    ["A-03", "最终程序路线", "确认由软件生成NC，还是下载P参数后调用CQ8宏/PLC；建议明确一条主路径。", "决定程序生成模块和控制器适配层方向。", "最高"],
    ["A-04", "修整路径计算边界", "确认路径由上位机计算，还是由CQ8宏程序计算。", "决定软件算法、预览和控制器宏的职责边界。", "最高"],
    ["A-05", "自动/手动修磨语义", "确认两种修磨模式中同名字段是否具有相同工艺含义。", "可能出现名称相同但单位、方向或作用不同。", "高"],
    ["A-06", "测量偏差口径", "当前暂定偏差=实测值-理论值，请甲方确认。", "测量记录、报表和补偿建议口径无法统一。", "高"],
    ["A-07", "补偿正负方向", "明确正补偿、负补偿分别代表什么机械/工艺效果。", "未确认前只能人工记录，不能自动计算或应用。", "最高"],
    ["A-08", "补偿应用对象", "确认补偿写入工件尺寸、砂轮磨损、坐标偏置还是工艺余量。", "无法确定测量结果应更新哪个任务字段。", "最高"],
    ["A-09", "补偿应用方式", "建议先人工确认并写入本地任务，后续再决定是否允许控制器写入。", "直接自动应用存在尺寸错误和碰撞风险。", "最高"],
    ["A-10", "任务确认流程", "建议采用草稿→校验→预览→人工确认→仿真→可上机。", "无法区分草稿和已批准版本。", "高"],
    ["A-11", "关键参数范围", "确认尺寸、坐标、进给、转速、修整量和补偿值是否均为关键参数。", "权限控制和运行中禁止修改范围无法落地。", "高"],
    ["A-12", "用户权限等级", "至少区分操作员、工艺员、调试员、管理员。", "关键参数、补偿和调试入口无法安全分级。", "高"],
    ["A-13", "历史保留策略", "确认工艺版本、测量历史、补偿记录和日志的保留周期与归档方式。", "数据清理、审计和追溯规则无法确定。", "中"],
    ["A-14", "第一版验收标准", "建议以参数保存、程序草案、图形预览、本地仿真、测试资料齐全为阶段验收条件。", "项目完成标准和交付边界不一致。", "最高"],
]
add_table(doc, ["编号", "确认主题", "需要甲方形成的结论", "不确认的影响", "优先级"], party_a_rows, [2, 4, 11, 8, 2.5])

add_heading(doc, "三、需甲方组织工艺、电气、PLC和控制器方共同确认", 1)
joint_rows = [
    ["J-01", "修磨参数正式字段表", "名称、含义、单位、范围、默认值、是否允许负数/空值、自动/手动是否一致。", "工艺/甲方/软件", "程序生成前"],
    ["J-02", "单位与缩放", "mm、rpm、mm/min、mm/rev、秒/毫秒、角度以及P变量缩放倍率。", "工艺/CQ8/电气", "真实映射前"],
    ["J-03", "枚举编码", "砂轮旋向、主轴旋向、修磨方式、循环模式、修磨模式的实际数值编码。", "工艺/PLC/CQ8", "真实映射前"],
    ["J-04", "自动/手动P变量映射", "确认两套变量的字段含义、复用关系及P2001等冲突变量。", "电气/PLC/CQ8", "真实下载前"],
    ["J-05", "测量与补偿P变量", "测量配置、结果、补偿值的正式变量、单位、读写方向和回读误差。", "工艺/PLC/CQ8", "补偿下发前"],
    ["J-06", "下载语法与应答", "P变量=值的具体格式、结束符、编码、ACK、超时、重试、批量/逐条规则。", "CQ8/通讯", "适配层实现前"],
    ["J-07", "写入生效和持久化", "是否需要提交变量、宏触发、断电保存以及报警状态下是否允许下载。", "PLC/CQ8/安全", "真实下载前"],
    ["J-08", "NC/G/M/宏规则", "支持的G/M代码、宏编号、调用方式、坐标系和结束流程。", "工艺/CQ8/PLC", "NC定稿前"],
    ["J-09", "坐标系", "机械坐标、工件坐标、修整器坐标、测量坐标之间的转换与零点来源。", "机械/工艺/CQ8", "路径定稿前"],
    ["J-10", "下载回读策略", "回读命令、允许误差、部分失败、回滚和中断处理。", "CQ8/通讯/安全", "联调前"],
]
add_table(doc, ["编号", "确认主题", "必须形成的结果", "责任/参与方", "最迟确认点"], joint_rows, [2, 4.5, 11.5, 5, 4])

add_heading(doc, "四、07专项与现有五轴面板需要会签的内容", 1)
panel_rows = [
    ["P-01", "基础方案", "是否明确以现有五轴面板作为07专项修改基础，并列出例外项。", "双方"],
    ["P-02", "直接保留", "形成无需修改的按键清单。", "双方"],
    ["P-03", "改丝印", "明确保留位置但修改名称的按键。", "甲方/面板设计"],
    ["P-04", "改功能", "明确原功能是否取消、新功能定义、软件/PLC/电气修改点。", "双方/PLC/电气"],
    ["P-05", "新增/取消", "形成新增、取消、不接入或不响应清单。", "双方"],
    ["P-06", "模式键", "确认手动、手轮、寸动、回零、自动、MDI、单段、M01最终映射。", "甲方/软件"],
    ["P-07", "轴类丝印", "确认X/Z/B1/B2/C与现有Y/4/5按键的最终对应和丝印。", "机械/工艺/软件"],
    ["P-08", "点动事件模型", "确认按下开始、按住连续、松开停止、倍率互斥等操作习惯。", "操作方/软件"],
    ["P-09", "重点冲突键", "修磨器1/2、程序模拟、安全门、装载机门、K1～K7、主轴定位/停止、急停。", "双方/安全/电气"],
    ["P-10", "确认形式", "形成签字版、会议纪要签字版或邮件确认版。", "双方"],
]
add_table(doc, ["编号", "分类", "需要确认的结论", "责任/参与方"], panel_rows, [2, 4.5, 15, 6])

add_heading(doc, "五、安全联锁会签事项", 1)
safety_rows = [
    ["S-01", "急停有效", "允许查看/诊断/复位准备中的哪些操作；危险输出必须禁止。"],
    ["S-02", "未回零", "是否允许手动、修整、测量、程序加载和低速操作。"],
    ["S-03", "工件未夹紧", "禁止自动启动的同时，是否禁止主轴和修整动作。"],
    ["S-04", "安全门打开", "是否允许手动低速动作，以及权限和速度限制。"],
    ["S-05", "程序运行中", "允许查看/修改哪些参数；建议关键参数全部禁止修改。"],
    ["S-06", "报警状态", "是否允许参数下载；建议默认禁止，仅按白名单开放。"],
    ["S-07", "通讯断开", "未完成任务、残留命令、重连和状态恢复如何处理。"],
    ["S-08", "复位后恢复", "主轴、模式、倍率、夹具状态是否允许自动恢复。"],
    ["S-09", "超程解除", "权限、按住有效方式、允许方向和日志要求。"],
    ["S-10", "输入一致性", "面板按键和软键必须共用同一套联锁规则。"],
]
add_table(doc, ["编号", "联锁场景", "需会签的行为边界"], safety_rows, [2, 5, 20])

add_heading(doc, "六、甲方需要提供的典型测试数据", 1)
add_bullets(doc, [
    "3～5组典型工件：图纸、材料、关键尺寸、公差和装夹方式。",
    "至少2组砂轮样例：类型、尺寸、当前尺寸、允许磨损和最高转速。",
    "至少1～2组修整轮样例：规格、位置、修整方式和允许参数。",
    "每组工件对应的正常工艺参数、允许边界参数和明确禁止参数。",
    "预期加工尺寸、允许公差、预期测量结果和建议人工补偿值。",
    "正常修整次数、单次修整量、磨损累计方式和可接受加工时间。",
    "期望的程序步骤和轨迹示意，用于核对程序草案和图形预览。",
])

add_heading(doc, "七、开发过程中已经识别的不确定项", 1)
uncertainty_rows = [
    ["U-H01", "P变量复用/冲突", "P2001附近变量在倍率、系统参数和修整参数中可能复用。", "高", "保持真实写入关闭，先做映射审计。"],
    ["U-H02", "自动/手动字段不一致", "字段数量、名称和P变量序列不同，可能不是同一语义。", "高", "分别保存和预览，不强行合并映射。"],
    ["U-H03", "补偿公式与方向", "当前仅确定偏差显示，未确定补偿公式、方向和应用对象。", "高", "只允许人工确认并记录。"],
    ["U-H04", "NC或宏路线", "最终程序执行路线尚未确定。", "高", "先生成内部工艺步骤和不可执行草案。"],
    ["U-H05", "坐标转换", "机械/工件/修整/测量坐标转换规则未冻结。", "高", "基础图形只做示意，不声明碰撞安全。"],
    ["U-H06", "通讯异常策略", "ACK、超时、重试、部分失败、回读和回滚规则不明确。", "高", "先建立接口和模拟结果，禁止真实写入。"],
    ["U-H07", "安全状态来源", "连接、急停、回零、夹紧、门锁和报警来自CQ8、PLC还是IO尚未统一。", "高", "先做模拟状态和统一联锁接口。"],
    ["U-M01", "任务版本和审批", "是否需要正式版本号、审批人、冻结状态和失效规则。", "中", "先增加内部修订号和状态。"],
    ["U-M02", "测量历史存储", "保存于任务JSON还是独立日志文件尚未确认。", "中", "先以任务内追加历史为主并保留导出能力。"],
    ["U-M03", "测量结果失效", "哪些参数变化会使已确认测量结果失效尚未定义。", "中", "参数变化后提示重新确认，不自动应用。"],
    ["U-M04", "多次测量处理", "采用最后一次、平均值还是人工选择尚未确认。", "中", "保留全部记录，不自动合并。"],
    ["U-M05", "图形精度范围", "示意级预览还是碰撞检查级仿真尚未确定。", "中", "第一版按示意与路径核对实现。"],
    ["U-T01", "旧界面字段命名", "大量lineEdit_XX使字段映射维护风险较高。", "技术", "通过规则表和测试约束，暂不大规模重构UI。"],
    ["U-T02", "旧中文文案", "部分旧页面存在问号/乱码文本。", "技术", "确认正确文案后按页面逐项修复。"],
    ["U-T03", "JSON版本", "工艺JSON尚未正式冻结schemaVersion和升级策略。", "技术", "任务管理阶段补充版本与迁移。"],
    ["U-T04", "GUI自动化不足", "当前修磨和测量测试以人工GUI回归为主。", "技术", "保留专项测试表并逐步补自动测试。"],
    ["U-T05", "数据源不统一", "程序生成和图形预览尚未共用内部工艺步骤。", "技术", "先建立步骤模型，再接程序和图形。"],
    ["U-T06", "旧发送路径审计", "项目旧模块仍可能存在真实命令发送路径。", "技术", "上机前完成全项目发送点和危险动作审计。"],
]
add_table(doc, ["编号", "不确定项", "当前问题", "风险", "当前处理原则"], uncertainty_rows, [2.3, 4.5, 10, 2.5, 8])

add_heading(doc, "八、甲方未确认前可以继续开发的功能", 1)
add_bullets(doc, [
    "测量结果历史记录、已确认结果预览和本地导出。",
    "工艺任务版本、修订号、状态和本地任务管理。",
    "参数校验框架、内部工艺步骤数据结构和不可执行的NC/内部指令草案。",
    "工件、砂轮和基础路径图形预览。",
    "本地仿真日志、操作日志、权限框架和GUI回归测试。",
    "统一安全联锁接口与模拟状态测试。",
    "CQ8适配接口和模拟应答，但真实写入能力必须保持关闭。",
])

add_heading(doc, "九、甲方未确认前必须暂停的功能", 1)
add_bullets(doc, [
    "CQ8真实参数写入和无回读验证的参数下载。",
    "测量补偿自动计算、自动应用和控制器写入。",
    "自动生成可直接上机执行的NC程序。",
    "PLC、IO、主轴、伺服和实机运动联动。",
    "实体面板危险按键写入和未会签的按键功能修改。",
    "急停、门锁、夹具、回零等最终安全逻辑。",
    "自动加工、自动修整和自动测量运动。",
])

add_heading(doc, "十、建议向甲方分批发送的确认资料", 1)
package_rows = [
    ["第一批", "典型工件与验收工艺确认表", "甲方/工艺", "冻结验收样件、工艺循环和验收指标"],
    ["第一批", "修磨/测量字段、单位、范围和枚举确认表", "甲方/工艺/软件", "冻结本地数据模型和校验规则"],
    ["第一批", "07专项与现有五轴面板逐键对比会签表", "双方/面板设计", "冻结按键保留、改名、改功能、新增、取消"],
    ["第一批", "NC/P参数宏路线与测量补偿规则确认表", "甲方/工艺/CQ8", "确定程序和补偿主路线"],
    ["第二批", "CQ8变量与通讯确认表", "CQ8/通讯/软件", "冻结写入、应答、回读和异常规则"],
    ["第二批", "PLC/IO与安全联锁确认表", "甲方/电气/PLC/安全", "冻结实机联锁和最终状态来源"],
]
add_table(doc, ["批次", "资料名称", "责任/参与方", "目标"], package_rows, [3, 10, 7, 9])

add_heading(doc, "十一、建议会议顺序", 1)
add_numbered(doc, [
    "确认第一版典型工件、工艺循环和验收标准。",
    "确认修磨与测量字段、单位、范围、枚举及测量补偿规则。",
    "确定软件生成NC还是P参数调用宏的主路径。",
    "使用标杆产品面板和现有五轴面板完成逐键对比。",
    "形成第一批签字版或邮件确认版，作为软件继续开发基线。",
    "第二批再讨论CQ8通讯、PLC/IO和实机安全联锁，避免一次会议范围过大。",
])

add_heading(doc, "十二、会签记录", 1)
sign_rows = [
    ["甲方/使用方", "", "", ""],
    ["工艺负责人", "", "", ""],
    ["软件负责人", "", "", ""],
    ["电气/PLC负责人", "", "", ""],
    ["控制器支持方", "", "", ""],
]
add_table(doc, ["角色", "姓名", "确认意见/保留事项", "签字及日期"], sign_rows, [6, 5, 14, 6])
add_para(doc, "会签结论：□ 同意作为后续开发基线    □ 修改后确认    □ 暂不确认")
add_para(doc, "未决事项责任人及完成时间：________________________________________________________________________________")

footer = section.footer.paragraphs[0]
footer.alignment = WD_ALIGN_PARAGRAPH.CENTER
set_font(footer.add_run("CNC_SYSTEM现阶段甲方确认事项与开发不确定项清单  |  2026-07-15"), 8.5, False, (100, 100, 100))

OUT.parent.mkdir(parents=True, exist_ok=True)
doc.save(OUT)
print(OUT)
