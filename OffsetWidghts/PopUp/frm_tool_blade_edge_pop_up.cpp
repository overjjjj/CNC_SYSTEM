#include "frm_tool_blade_edge_pop_up.h"
#include "ui_frm_tool_blade_edge_pop_up.h"
#include <QDesktopWidget>

Frm_Tool_Blade_Edge_Pop_Up::Frm_Tool_Blade_Edge_Pop_Up(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Tool_Blade_Edge_Pop_Up)
{
    ui->setupUi(this);
    this->setFixedSize(400,600);
    tableWidget = ui->tableWidget;
    m_sysParameter = new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_CutToolConfig = new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);
    m_CutToolConfig->setIniCodec("utf-8");
    SetPageBackground();
    ReadCutterheadConfig();
    SetCutterheadTableWidget();
    setWindowFlags(Qt::FramelessWindowHint);
    QDesktopWidget *desktop = QApplication::desktop();
    move((desktop->width()-this->width())/2,(desktop->height()-this->height())/2);
}

Frm_Tool_Blade_Edge_Pop_Up::~Frm_Tool_Blade_Edge_Pop_Up()
{
    delete ui;
}

void Frm_Tool_Blade_Edge_Pop_Up::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key()==Qt::Key_Escape)
    {
        this->hide();
    }
    if(event->key()==Qt::Key_Return)
    {
        int nRow = tableWidget->currentRow();
        if(m_nMaxBladeEdge > 1 && nRow > m_nMaxBladeEdge)
        {
            emit SendPromptInfo(QString("该刀具最大刀沿只有%1").arg(m_nMaxBladeEdge));
        }
        else
        {
           emit SendPromptInfo(" ");
           CheckBoxSetSate();
           this->hide();
        }
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Tool_Blade_Edge_Pop_Up::CheckBoxSetSate()
{
    int nRow = tableWidget->currentRow();
    for (int i = 0; i < 9; i++)
    {
        if(i != nRow)
        {
           checkBox[i]->setCheckState(Qt::Unchecked);
        }
        else
        {
           checkBox[i]->setCheckState(Qt::Checked);
           m_strBladeEdge = checkBox[i]->text();
           emit SendBladeEdgePopUpData(m_nOffsetRow,m_strBladeEdge);
        }
    }
}

void Frm_Tool_Blade_Edge_Pop_Up::RecvOffsetRow(int nRow, QString strToolName)
{
    m_nOffsetRow = nRow;
    m_CutToolConfig->beginGroup("cut_tool_config");
    int m_nToolNumber = m_CutToolConfig->value("tool_number").toInt();
    for (int i = 0; i < m_nToolNumber; i++)
    {
        QString m_nToolName = m_CutToolConfig->value(QString("cutterName_%1").arg(i)).toString();

        if(m_nToolName == strToolName)
        {
            m_nMaxBladeEdge = m_CutToolConfig->value(QString("maxBladeEdge_%1").arg(i)).toInt();
            continue;
        }
    }
    m_CutToolConfig->endGroup();
}

void Frm_Tool_Blade_Edge_Pop_Up::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    int fontLarge = m_sysParameter->value("fontLarge").toInt();
    QString spliteColor = m_sysParameter->value("spliteColor").toString();
    m_sysParameter->endGroup();

    //设置背景
    QString subPageStyle = QString("background-color: %1;").arg(subPageGroundColor);
    QString spliteStyle =  QString("background-color: %1;").arg(spliteColor);
    QString titleBarStyle = QString("color: %1; font-family: %2; font-size: %3pt; background-color:%4;")\
                                    .arg(fontColor).arg(fontName).arg(fontMedium).arg(titleBarGroundColor);
    QString largeFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                     .arg(fontLargeColor).arg(fontName).arg(fontLarge);
    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                      .arg(fontLargeColor).arg(fontName).arg(fontMedium);

    this->setStyleSheet(subPageStyle);
    tableWidget->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    tableWidget->verticalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(QString("QTableCornerButton::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(mediumFontStyle);
}

void Frm_Tool_Blade_Edge_Pop_Up::ReadCutterheadConfig()  //读取刀库配置
{
    for (int i = 0; i < 9; i++)
    {
        checkBox[i] = new QTableWidgetItem();
        checkBox[i]->setCheckState(Qt::Unchecked);
    }
}

void Frm_Tool_Blade_Edge_Pop_Up::SetCutterheadTableWidget()     //设置刀库列表
{
    tableWidget->setRowCount(9);
    tableWidget->setColumnCount(1);
    QStringList header;
    header<<"选择刀沿";
    tableWidget->setHorizontalHeaderLabels(header);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->verticalHeader()->setHidden(true);
    ui->tableWidget->verticalHeader()->setDefaultSectionSize(51);//可以设置tableWidget所有列的默认行高为15。
    for (int i = 0; i < 9; i++)
    {
        //设置QComboBox的item
        checkBox[i]->setText(QString("%1").arg(i+1));
        tableWidget->setItem(i, 0, checkBox[i]);
        QTableWidgetItem* pItem_1 = ui->tableWidget->item(i, 0);
        pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
    }

}
