#include "frm_offset.h"
#include "ui_frm_offset.h"
#include "frm_offset_magazine_list.h"

Frm_Offset::Frm_Offset(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset)
{
    ui->setupUi(this);
    AddControlList();
    magazine = new Magazine[16];
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_CutToolConfig =new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);
    m_CutToolConfig->setIniCodec("utf-8");
    m_sysGeneral =new QSettings("./system/SysSetting.ini",QSettings::IniFormat);
    m_sysGeneral->setIniCodec("utf-8");
    tableWidget = ui->tableWidget;
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    SetPageBackground();  //设置页面背景
    ReadCutterheadConfig();  //读取刀盘配置
    SetMotorNumber();
    ToolMgzPopUp = new Frm_Tool_Magazine_Pop_Up;
    connect(this,&Frm_Offset::SendRowToMgzPopup,ToolMgzPopUp,&Frm_Tool_Magazine_Pop_Up::RecvOffsetRow);
    connect(ToolMgzPopUp,&Frm_Tool_Magazine_Pop_Up::SendToolMgzPopUpData,this,&Frm_Offset::RecvToolMgzPopUpData);

    BladeEdgePopUp = new Frm_Tool_Blade_Edge_Pop_Up;
    connect(this,&Frm_Offset::SendRowToBladeEdgePopup,BladeEdgePopUp,&Frm_Tool_Blade_Edge_Pop_Up::RecvOffsetRow);
    connect(BladeEdgePopUp,&Frm_Tool_Blade_Edge_Pop_Up::SendBladeEdgePopUpData,this,&Frm_Offset::RecvBladeEdgePopUpData);
    connect(BladeEdgePopUp,&Frm_Tool_Blade_Edge_Pop_Up::SendPromptInfo,this,&Frm_Offset::RecvPromptInfo);

    ui->tableWidget->installEventFilter(this);
}

Frm_Offset::~Frm_Offset()
{
    delete ui;
}
void Frm_Offset::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");
    if(btnName == "初始化")
    {
        m_ToolOffSetLst.clear();
        SetCutterheadTableWidget(MainWindow::m_nSysMotorNumber);
        if(MainWindow::PMAC_IsConnect)
        {
            QString strSendData = "";
            if(MainWindow::m_nSysMotorNumber > 3)
            {
                for(int i = 0; i < m_nTableRow; i++)
                {
                    m_CutToolConfig->beginGroup(QString("cutterhead_%1").arg(i));
                    QString _comBoxName   = m_CutToolConfig->value("name").toString();
                    QString _blade_edge   = m_CutToolConfig->value("blade_edge").toString();
                    QString _shapeX       = m_CutToolConfig->value("shapeX").toString();
                    QString _wearX        = m_CutToolConfig->value("wearX").toString();
                    QString _shapeY       = m_CutToolConfig->value("shapeY").toString();
                    QString _wearY        = m_CutToolConfig->value("wearY").toString();
                    QString _shapeZ       = m_CutToolConfig->value("shapeZ").toString();
                    QString _wearZ        = m_CutToolConfig->value("wearZ").toString();
                    QString _R            = m_CutToolConfig->value("R").toString();
                    m_CutToolConfig->endGroup();

                    double _wearVarX = _wearX.toDouble();

                    //直径编程下需要 /2.0，下位机只接收半径编程
//                    if(MainWindow::m_nGCodeProgramWay == 0)
//                    {
                        _wearVarX = _wearVarX/2.0;
//                    }

                    QString _wearDownX = QString::number(_wearVarX);

                    qDebug() << "_wearDownX = " << _wearDownX;

                    if(i < 10)
                    {
                        strSendData = QString("P12%010 = %2 P12%011 = %3 P12%012 = %4 P12%013 = %5 P12%014 = %6 P12%015 = %7 P12%016 = %8 P12%017 = %9")
                                      .arg(i).arg(_shapeX.toDouble()/2).arg(_wearVarX).arg(_shapeY).arg(_wearY).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
                    }
                    else
                    {
                        strSendData = QString("P13%010 = %2 P13%011 = %3 P13%012 = %4 P13%013 = %5 P13%014 = %6 P13%015 = %7 P13%016 = %8 P13%017 = %9")
                                      .arg(i-10).arg(_shapeX.toDouble()/2).arg(_wearVarX).arg(_shapeY).arg(_wearY).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
                    }
//                    while(MainWindow::m_bPMAC_InCommunication)
//                    {
//                        QApplication::processEvents();
//                    }
//                    MainWindow::m_bPMAC_InCommunication = true;
//                    MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffset;
                    qDebug()<<strSendData;
                    emit SendData(strSendData.toLatin1(),"PMAC_CommOffset");
                }
            }
            else
            {
                for(int i = 0; i < m_nTableRow; i++)
                {
                    m_CutToolConfig->beginGroup(QString("cutterhead_%1").arg(i));
                    QString _comBoxName   = m_CutToolConfig->value("name").toString();
                    QString _blade_edge   = m_CutToolConfig->value("blade_edge").toString();
                    QString _shapeX       = m_CutToolConfig->value("shapeX").toString();
                    QString _wearX        = m_CutToolConfig->value("wearX").toString();
                    QString _shapeZ       = m_CutToolConfig->value("shapeZ").toString();
                    QString _wearZ        = m_CutToolConfig->value("wearZ").toString();
                    QString _R            = m_CutToolConfig->value("R").toString();
                    m_CutToolConfig->endGroup();

                    PL_ToolOffsetParam m_ToolOffSetP;

                    m_ToolOffSetP.ShapeX = _shapeX.toDouble();
                    m_ToolOffSetP.WearX = _wearX.toDouble();
                    m_ToolOffSetP.ShapeZ = _shapeZ.toDouble();
                    m_ToolOffSetP.WearZ = _wearZ.toDouble();
                    m_ToolOffSetP.R     = _R.toDouble();

                    m_ToolOffSetLst.append(m_ToolOffSetP);

                    double _wearVarX = _wearX.toDouble();

                    //直径编程下需要 /2.0，下位机只接收半径编程
//                    if(MainWindow::m_nGCodeProgramWay == 0)
//                    {
                        _wearVarX = _wearVarX/2.0;
//                    }

                     QString _wearDownX = QString::number(_wearVarX);

                      if(i < 10)
                      {
                         strSendData = QString("P12%010 = %2 P12%011 = %3 P12%014 = %4 P12%015 = %5 P12%016 = %6 P12%017 = %7")
                                      .arg(i).arg(_shapeX.toDouble()/2).arg(_wearDownX).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
                      }
                      else
                      {
                         strSendData = QString("P13%010 = %2 P13%011 = %3 P13%014 = %4 P13%015 = %5 P13%016 = %6 P13%017 = %7")
                                      .arg(i-10).arg(_shapeX.toDouble()/2).arg(_wearDownX).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
                      }
//                    while(MainWindow::m_bPMAC_InCommunication)
//                    {
//                        QApplication::processEvents();
//                    }
//                    MainWindow::m_bPMAC_InCommunication = true;
//                    MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffset;
                     qDebug()<<strSendData;
                     emit SendData(strSendData.toLatin1(),"PMAC_CommOffset");
                }
            }

        }
    }
    if(btnName == "工件坐标")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "工件坐标";
        MainWindow::m_nWidghtIndexNow = 1;
    }
    if(btnName == "刀库清单")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀库清单";
        MainWindow::m_nWidghtIndexNow = 2;
    }
    if(btnName == "自定义")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "自定义";
        MainWindow::m_nWidghtIndexNow = 3;
    }
    if(btnName == "修磨")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "修磨";
        MainWindow::m_nWidghtIndexNow = 4;
    }
    if(btnName == "测量")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "测量";
        MainWindow::m_nWidghtIndexNow = 8;
    }
    if(btnName == "保存")
    {
        SaveDownload();
    }
    if(btnName == "写入Z0")
    {
        WriteZ0();
    }

}

void Frm_Offset::StateRefresh()
{
    MotorPosRefersh();
}

void Frm_Offset::keyPressEvent(QKeyEvent *event) //键盘按下事件
{

    //qDebug() << "this is Offset event->key() = " << event->key();

    if(event->key()==Qt::Key_Tab)
    {
        int Row = ui->tableWidget->currentRow();
        tableWidget->setCurrentCell(Row+1, QItemSelectionModel::Select);

        emit SendPromptInfo(" ");

    }
    if(event->key()==Qt::Key_Return)
    {
        qDebug()<<"1111";
        int Row = ui->tableWidget->currentRow();
        int Column = ui->tableWidget->currentColumn();
        QString strToolName = ui->tableWidget->item(Row,0)->text();
        if(Row > -1 &&Row < 12)
        {
            if(Column ==0)
            {
                SendRowToMgzPopup(Row,strToolName);
                ToolMgzPopUp->show();
            }
            if(Column ==1)
            {
                SendRowToBladeEdgePopup(Row,strToolName);
                BladeEdgePopUp->show();
            }
            QString temp = tableWidget->item(Row,Column)->text();
            double dCoordinate = 0.0;
            if(Column == 2)
            {
                double current;

                //此处输入的为增量，需要在原有的基础上进行计算
                if(temp.contains("U")&&(hasSingleChar(temp,QChar('U'))))
                {
                    temp = temp.remove("U");

                    dCoordinate = m_ToolOffSetLst[Row].ShapeX;

                    dCoordinate += temp.toDouble();

                    tableWidget->item(Row,Column)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));

                    SaveDownload();
                }
                else if(stringContainsLetter(temp))
                {
                    tableWidget->item(Row,Column)->setText(QString::number(m_ToolOffSetLst[Row].ShapeX,'f',MainWindow::m_nCurrentPrecision));

                    emit SendPromptInfo("输入值包含非法字符");

                }
                else {
                    if(temp.indexOf("-") > -1)
                    {
                      emit SendPromptInfo("输入值不能为负");
                      tableWidget->item(Row,Column)->setText(QString::number(0.0,'f',MainWindow::m_nCurrentPrecision));
                    }
                    else
                    {
                       current = temp.toDouble();
                       if(MainWindow::m_nGCodeProgramWay == 0)
                       {
                           dCoordinate  = MainWindow::m_dMacMotorX - current;
                       }
                       else
                       {
                           dCoordinate  = MainWindow::m_dMacMotorX - current/2;
                       }

                       tableWidget->item(Row,Column)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));
                    }

                    SaveDownload();

                }        
            }

            if(Column == 3)
            {
                //此处输入的为增量，需要在原有的基础上进行计算
                if(temp.contains("U")&&(hasSingleChar(temp,QChar('U'))))
                {
                    temp = temp.remove("U");

                    dCoordinate = m_ToolOffSetLst[Row].WearX;

                    dCoordinate += temp.toDouble();

                    tableWidget->item(Row,Column)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));

                    SaveDownload();
                }
                else if(stringContainsLetter(temp))
                {
                    tableWidget->item(Row,Column)->setText(QString::number(m_ToolOffSetLst[Row].WearX,'f',MainWindow::m_nCurrentPrecision));

                    emit SendPromptInfo("输入值包含非法字符");

                }
                else {
                    SaveDownload();
                }

            }

            if(Column == 5)
            {
                //此处输入的为增量，需要在原有的基础上进行计算
                if(temp.contains("W")&&(hasSingleChar(temp,QChar('W'))))
                {
                    temp = temp.remove("W");

                    dCoordinate = m_ToolOffSetLst[Row].WearZ;

                    dCoordinate += temp.toDouble();

                    tableWidget->item(Row,Column)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));

                    SaveDownload();
                }
                else if(stringContainsLetter(temp))
                {
                    tableWidget->item(Row,Column)->setText(QString::number(m_ToolOffSetLst[Row].WearZ,'f',MainWindow::m_nCurrentPrecision));

                    emit SendPromptInfo("输入值包含非法字符");

                }
                else {
                    SaveDownload();
                }
            }

            if(Column == 6)
            {
                SaveDownload();
            }

            if(Column == 4)
            {
                double current;

                //此处输入的为增量，需要在原有的基础上进行计算
                if(temp.contains("W")&&(hasSingleChar(temp,QChar('W'))))
                {
                    temp = temp.remove("W");

                    dCoordinate = m_ToolOffSetLst[Row].ShapeZ;

                    dCoordinate += temp.toDouble();

                    tableWidget->item(Row,Column)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));

                    SaveDownload();
                }
                else if(stringContainsLetter(temp))
                {
                    tableWidget->item(Row,Column)->setText(QString::number(m_ToolOffSetLst[Row].ShapeZ,'f',MainWindow::m_nCurrentPrecision));

                    emit SendPromptInfo("输入值包含非法字符");

                }
                else {
                    if(temp.indexOf("-") > -1)
                    {
                       temp.remove("-");
                       current = temp.toDouble();
                       dCoordinate  = MainWindow::m_dMacMotorZ + current;
                       tableWidget->item(Row,Column)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));
                    }
                    else
                    {
                       current = temp.toDouble();
                       dCoordinate  = MainWindow::m_dMacMotorZ - current;
                       tableWidget->item(Row,Column)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));
                    }

                    SaveDownload();
                }

            }
        }
    }

    return QWidget::keyPressEvent(event);
}

bool Frm_Offset::eventFilter(QObject *watched, QEvent *event)
{
    if(watched->objectName() == ui->tableWidget->objectName())
    {
        if(event->type() == QEvent::KeyPress)
        {
            QKeyEvent *m_Key = static_cast<QKeyEvent*> (event);

            if(m_Key->key() == Qt::Key_Up ||
                    m_Key->key() == Qt::Key_Left ||
                    m_Key->key() == Qt::Key_Right ||
                    m_Key->key() == Qt::Key_Down ||
                    m_Key->key() == Qt::Key_Tab)
            {
                emit SendPromptInfo(" ");
            }

            qDebug() << "this is eventFilter = " << m_Key->key();
        }
    }

    return QWidget::eventFilter(watched,event);
}

void Frm_Offset::RecvToolMgzPopUpData(int nRow, QString strToolName)  //接收刀库弹窗数据
{
    tableWidget->item(nRow,0)->setText(strToolName);
}

void Frm_Offset::RecvBladeEdgePopUpData(int nRow, QString strBladeEdge)  //接收刀库弹窗数据
{
    tableWidget->item(nRow,1)->setText(strBladeEdge);
}
void Frm_Offset::RecvPromptInfo(QString strMessage)  //接收提示信息
{
    emit SendPromptInfo(strMessage);
}
void Frm_Offset::TimeStart()
{
    tableWidget->setCurrentCell(0,2);
    tableWidget->setFocus();
    timer->start(200);
    qDebug()<<"Offest触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset::TimeStop()
{
    timer->stop();
    qDebug()<<"Offest触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Offset::AddControlList()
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
    lab_TitleList << ui->lab_abs << ui->lab_rel << ui->lab_mac;
    widget_SubPageList << ui->widget << ui->widget_1 << ui->widget_2 << ui->widget_3;
}

void Frm_Offset::SetPageBackground()  //设置页面背景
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

    tableWidget->setStyleSheet(subPageStyle);

    tableWidget->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    tableWidget->verticalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(QString("QTableCornerButton::section{%1}").arg(titleBarStyle));
    tableWidget->setStyleSheet(mediumFontStyle);
//    tableWidget->verticalHeader()->setDefaultSectionSize(30);
}


void Frm_Offset::ReadCutterheadConfig()  //读取刀盘配置
{
    m_CutToolConfig->beginGroup("cut_tool_config");
    m_nTableRow = m_CutToolConfig->value("table_number").toInt();
    m_nToolNumber = m_CutToolConfig->value("tool_number").toInt();
    QString comBoxName;
    for(int i = 0; i < m_nTableRow; i++)
    {
        for(int j = 0; j < m_nToolNumber; j++)
        {
            comBoxName = m_CutToolConfig->value(QString("cutterName_%1").arg(j)).toString();
//            Name_comBox[i]->addItem(comBoxName);    //添加刀库刀具
        }
    }
    for(int i = 0; i < m_nToolNumber; i++)   //保存每把刀具对应的最大刀沿
    {
        magazine[i].m_strToolName = m_CutToolConfig->value(QString("cutterName_%1").arg(i)).toString();
        magazine[i].m_nMaxBladeEdge = m_CutToolConfig->value(QString("maxBladeEdge_%1").arg(i)).toInt();
    }
    m_CutToolConfig->endGroup();
}

void Frm_Offset::SetCutterheadTableWidget(int nLevel)     //设置刀盘列表
{
    tableWidget->setRowCount(m_nTableRow);

    if(nLevel > 3)
    {
        tableWidget->setColumnCount(9);
    }
    else
    {
        tableWidget->setColumnCount(7);
    }
    QStringList header;

    if(nLevel < 4)
    {
        header<<"名称"<<"刀沿"<<"形状X"<<"磨损X"<<"形状Z"<<"磨损Z"<<"R";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        tableWidget->verticalHeader()->setDefaultSectionSize(51);//可以设置tableWidget所有列的默认行高为15。
        for (int i = 0; i < m_nTableRow; i++)
        {
            //设置QComboBox的item
            m_CutToolConfig->beginGroup(QString("cutterhead_%1").arg(i));
            QString _comBoxName   = m_CutToolConfig->value("name").toString();
            QString _comBoxNumber = m_CutToolConfig->value("blade_edge").toString();
            QString _shapeX       = m_CutToolConfig->value("shapeX").toString();
            QString _wearX        = m_CutToolConfig->value("wearX").toString();
            QString _shapeZ       = m_CutToolConfig->value("shapeZ").toString();
            QString _wearZ        = m_CutToolConfig->value("wearZ").toString();
            QString _R            = m_CutToolConfig->value("R").toString();
            m_CutToolConfig->endGroup();

            //建立信号槽
            //将QComboBox控件设置到QTableWidget中
            tableWidget->setItem(i, 0, new QTableWidgetItem(_comBoxName));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_comBoxNumber));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_shapeX));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_wearX));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_shapeZ));
            tableWidget->setItem(i, 5, new QTableWidgetItem(_wearZ));
            tableWidget->setItem(i, 6, new QTableWidgetItem(_R));

            QTableWidgetItem* pItem_1 = ui->tableWidget->item(i, 0);
            QTableWidgetItem* pItem_2 = ui->tableWidget->item(i, 1);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
            pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        }
    }
    else
    {
        header<<"名称"<<"刀沿"<<"形状X"<<"磨损X"<<"形状Y"<<"磨损Y"<<"形状Z"<<"磨损Z"<<"R";
        tableWidget->setHorizontalHeaderLabels(header);
        tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        tableWidget->verticalHeader()->setDefaultSectionSize(51);//可以设置tableWidget所有列的默认行高为15。
        for (int i = 0; i < m_nTableRow; i++)
        {
            //设置QComboBox的item
            m_CutToolConfig->beginGroup(QString("cutterhead_%1").arg(i));
            QString _comBoxName   = m_CutToolConfig->value("name").toString();
            QString _comBoxNumber = m_CutToolConfig->value("blade_edge").toString();
            QString _shapeX       = m_CutToolConfig->value("shapeX").toString();
            QString _wearX        = m_CutToolConfig->value("wearX").toString();
            QString _shapeY       = m_CutToolConfig->value("shapeY").toString();
            QString _wearY        = m_CutToolConfig->value("wearY").toString();
            QString _shapeZ       = m_CutToolConfig->value("shapeZ").toString();
            QString _wearZ        = m_CutToolConfig->value("wearZ").toString();
            QString _R            = m_CutToolConfig->value("R").toString();
            m_CutToolConfig->endGroup();

            //建立信号槽
            //将QComboBox控件设置到QTableWidget中
            tableWidget->setItem(i, 0, new QTableWidgetItem(_comBoxName));
            tableWidget->setItem(i, 1, new QTableWidgetItem(_comBoxNumber));
            tableWidget->setItem(i, 2, new QTableWidgetItem(_shapeX));
            tableWidget->setItem(i, 3, new QTableWidgetItem(_wearX));
            tableWidget->setItem(i, 4, new QTableWidgetItem(_shapeY));
            tableWidget->setItem(i, 5, new QTableWidgetItem(_wearY));
            tableWidget->setItem(i, 6, new QTableWidgetItem(_shapeZ));
            tableWidget->setItem(i, 7, new QTableWidgetItem(_wearZ));
            tableWidget->setItem(i, 8, new QTableWidgetItem(_R));

            QTableWidgetItem* pItem_1 = ui->tableWidget->item(i, 0);
            QTableWidgetItem* pItem_2 = ui->tableWidget->item(i, 1);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
            pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        }
    }
}

void Frm_Offset::ComboBoxChange(int nIndex)
{
    int index = ui->tableWidget->currentRow();
    if(index > -1 && index < m_nToolNumber)
    {
        tableWidget->setItem(index, 2, new QTableWidgetItem("100.00"));
        tableWidget->setItem(index, 3, new QTableWidgetItem("0.00"));
        tableWidget->setItem(index, 4, new QTableWidgetItem("100.00"));
        tableWidget->setItem(index, 5, new QTableWidgetItem("0.00"));
        tableWidget->setItem(index, 6, new QTableWidgetItem("0.00"));
    }
}

void Frm_Offset::RecvMagazineList(QString strList)
{
    ReadCutterheadConfig();
    SetCutterheadTableWidget(MainWindow::m_nSysMotorNumber);
}

void Frm_Offset::SetMotorNumber()  //设置轴数
{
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
void Frm_Offset::MotorPosRefersh() //电机位置刷新
{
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

void Frm_Offset::SaveDownload()  //  保存下发
{
    if(MainWindow::m_nSysMotorNumber < 4)
    {
        int index = tableWidget->currentRow();
        QString _name = tableWidget->item(index,0)->text();
        QString _blade_edge = tableWidget->item(index,1)->text();
        QString _shapeX = tableWidget->item(index,2)->text();
        QString _wearX = tableWidget->item(index,3)->text();
        QString _shapeZ = tableWidget->item(index,4)->text();
        QString _wearZ = tableWidget->item(index,5)->text();
        QString _R = tableWidget->item(index,6)->text();

        m_ToolOffSetLst[index].ShapeX = _shapeX.toDouble();
        m_ToolOffSetLst[index].WearX = _wearX.toDouble();
        m_ToolOffSetLst[index].ShapeZ = _shapeZ.toDouble();
        m_ToolOffSetLst[index].WearZ = _wearZ.toDouble();
        m_ToolOffSetLst[index].R     = _R.toDouble();

        double _wearVarX = _wearX.toDouble();

        //直径编程下需要 /2.0，下位机只接收半径编程
        if(MainWindow::m_nGCodeProgramWay == 0)
        {
            _wearVarX = _wearVarX/2.0;
        }

        QString _wearDownX = QString::number(_wearVarX);

        qDebug() << "_wearDownX = " << _wearDownX;

        QString strSendData;
        if(index < 10)
        {
            strSendData = QString("P12%010 = %2 P12%011 = %3 P12%014 = %4 P12%015 = %5 P12%016 = %6 P12%017 = %7")
                          .arg(index).arg(_shapeX.toDouble()/2).arg(_wearDownX).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
        }
        else
        {
            strSendData = QString("P13%010 = %2 P13%011 = %3 P13%014 = %4 P13%015 = %5 P13%016 = %6 P13%017 = %7")
                          .arg(index-10).arg(_shapeX.toDouble()/2).arg(_wearDownX).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
        }

        qDebug()<<strSendData;

//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
//        MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffset;
        emit SendData(strSendData.toLatin1(),"PMAC_CommOffset");

        if(!MainWindow::PMAC_IsConnect)
            return;

        m_CutToolConfig->beginGroup(QString("cutterhead_%1").arg(index));
        m_CutToolConfig->setValue("name",_name);
        m_CutToolConfig->setValue("blade_edge",_blade_edge);
        m_CutToolConfig->setValue("shapeX",_shapeX);
        m_CutToolConfig->setValue("wearX",_wearX);
        m_CutToolConfig->setValue("shapeZ",_shapeZ);
        m_CutToolConfig->setValue("wearZ",_wearZ);
        m_CutToolConfig->setValue("R",_R);
        m_CutToolConfig->endGroup();
        emit SendPromptInfo("保存成功");
    }
    else
    {
        int index = tableWidget->currentRow();
        QString _name = tableWidget->item(index,0)->text();
        QString _blade_edge = tableWidget->item(index,1)->text();
        QString _shapeX = tableWidget->item(index,2)->text();
        QString _wearX = tableWidget->item(index,3)->text();
        QString _shapeY = tableWidget->item(index,4)->text();
        QString _wearY = tableWidget->item(index,5)->text();
        QString _shapeZ = tableWidget->item(index,6)->text();
        QString _wearZ = tableWidget->item(index,7)->text();
        QString _R = tableWidget->item(index,8)->text();

        QString strSendData;
        if(index < 10)
        {
            strSendData = QString("P12%010 = %2 P12%011 = %3 P12%012 = %4 P12%013 = %5 P12%014 = %6 P12%015 = %7 P12%016 = %8 P12%017 = %9")
                          .arg(index).arg(_shapeX.toDouble()/2).arg(_wearX).arg(_shapeY).arg(_wearY).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
        }
        else
        {
            strSendData = QString("P13%010 = %2 P13%011 = %3 P13%012 = %4 P13%013 = %5 P13%014 = %6 P13%015 = %7 P13%016 = %8 P13%017 = %9")
                          .arg(index-10).arg(_shapeX.toDouble()/2).arg(_wearX).arg(_shapeY).arg(_wearY).arg(_shapeZ).arg(_wearZ).arg(_R).arg(_blade_edge);
        }

        qDebug()<<strSendData;

//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
//        MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommOffset;
        emit SendData(strSendData.toLatin1(),"PMAC_CommOffset");

        if(!MainWindow::PMAC_IsConnect)
            return;

        m_CutToolConfig->beginGroup(QString("cutterhead_%1").arg(index));
        m_CutToolConfig->setValue("name",_name);
        m_CutToolConfig->setValue("blade_edge",_blade_edge);
        m_CutToolConfig->setValue("shapeX",_shapeX);
        m_CutToolConfig->setValue("wearX",_wearX);
        m_CutToolConfig->setValue("shapeY",_shapeY);
        m_CutToolConfig->setValue("wearY",_wearY);
        m_CutToolConfig->setValue("shapeZ",_shapeZ);
        m_CutToolConfig->setValue("wearZ",_wearZ);
        m_CutToolConfig->setValue("R",_R);
        m_CutToolConfig->endGroup();
        emit SendPromptInfo("保存成功");
    }

}
void Frm_Offset::WriteZ0() //  清除写入
{
    int nRow = ui->tableWidget->currentRow();
    int nColumn = ui->tableWidget->currentColumn();
    if(nColumn != 4)
    {
        emit SendPromptInfo("当前项不能写入");
        return;
    }
    double dCoordinate = MainWindow::m_dMacMotorZ;
    tableWidget->item(nRow,nColumn)->setText(QString::number(dCoordinate,'f',MainWindow::m_nCurrentPrecision));

    QString strSendData;

    if(nRow < 10)
    {
        strSendData = QString("P12%014 = %2").arg(nRow).arg(dCoordinate);

    }
    else
    {
        strSendData = QString("P13%014 = %2").arg(nRow).arg(dCoordinate);
    }


    emit SendData(strSendData.toLatin1(),"PMAC_CommOffset");
    emit SendPromptInfo("保存成功");

}

//void Frm_Offset::SaveToolOffSetToLst(PL_ToolOffset toolOffset)
//{
//    bool findToolNum = false;
//    for (int i = 0; i < MainWindow::g_ToolOffset.size(); ++i) {

//        PL_ToolOffset m_buf = MainWindow::g_ToolOffset.at(i);

//        if(m_buf.ToolNum == toolOffset.ToolNum)
//        {
//            findToolNum = true;
//            MainWindow::g_ToolOffset[i] = toolOffset;
//        }
//    }

//    if(!findToolNum)
//    {
//        MainWindow::g_ToolOffset.append(toolOffset);
//    }
//}
