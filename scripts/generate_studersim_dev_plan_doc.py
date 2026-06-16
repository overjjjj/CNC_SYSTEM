from datetime import date
from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.shared import Inches, Pt
from PIL import Image, ImageDraw, ImageFont


ROOT = Path(__file__).resolve().parents[1]
OUT_DIR = ROOT / "docs" / "开发计划"
OUT_DIR.mkdir(parents=True, exist_ok=True)

DOCX_PATH = OUT_DIR / "CNC_SYSTEM_StuderSIM对标开发计划_2026-06-17至2026-07-31.docx"
GANTT_PATH = OUT_DIR / "CNC_SYSTEM_StuderSIM对标开发计划甘特图_2026-06-17至2026-07-31.png"


TASKS = [
    ("P0 接口基线", "6.17-6.23", date(2026, 6, 17), date(2026, 6, 23), "变量、轴名、内径/修整/测量参数模型冻结"),
    ("P1 内径研磨页面", "6.24-6.30", date(2026, 6, 24), date(2026, 6, 30), "研磨工艺入口、参数输入、帮助、校验、保存加载"),
    ("P2 程序生成与预览", "7.01-7.07", date(2026, 7, 1), date(2026, 7, 7), "内径研磨步骤、NC/内部指令、工件/砂轮/轨迹预览"),
    ("P3 修整与测量闭环", "7.08-7.16", date(2026, 7, 8), date(2026, 7, 16), "修整参数下发、保存校验、测量补偿入口、V0.6 演示版"),
    ("P4 安全、权限、日志", "7.17-7.26", date(2026, 7, 17), date(2026, 7, 26), "任务管理、下发限制、权限限制、通信复测、日志报警"),
    ("P5 上机准备冻结", "7.27-7.31", date(2026, 7, 27), date(2026, 7, 31), "测试用例、参数包、发布包、V0.8 上机测试准备版"),
]

CHART_NOTES = ["接口冻结", "页面可演示", "程序+预览", "V0.6 演示", "安全闭环", "V0.8 冻结"]


DAILY_TASKS = [
    ("6.17", "P0 基线", "梳理现有研磨、修整、测量、图形、通信模块", "模块清单"),
    ("6.18", "P0 基线", "整理 P1000、P2000、P2092-P2094、修整相关变量", "P变量接口总表初版"),
    ("6.19", "P0 基线", "整理轴名、坐标、UI字段、PMAC变量映射", "轴与坐标映射表"),
    ("6.20", "P0 基线", "定义内径研磨参数模型", "参数名称、单位、范围、默认值"),
    ("6.21", "P0 基线", "定义修整参数模型", "修整参数清单"),
    ("6.22", "P0 基线", "定义测量/补偿参数模型", "测量补偿参数清单"),
    ("6.23", "P0 评审", "确认第一个月范围并冻结字段", "P0 文档冻结"),
    ("6.24", "P1 页面", "新增研磨工艺入口", "可进入工艺页面"),
    ("6.25", "P1 页面", "实现内径研磨参数输入页", "参数 UI 初版"),
    ("6.26", "P1 页面", "增加右侧动态帮助区", "参数选中后显示说明"),
    ("6.27", "P1 页面", "实现必填、范围、逻辑关系校验", "非法输入可拦截"),
    ("6.28", "P1 数据", "实现内径研磨参数保存/加载", "重启后可恢复"),
    ("6.29", "P1 数据", "增加研磨任务文件结构", "可新建/打开任务"),
    ("6.30", "P1 验收", "编译、页面检查、参数保存测试", "内径研磨页面可演示"),
    ("7.01", "P2 程序", "定义工艺步骤数据结构", "内部工艺步骤模型"),
    ("7.02", "P2 程序", "参数生成内径研磨步骤", "粗磨/精磨/退刀步骤"),
    ("7.03", "P2 程序", "生成简化 NC 或内部指令", "可输出程序文件"),
    ("7.04", "P2 图形", "图形页显示工件孔、砂轮轮廓", "基础轮廓预览"),
    ("7.05", "P2 图形", "显示内径研磨路径", "起点、终点、进给轨迹"),
    ("7.06", "P2 图形", "参数变更后刷新预览", "参数-预览联动"),
    ("7.07", "P2 验收", "内径研磨完整闭环测试", "填参、保存、生成、预览"),
    ("7.08", "P3 修整", "梳理现有修整页面下发逻辑", "找出下发方向/格式问题"),
    ("7.09", "P3 修整", "修正修整参数下发格式", "P变量=值 正确下发"),
    ("7.10", "P3 修整", "增加修整参数保存/加载", "修整模板可恢复"),
    ("7.11", "P3 修整", "增加修整参数校验", "非法修整参数拦截"),
    ("7.12", "P3 修整", "修整轨迹/轮廓基础预览", "可看修整路径"),
    ("7.13", "P3 测量", "增加测量参数入口", "测量参数页可用"),
    ("7.14", "P3 测量", "增加测量结果/补偿输入", "可记录补偿值"),
    ("7.15", "P3 测量", "补偿值写入工艺任务", "测量-补偿闭环初版"),
    ("7.16", "P3 验收", "内径研磨 + 修整 + 测量基础闭环演示", "V0.6 可演示版"),
    ("7.17", "P4 管理", "研磨任务列表：新建、复制、删除、重命名", "任务管理可用"),
    ("7.18", "P4 程序", "生成程序进入程序页管理", "可打开生成 NC"),
    ("7.19", "P4 安全", "控制器未连接禁止下发", "离线可编辑不可执行"),
    ("7.20", "P4 安全", "未校验通过禁止生成/下发", "安全条件生效"),
    ("7.21", "P4 安全", "运行中禁止修改当前任务", "防误操作"),
    ("7.22", "P4 权限", "关键工艺参数绑定权限", "低权限不可改关键参数"),
    ("7.23", "P4 通信", "手动连接、断线、失败提示复测", "连接状态稳定"),
    ("7.24", "P4 面板", "P2092/P2093/P2094 按键位核对", "面板映射表"),
    ("7.25", "P4 日志", "增加保存、生成、下发、失败日志", "操作可追踪"),
    ("7.26", "P4 报警", "工艺校验失败/下发失败提示或报警", "异常有明确提示"),
    ("7.27", "P5 准备", "建立上机测试用例：内径研磨、修整、测量", "测试清单"),
    ("7.28", "P5 准备", "准备 3-5 组典型参数和边界参数", "上机参数包"),
    ("7.29", "P5 准备", "编译发布包、配置文件、数据库、GCode目录整理", "测试发布包"),
    ("7.30", "P5 回归", "离线完整流程回归", "V0.8 候选版"),
    ("7.31", "P5 冻结", "冻结 8 月上机测试版本", "V0.8 上机测试准备版"),
]


def load_font(size, bold=False):
    candidates = [
        Path("C:/Windows/Fonts/msyhbd.ttc") if bold else Path("C:/Windows/Fonts/msyh.ttc"),
        Path("C:/Windows/Fonts/simhei.ttf"),
        Path("C:/Windows/Fonts/arial.ttf"),
    ]
    for path in candidates:
        if path.exists():
            return ImageFont.truetype(str(path), size)
    return ImageFont.load_default()


def draw_gantt():
    start = date(2026, 6, 17)
    end = date(2026, 7, 31)
    total_days = (end - start).days + 1

    left = 330
    top = 92
    day_w = 30
    row_h = 56
    width = left + total_days * day_w + 80
    height = top + len(TASKS) * row_h + 90

    img = Image.new("RGB", (width, height), "#ffffff")
    draw = ImageDraw.Draw(img)
    title_font = load_font(28, True)
    header_font = load_font(15, True)
    body_font = load_font(15)
    small_font = load_font(12)

    draw.text((30, 24), "CNC_SYSTEM StuderSIM 对标开发计划甘特图（2026.06.17 - 2026.07.31）", fill="#17324b", font=title_font)

    colors = ["#4f8edb", "#5bbad2", "#6dbb63", "#e4a83a", "#d9784f", "#7f69c5"]

    for i in range(total_days):
        current = start.toordinal() + i
        d = date.fromordinal(current)
        x = left + i * day_w
        fill = "#f0f6fd" if d.weekday() < 5 else "#f8eeee"
        draw.rectangle((x, top - 34, x + day_w, height - 54), fill=fill)
        draw.line((x, top - 34, x, height - 54), fill="#d2deea")
        if d.day in (1, 10, 20, 30) or i == 0:
            draw.text((x + 2, top - 30), f"{d.month}.{d.day}", fill="#31475c", font=small_font)

    draw.text((30, top - 30), "阶段", fill="#17324b", font=header_font)
    draw.text((205, top - 30), "时间", fill="#17324b", font=header_font)
    draw.line((20, top - 4, width - 40, top - 4), fill="#8fb5df", width=2)

    for idx, (name, period, s, e, note) in enumerate(TASKS):
        y = top + idx * row_h
        draw.text((30, y + 12), name, fill="#17324b", font=body_font)
        draw.text((205, y + 12), period, fill="#31475c", font=body_font)
        x0 = left + (s - start).days * day_w + 2
        x1 = left + (e - start).days * day_w + day_w - 2
        bar_y0 = y + 10
        bar_y1 = y + 34
        draw.rounded_rectangle((x0, bar_y0, x1, bar_y1), radius=8, fill=colors[idx % len(colors)])
        draw.text((x1 + 8, y + 9), CHART_NOTES[idx], fill="#31475c", font=small_font)
        draw.line((20, y + row_h - 4, width - 40, y + row_h - 4), fill="#e2eaf3")

    draw.text((30, height - 38), "目标：7.31 冻结 V0.8 上机测试准备版；8-9 月进入机床联调、空运行、低速试磨和稳定性修复。", fill="#17324b", font=body_font)
    img.save(GANTT_PATH)


def set_font(run, size=10.5, bold=False):
    run.font.name = "Microsoft YaHei"
    run.font.size = Pt(size)
    run.bold = bold
    run._element.rPr.rFonts.set("{http://schemas.openxmlformats.org/wordprocessingml/2006/main}eastAsia", "Microsoft YaHei")


def add_heading(doc, text, level=1):
    p = doc.add_heading(level=level)
    run = p.add_run(text)
    set_font(run, 15 if level == 1 else 12.5, True)
    return p


def add_paragraph(doc, text):
    p = doc.add_paragraph()
    run = p.add_run(text)
    set_font(run, 10.5)
    return p


def style_table(table):
    table.style = "Table Grid"
    for row in table.rows:
        for cell in row.cells:
            for p in cell.paragraphs:
                for run in p.runs:
                    set_font(run, 9)


def build_docx():
    draw_gantt()

    doc = Document()
    sec = doc.sections[0]
    sec.top_margin = Inches(0.55)
    sec.bottom_margin = Inches(0.55)
    sec.left_margin = Inches(0.55)
    sec.right_margin = Inches(0.55)

    title = doc.add_paragraph()
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = title.add_run("CNC_SYSTEM StuderSIM 对标软件开发计划")
    set_font(run, 20, True)
    subtitle = doc.add_paragraph()
    subtitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = subtitle.add_run("计划周期：2026-06-17 至 2026-07-31")
    set_font(run, 12, True)

    add_heading(doc, "一、开发目标", 1)
    add_paragraph(doc, "在 2026-07-31 前完成 CNC_SYSTEM 研磨工艺上机测试准备版 V0.8，为 2026 年 8-9 月上机测试提供可执行的软件基础。")
    add_paragraph(doc, "本阶段对标 StuderSIM 的核心不是复制界面，而是建立参数化研磨编程、修整、测量补偿、图形预览、程序生成和安全限制的基础闭环。")

    add_heading(doc, "二、StuderSIM 对标缺口", 1)
    gap_table = doc.add_table(rows=1, cols=3)
    hdr = gap_table.rows[0].cells
    hdr[0].text = "StuderSIM 能力"
    hdr[1].text = "当前状态"
    hdr[2].text = "7 月补齐方向"
    gaps = [
        ("参数化磨削循环", "当前偏传统 HMI/GCode 管理", "新增研磨工艺页面和内径研磨循环"),
        ("修整循环", "已有修整页面但闭环弱", "保存、校验、下发、轨迹预览"),
        ("测量补偿", "有测量页面雏形", "补偿入口、记录和写入任务"),
        ("动态帮助", "帮助页独立", "参数焦点联动说明"),
        ("图形仿真", "图形页未成为校验工具", "工件、砂轮、路径基础预览"),
        ("上机安全", "主要依赖底层控制", "未连接、未校验、运行中修改等前置限制"),
    ]
    for row in gaps:
        cells = gap_table.add_row().cells
        for i, text in enumerate(row):
            cells[i].text = text
    style_table(gap_table)

    add_heading(doc, "三、阶段计划甘特图", 1)
    doc.add_picture(str(GANTT_PATH), width=Inches(7.2))

    add_heading(doc, "四、阶段目标", 1)
    phase_table = doc.add_table(rows=1, cols=5)
    hdr = phase_table.rows[0].cells
    hdr[0].text = "阶段"
    hdr[1].text = "时间"
    hdr[2].text = "开始"
    hdr[3].text = "结束"
    hdr[4].text = "目标"
    for name, period, s, e, note in TASKS:
        cells = phase_table.add_row().cells
        cells[0].text = name
        cells[1].text = period
        cells[2].text = s.isoformat()
        cells[3].text = e.isoformat()
        cells[4].text = note
    style_table(phase_table)

    add_heading(doc, "五、每日开发计划", 1)
    daily_table = doc.add_table(rows=1, cols=4)
    hdr = daily_table.rows[0].cells
    hdr[0].text = "日期"
    hdr[1].text = "阶段"
    hdr[2].text = "任务"
    hdr[3].text = "交付 / 验收"
    for row in DAILY_TASKS:
        cells = daily_table.add_row().cells
        for i, text in enumerate(row):
            cells[i].text = text
    style_table(daily_table)

    add_heading(doc, "六、7 月底必须完成的最小范围", 1)
    must_table = doc.add_table(rows=1, cols=2)
    must_table.rows[0].cells[0].text = "模块"
    must_table.rows[0].cells[1].text = "必须达到"
    musts = [
        ("内径研磨", "可填参数、保存、加载、校验、生成程序、图形预览"),
        ("修整", "可填参数、保存、校验、下发、显示基础路径"),
        ("测量补偿", "有参数入口、补偿值记录、能写入任务"),
        ("图形预览", "显示工件、砂轮、加工路径、修整路径"),
        ("通信安全", "未连接不可下发，失败有提示"),
        ("权限与日志", "关键参数受权限限制，保存/生成/下发/失败有记录"),
        ("测试资料", "上机测试清单、参数包、风险清单、发布包"),
    ]
    for row in musts:
        cells = must_table.add_row().cells
        cells[0].text = row[0]
        cells[1].text = row[1]
    style_table(must_table)

    doc.save(DOCX_PATH)


if __name__ == "__main__":
    build_docx()
    print(DOCX_PATH)
    print(GANTT_PATH)
