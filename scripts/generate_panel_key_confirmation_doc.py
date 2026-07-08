from pathlib import Path

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Pt


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "docs" / "开发计划" / "07专项与5轴面板按键本阶段确认问题.md"
OUTPUT = ROOT / "docs" / "开发计划" / "07专项与5轴面板按键本阶段确认问题.docx"


def set_run_font(run, size=10.5, bold=False):
    run.font.name = "宋体"
    run.font.size = Pt(size)
    run.font.bold = bold
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")


def set_paragraph_font(paragraph, size=10.5, bold=False):
    for run in paragraph.runs:
        set_run_font(run, size=size, bold=bold)


def set_cell_text(cell, text, bold=False):
    cell.text = ""
    paragraph = cell.paragraphs[0]
    run = paragraph.add_run(text.strip())
    set_run_font(run, size=9, bold=bold)


def set_cell_shading(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shading = OxmlElement("w:shd")
    shading.set(qn("w:fill"), fill)
    tc_pr.append(shading)


def parse_table(lines, start):
    rows = []
    i = start
    while i < len(lines) and lines[i].strip().startswith("|"):
        raw = lines[i].strip()
        cells = [cell.strip() for cell in raw.strip("|").split("|")]
        rows.append(cells)
        i += 1

    if len(rows) >= 2 and all(set(cell.replace(" ", "")) <= {"-", ":"} for cell in rows[1]):
        rows.pop(1)

    return rows, i


def add_table(doc, rows):
    if not rows:
        return

    max_cols = max(len(row) for row in rows)
    table = doc.add_table(rows=len(rows), cols=max_cols)
    table.style = "Table Grid"

    for row_index, row in enumerate(rows):
        for col_index in range(max_cols):
            text = row[col_index] if col_index < len(row) else ""
            cell = table.cell(row_index, col_index)
            set_cell_text(cell, text, bold=(row_index == 0))
            if row_index == 0:
                set_cell_shading(cell, "D9EAF7")


def add_paragraph(doc, text):
    paragraph = doc.add_paragraph()
    run = paragraph.add_run(text)
    set_run_font(run)


def add_markdown_doc():
    source_text = SOURCE.read_text(encoding="utf-8")
    lines = source_text.splitlines()

    doc = Document()
    section = doc.sections[0]
    section.top_margin = Pt(56)
    section.bottom_margin = Pt(56)
    section.left_margin = Pt(56)
    section.right_margin = Pt(56)

    styles = doc.styles
    styles["Normal"].font.name = "宋体"
    styles["Normal"].font.size = Pt(10.5)
    styles["Normal"]._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")

    i = 0
    while i < len(lines):
        line = lines[i].rstrip()
        stripped = line.strip()

        if not stripped:
            i += 1
            continue

        if stripped.startswith("|"):
            rows, i = parse_table(lines, i)
            add_table(doc, rows)
            continue

        if stripped.startswith("#"):
            level = len(stripped) - len(stripped.lstrip("#"))
            text = stripped[level:].strip()
            paragraph = doc.add_heading(level=min(level, 4))
            run = paragraph.add_run(text)
            set_run_font(run, size=16 if level == 1 else 13 if level == 2 else 11, bold=True)
            if level == 1:
                paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
            i += 1
            continue

        if stripped.startswith(">"):
            text = stripped.lstrip(">").strip()
            paragraph = doc.add_paragraph()
            run = paragraph.add_run(text)
            set_run_font(run, size=10)
            paragraph.paragraph_format.left_indent = Pt(18)
            i += 1
            continue

        if stripped.startswith("- "):
            paragraph = doc.add_paragraph(style="List Bullet")
            run = paragraph.add_run(stripped[2:].strip())
            set_run_font(run)
            i += 1
            continue

        numbered = stripped.split(". ", 1)
        if len(numbered) == 2 and numbered[0].isdigit():
            paragraph = doc.add_paragraph(style="List Number")
            run = paragraph.add_run(numbered[1].strip())
            set_run_font(run)
            i += 1
            continue

        add_paragraph(doc, stripped)
        i += 1

    doc.save(OUTPUT)


if __name__ == "__main__":
    add_markdown_doc()
    print(OUTPUT)
