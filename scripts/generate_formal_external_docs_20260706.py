from pathlib import Path

from docx import Document
from docx.enum.section import WD_SECTION
from docx.enum.table import WD_CELL_VERTICAL_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


ROOT = Path(__file__).resolve().parents[1]
DOCS_DIR = ROOT / 'docs' / '开发计划'
DOC_CONFIGS = [
    {
        'source': '07专项面板对比确认与会签建议_2026-07-06.md',
        'output': '07专项面板对比确认与会签建议_2026-07-06_正式版.docx',
        'title': '07专项面板对比确认与会签建议',
        'subtitle': '正式版',
        'doc_no': 'CNC-07-20260706-01',
        'purpose': '用于说明07专项面板确认工作的推进方式、讨论边界和会签建议。',
    },
    {
        'source': '07专项面板对比确认表_2026-07-06.md',
        'output': '07专项面板对比确认表_2026-07-06_正式版.docx',
        'title': '07专项面板对比确认表',
        'subtitle': '正式版',
        'doc_no': 'CNC-07-20260706-02',
        'purpose': '用于会议现场逐项确认按键保留、修改、取消、新增及配合修改事项。',
    },
    {
        'source': '07专项面板对比确认会_会议纪要与会签记录模板_2026-07-06.md',
        'output': '07专项面板对比确认会_会议纪要与会签记录模板_2026-07-06_正式版.docx',
        'title': '07专项面板对比确认会会议纪要与会签记录模板',
        'subtitle': '正式版',
        'doc_no': 'CNC-07-20260706-03',
        'purpose': '用于会议记录、责任分配、未决项跟踪和双方会签留档。',
    },
    {
        'source': '07专项资料发送说明与会议使用顺序_2026-07-06.md',
        'output': '07专项资料发送说明与会议使用顺序_2026-07-06_正式版.docx',
        'title': '07专项资料发送说明与会议使用顺序',
        'subtitle': '正式版',
        'doc_no': 'CNC-07-20260706-04',
        'purpose': '用于说明资料用途、发送顺序、会议使用方式和对外沟通口径。',
    },
]

PROJECT_NAME = 'CNC_SYSTEM / 07专项'
VERSION = 'V1.0'
DOC_DATE = '2026-07-06'
AUTHOR = 'Codex生成初稿'
REVIEWER = '待填写'
APPROVER = '待填写'
COMPANY = '项目组内部资料'


def set_run_font(run, *, size=10.5, bold=False):
    run.font.name = '宋体'
    run.font.size = Pt(size)
    run.font.bold = bold
    run._element.rPr.rFonts.set(qn('w:eastAsia'), '宋体')


def set_paragraph(paragraph, *, align=None, space_before=0, space_after=0, line_spacing=1.3):
    if align is not None:
        paragraph.alignment = align
    fmt = paragraph.paragraph_format
    fmt.space_before = Pt(space_before)
    fmt.space_after = Pt(space_after)
    fmt.line_spacing = line_spacing


def add_text_paragraph(doc, text, *, size=10.5, bold=False, align=None, space_before=0, space_after=6):
    paragraph = doc.add_paragraph()
    set_paragraph(paragraph, align=align, space_before=space_before, space_after=space_after)
    run = paragraph.add_run(text)
    set_run_font(run, size=size, bold=bold)
    return paragraph


def set_cell_text(cell, text, *, bold=False, size=9):
    cell.text = ''
    paragraph = cell.paragraphs[0]
    set_paragraph(paragraph, align=WD_ALIGN_PARAGRAPH.CENTER, space_before=0, space_after=0, line_spacing=1.1)
    run = paragraph.add_run(text.strip())
    set_run_font(run, size=size, bold=bold)
    cell.vertical_alignment = WD_CELL_VERTICAL_ALIGNMENT.CENTER


def set_cell_shading(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shading = OxmlElement('w:shd')
    shading.set(qn('w:fill'), fill)
    tc_pr.append(shading)


def parse_table(lines, start_index):
    rows = []
    index = start_index
    while index < len(lines) and lines[index].strip().startswith('|'):
        raw = lines[index].strip()
        rows.append([cell.strip() for cell in raw.strip('|').split('|')])
        index += 1

    if len(rows) >= 2 and all(set(cell.replace(' ', '')) <= {'-', ':'} for cell in rows[1]):
        rows.pop(1)

    return rows, index


def add_table(doc, rows):
    if not rows:
        return

    max_cols = max(len(row) for row in rows)
    table = doc.add_table(rows=len(rows), cols=max_cols)
    table.style = 'Table Grid'

    for row_index, row in enumerate(rows):
        for col_index in range(max_cols):
            text = row[col_index] if col_index < len(row) else ''
            cell = table.cell(row_index, col_index)
            set_cell_text(cell, text, bold=(row_index == 0), size=9 if row_index == 0 else 9)
            if row_index == 0:
                set_cell_shading(cell, 'D9EAF7')

    doc.add_paragraph()


def configure_page(section):
    section.top_margin = Cm(2.5)
    section.bottom_margin = Cm(2.2)
    section.left_margin = Cm(2.8)
    section.right_margin = Cm(2.2)


def add_cover_page(doc, cfg):
    p = doc.add_paragraph()
    set_paragraph(p, align=WD_ALIGN_PARAGRAPH.CENTER, space_before=80, space_after=18, line_spacing=1.0)
    run = p.add_run(PROJECT_NAME)
    set_run_font(run, size=18, bold=True)

    p = doc.add_paragraph()
    set_paragraph(p, align=WD_ALIGN_PARAGRAPH.CENTER, space_before=26, space_after=14, line_spacing=1.0)
    run = p.add_run(cfg['title'])
    set_run_font(run, size=22, bold=True)

    p = doc.add_paragraph()
    set_paragraph(p, align=WD_ALIGN_PARAGRAPH.CENTER, space_before=8, space_after=28, line_spacing=1.0)
    run = p.add_run(cfg['subtitle'])
    set_run_font(run, size=14, bold=False)

    info = [
        ('文档编号', cfg['doc_no']),
        ('版本', VERSION),
        ('日期', DOC_DATE),
        ('编制', AUTHOR),
        ('审核', REVIEWER),
        ('批准', APPROVER),
        ('资料属性', COMPANY),
    ]

    table = doc.add_table(rows=len(info), cols=2)
    table.style = 'Table Grid'
    for i, (k, v) in enumerate(info):
        set_cell_text(table.cell(i, 0), k, bold=True, size=10)
        set_cell_text(table.cell(i, 1), v, size=10)
        set_cell_shading(table.cell(i, 0), 'EAF2F8')

    add_text_paragraph(doc, '', space_before=20, space_after=0)
    add_text_paragraph(doc, '用途说明：' + cfg['purpose'], size=11, space_before=18, space_after=0)

    doc.add_page_break()


def add_info_page(doc, cfg):
    add_text_paragraph(doc, '文档信息', size=16, bold=True, align=WD_ALIGN_PARAGRAPH.CENTER, space_after=14)

    rows = [
        ['项目名称', PROJECT_NAME],
        ['文档标题', cfg['title']],
        ['文档编号', cfg['doc_no']],
        ['文档版本', VERSION],
        ['编制日期', DOC_DATE],
        ['编制人', AUTHOR],
        ['审核人', REVIEWER],
        ['批准人', APPROVER],
        ['适用范围', '07专项面板对比确认、会议执行和会签留档'],
        ['说明', '本正式版在不改变原始内容结论的前提下，仅做版式、封面和文档信息统一。'],
    ]
    add_table(doc, rows)

    add_text_paragraph(doc, '阅读说明', size=13, bold=True, space_before=8, space_after=8)
    add_text_paragraph(doc, '1. 本文档为对外发送和打印使用版本。')
    add_text_paragraph(doc, '2. 若与会议现场实际填写内容存在差异，以会后确认并签字的版本为准。')
    add_text_paragraph(doc, '3. 原始 Markdown 文档保留为编辑底稿，本文件用于正式流转。')

    doc.add_page_break()


def add_markdown_body(doc, source_path):
    lines = source_path.read_text(encoding='utf-8').splitlines()
    index = 0

    while index < len(lines):
        stripped = lines[index].strip()

        if not stripped:
            index += 1
            continue

        if stripped in {'---', '***'}:
            index += 1
            continue

        if stripped.startswith('|'):
            rows, index = parse_table(lines, index)
            add_table(doc, rows)
            continue

        if stripped.startswith('#'):
            level = len(stripped) - len(stripped.lstrip('#'))
            text = stripped[level:].strip()
            size = 16 if level == 1 else 13 if level == 2 else 11
            align = WD_ALIGN_PARAGRAPH.CENTER if level == 1 else None
            add_text_paragraph(doc, text, size=size, bold=True, align=align, space_before=8 if level > 1 else 0, space_after=8)
            index += 1
            continue

        if stripped.startswith('>'):
            paragraph = add_text_paragraph(doc, stripped.lstrip('>').strip(), size=10.5, space_before=0, space_after=6)
            paragraph.paragraph_format.left_indent = Pt(18)
            index += 1
            continue

        if stripped.startswith('- '):
            paragraph = doc.add_paragraph(style='List Bullet')
            set_paragraph(paragraph, space_before=0, space_after=4, line_spacing=1.2)
            run = paragraph.add_run(stripped[2:].strip())
            set_run_font(run, size=10.5)
            index += 1
            continue

        numbered = stripped.split('. ', 1)
        if len(numbered) == 2 and numbered[0].isdigit():
            paragraph = doc.add_paragraph(style='List Number')
            set_paragraph(paragraph, space_before=0, space_after=4, line_spacing=1.2)
            run = paragraph.add_run(numbered[1].strip())
            set_run_font(run, size=10.5)
            index += 1
            continue

        add_text_paragraph(doc, stripped, size=10.5, space_before=0, space_after=6)
        index += 1


def add_footer(section, cfg):
    footer = section.footer
    paragraph = footer.paragraphs[0]
    paragraph.text = ''
    set_paragraph(paragraph, align=WD_ALIGN_PARAGRAPH.CENTER, space_before=0, space_after=0, line_spacing=1.0)
    run = paragraph.add_run(f"{cfg['title']}  |  {VERSION}  |  {DOC_DATE}")
    set_run_font(run, size=9)


def build_formal_doc(cfg):
    source_path = DOCS_DIR / cfg['source']
    output_path = DOCS_DIR / cfg['output']

    doc = Document()
    configure_page(doc.sections[0])

    normal = doc.styles['Normal']
    normal.font.name = '宋体'
    normal.font.size = Pt(10.5)
    normal._element.rPr.rFonts.set(qn('w:eastAsia'), '宋体')

    add_cover_page(doc, cfg)
    add_info_page(doc, cfg)
    add_markdown_body(doc, source_path)

    for section in doc.sections:
        configure_page(section)
        add_footer(section, cfg)

    doc.save(output_path)
    return output_path


def main():
    outputs = []
    for cfg in DOC_CONFIGS:
        outputs.append(build_formal_doc(cfg))

    for output in outputs:
        print(output)


if __name__ == '__main__':
    main()
