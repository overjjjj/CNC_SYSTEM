from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Cm, Pt


ROOT = Path(__file__).resolve().parents[1]
DOCS_DIR = ROOT / 'docs' / '开发计划'
FILES = [
    '07专项面板对比确认与会签建议_2026-07-06.md',
    '07专项面板对比确认表_2026-07-06.md',
    '07专项面板对比确认会_会议纪要与会签记录模板_2026-07-06.md',
    '07专项资料发送说明与会议使用顺序_2026-07-06.md',
    '本周开发方案与进度排表_2026-07-06.md',
    '本周任务分工表_2026-07-06.md',
    '联锁矩阵初稿_2026-07-06.md',
]


def set_run_font(run, *, size=10.5, bold=False):
    run.font.name = '宋体'
    run.font.size = Pt(size)
    run.font.bold = bold
    run._element.rPr.rFonts.set(qn('w:eastAsia'), '宋体')


def set_cell_text(cell, text, *, bold=False):
    cell.text = ''
    paragraph = cell.paragraphs[0]
    run = paragraph.add_run(text.strip())
    set_run_font(run, size=9, bold=bold)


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
            set_cell_text(cell, text, bold=(row_index == 0))
            if row_index == 0:
                set_cell_shading(cell, 'D9EAF7')


def add_plain_paragraph(doc, text, *, indent=False):
    paragraph = doc.add_paragraph()
    run = paragraph.add_run(text)
    set_run_font(run)
    if indent:
        paragraph.paragraph_format.left_indent = Pt(18)


def build_doc(source_path, output_path):
    lines = source_path.read_text(encoding='utf-8').splitlines()

    doc = Document()
    section = doc.sections[0]
    section.top_margin = Cm(2.0)
    section.bottom_margin = Cm(2.0)
    section.left_margin = Cm(2.4)
    section.right_margin = Cm(2.0)

    normal = doc.styles['Normal']
    normal.font.name = '宋体'
    normal.font.size = Pt(10.5)
    normal._element.rPr.rFonts.set(qn('w:eastAsia'), '宋体')

    index = 0
    while index < len(lines):
        stripped = lines[index].strip()

        if not stripped:
            index += 1
            continue

        if stripped in {'---', '***'}:
            doc.add_paragraph()
            index += 1
            continue

        if stripped.startswith('|'):
            rows, index = parse_table(lines, index)
            add_table(doc, rows)
            continue

        if stripped.startswith('#'):
            level = len(stripped) - len(stripped.lstrip('#'))
            text = stripped[level:].strip()
            paragraph = doc.add_heading('', level=min(level, 4))
            run = paragraph.add_run(text)
            size = 16 if level == 1 else 13 if level == 2 else 11
            set_run_font(run, size=size, bold=True)
            if level == 1:
                paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
            index += 1
            continue

        if stripped.startswith('>'):
            add_plain_paragraph(doc, stripped.lstrip('>').strip(), indent=True)
            index += 1
            continue

        if stripped.startswith('- '):
            paragraph = doc.add_paragraph(style='List Bullet')
            run = paragraph.add_run(stripped[2:].strip())
            set_run_font(run)
            index += 1
            continue

        numbered = stripped.split('. ', 1)
        if len(numbered) == 2 and numbered[0].isdigit():
            paragraph = doc.add_paragraph(style='List Number')
            run = paragraph.add_run(numbered[1].strip())
            set_run_font(run)
            index += 1
            continue

        add_plain_paragraph(doc, stripped)
        index += 1

    doc.save(output_path)


def main():
    outputs = []
    for name in FILES:
        source_path = DOCS_DIR / name
        output_path = source_path.with_suffix('.docx')
        build_doc(source_path, output_path)
        outputs.append(output_path)

    for output in outputs:
        print(output)


if __name__ == '__main__':
    main()
