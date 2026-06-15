#include "frm_offset_magazine_list.h"
#include "ui_frm_offset_magazine_list.h"

Frm_Offset_Magazine_List::Frm_Offset_Magazine_List(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Magazine_List)
{
    ui->setupUi(this);
    tableWidget = ui->tableWidget;
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_CutToolConfig =new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);
    m_CutToolConfig->setIniCodec("utf-8");
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    SetPageBackground();
    ReadCutterheadConfig();
    SetCutterheadTableWidget();
}

Frm_Offset_Magazine_List::~Frm_Offset_Magazine_List()
{
    delete ui;
}


void Frm_Offset_Magazine_List::SelectButtonSlot(QString btnName)
{

    if(btnName == "新增")
    {
        AddToolNumber();
    }
    if(btnName == "更改")
    {
        ChangeToolParameter();
    }
    if(btnName == "保存")
    {
        SaveToolNumber();
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀偏";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Offset_Magazine_List::StateRefresh()
{

}

void Frm_Offset_Magazine_List::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
//    if(event->key()==Qt::Key_Tab)
//    {
//        int Row = ui->tableWidget->currentRow();
//        tableWidget->setCurrentCell(Row+1, QItemSelectionModel::Select);
//    }
    return QWidget::keyPressEvent(event);
}

void Frm_Offset_Magazine_List::TimeStart()
{
    tableWidget->setCurrentCell(0,0);
    tableWidget->setFocus();
    timer->start(200);
    qDebug()<<"Offest_Magazine_List触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset_Magazine_List::TimeStop()
{
    timer->stop();
    qDebug()<<"Offest_Magazine_List触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Offset_Magazine_List::SetPageBackground()  //设置页面背景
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
    ui->label->setStyleSheet(titleBarStyle);
    tableWidget->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    tableWidget->verticalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(QString("QTableCornerButton::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(mediumFontStyle);
}

void Frm_Offset_Magazine_List::ReadCutterheadConfig()  //读取刀库配置
{
    m_CutToolConfig->beginGroup("cut_tool_config");
    m_nToolNumber = m_CutToolConfig->value("tool_number").toInt();
    m_CutToolConfig->endGroup();
}

void Frm_Offset_Magazine_List::SetCutterheadTableWidget()     //设置刀库列表
{
    tableWidget->setRowCount(m_nToolNumber);
    tableWidget->setColumnCount(2);
    QStringList header;
    header<<"名称"<<"最大刀沿";
    tableWidget->setHorizontalHeaderLabels(header);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    for (int i = 0; i < m_nToolNumber; i++)
    {
        //设置QComboBox的item
        m_CutToolConfig->beginGroup("cut_tool_config");
        QString _name       = m_CutToolConfig->value(QString("cutterName_%1").arg(i)).toString();;
        QString _maxBladeEdge = m_CutToolConfig->value(QString("maxBladeEdge_%1").arg(i)).toString();
        m_CutToolConfig->endGroup();

        tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
        tableWidget->setItem(i, 1, new QTableWidgetItem(_maxBladeEdge));
        QTableWidgetItem* pItem_1 = ui->tableWidget->item(i, 0);
        QTableWidgetItem* pItem_2 = ui->tableWidget->item(i, 1);
        pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
    }
}

void Frm_Offset_Magazine_List::AddToolNumber() //新增刀具
{
    if(!m_bAddToolNumber && !m_bChangeToolParameter)
    {
        m_nToolNumber++;
        tableWidget->setRowCount(m_nToolNumber);
        tableWidget->setCurrentCell(m_nToolNumber-1,0);
        tableWidget->setFocus();
        tableWidget->editItem(tableWidget->item(m_nToolNumber-1,0));
        m_bAddToolNumber = true;
    }
    else
    {
//        QMessageBox::information(this,"提示","请保存上一次操作后重试");
        emit SendPromptInfo("请保存上一次操作后重试");
    }
}

void Frm_Offset_Magazine_List::ChangeToolParameter() //更改刀具参数
{
    if(!m_bAddToolNumber && !m_bChangeToolParameter)
    {
        QTableWidgetItem* pItem = tableWidget->currentItem();
        int nRow = tableWidget->currentRow();
        int nColumn = tableWidget->currentColumn();
        pItem->setFlags(Qt::ItemIsEnabled | Qt::ItemIsEditable);
        tableWidget->setCurrentCell(nRow,nColumn);
        tableWidget->setFocus();
        tableWidget->editItem(tableWidget->item(nRow,nColumn));
        m_bChangeToolParameter = true;
    }
    else
    {
//        QMessageBox::information(this,"提示","请保存上一次操作后重试");
        emit SendPromptInfo("请保存上一次操作后重试");
    }
}

void Frm_Offset_Magazine_List::SaveToolNumber() //保存刀具
{
    if(!m_bChangeToolParameter && !m_bAddToolNumber)
    {
//        QMessageBox::information(this,"提示","请先选择新增或修改");
        emit SendPromptInfo("请先选择新增或修改");
        return ;
    }
    int nRow = tableWidget->currentRow();
    m_CutToolConfig->beginGroup("cut_tool_config");
    tableWidget->setCurrentItem(NULL);
    if(tableWidget->item(nRow,0)->text() == nullptr || tableWidget->item(nRow,1)->text() == nullptr)
    {
//        QMessageBox::information(this,"提示","刀具参数未填写完整");
        emit SendPromptInfo("刀具参数未填写完整");
        m_CutToolConfig->endGroup();
        return ;
    }
    else
    {
        m_CutToolConfig->setValue(QString("cutterName_%1").arg(nRow),tableWidget->item(nRow,0)->text());
        m_CutToolConfig->setValue(QString("maxBladeEdge_%1").arg(nRow),tableWidget->item(nRow,1)->text());
        QTableWidgetItem* pItem_1 = ui->tableWidget->item(nRow, 0);
        QTableWidgetItem* pItem_2 = ui->tableWidget->item(nRow, 1);
        pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
    }
    if(m_bAddToolNumber)
    {
        m_CutToolConfig->setValue("tool_number",QString("%1").arg(m_nToolNumber));
        m_bAddToolNumber = false;
    }
    if(m_bChangeToolParameter)
    {
        m_bChangeToolParameter = false;
    }
//    QMessageBox::information(this,"提示","保存成功");
    emit SendPromptInfo("保存成功");
    emit SendMagazineList("");
    tableWidget->setCurrentCell(0,0);
    m_CutToolConfig->endGroup();
}
