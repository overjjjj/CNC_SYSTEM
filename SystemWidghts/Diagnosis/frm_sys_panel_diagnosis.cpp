#include "frm_sys_panel_diagnosis.h"

#include "mainwindow.h"
#include "myglobalvaldef.h"

#include <QColor>
#include <QDebug>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace {
const QStringList kP2092Names = {
    "手动", "手轮", "回零", "寸动", "x1", "x10", "x100", "x1000",
    "M01选择", "自动", "MDI", "单段", "复位", "超程解除", "手轮模拟", "跳段",
    "工件处冷却液", "冷却液1", "冷却液2", "冷却液3", "刀具处冷却液", "修磨器1", "修磨器2", "MC LOCK"
};

const QStringList kP2093Names = {
    "工作灯", "回参考点", "转台正转", "转台反转", "安全门", "+", "-", "X",
    "Z", "A", "B1", "B2", "C", "快速(RAPID)", "程序启动", "程序停止",
    "卡盘", "副顶针", "装载机门", "测量气缸", "修磨气缸", "K1", "K2", "K3"
};

const QStringList kP2094Names = {
    "K4", "K5", "K6", "K7", "主轴定位", "主轴反转", "主轴停止", "主轴正转",
    "急停", "润滑", "刀具启停", "预留11", "预留12", "预留13", "预留14", "预留15",
    "待确认16", "待确认17", "待确认18", "待确认19", "待确认20", "待确认21", "待确认22", "待确认23"
};
}

Frm_Sys_Panel_Diagnosis::Frm_Sys_Panel_Diagnosis(QWidget *parent) :
    QWidget(parent),
    timer(new QTimer(this)),
    m_sysParameter(new QSettings("./system/Parameter.ini", QSettings::IniFormat))
{
    BuildUi();
    SetPageBackground();
    connect(timer, &QTimer::timeout, this, &Frm_Sys_Panel_Diagnosis::StateRefresh);
}

Frm_Sys_Panel_Diagnosis::~Frm_Sys_Panel_Diagnosis()
{
}

void Frm_Sys_Panel_Diagnosis::BuildUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(6, 6, 6, 6);
    mainLayout->setSpacing(6);

    QLabel *title = new QLabel("面板按键诊断 P2092 / P2093 / P2094", this);
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    title->setMinimumHeight(34);
    mainLayout->addWidget(title);

    QHBoxLayout *groupsLayout = new QHBoxLayout;
    groupsLayout->setContentsMargins(0, 0, 0, 0);
    groupsLayout->setSpacing(6);
    groupsLayout->addWidget(CreateGroup("P2092 输入组 1 / P1092 灯反馈", &m_p2092));
    groupsLayout->addWidget(CreateGroup("P2093 输入组 2 / P1093 灯反馈", &m_p2093));
    groupsLayout->addWidget(CreateGroup("P2094 输入组 3 / P1094 灯反馈", &m_p2094));
    mainLayout->addLayout(groupsLayout);
}

QWidget *Frm_Sys_Panel_Diagnosis::CreateGroup(const QString &title, PanelGroupView *group)
{
    QWidget *widget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(widget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    QLabel *titleLabel = new QLabel(title, widget);
    titleLabel->setObjectName("groupTitleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setMinimumHeight(28);
    layout->addWidget(titleLabel);

    group->valueLabel = new QLabel(widget);
    group->valueLabel->setObjectName("valueLabel");
    group->valueLabel->setMinimumHeight(50);
    group->valueLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    group->valueLabel->setWordWrap(true);
    group->valueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(group->valueLabel);

    group->table = new QTableWidget(widget);
    InitTable(group->table);
    layout->addWidget(group->table);

    return widget;
}

void Frm_Sys_Panel_Diagnosis::InitTable(QTableWidget *table)
{
    table->setColumnCount(5);
    table->setRowCount(24);
    table->setHorizontalHeaderLabels(QStringList() << "位" << "功能" << "输入" << "灯" << "状态");
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setFocusPolicy(Qt::NoFocus);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setDefaultSectionSize(22);

    for(int row = 0; row < 24; ++row)
    {
        table->setItem(row, 0, new QTableWidgetItem(QString::number(row)));
        table->setItem(row, 1, new QTableWidgetItem);
        table->setItem(row, 2, new QTableWidgetItem("0"));
        table->setItem(row, 3, new QTableWidgetItem("0"));
        table->setItem(row, 4, new QTableWidgetItem("空闲"));
        table->item(row, 0)->setTextAlignment(Qt::AlignCenter);
        table->item(row, 2)->setTextAlignment(Qt::AlignCenter);
        table->item(row, 3)->setTextAlignment(Qt::AlignCenter);
        table->item(row, 4)->setTextAlignment(Qt::AlignCenter);
    }
}

void Frm_Sys_Panel_Diagnosis::SetPageBackground()
{
    m_sysParameter->beginGroup("system");
    const QString subPageGroundColor = m_sysParameter->value("subPageGroundColor", "#e8f2fb").toString();
    const QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor", "#6fa4d8").toString();
    const QString fontColor = m_sysParameter->value("fontColor", "#ffffff").toString();
    const QString fontName = m_sysParameter->value("fontName", "Microsoft YaHei").toString();
    const QString fontLargeColor = m_sysParameter->value("fontLargeColor", "#00335a").toString();
    const int fontMedium = m_sysParameter->value("fontMedium", 12).toInt();
    m_sysParameter->endGroup();

    const QString style = QString(
        "Frm_Sys_Panel_Diagnosis{background-color:%1;}"
        "QLabel#titleLabel,QLabel#groupTitleLabel{color:%2;font-family:%3;font-size:%4pt;background-color:%5;border-radius:4px;}"
        "QLabel#valueLabel{color:%6;font-family:%3;font-size:%7pt;background-color:#ffffff;border:1px solid #9bbce0;padding-left:6px;}"
        "QTableWidget{color:%6;font-family:%3;font-size:%7pt;background-color:#ffffff;alternate-background-color:#eef6ff;gridline-color:#c9d8e8;}"
        "QHeaderView::section{color:%2;font-family:%3;font-size:%7pt;background-color:%5;border:1px solid #9bbce0;}")
        .arg(subPageGroundColor)
        .arg(fontColor)
        .arg(fontName)
        .arg(fontMedium)
        .arg(titleBarGroundColor)
        .arg(fontLargeColor)
        .arg(qMax(fontMedium - 2, 9));
    setStyleSheet(style);
}

void Frm_Sys_Panel_Diagnosis::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "诊断";
        MainWindow::m_nWidghtIndexNow = 5;
    }
}

void Frm_Sys_Panel_Diagnosis::StateRefresh()
{
    RefreshGroup(m_p2092, "P2092", "P1092",
                 MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,
                 MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,
                 kP2092Names);
    RefreshGroup(m_p2093, "P2093", "P1093",
                 MyGlobalValDef::m_KeyVal_App_PMAC.P_2093,
                 MyGlobalValDef::m_KeyVal_PMAC_App.P_2093,
                 kP2093Names);
    RefreshGroup(m_p2094, "P2094", "P1094",
                 MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,
                 MyGlobalValDef::m_KeyVal_PMAC_App.P_2094,
                 kP2094Names);
}

void Frm_Sys_Panel_Diagnosis::RefreshGroup(const PanelGroupView &group,
                                           const QString &inputName,
                                           const QString &lampName,
                                           uint32_t inputValue,
                                           uint32_t lampValue,
                                           const QStringList &bitNames)
{
    group.valueLabel->setText(QString("%1输入 = %2  0x%3\n%4灯反馈 = %5  0x%6")
                              .arg(inputName)
                              .arg(inputValue)
                              .arg(inputValue, 8, 16, QLatin1Char('0')).toUpper()
                              .arg(lampName)
                              .arg(lampValue)
                              .arg(lampValue, 8, 16, QLatin1Char('0')).toUpper());

    for(int bit = 0; bit < 24; ++bit)
    {
        const bool inputEnabled = ((inputValue >> bit) & 0x1u) != 0;
        const bool lampEnabled = ((lampValue >> bit) & 0x1u) != 0;
        QString status = "空闲";
        QColor statusColor(230, 230, 230);

        if(inputEnabled && lampEnabled)
        {
            status = "已确认";
            statusColor = QColor(70, 190, 90);
        }
        else if(inputEnabled)
        {
            status = "等待反馈";
            statusColor = QColor(255, 220, 90);
        }
        else if(lampEnabled)
        {
            status = "仅灯反馈";
            statusColor = QColor(120, 190, 230);
        }

        group.table->item(bit, 1)->setText(bitNames.value(bit));
        group.table->item(bit, 2)->setText(inputEnabled ? "1" : "0");
        group.table->item(bit, 3)->setText(lampEnabled ? "1" : "0");
        group.table->item(bit, 4)->setText(status);
        group.table->item(bit, 2)->setBackground(inputEnabled ? QColor(255, 236, 160) : QColor(245, 245, 245));
        group.table->item(bit, 3)->setBackground(lampEnabled ? QColor(150, 215, 245) : QColor(245, 245, 245));
        group.table->item(bit, 4)->setBackground(statusColor);
    }
}

void Frm_Sys_Panel_Diagnosis::TimeStart()
{
    StateRefresh();
    timer->start(200);
    qDebug() << "System_Panel_Diagnosis start";
}

void Frm_Sys_Panel_Diagnosis::TimeStop()
{
    timer->stop();
    qDebug() << "System_Panel_Diagnosis stop";
}
