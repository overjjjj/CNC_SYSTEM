#include "hmidesignstyle.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHeaderView>
#include <QSettings>
#include <QTableView>
#include <QTreeView>
#include <QtGlobal>

QString HmiDesignStyle::fontName(QSettings *settings)
{
    if (!settings)
        return QString("Microsoft YaHei");

    settings->beginGroup("system");
    QString name = settings->value("fontName", "Microsoft YaHei").toString();
    settings->endGroup();
    return name.trimmed().isEmpty() ? QString("Microsoft YaHei") : name;
}

int HmiDesignStyle::mediumFontSize(QSettings *settings)
{
    if (!settings)
        return 20;

    settings->beginGroup("system");
    int size = settings->value("fontMedium", 20).toInt();
    settings->endGroup();
    return size > 0 ? size : 20;
}

QString HmiDesignStyle::appBackground()
{
    return QString("background-color: #dbe7f3;");
}

QString HmiDesignStyle::pageBackground()
{
    return QString("background-color: #eef5fc;");
}

QString HmiDesignStyle::panelStyle(const QString &objectName)
{
    return QString("QWidget#%1 { background-color: #f8fbff; border: 1px solid #9fbfe0; border-radius: 6px; }").arg(objectName);
}

QString HmiDesignStyle::titleBarStyle(const QString &fontName, int pointSize)
{
    return QString("color: #ffffff; font-family: %1; font-size: %2pt; font-weight: 600; background-color: #5f94cb; padding: 3px 8px;")
            .arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::messageBarStyle(const QString &fontName, int pointSize)
{
    return QString("color: #4a6077; font-family: %1; font-size: %2pt; font-weight: 500; background-color: #f7fbff; border: 1px solid #a7c5e4; border-radius: 12px; padding: 2px 14px;")
            .arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::infoTagStyle(const QString &fontName, int pointSize)
{
    return QString("color: #ffffff; font-family: %1; font-size: %2pt; font-weight: 600; background-color: #5f94cb; border: 1px solid #86add8; border-radius: 10px; padding: 2px 8px;")
            .arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::pageTagStyle(const QString &fontName, int pointSize)
{
    return QString("color: #ffffff; font-family: %1; font-size: %2pt; font-weight: 700; background-color: #6c9dd0; border: 1px solid #95bee5; border-radius: 10px; padding: 2px 4px;")
            .arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::subPageTagStyle(const QString &fontName, int pointSize)
{
    return QString("color: #ffffff; font-family: %1; font-size: %2pt; font-weight: 700; background-color: #5a87bd; border: 1px solid #86add8; border-radius: 10px; padding: 2px 4px;")
            .arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::promptBoxStyle(const QString &fontName)
{
    return QString("color: #fff176; font-family: %1; font-size: 14pt; font-weight: 600; background-color: #5f8fc0; border: 1px solid #84afd4; border-radius: 10px; padding-left: 12px;")
            .arg(fontName);
}

QString HmiDesignStyle::navButtonStyle(const QString &fontName, int pointSize, bool selected)
{
    const QString bg = selected ? "#5bbad2" : "#2f62cf";
    const QString border = selected ? "#87d4e4" : "#7ea6ea";
    return QString("ButtonCustomControl { background-color: %1; border: 1px solid %2; border-radius: 12px; }"
                   "ButtonCustomControl QLabel { background-color: transparent; border: none; color: #ffffff; font-family: %3; font-size: %4pt; font-weight: 600; }")
            .arg(bg).arg(border).arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::actionButtonStyle(const QString &fontName, int pointSize)
{
    return QString("ButtonCustomControl { background-color: #2f62cf; border: 1px solid #7ea6ea; border-radius: 12px; }"
                   "ButtonCustomControl QLabel { background-color: transparent; border: none; color: #ffffff; font-family: %1; font-size: %2pt; font-weight: 600; }")
            .arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::connectionStateStyle(const QString &state)
{
    if (state == "connected")
        return QString("background-color: #23a55a; border: 1px solid #66cb8a; border-radius: 8px; color: white; font-weight: 600; font-size: 10pt; padding: 0 6px;");
    if (state == "connecting")
        return QString("background-color: #e59f22; border: 1px solid #f0c36d; border-radius: 8px; color: white; font-weight: 600; font-size: 10pt; padding: 0 6px;");
    return QString("background-color: #d62828; border: 1px solid #f08b8b; border-radius: 8px; color: white; font-weight: 600; font-size: 10pt; padding: 0 6px;");
}

QString HmiDesignStyle::dataViewStyle(const QString &fontName, int pointSize)
{
    return QString(
                "QAbstractItemView { background-color: #ffffff; alternate-background-color: #f3f8fe; color: #17324b; font-family: %1; font-size: %2pt; border: 1px solid #9fbfe0; border-radius: 6px; gridline-color: #d4e2f0; selection-background-color: #d5e8ff; selection-color: #0f2740; outline: 0; padding: 2px; }"
                "QAbstractItemView::item { min-height: 34px; padding: 5px 8px; border: none; }"
                "QAbstractItemView::item:selected { background-color: #d5e8ff; color: #0f2740; }"
                "QScrollBar:vertical { background: #edf4fb; width: 16px; margin: 2px; border-radius: 8px; }"
                "QScrollBar::handle:vertical { background: #aac5e2; min-height: 34px; border-radius: 7px; }"
                "QScrollBar:horizontal { background: #edf4fb; height: 16px; margin: 2px; border-radius: 8px; }"
                "QScrollBar::handle:horizontal { background: #aac5e2; min-width: 34px; border-radius: 7px; }"
                "QScrollBar::add-line, QScrollBar::sub-line, QScrollBar::add-page, QScrollBar::sub-page { background: transparent; border: none; }")
            .arg(fontName).arg(qMax(10, pointSize - 5));
}

QString HmiDesignStyle::dataHeaderStyle(const QString &fontName, int pointSize)
{
    return QString("QHeaderView::section { background-color: #5f94cb; color: #ffffff; font-family: %1; font-size: %2pt; font-weight: 600; border: 1px solid #8fb5df; padding: 6px 8px; }")
            .arg(fontName).arg(pointSize);
}

QString HmiDesignStyle::valueBoxStyle(const QString &fontName, int pointSize, bool strong)
{
    return QString("background-color: #ffffff; border: 1px solid #9fbfe0; border-radius: 6px; color: #17324b; font-family: %1; font-size: %2pt; font-weight: %3; padding: 1px 8px;")
            .arg(fontName).arg(pointSize).arg(strong ? 700 : 600);
}

QString HmiDesignStyle::mutedTextStyle(const QString &fontName, int pointSize)
{
    return QString("color: #5a6f84; font-family: %1; font-size: %2pt; font-weight: 500;")
            .arg(fontName).arg(pointSize);
}

void HmiDesignStyle::applyDataView(QAbstractItemView *view, const QString &fontName, int pointSize)
{
    if (!view)
        return;

    view->setFrameShape(QFrame::NoFrame);
    view->setAlternatingRowColors(true);
    view->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    view->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    view->setStyleSheet(dataViewStyle(fontName, pointSize));

    if (QTreeView *treeView = qobject_cast<QTreeView*>(view))
    {
        treeView->setIndentation(18);
        applyHeader(treeView->header(), fontName, pointSize);
    }

    if (QTableView *tableView = qobject_cast<QTableView*>(view))
    {
        tableView->setShowGrid(true);
        applyHeader(tableView->horizontalHeader(), fontName, pointSize);
        if (tableView->verticalHeader())
        {
            tableView->verticalHeader()->setDefaultSectionSize(qMax(tableView->verticalHeader()->defaultSectionSize(), 42));
            tableView->verticalHeader()->setHighlightSections(false);
            tableView->verticalHeader()->setStyleSheet(dataHeaderStyle(fontName, pointSize));
        }
    }
}

void HmiDesignStyle::applyHeader(QHeaderView *header, const QString &fontName, int pointSize)
{
    if (!header)
        return;

    header->setMinimumHeight(40);
    header->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    header->setHighlightSections(false);
    header->setStyleSheet(dataHeaderStyle(fontName, pointSize));
}
