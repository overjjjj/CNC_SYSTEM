#include "frm_offset_coordinates.h"
#include "ui_frm_offset_coordinates.h"

Frm_Offset_Coordinates::Frm_Offset_Coordinates(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Coordinates)
{
    ui->setupUi(this);
    AddControlList();
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_ConfigG54_G59 =new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);
    m_sysGeneral =new QSettings("./system/SysSetting.ini",QSettings::IniFormat);
    m_sysGeneral->setIniCodec("utf-8");
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    tableWidget = ui->tableWdgt_G54_59;
    SetPageBackground();  //设置页面背景
    SetMotorNumber();
}

Frm_Offset_Coordinates::~Frm_Offset_Coordinates()
{
    delete ui;
}

void Frm_Offset_Coordinates::SelectButtonSlot(QString btnName)
{
    if(btnName == "初始化")   // 初始化专用，不存在按钮数组中
    {
        if(MainWindow::m_nSysMotorNumber > 1 && MainWindow::m_nSysMotorNumber < 9)
        {
            m_nCurrentSysMotorNum = MainWindow::m_nSysMotorNumber;
            ReadG54_G59Config(m_nCurrentSysMotorNum);
            SystemInit(0,m_strSendToPMAC);
        }
    }
    else if(btnName == "写入EXT")
    {
        ImportPosCompen(0);
    }
    else if(btnName == "写入G54")
    {
        ImportPosCompen(1);
    }
    else if(btnName == "写入G55")
    {
        ImportPosCompen(2);
    }
    else if(btnName == "写入G56")
    {
        ImportPosCompen(3);
    }
    else if(btnName == "写入G57")
    {
        ImportPosCompen(4);
    }
    else if(btnName == "写入G58")
    {
        ImportPosCompen(5);
    }
    else if(btnName == "写入G59")
    {
        ImportPosCompen(6);
    }
    else if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀偏";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Offset_Coordinates::SystemInit(int nInitStart,QStringList strSendToPMAC)   //参数初始化
{
    if(!MainWindow::PMAC_IsConnect)
    {
        return;
    }
    QString temp = "";
    QString strSendData = "";
    for (int i = nInitStart; i < strSendToPMAC.length(); i++)
    {
        temp.append(strSendToPMAC[i]);
        if(temp.length() > 240)
        {
//            while(MainWindow::m_bPMAC_InCommunication)
//            {
//                QApplication::processEvents();
//            }
//            MainWindow::m_bPMAC_InCommunication = true;
//            MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffsetCoordinates;
            qDebug()<<"strSendData"<<strSendData;
            emit SendData(strSendData.toLatin1(),"PMAC_CommOffsetCoordinates");
            nInitStart = i;
            SystemInit(nInitStart,strSendToPMAC);
            return;
        }
        strSendData.append(strSendToPMAC[i]);
    }
//    while(MainWindow::m_bPMAC_InCommunication)
//    {
//        QApplication::processEvents();
//    }
//    MainWindow::m_bPMAC_InCommunication = true;
//    MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffsetCoordinates;
    emit SendData(strSendData.toLatin1(),"PMAC_CommOffsetCoordinates");
    return;
}

void Frm_Offset_Coordinates::StateRefresh()
{
    CheckRowOrColumnChange();
    MotorPosRefersh();
}

void Frm_Offset_Coordinates::CheckRowOrColumnChange()  // 检查行列号改变
{
    int nRow = tableWidget->currentRow();
    int nColumn = tableWidget->currentColumn();

    if(nRow != m_nLastRowNumber || nColumn != m_nLastColumnNumber)
    {
        m_nLastRowNumber = nRow;
        m_nLastColumnNumber = nColumn;
        emit SendPromptInfo("");
    }
}

void Frm_Offset_Coordinates::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key()==Qt::Key_Tab)
    {
        int Row = ui->tableWdgt_G54_59->currentRow();
        tableWidget->setCurrentCell(Row+1, QItemSelectionModel::Select);
    }
    if(event->key()==Qt::Key_Return)
    {
        int row = ui->tableWdgt_G54_59->currentRow();
        int column = ui->tableWdgt_G54_59->currentColumn();
        QString name_G = tableWidget->item(row,0)->text();
        QString name_Motor = tableWidget->horizontalHeaderItem(column)->text();
        QString send = tableWidget->currentItem()->text();

        QString send_End;

        //EXT
        if(row == 0)
        {
            qDebug() << "this is EXT";

            if(column == 1)
            {

                if(send.contains("X") && hasSingleChar(send,'X'))
                {
                    send = send.remove("X");

                    double offSet_EXT = MainWindow::m_dAbsMotorX - send.toDouble();


                    m_ToolCoordOffLst[row].OffSetX = offSet_EXT;

                    send = QString::number(m_ToolCoordOffLst[row].OffSetX,'f',3);


                    ui->tableWdgt_G54_59->item(row,column)->setText(send);

                }
                else {
                    ui->tableWdgt_G54_59->item(row,column)->setText(QString::number(m_ToolCoordOffLst[row].OffSetX,'f',3));

                    send = QString::number(m_ToolCoordOffLst[row].OffSetX,'f',3);

                    emit SendPromptInfo("输入值非法");
                }

            }
            else if (column == 2) {

                if(send.contains("Z") && hasSingleChar(send,'Z'))
                {
                    send = send.remove("Z");

                    double offSet_EXT = MainWindow::m_dAbsMotorZ - send.toDouble();

                    m_ToolCoordOffLst[row].OffSetZ +=  offSet_EXT;

                    send = QString::number(m_ToolCoordOffLst[row].OffSetZ,'f',3);

                    ui->tableWdgt_G54_59->item(row,column)->setText(send);

                }
                else {
                    ui->tableWdgt_G54_59->item(row,column)->setText(QString::number(m_ToolCoordOffLst[row].OffSetZ,'f',3));

                    send = QString::number(m_ToolCoordOffLst[row].OffSetZ,'f',3);

                    emit SendPromptInfo("输入值非法");
                }
            }
        }

        QString strDownloadData = "";  //
        //qDebug() << "send_End" << send_End;
        GetDownloadData(&strDownloadData,name_G,name_Motor,send);
        if(MainWindow::PMAC_IsConnect)
        {
//            while(MainWindow::m_bPMAC_InCommunication)
//            {
//                QApplication::processEvents();
//            }
//            MainWindow::m_bPMAC_InCommunication = true;
//            MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffsetCoordinates;

            m_ConfigG54_G59->beginGroup("G54-G59");
            m_ConfigG54_G59->setValue(name_G + "_" + name_Motor,send);
            m_ConfigG54_G59->endGroup();
            emit SendData(strDownloadData.toLatin1(),"PMAC_CommOffsetCoordinates");
        }
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Offset_Coordinates::GetDownloadData(QString* strSend,QString name_G,QString name_Motor,QString currentData)//获取发送数据
{
    QStringList temp_1;
    QStringList temp_2;
    temp_1 << "EXT" << "G54" << "G55" << "G56" << "G57" << "G58" << "G59";
    temp_2 << "X" << "Y" << "Z" << "A" << "B" << "C" << "U" << "V" << "W";

    for (int j = 0; j < temp_1.length(); j++)
    {
        if(name_G == temp_1[j])
        {
            for (int K = 0; K < temp_2.length(); K++)
            {
                if(name_Motor == temp_2[K])
                {
                    //X需要/2.0
                    if(K == 0)
                    {
                        currentData = QString::number(currentData.toDouble()/2.0,'f',3);
                    }

                    *strSend = QString("P11%01%02 = %3").arg(j).arg(K).arg(currentData);
                }
            }
        }
    }
}

void Frm_Offset_Coordinates::TimeStart()
{
    if(MainWindow::m_nSysMotorNumber > 1 && MainWindow::m_nSysMotorNumber < 9 && m_nCurrentSysMotorNum != MainWindow::m_nSysMotorNumber)
    {
        tableWidget->clear();
        m_nCurrentSysMotorNum = MainWindow::m_nSysMotorNumber;
        ReadG54_G59Config(m_nCurrentSysMotorNum);
    }
    timer->start(200);
    qDebug()<<"Offest_coord触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset_Coordinates::TimeStop()
{
    timer->stop();
//    m_bTableFocus = true;
    qDebug()<<"Offest_coord触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Offset_Coordinates::AddControlList()
{
    lab_MediumFontList  << ui->lab_abs_Name_X << ui->lab_abs_Data_X << ui->lab_abs_Name_Y << ui->lab_abs_Data_Y << ui->lab_abs_Name_Z << ui->lab_abs_Data_Z
                        << ui->lab_mac_Name_X << ui->lab_mac_Data_X << ui->lab_mac_Name_Y << ui->lab_mac_Data_Y << ui->lab_mac_Name_Z << ui->lab_mac_Data_Z
                        << ui->lab_rel_Name_X << ui->lab_rel_Data_X << ui->lab_rel_Name_Y << ui->lab_rel_Data_Y << ui->lab_rel_Name_Z << ui->lab_rel_Data_Z;

    lab_MinorFontList  << ui->lab_abs_Name_A << ui->lab_abs_Data_A << ui->lab_abs_Name_B << ui->lab_abs_Data_B << ui->lab_abs_Name_C << ui->lab_abs_Data_C
                       << ui->lab_abs_Name_U << ui->lab_abs_Data_U << ui->lab_abs_Name_V << ui->lab_abs_Data_V << ui->lab_abs_Name_W << ui->lab_abs_Data_W
                       << ui->lab_mac_Name_A << ui->lab_mac_Data_A << ui->lab_mac_Name_B << ui->lab_mac_Data_B << ui->lab_mac_Name_C << ui->lab_mac_Data_C
                       << ui->lab_mac_Name_U << ui->lab_mac_Data_U << ui->lab_mac_Name_V << ui->lab_mac_Data_V << ui->lab_mac_Name_W << ui->lab_mac_Data_W
                       << ui->lab_rel_Name_A << ui->lab_rel_Data_A << ui->lab_rel_Name_B << ui->lab_rel_Data_B<< ui->lab_rel_Name_C << ui->lab_rel_Data_C
                       << ui->lab_rel_Name_U << ui->lab_rel_Data_U << ui->lab_rel_Name_V << ui->lab_rel_Data_V<< ui->lab_rel_Name_W << ui->lab_rel_Data_W;

    line_SpliteList << ui->split_line_1 << ui->split_line_2 << ui->split_line_3;

    lab_TitleList   << ui->lab_abs << ui->lab_rel << ui->lab_mac;

    widget_SubPageList << ui->widget_1 << ui->widget_2 << ui->widget_3 << ui->widget_4;
}

void Frm_Offset_Coordinates::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMinor = m_sysParameter->value("fontMinor").toInt();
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

    QString minorFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                    .arg(fontLargeColor).arg(fontName).arg(fontMinor);

    this->setStyleSheet(subPageStyle);
    for (int i = 0; i < widget_SubPageList.size(); i ++)
        widget_SubPageList.at(i)->setStyleSheet(subPageStyle);

    for (int i = 0; i < lab_TitleList.size(); i ++)
        lab_TitleList.at(i)->setStyleSheet(titleBarStyle);

    for (int i = 0; i < lab_MediumFontList.size(); i ++)
    {
        lab_MediumFontList.at(i)->setStyleSheet(mediumFontStyle);
        lab_MediumFontList.at(i)->setAlignment(Qt::AlignCenter);
    }

    for (int i = 0; i < lab_MinorFontList.size(); i ++)
    {
        lab_MinorFontList.at(i)->setStyleSheet(minorFontStyle);
        lab_MinorFontList.at(i)->setAlignment(Qt::AlignCenter);
    }

    for (int i = 0; i < line_SpliteList.size(); i ++)
        line_SpliteList.at(i)->setStyleSheet(spliteStyle);

    ui->tab_G54_59->setStyleSheet(mediumFontStyle);
    ui->tabWidget->setStyleSheet(mediumFontStyle);

    tableWidget->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    tableWidget->setStyleSheet(QString("QTableCornerButton::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(mediumFontStyle);
    tableWidget->verticalHeader()->setHidden(true);
    ui->tabWidget->setDocumentMode(true);
//    ui->tableWdgt_G54_59->setStyleSheet("background:transparent;border-width:0;border-style:outset");  //去除控件白边框
}

void Frm_Offset_Coordinates::ReadG54_G59Config(int nLevel)
{
    m_strSendToPMAC.clear();
    tableWidget->setRowCount(7);
    m_ToolCoordOffLst.clear();
    m_ConfigG54_G59->beginGroup("G54-G59");
    for(int i = 0; i < 7; i++)
    {
        m_strG54_G59Name[i] = m_ConfigG54_G59->value(QString("name_%1").arg(i)).toString();
    }
    m_ConfigG54_G59->endGroup();

    tableWidget->setColumnCount(nLevel+2);
    QStringList header;

    if(nLevel == 2)
    {
        header<<"名称"<<"X"<<"Z"<<"C";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for (int i = 0; i < 7; i++)
        {
            //设置QComboBox的item
            m_ConfigG54_G59->beginGroup("G54-G59");
            QString _name = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_name").toString();
            QString _X    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_X").toString();
            QString _Z    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Z").toString();
            QString _C    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_C").toString();

            m_ConfigG54_G59->endGroup();

            tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_X));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_Z));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_C));

            QTableWidgetItem* pItem_1 = tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑

            QString temp_1 = QString("P11%010=%2").arg(i).arg(_X);
            QString temp_2 = QString("P11%012=%2").arg(i).arg(_Z);
            QString temp_3 = QString("P11%015=%2").arg(i).arg(_C);
            m_strSendToPMAC.append(temp_1);
            m_strSendToPMAC.append(temp_2);
            m_strSendToPMAC.append(temp_3);
        }
    }
    else if(nLevel == 3)
    {
        header<<"名称"<<"X"<<"Z"<<"A"<<"C";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for (int i = 0; i < 7; i++)
        {
            //设置QComboBox的item
            m_ConfigG54_G59->beginGroup("G54-G59");
            QString _name = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_name").toString();
            QString _X    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_X").toString();
            QString _Z    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Z").toString();
            QString _A    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_A").toString();
            QString _C    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_C").toString();
            m_ConfigG54_G59->endGroup();

            PL_ToolCoordOffSet m_ToolCOffset;
            memset(&m_ToolCOffset,0,sizeof(PL_ToolCoordOffSet));

            m_ToolCOffset.OffSetX   = _X.toDouble();
            m_ToolCOffset.OffSetZ   = _Z.toDouble();
            m_ToolCOffset.OffSetA   = _A.toDouble();
            m_ToolCOffset.OffSetC   = _C.toDouble();

            m_ToolCoordOffLst.append(m_ToolCOffset);

            tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_X));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_Z));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_A));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_C));

            QTableWidgetItem* pItem_1 = tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑


            QString temp_1 = QString("P11%010=%2").arg(i).arg(_X);
            QString temp_2 = QString("P11%012=%2").arg(i).arg(_Z);
            QString temp_3 = QString("P11%013=%2").arg(i).arg(_A);
            QString temp_4 = QString("P11%015=%2").arg(i).arg(_C);


            m_strSendToPMAC.append(temp_1);
            m_strSendToPMAC.append(temp_2);
            m_strSendToPMAC.append(temp_3);
            m_strSendToPMAC.append(temp_4);
        }
    }
    else if(nLevel == 4)
    {
        header<<"名称"<<"X"<<"Y"<<"Z"<<"A"<<"C";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for (int i = 0; i < 7; i++)
        {
            //设置QComboBox的item
            m_ConfigG54_G59->beginGroup("G54-G59");
            QString _name = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_name").toString();
            QString _X    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_X").toString();
            QString _Y    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Y").toString();
            QString _Z    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Z").toString();
            QString _A    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_A").toString();
            QString _C    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_C").toString();
            m_ConfigG54_G59->endGroup();

            tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_X));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_Y));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_Z));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_A));
            tableWidget->setItem(i, 5, new QTableWidgetItem(_C));

            QTableWidgetItem* pItem_1 = tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑

            QString temp_1 = QString("P11%010=%2").arg(i).arg(_X);
            QString temp_2 = QString("P11%011=%2").arg(i).arg(_Y);
            QString temp_3 = QString("P11%012=%2").arg(i).arg(_Z);
            QString temp_4 = QString("P11%013=%2").arg(i).arg(_A);
            QString temp_5 = QString("P11%015=%2").arg(i).arg(_C);
            m_strSendToPMAC.append(temp_1);
            m_strSendToPMAC.append(temp_2);
            m_strSendToPMAC.append(temp_3);
            m_strSendToPMAC.append(temp_4);
            m_strSendToPMAC.append(temp_5);
        }
    }
    else if(nLevel == 5)
    {
        header<<"名称"<<"X"<<"Y"<<"Z"<<"A"<<"B"<<"C";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for (int i = 0; i < 7; i++)
        {
            //设置QComboBox的item
            m_ConfigG54_G59->beginGroup("G54-G59");
            QString _name = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_name").toString();
            QString _X    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_X").toString();
            QString _Y    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Y").toString();
            QString _Z    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Z").toString();
            QString _A    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_A").toString();
            QString _B    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_B").toString();
            QString _C    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_C").toString();
            m_ConfigG54_G59->endGroup();

            tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_X));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_Y));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_Z));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_A));
            tableWidget->setItem(i, 5, new QTableWidgetItem(_B));
            tableWidget->setItem(i, 6, new QTableWidgetItem(_C));

            QTableWidgetItem* pItem_1 = tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑

            QString temp_1 = QString("P11%010=%2").arg(i).arg(_X);
            QString temp_2 = QString("P11%011=%2").arg(i).arg(_Y);
            QString temp_3 = QString("P11%012=%2").arg(i).arg(_Z);
            QString temp_4 = QString("P11%013=%2").arg(i).arg(_A);
            QString temp_5 = QString("P11%014=%2").arg(i).arg(_B);
            QString temp_6 = QString("P11%015=%2").arg(i).arg(_C);
            m_strSendToPMAC.append(temp_1);
            m_strSendToPMAC.append(temp_2);
            m_strSendToPMAC.append(temp_3);
            m_strSendToPMAC.append(temp_4);
            m_strSendToPMAC.append(temp_5);
            m_strSendToPMAC.append(temp_6);
        }
    }
    else if(nLevel == 6)
    {
        header<<"名称"<<"X"<<"Y"<<"Z"<<"A"<<"B"<<"C"<<"U";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for (int i = 0; i < 7; i++)
        {
            //设置QComboBox的item
            m_ConfigG54_G59->beginGroup("G54-G59");
            QString _name = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_name").toString();
            QString _X    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_X").toString();
            QString _Y    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Y").toString();
            QString _Z    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Z").toString();
            QString _A    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_A").toString();
            QString _B    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_B").toString();
            QString _C    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_C").toString();
            QString _U    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_U").toString();
            m_ConfigG54_G59->endGroup();

            tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_X));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_Y));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_Z));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_A));
            tableWidget->setItem(i, 5, new QTableWidgetItem(_B));
            tableWidget->setItem(i, 6, new QTableWidgetItem(_C));
            tableWidget->setItem(i, 7, new QTableWidgetItem(_U));

            QTableWidgetItem* pItem_1 = tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑

            QString temp_1 = QString("P11%010=%2").arg(i).arg(_X);
            QString temp_2 = QString("P11%011=%2").arg(i).arg(_Y);
            QString temp_3 = QString("P11%012=%2").arg(i).arg(_Z);
            QString temp_4 = QString("P11%013=%2").arg(i).arg(_A);
            QString temp_5 = QString("P11%014=%2").arg(i).arg(_B);
            QString temp_6 = QString("P11%015=%2").arg(i).arg(_C);
            QString temp_7 = QString("P11%016=%2").arg(i).arg(_U);
            m_strSendToPMAC.append(temp_1);
            m_strSendToPMAC.append(temp_2);
            m_strSendToPMAC.append(temp_3);
            m_strSendToPMAC.append(temp_4);
            m_strSendToPMAC.append(temp_5);
            m_strSendToPMAC.append(temp_6);
            m_strSendToPMAC.append(temp_7);
        }
    }
    else if(nLevel == 7)
    {
        header<<"名称"<<"X"<<"Y"<<"Z"<<"A"<<"B"<<"C"<<"U"<<"V";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for (int i = 0; i < 7; i++)
        {
            //设置QComboBox的item
            m_ConfigG54_G59->beginGroup("G54-G59");
            QString _name = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_name").toString();
            QString _X    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_X").toString();
            QString _Y    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Y").toString();
            QString _Z    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Z").toString();
            QString _A    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_A").toString();
            QString _B    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_B").toString();
            QString _C    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_C").toString();
            QString _U    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_U").toString();
            QString _V    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_V").toString();
            m_ConfigG54_G59->endGroup();

            tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_X));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_Y));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_Z));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_A));
            tableWidget->setItem(i, 5, new QTableWidgetItem(_B));
            tableWidget->setItem(i, 6, new QTableWidgetItem(_C));
            tableWidget->setItem(i, 7, new QTableWidgetItem(_U));
            tableWidget->setItem(i, 8, new QTableWidgetItem(_V));

            QTableWidgetItem* pItem_1 = tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑

            QString temp_1 = QString("P11%010=%2").arg(i).arg(_X);
            QString temp_2 = QString("P11%011=%2").arg(i).arg(_Y);
            QString temp_3 = QString("P11%012=%2").arg(i).arg(_Z);
            QString temp_4 = QString("P11%013=%2").arg(i).arg(_A);
            QString temp_5 = QString("P11%014=%2").arg(i).arg(_B);
            QString temp_6 = QString("P11%015=%2").arg(i).arg(_C);
            QString temp_7 = QString("P11%016=%2").arg(i).arg(_U);
            QString temp_8 = QString("P11%017=%2").arg(i).arg(_V);
            m_strSendToPMAC.append(temp_1);
            m_strSendToPMAC.append(temp_2);
            m_strSendToPMAC.append(temp_3);
            m_strSendToPMAC.append(temp_4);
            m_strSendToPMAC.append(temp_5);
            m_strSendToPMAC.append(temp_6);
            m_strSendToPMAC.append(temp_7);
            m_strSendToPMAC.append(temp_8);
        }
    }
    else if(nLevel == 8)
    {
        header<<"名称"<<"X"<<"Y"<<"Z"<<"A"<<"B"<<"C"<<"U"<<"V"<<"W";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for (int i = 0; i < 7; i++)
        {
            //设置QComboBox的item
            m_ConfigG54_G59->beginGroup("G54-G59");
            QString _name = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_name").toString();
            QString _X    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_X").toString();
            QString _Y    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Y").toString();
            QString _Z    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_Z").toString();
            QString _A    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_A").toString();
            QString _B    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_B").toString();
            QString _C    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_C").toString();
            QString _U    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_U").toString();
            QString _V    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_V").toString();
            QString _W    = m_ConfigG54_G59->value(m_strG54_G59Name[i] + "_W").toString();
            m_ConfigG54_G59->endGroup();

            tableWidget->setItem(i, 0, new QTableWidgetItem(_name));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_X));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_Y));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_Z));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_A));
            tableWidget->setItem(i, 5, new QTableWidgetItem(_B));
            tableWidget->setItem(i, 6, new QTableWidgetItem(_C));
            tableWidget->setItem(i, 7, new QTableWidgetItem(_U));
            tableWidget->setItem(i, 8, new QTableWidgetItem(_V));
            tableWidget->setItem(i, 9, new QTableWidgetItem(_W));

            QTableWidgetItem* pItem_1 = tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑

            QString temp_1 = QString("P11%010=%2").arg(i).arg(_X);
            QString temp_2 = QString("P11%011=%2").arg(i).arg(_Y);
            QString temp_3 = QString("P11%012=%2").arg(i).arg(_Z);
            QString temp_4 = QString("P11%013=%2").arg(i).arg(_A);
            QString temp_5 = QString("P11%014=%2").arg(i).arg(_B);
            QString temp_6 = QString("P11%015=%2").arg(i).arg(_C);
            QString temp_7 = QString("P11%016=%2").arg(i).arg(_U);
            QString temp_8 = QString("P11%017=%2").arg(i).arg(_V);
            QString temp_9 = QString("P11%018=%2").arg(i).arg(_W);
            m_strSendToPMAC.append(temp_1);
            m_strSendToPMAC.append(temp_2);
            m_strSendToPMAC.append(temp_3);
            m_strSendToPMAC.append(temp_4);
            m_strSendToPMAC.append(temp_5);
            m_strSendToPMAC.append(temp_6);
            m_strSendToPMAC.append(temp_7);
            m_strSendToPMAC.append(temp_8);
            m_strSendToPMAC.append(temp_9);
        }
    }
}

void Frm_Offset_Coordinates::SetMotorNumber()  //设置轴数
{
    if(m_nMotorNumber < 1)
    {
        emit SendPromptInfo("轴数不能小于1");
        return;
    }
    m_sysGeneral->beginGroup("config_6");
    m_nMotorNumber = m_sysGeneral->value("cfg_Data0").toInt();
    m_sysGeneral->endGroup();

    for (int i = 0; i < lab_MediumFontList.size(); i ++)
    {
        lab_MediumFontList.at(i)->setVisible(true);
    }

    for (int i = 0; i < lab_MinorFontList.size(); i ++)
    {
        lab_MinorFontList.at(i)->setVisible(true);
    }

    if(m_nMotorNumber < 8)
    {
        ui->lab_abs_Name_W->setVisible(false);
        ui->lab_abs_Data_W->setVisible(false);
        ui->lab_mac_Name_W->setVisible(false);
        ui->lab_mac_Data_W->setVisible(false);
        ui->lab_rel_Name_W->setVisible(false);
        ui->lab_rel_Data_W->setVisible(false);
        if(m_nMotorNumber < 7)
        {
            ui->lab_abs_Name_V->setVisible(false);
            ui->lab_abs_Data_V->setVisible(false);
            ui->lab_mac_Name_V->setVisible(false);
            ui->lab_mac_Data_V->setVisible(false);
            ui->lab_rel_Name_V->setVisible(false);
            ui->lab_rel_Data_V->setVisible(false);
            if(m_nMotorNumber < 6)
            {
                ui->lab_abs_Name_U->setVisible(false);
                ui->lab_abs_Data_U->setVisible(false);
                ui->lab_mac_Name_U->setVisible(false);
                ui->lab_mac_Data_U->setVisible(false);
                ui->lab_rel_Name_U->setVisible(false);
                ui->lab_rel_Data_U->setVisible(false);
                if(m_nMotorNumber < 5)
                {
                    ui->lab_abs_Name_B->setVisible(false);
                    ui->lab_abs_Data_B->setVisible(false);
                    ui->lab_mac_Name_B->setVisible(false);
                    ui->lab_mac_Data_B->setVisible(false);
                    ui->lab_rel_Name_B->setVisible(false);
                    ui->lab_rel_Data_B->setVisible(false);
                    if(m_nMotorNumber < 4)
                    {
                        ui->lab_abs_Name_Y->setVisible(false);
                        ui->lab_abs_Data_Y->setVisible(false);
                        ui->lab_mac_Name_Y->setVisible(false);
                        ui->lab_mac_Data_Y->setVisible(false);
                        ui->lab_rel_Name_Y->setVisible(false);
                        ui->lab_rel_Data_Y->setVisible(false);
                        if(m_nMotorNumber < 3)
                        {
                            ui->lab_abs_Name_A->setVisible(false);
                            ui->lab_abs_Data_A->setVisible(false);
                            ui->lab_mac_Name_A->setVisible(false);
                            ui->lab_mac_Data_A->setVisible(false);
                            ui->lab_rel_Name_A->setVisible(false);
                            ui->lab_rel_Data_A->setVisible(false);
                        }
                    }
                }
            }
        }
    }
}

void Frm_Offset_Coordinates::MotorPosRefersh() //电机位置刷新
{
    if(m_nMotorNumber < 1)
    {
        emit SendPromptInfo("轴数不能小于1");
        return;
    }
    if(m_nMotorNumber > 1)
    {
        ui->lab_abs_Data_X->setText(QString::number(MainWindow::m_dAbsMotorX,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_abs_Data_X->setAlignment(Qt::AlignCenter);
        ui->lab_abs_Data_Z->setText(QString::number(MainWindow::m_dAbsMotorZ,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_abs_Data_Z->setAlignment(Qt::AlignCenter);
        ui->lab_abs_Data_C->setText(QString::number(MainWindow::m_dAbsMotorC,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_abs_Data_C->setAlignment(Qt::AlignCenter);

        ui->lab_mac_Data_X->setText(QString::number(MainWindow::m_dMacMotorX,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_mac_Data_X->setAlignment(Qt::AlignCenter);
        ui->lab_mac_Data_Z->setText(QString::number(MainWindow::m_dMacMotorZ,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_mac_Data_Z->setAlignment(Qt::AlignCenter);
        ui->lab_mac_Data_C->setText(QString::number(MainWindow::m_dMacMotorC,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_mac_Data_C->setAlignment(Qt::AlignCenter);

        ui->lab_rel_Data_X->setText(QString::number(MainWindow::m_dRelMotorX,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_rel_Data_X->setAlignment(Qt::AlignCenter);
        ui->lab_rel_Data_Z->setText(QString::number(MainWindow::m_dRelMotorZ,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_rel_Data_Z->setAlignment(Qt::AlignCenter);
        ui->lab_rel_Data_C->setText(QString::number(MainWindow::m_dRelMotorC,'f',MainWindow::m_nCurrentPrecision));
        ui->lab_rel_Data_C->setAlignment(Qt::AlignCenter);

        if(m_nMotorNumber > 2)
        {
            ui->lab_abs_Data_A->setText(QString::number(MainWindow::m_dAbsMotorA,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_abs_Data_A->setAlignment(Qt::AlignCenter);

            ui->lab_mac_Data_A->setText(QString::number(MainWindow::m_dMacMotorA,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_mac_Data_A->setAlignment(Qt::AlignCenter);

            ui->lab_rel_Data_A->setText(QString::number(MainWindow::m_dRelMotorA,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_rel_Data_A->setAlignment(Qt::AlignCenter);
            if(m_nMotorNumber > 3)
            {
                ui->lab_abs_Data_Y->setText(QString::number(MainWindow::m_dAbsMotorY,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_abs_Data_Y->setAlignment(Qt::AlignCenter);

                ui->lab_mac_Data_Y->setText(QString::number(MainWindow::m_dMacMotorY,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_mac_Data_Y->setAlignment(Qt::AlignCenter);

                ui->lab_rel_Data_Y->setText(QString::number(MainWindow::m_dRelMotorY,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_rel_Data_Y->setAlignment(Qt::AlignCenter);
                if(m_nMotorNumber > 4)
                {
                    ui->lab_abs_Data_B->setText(QString::number(MainWindow::m_dAbsMotorB,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_abs_Data_B->setAlignment(Qt::AlignCenter);

                    ui->lab_mac_Data_B->setText(QString::number(MainWindow::m_dMacMotorB,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_mac_Data_B->setAlignment(Qt::AlignCenter);

                    ui->lab_rel_Data_B->setText(QString::number(MainWindow::m_dRelMotorB,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_rel_Data_B->setAlignment(Qt::AlignCenter);
                    if(m_nMotorNumber > 5)
                    {
                        ui->lab_abs_Data_U->setText(QString::number(MainWindow::m_dAbsMotorU,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_abs_Data_U->setAlignment(Qt::AlignCenter);

                        ui->lab_mac_Data_U->setText(QString::number(MainWindow::m_dMacMotorU,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_mac_Data_U->setAlignment(Qt::AlignCenter);

                        ui->lab_rel_Data_U->setText(QString::number(MainWindow::m_dRelMotorU,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_rel_Data_U->setAlignment(Qt::AlignCenter);
                        if(m_nMotorNumber > 6)
                        {
                            ui->lab_abs_Data_V->setText(QString::number(MainWindow::m_dAbsMotorV,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_abs_Data_V->setAlignment(Qt::AlignCenter);

                            ui->lab_mac_Data_V->setText(QString::number(MainWindow::m_dMacMotorV,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_mac_Data_V->setAlignment(Qt::AlignCenter);

                            ui->lab_rel_Data_V->setText(QString::number(MainWindow::m_dRelMotorV,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_rel_Data_V->setAlignment(Qt::AlignCenter);
                            if(m_nMotorNumber > 7)
                            {
                                ui->lab_abs_Data_W->setText(QString::number(MainWindow::m_dAbsMotorW,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_abs_Data_W->setAlignment(Qt::AlignCenter);

                                ui->lab_mac_Data_W->setText(QString::number(MainWindow::m_dMacMotorW,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_mac_Data_W->setAlignment(Qt::AlignCenter);

                                ui->lab_rel_Data_W->setText(QString::number(MainWindow::m_dRelMotorW,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_rel_Data_W->setAlignment(Qt::AlignCenter);
                            }
                        }
                    }
                }
            }
        }
    }
}

void Frm_Offset_Coordinates::ImportPosCompen(int nPosition)  //导入位置补偿
{

    //EXT不需要导入
    if(nPosition == 0)
        return;

    QString strSendData = "";
    QStringList temp;
    temp << "EXT" << "G54" << "G55" << "G56" << "G57" << "G58" << "G59";

    qDebug()<<"nPosition "<<nPosition;
    if(m_nMotorNumber > 1)
    {
        m_ConfigG54_G59->beginGroup("G54-G59");

        QString strMotor_X = ui->lab_mac_Data_X->text();
        double m_dMotor_X;
        if(MainWindow::m_nGCodeProgramWay == 0)
        {
            m_dMotor_X = strMotor_X.toDouble()/2.0;
        }
        else
        {
            m_dMotor_X = strMotor_X.toDouble();
        }
        tableWidget->setItem(nPosition, 1, new QTableWidgetItem(QString("%1").arg(strMotor_X)));
        strSendData.append(QString("p11%010=%2 ").arg(nPosition).arg(m_dMotor_X));
        m_ConfigG54_G59->setValue(temp[nPosition] + "_X",strMotor_X);

        QString strMotor_Z = ui->lab_mac_Data_Z->text();
        double m_dMotor_Z;
        m_dMotor_Z = strMotor_Z.toDouble();
        tableWidget->setItem(nPosition, 2, new QTableWidgetItem(QString("%1").arg(m_dMotor_Z)));
        strSendData.append(QString("p11%012=%2 ").arg(nPosition).arg(m_dMotor_Z));
        m_ConfigG54_G59->setValue(temp[nPosition] + "_Z",m_dMotor_Z);

        QString strMotor_C = ui->lab_mac_Data_C->text();
        double m_dMotor_C;
        m_dMotor_C = strMotor_C.toDouble();
        tableWidget->setItem(nPosition, 3, new QTableWidgetItem(QString("%1").arg(m_dMotor_C)));
        strSendData.append(QString("p11%015=%2  ").arg(nPosition).arg(m_dMotor_C));
        m_ConfigG54_G59->setValue(temp[nPosition] + "_C",m_dMotor_C);

        if(m_nMotorNumber > 2)
        {
            QString strMotor_A = ui->lab_mac_Data_A->text();
            double m_dMotor_A;
            m_dMotor_A = strMotor_A.toDouble();
            tableWidget->setItem(nPosition, 3, new QTableWidgetItem(QString("%1").arg(m_dMotor_A)));   //表格显示重新排序  X Z A C
            tableWidget->setItem(nPosition, 4, new QTableWidgetItem(QString("%1").arg(m_dMotor_C)));   //表格显示重新排序

            strSendData.append(QString("p11%013=%2 ").arg(nPosition).arg(m_dMotor_A));
            m_ConfigG54_G59->setValue(temp[nPosition] + "_A",m_dMotor_A);

            if(m_nMotorNumber > 3)
            {
                QString strMotor_Y = ui->lab_mac_Data_Y->text();
                double m_dMotor_Y;       
                m_dMotor_Y = strMotor_Y.toDouble();
                tableWidget->setItem(nPosition, 2, new QTableWidgetItem(QString("%1").arg(m_dMotor_Y)));   //表格显示重新排序  X Y Z A C
                tableWidget->setItem(nPosition, 3, new QTableWidgetItem(QString("%1").arg(m_dMotor_Z)));   //表格显示重新排序
                tableWidget->setItem(nPosition, 4, new QTableWidgetItem(QString("%1").arg(m_dMotor_A)));   //表格显示重新排序
                tableWidget->setItem(nPosition, 5, new QTableWidgetItem(QString("%1").arg(m_dMotor_C)));   //表格显示重新排序

                strSendData.append(QString("p11%011=%2 ").arg(nPosition).arg(m_dMotor_Y));
                m_ConfigG54_G59->setValue(temp[nPosition] + "_Y",m_dMotor_Y);

                if(m_nMotorNumber > 4)
                {
//                    QString strMotor_B = ui->lab_mac_Data_B->text();
//                    double m_dMotor_B;
//                    m_dMotor_B = strMotor_B.toDouble();
//                    tableWidget->setItem(nPosition, 2, new QTableWidgetItem(QString("%1").arg(m_dMotor_Y)));   //表格显示重新排序  X Y Z A B C
//                    tableWidget->setItem(nPosition, 3, new QTableWidgetItem(QString("%1").arg(m_dMotor_Z)));   //表格显示重新排序
//                    tableWidget->setItem(nPosition, 4, new QTableWidgetItem(QString("%1").arg(m_dMotor_A)));   //表格显示重新排序
//                    tableWidget->setItem(nPosition, 5, new QTableWidgetItem(QString("%1").arg(m_dMotor_B)));   //表格显示重新排序
//                    tableWidget->setItem(nPosition, 6, new QTableWidgetItem(QString("%1").arg(m_dMotor_C)));   //表格显示重新排序
//                    strSendData.append(QString("p11%014=%2 ").arg(nPosition).arg(m_dMotor_B));
//                    m_ConfigG54_G59->setValue(temp[nPosition] + "_B",m_dMotor_B);

                    if(m_nMotorNumber > 5)
                    {
                        QString strMotor_U = ui->lab_mac_Data_U->text();
                        double m_dMotor_U;
                        m_dMotor_U = strMotor_U.toDouble();
                        tableWidget->setItem(nPosition, 7, new QTableWidgetItem(QString("%1").arg(m_dMotor_U)));
                        strSendData.append(QString("p11%016=%2 ").arg(nPosition).arg(m_dMotor_U));
                        m_ConfigG54_G59->setValue(temp[nPosition] + "_U",m_dMotor_U);

                        if(m_nMotorNumber > 6)
                        {
                            QString strMotor_V = ui->lab_mac_Data_V->text();
                            double m_dMotor_V;
                            m_dMotor_V = strMotor_V.toDouble();
                            tableWidget->setItem(nPosition, 8, new QTableWidgetItem(QString("%1").arg(m_dMotor_V)));
                            strSendData.append(QString("p11%017=%2 ").arg(nPosition).arg(m_dMotor_V));
                            m_ConfigG54_G59->setValue(temp[nPosition] + "_V",m_dMotor_V);

                            if(m_nMotorNumber > 7)
                            {
                                QString strMotor_W = ui->lab_mac_Data_W->text();
                                double m_dMotor_W;
                                m_dMotor_W = strMotor_W.toDouble();
                                tableWidget->setItem(nPosition, 9, new QTableWidgetItem(QString("%1").arg(m_dMotor_W)));
                                strSendData.append(QString("p11%018=%2 ").arg(nPosition).arg(m_dMotor_W));
                                m_ConfigG54_G59->setValue(temp[nPosition] + "_W",m_dMotor_W);
                            }
                        }
                    }
                }
            }
        }
        m_ConfigG54_G59->endGroup();
    }

//    while(MainWindow::m_bPMAC_InCommunication)
//    {
//        QApplication::processEvents();
//    }
//    MainWindow::m_bPMAC_InCommunication = true;
//    MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffsetCoordinates;
    emit SendData(strSendData.toLatin1(),"PMAC_CommOffsetCoordinates");

    qDebug()<<"strSendData"<<strSendData;
}
