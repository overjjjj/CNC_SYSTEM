#include "frm_system.h"
#include "ui_frm_system.h"
#include <QDebug>

//#include <QtTest/QtTest>
Frm_System::Frm_System(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_System)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    Idialog = new QInputDialog(this);
   // Idialog->setAttribute(Qt::WA_DeleteOnClose);
    Idialog->setWindowTitle("Enter Data");
    Idialog->setLabelText("Please Enter a int:");
    Idialog->setInputMode(QInputDialog::TextInput);
    connect(Idialog,&QInputDialog::accepted,this,&Frm_System::ChangeToSysAdvanced);

    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysGeneral =new QSettings("./system/SysSetting.ini",QSettings::IniFormat);

    m_sysGeneral->setIniCodec(QTextCodec::codecForName("utf-8"));
    m_CutToolConfig =new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);
    m_CutToolConfig->setIniCodec("utf-8");
    ReadConfig();
    AddListData();
    setFocusPolicy(Qt::StrongFocus);
    SetPageBackground();
}

Frm_System::~Frm_System()
{
    delete ui;
}

void Frm_System::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");
    if(btnName == "初始化")
    {
        if(MainWindow::PMAC_IsConnect)
        {
            QString strSendData = "I5 = 3" ;
            emit SendData(strSendData.toLatin1(),"PMAC_CommSystem");
            m_CutToolConfig->beginGroup("CutterNumberNow");
            int m_nCutterNumberNow = m_CutToolConfig->value("m_nCutterNumberNow").toInt();
            m_CutToolConfig->endGroup();
            QString temp = QString("CLOSE P2003 = %1 P2004 = %2 P2005 = %3 P2006 = %4 P2007 = %5 P2008 = %6 P2009 = %7 P2010 = %8 P2011 = %9 \
                                   P1433 = %10 P5132 = %11 P5133 = %12 P1056 = %13 ")
                    .arg(m_dManualSpeed).arg(m_dManualFastSpeed).arg(m_dZeroingSpeed).arg(m_dHandwheelSpeed).arg(m_dMaxSpindeSpeed)\
                    .arg(m_nChuckValid).arg(m_dMaxManualSpeed).arg(m_dMaxAutoSpeed).arg(m_dToolSpeed).arg(m_nGCodeProgramWay).arg(m_nCutterNumberNow)\
                    .arg(m_nCutterNumberNow).arg(m_nCutterNumberNow);
            emit SendData(temp.toLatin1(),"PMAC_CommSystem");
        }
    }
    if(btnName == "系统参数")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统参数";
        MainWindow::m_nWidghtIndexNow = 0;
    }
    if(btnName == "伺服参数")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "伺服参数";
        MainWindow::m_nWidghtIndexNow = 1;
    }
    if(btnName == "主轴参数")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "主轴参数";
        MainWindow::m_nWidghtIndexNow = 2;
    }
    if(btnName == "坐标系")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "坐标系";
        MainWindow::m_nWidghtIndexNow = 3;
    }
    if(btnName == "外设参数")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "外设参数";
        MainWindow::m_nWidghtIndexNow = 4;
    }
    if(btnName == "诊断")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "诊断";
        MainWindow::m_nWidghtIndexNow = 5;
    }
    if(btnName == "高级调试")
    {
        Idialog->show();
        Idialog->setAttribute(Qt::WA_InputMethodEnabled, true);
    }
    if(btnName == "螺距补偿")
    {
        qDebug() << "this is 螺距补偿界面";

        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "螺距补偿";

        MainWindow::m_nWidghtIndexNow = 13;
    }
}
void Frm_System::ChangeToSysAdvanced()
{
//    qDebug()<<"Idialog"<< Idialog->textValue();
    if (Idialog->textValue() == "1")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "高级调试";
        MainWindow::m_bSysAdvancedDebuging = true;
        MainWindow::m_nWidghtIndexNow = 11;
    }
    else
    {
        emit SendPromptInfo("密码错误");
    }
    Idialog->setTextValue("");
}

void Frm_System::StateRefresh()
{
    CheckRowOrColumnChange();
}

void Frm_System::CheckRowOrColumnChange()  // 检查行列号改变
{
    int nRow = ui->tableWidget->currentRow();
    int nColumn = ui->tableWidget->currentColumn();

    if(nRow != m_nLastRowNumber || nColumn != m_nLastColumnNumber)
    {
        m_nLastRowNumber = nRow;
        m_nLastColumnNumber = nColumn;
        emit SendPromptInfo("");
    }
}

void Frm_System::TimeStart()
{
    ui->tableWidget->setCurrentCell(4,1);
    ui->tableWidget->setFocus();
    timer->start(200);
    qDebug()<<"system触发线程开始";
    emit SendPromptInfo("");
}

void Frm_System::TimeStop()
{
    timer->stop();
    qDebug()<<"system触发线程停止";
    emit SendPromptInfo("");
}

void Frm_System::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        UpDataListData();
    }
    if(event->key() == Qt::Key_Control)
    {
        int nRowCurrent = ui->tableWidget->currentRow();
        int current_index = ConfigComBox[nRowCurrent]->currentIndex();
        QModelIndex itemIndex = ConfigComBox[nRowCurrent]->view()->model()->index(current_index,0);
        ConfigComBox[nRowCurrent]->view()->selectionModel()->setCurrentIndex(itemIndex,QItemSelectionModel::ToggleCurrent);
        ConfigComBox[nRowCurrent]->setCurrentIndex(current_index);
        ConfigComBox[nRowCurrent]->showPopup();
    }
    return QWidget::keyPressEvent(event);
}

void Frm_System::SetPageBackground()  //设置页面背景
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
    ui->tableWidget->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    ui->tableWidget->verticalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle));
    ui->tableWidget->setStyleSheet(QString("QTableCornerButton::section{%1}").arg(titleBarStyle));
    ui->tableWidget->setStyleSheet(mediumFontStyle);
    for (int i = 0; i < m_nConfigNumber; i++)
    {
        ConfigComBox[i]->setStyleSheet(mediumFontStyle);
    }
}

void Frm_System::ReadConfig()  //读取配置
{
    m_sysGeneral->beginGroup("config");
    m_nConfigNumber = m_sysGeneral->value("configNumber").toInt();
    m_sysGeneral->endGroup();
    for(int i = 0; i < m_nConfigNumber; i++)
    {
        ConfigComBox[i] = new MyCombox;
        m_sysGeneral->beginGroup(QString("config_%1").arg(i));
        if(i == 7)
        {
            MainWindow::m_nMaxLineCodeNC = m_sysGeneral->value("cfg_Data0").toInt();
        }
        else if(i == 4)
        {
            MainWindow::m_nCurrentPrecision = m_sysGeneral->value("cfg_Data0").toInt();
        }
        else if(i == 9)    //手动模式速度
        {
            m_dManualSpeed = m_sysGeneral->value("cfg_Data0").toDouble();
        }
        else if(i == 10)   //手动模式快速速度
        {
            m_dManualFastSpeed = m_sysGeneral->value("cfg_Data0").toDouble();
        }
        else if(i == 11)   //回零模式速度
        {
            m_dZeroingSpeed = m_sysGeneral->value("cfg_Data0").toDouble();
        }
        else if(i == 12)   //手轮模式速度
        {
            m_dHandwheelSpeed = m_sysGeneral->value("cfg_Data0").toDouble();
        }
        else if(i == 13)   //主轴最大转速
        {
            m_dMaxSpindeSpeed = m_sysGeneral->value("cfg_Data0").toDouble();
        }
        else if(i == 14)   //卡盘有效
        {
            m_nChuckValid = m_sysGeneral->value("cfg_Data0").toInt();
        }
        else if(i == 15)   //手动最大速度
        {
            m_dMaxManualSpeed = m_sysGeneral->value("cfg_Data0").toDouble();
        }
        else if(i == 16)   //自动最大速度
        {
            m_dMaxAutoSpeed = m_sysGeneral->value("cfg_Data0").toDouble();
        }
        else if(i == 17)   //G代码编程方式
        {
            m_nGCodeProgramWay = m_sysGeneral->value("cfg_Data0").toInt();
            MainWindow::m_nGCodeProgramWay = m_nGCodeProgramWay;
        }
        else if (i == 18) //刀塔转速
        {
            m_dToolSpeed = m_sysGeneral->value("cfg_Data0").toDouble();

        }
        int DataNumber = m_sysGeneral->value("cfg_DataNumber").toInt();
        if(DataNumber > 1)
        {
            connect(ConfigComBox[i],SIGNAL(currentIndexChanged(int)), this, SLOT(ComboBoxChange(int)));
            for(int j = 0; j < DataNumber; j++)
            {
                QString Data = m_sysGeneral->value(QString("cfg_Data%1").arg(j)).toString();
                ConfigComBox[i]->addItem(Data);
            }
        }
        m_sysGeneral->endGroup();
    }
}

void Frm_System::AddListData()  //添加列表数据
{
    ui->tableWidget->setRowCount(m_nConfigNumber);
    ui->tableWidget->setColumnCount(2);
    QStringList header;
    header<<"参数名称"<<"参数值";
    ui->tableWidget->setHorizontalHeaderLabels(header);
    //设置表头信息居中
    ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    //设置列宽
//    ui->tableWidget->setColumnWidth(0,900);			//参数：列号,宽度
//    ui->tableWidget->setColumnWidth(1,900);			//参数：列号,宽度
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableWidget->verticalHeader()->setDefaultSectionSize(51);//可以设置tableWidget所有列的默认行高为15。

//    ui->tableWidget->horizontalHeader()->setDefaultSectionSize(25); //可以设置tableWidget所有行的默认列宽为15。


    //往表格中添加数据
    for (int i = 0; i < m_nConfigNumber; i++)
    {
        m_sysGeneral->beginGroup(QString("config_%1").arg(i));
        QString _name = m_sysGeneral->value("cfg_Name").toString();      // 参数名
        int DataNumber = m_sysGeneral->value("cfg_DataNumber").toInt();
        int _currentNumber = m_sysGeneral->value("cfg_CurrentNumber").toInt();      // 当前参数号
        QString data0 = m_sysGeneral->value("cfg_Data0").toString();
        m_sysGeneral->endGroup();
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
        if(DataNumber < 1)
        {
            emit SendPromptInfo("<系统设置>中参数个数不能小于1");
            return;
        }
        else if(DataNumber > 1)
        {
            ConfigComBox[i]->setCurrentIndex(_currentNumber);
            ui->tableWidget->setCellWidget(i, 1, ConfigComBox[i]);
        }
        else
        {
            ui->tableWidget->setItem(i, 1, new QTableWidgetItem(data0));
        }
        QTableWidgetItem* pItem_1 = ui->tableWidget->item(i, 0);
        pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable) & (~Qt::ItemIsSelectable));   //设置不可编辑

        if(i < 3)
        {
            ConfigComBox[i]->setEnabled(false);
        }
        if(i == 3 || i == 5 || i == 8)
        {
            QTableWidgetItem* pItem_2 = ui->tableWidget->item(i, 1);
            pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        }
    }
}

void Frm_System::ComboBoxChange(int nidex)
{}

void Frm_System::UpDataListData()  //更新列表数据
{
    int nRowCurrent = ui->tableWidget->currentRow();

    QString str_Log = ui->tableWidget->item(nRowCurrent,0)->text();



//    int nColumnCurrent = ui->tableWidget->currentColumn();
    m_sysGeneral->beginGroup(QString("config_%1").arg(nRowCurrent));
    int DataNumber = m_sysGeneral->value("cfg_DataNumber").toInt();
    QString str_Old = m_sysGeneral->value("cfg_Data0").toString();
    int old_NumIndex = m_sysGeneral->value("cfg_CurrentNumber").toInt();
    m_sysGeneral->endGroup();
    if(DataNumber > 1)
    {
        int current_index = ConfigComBox[nRowCurrent]->currentIndex();
        QModelIndex itemIndex = ConfigComBox[nRowCurrent]->view()->model()->index(current_index,0);
        ConfigComBox[nRowCurrent]->view()->selectionModel()->setCurrentIndex(itemIndex,QItemSelectionModel::ToggleCurrent);
        ConfigComBox[nRowCurrent]->setCurrentIndex(current_index);
        ConfigComBox[nRowCurrent]->showPopup();

        if(old_NumIndex != current_index)
        {
            str_Log = str_Log+ QString("从") + ConfigComBox[old_NumIndex]->currentText() + "修改为" +ConfigComBox[nRowCurrent]->currentText();

            MainWindow::m_LogThread->writeLogInfo(Operate_Level,str_Log,MainWindow::m_StrCPL);
        }

        emit SendPromptInfo("修改成功");
    }
    else if(DataNumber == 1)
    {
        QString strCurrent = ui->tableWidget->currentItem()->text();

        if(str_Old != strCurrent)
        {
            str_Log = str_Log+ QString("从") + str_Old + "修改为" +strCurrent;

            MainWindow::m_LogThread->writeLogInfo(Operate_Level,str_Log,MainWindow::m_StrCPL);
        }

        if(nRowCurrent == 18)
        {
            if(strCurrent.toDouble() >= 8000)
            {
                strCurrent = QString::number(8000,'f',MainWindow::m_nCurrentPrecision);
                ui->tableWidget->currentItem()->setText(strCurrent);
                emit SendPromptInfo("刀塔转速最大为8000°/min");
            }
        }

        m_sysGeneral->beginGroup(QString("config_%1").arg(nRowCurrent));
        m_sysGeneral->setValue("cfg_Data0",strCurrent);
        if(nRowCurrent == 6)
        {
//            emit SendMotorNumberChangeSignal();
            MainWindow::m_nSysMotorNumber = m_sysGeneral->value("cfg_Data0").toInt();
        }
        if(nRowCurrent == 7)
        {
            MainWindow::m_nMaxLineCodeNC = m_sysGeneral->value("cfg_Data0").toInt();
        }
        else if(nRowCurrent == 4)
        {
            MainWindow::m_nCurrentPrecision = m_sysGeneral->value("cfg_Data0").toInt();
        }
        else if(nRowCurrent == 9)    //手动模式速度
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2003 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 10)   //手动模式快速速度
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2004 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 11)   //回零模式速度
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2005 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 12)   //手轮模式速度
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2006 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 13)   //主轴最大转速
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2007 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 14)   //卡盘有效
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2008 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 15)   //手动最大速度
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2009 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 16)   //自动最大速度
        {
            double temp = m_sysGeneral->value("cfg_Data0").toDouble();
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2010 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if(nRowCurrent == 17)   //G代码编程方式
        {
            int temp = m_sysGeneral->value("cfg_Data0").toInt();
            MainWindow::m_nGCodeProgramWay = temp;
            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P1433 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        else if (nRowCurrent == 18)
        {
            int temp = m_sysGeneral->value("cfg_Data0").toInt();

            if(MainWindow::PMAC_IsConnect)
            {
                QString send = QString("CLOSE P2011 = %1 ").arg(temp);
                emit SendData(send.toLatin1(),"PMAC_CommSystem");
            }
        }
        m_sysGeneral->endGroup();
        emit SendPromptInfo("修改成功");
    }
    else
    {}
}
