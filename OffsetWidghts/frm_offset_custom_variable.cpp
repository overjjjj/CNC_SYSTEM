#include "frm_offset_custom_variable.h"
#include "ui_frm_offset_custom_variable.h"

Frm_Offset_Custom_Variable::Frm_Offset_Custom_Variable(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Custom_Variable)
{
    ui->setupUi(this);

    tableWidget = ui->tableWidget;
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    SetPageBackground();
    SetCustomVariableForm();
}

Frm_Offset_Custom_Variable::~Frm_Offset_Custom_Variable()
{
    delete ui;
}

void Frm_Offset_Custom_Variable::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀偏";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Offset_Custom_Variable::StateRefresh()
{

}

void Frm_Offset_Custom_Variable::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key()==Qt::Key_Return)
    {
        int Row = tableWidget->currentRow();
        int Column = tableWidget->currentColumn();
        QString temp_1 = tableWidget->item(Row,Column-1)->text();
        QString temp_2 = tableWidget->currentItem()->text();
        QString sendData = QString("%1 = %2").arg(temp_1).arg(temp_2);
        if(MainWindow::PMAC_IsConnect)
        {
//            while(MainWindow::m_bPMAC_InCommunication)
//            {
//                QApplication::processEvents();
//            }
//            MainWindow::m_bPMAC_InCommunication = true;
//            MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffsetCustomVariable;
            emit SendData(sendData.toLatin1(),"PMAC_CommOffsetCustomVariable");
//            qDebug()<< "fasong = " <<sendData;
//            MainWindow::m_bPMAC_InCommunication = false;
        }
        else
        {
//            QMessageBox::information(0,"提示","通讯异常");
            emit SendPromptInfo("控制器未连接");
        }
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Offset_Custom_Variable::TimeStart()
{
    tableWidget->setCurrentCell(0,1);
    tableWidget->setFocus();
    timer->start(200);
    ReadCustomVariable();
    qDebug()<<"Offest_Custom_Variable触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset_Custom_Variable::TimeStop()
{
    timer->stop();
    qDebug()<<"Offest_Custom_Variable触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Offset_Custom_Variable::SetPageBackground()  //设置页面背景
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

    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;text-align: center;")\
                                    .arg(fontLargeColor).arg(fontName).arg(fontMedium);

    this->setStyleSheet(subPageStyle);
    tableWidget->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    tableWidget->verticalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(QString("QTableCornerButton::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(mediumFontStyle);
    tableWidget->verticalHeader()->setHidden(true);
}

void Frm_Offset_Custom_Variable::SetCustomVariableForm()   //设置自定义变量表格
{
    tableWidget->setRowCount(100);
    tableWidget->setColumnCount(4);

    QStringList header;
    header<<"P变量"<<"值"<<"P变量"<<"值";
    tableWidget->setHorizontalHeaderLabels(header);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    for (int i = 0, j = 1; i < 100; i++)
    {
        QString temp_1 = QString("P%1").arg(j);
        QString temp_2 = "";
        QString temp_3 = QString("P%1").arg(j+1);
        QString temp_4 = "";

        tableWidget->setItem(i, 0, new QTableWidgetItem(temp_1));
        tableWidget->setItem(i, 1, new QTableWidgetItem(temp_2));
        tableWidget->setItem(i, 2, new QTableWidgetItem(temp_3));
        tableWidget->setItem(i, 3, new QTableWidgetItem(temp_4));
        QTableWidgetItem* pItem_1 = ui->tableWidget->item(i, 0);
        QTableWidgetItem* pItem_2 = ui->tableWidget->item(i, 2);
        pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        j+=2;
    }
}

void Frm_Offset_Custom_Variable::ReadCustomVariable()      //读取自定义变量
{
    if(MainWindow::PMAC_IsConnect)
    {
        QString sendData = "P1..200";
//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
//        MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffsetCustomVariable;
        emit SendData(sendData.toLatin1(),"PMAC_CommOffsetCustomVariable");
//        MainWindow::m_bPMAC_InCommunication = false;
    }
    else
    {
//        QMessageBox::information(0,"提示","通讯异常");
        emit SendPromptInfo("控制器未连接");
    }
}

void Frm_Offset_Custom_Variable::ReceiveData(QString strRecv)  //接收返回数据
{
    QStringList temp = strRecv.split("\r");

    if(temp.size() == 200 || temp.size() > 200)
    {
        for (int i = 0, j = 0; i < 100; i++)
        {
            tableWidget->setItem(i, 1, new QTableWidgetItem(temp[j]));
            tableWidget->setItem(i, 3, new QTableWidgetItem(temp[j+1]));
            j+=2;
        }
    }
}








