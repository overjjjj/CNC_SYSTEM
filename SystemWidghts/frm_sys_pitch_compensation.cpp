#include "frm_sys_pitch_compensation.h"
#include "ui_frm_sys_pitch_compensation.h"
#include <QDebug>

Frm_Sys_Pitch_Compensation::Frm_Sys_Pitch_Compensation(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Pitch_Compensation)
{
    ui->setupUi(this);

    setPlaceholdeText();

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});

    ui->tableView->installEventFilter(this);

    ui->label->setText("当前轴为轴X");

    SetPageBackground();
    AddListData();

    GetPitchParam_Init(1);
    GetPitchParam_Init(2);
    GetPitchParam_Init(3);
    GetPitchParam_Init(4);
    GetPitchParam_Init(5);
    GetPitchParam_Init(6);

    GetPrePitchParam_Init(1);
    GetPrePitchParam_Init(2);
    GetPrePitchParam_Init(3);
    GetPrePitchParam_Init(4);
    GetPrePitchParam_Init(5);
    GetPrePitchParam_Init(6);

    RemoveAllRow();

    SetPrePitchParam(1);
    AddCurAlarmData(1);

    GetPitchParamSort_Init(1);
    GetPitchParamSort_Init(2);
    GetPitchParamSort_Init(3);
    GetPitchParamSort_Init(4);
    GetPitchParamSort_Init(5);
    GetPitchParamSort_Init(6);
    timer->start(200);

    qDebug() << "this is pitch Start";
    SelectButtonSlot("初始化");
}

Frm_Sys_Pitch_Compensation::~Frm_Sys_Pitch_Compensation()
{
    delete ui;
}

void Frm_Sys_Pitch_Compensation::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");
    if(btnName == "加载补偿")
    {
        MainWindow::m_nStartPitchFlag = true;

        MyGlobalValDef::g_PosOrig_Pitch[0] = MyGlobalValDef::g_PosBufOrig_Pitch[0];

        MyGlobalValDef::g_offsetOrig_Pitch[0] = MyGlobalValDef::g_offsetBufOrig_Pitch[0];

        //调整原始螺距补偿

        if(!(MyGlobalValDef::g_offsetOrig_Pitch[0].isEmpty()))
        {

            MyGlobalValDef::g_offsetSort_Pitch[0] = m_PitchCaucle.AdjustPitch(MyGlobalValDef::g_PosOrig_Pitch[0],MyGlobalValDef::g_offsetOrig_Pitch[0]);
            MyGlobalValDef::g_ZeroPosOffSet[0] = MyGlobalValDef::g_offsetSort_Pitch[0].at(MyGlobalValDef::g_offsetSort_Pitch[0].size() - 1);


            //保存螺距补偿数据
            WritePitch_To_File(1);

            WritePitchSort_To_File(1);

            WritePrePitchParam_To_File(1);
        }

        MyGlobalValDef::g_PosOrig_Pitch[1] = MyGlobalValDef::g_PosBufOrig_Pitch[1];

        MyGlobalValDef::g_offsetOrig_Pitch[1] = MyGlobalValDef::g_offsetBufOrig_Pitch[1];

        if(!(MyGlobalValDef::g_offsetOrig_Pitch[1].isEmpty()))
        {

            MyGlobalValDef::g_offsetSort_Pitch[1] = m_PitchCaucle.AdjustPitch(MyGlobalValDef::g_PosOrig_Pitch[1],MyGlobalValDef::g_offsetOrig_Pitch[1]);
            MyGlobalValDef::g_ZeroPosOffSet[1] = MyGlobalValDef::g_offsetSort_Pitch[1].at(MyGlobalValDef::g_offsetSort_Pitch[1].size() - 1);
            //保存螺距补偿数据
            WritePitch_To_File(2);

            WritePitchSort_To_File(2);

            WritePrePitchParam_To_File(2);
        }

        MyGlobalValDef::g_PosOrig_Pitch[2] = MyGlobalValDef::g_PosBufOrig_Pitch[2];

        MyGlobalValDef::g_offsetOrig_Pitch[2] = MyGlobalValDef::g_offsetBufOrig_Pitch[2];

        if(!(MyGlobalValDef::g_offsetOrig_Pitch[2].isEmpty()))
        {

            MyGlobalValDef::g_offsetSort_Pitch[2] = m_PitchCaucle.AdjustPitch(MyGlobalValDef::g_PosOrig_Pitch[2],MyGlobalValDef::g_offsetOrig_Pitch[2]);

            MyGlobalValDef::g_ZeroPosOffSet[2] = MyGlobalValDef::g_offsetSort_Pitch[2].at(MyGlobalValDef::g_offsetSort_Pitch[2].size() - 1);

            //保存螺距补偿数据
            WritePitch_To_File(3);

            WritePitchSort_To_File(3);

            WritePrePitchParam_To_File(3);
        }

        MyGlobalValDef::g_PosOrig_Pitch[3] = MyGlobalValDef::g_PosBufOrig_Pitch[3];

        MyGlobalValDef::g_offsetOrig_Pitch[3] = MyGlobalValDef::g_offsetBufOrig_Pitch[3];

        if(!(MyGlobalValDef::g_offsetOrig_Pitch[3].isEmpty()))
        {

            MyGlobalValDef::g_offsetSort_Pitch[3] = m_PitchCaucle.AdjustPitch(MyGlobalValDef::g_PosOrig_Pitch[3],MyGlobalValDef::g_offsetOrig_Pitch[3]);

            MyGlobalValDef::g_ZeroPosOffSet[3] = MyGlobalValDef::g_offsetSort_Pitch[3].at(MyGlobalValDef::g_offsetSort_Pitch[3].size() - 1);

            //保存螺距补偿数据
            WritePitch_To_File(4);

            WritePitchSort_To_File(4);

            WritePrePitchParam_To_File(4);
        }

        MyGlobalValDef::g_PosOrig_Pitch[4] = MyGlobalValDef::g_PosBufOrig_Pitch[4];

        MyGlobalValDef::g_offsetOrig_Pitch[4] = MyGlobalValDef::g_offsetBufOrig_Pitch[4];

        if(!(MyGlobalValDef::g_offsetOrig_Pitch[4].isEmpty()))
        {

            MyGlobalValDef::g_offsetSort_Pitch[4] = m_PitchCaucle.AdjustPitch(MyGlobalValDef::g_PosOrig_Pitch[4],MyGlobalValDef::g_offsetOrig_Pitch[4]);

            MyGlobalValDef::g_ZeroPosOffSet[4] = MyGlobalValDef::g_offsetSort_Pitch[4].at(MyGlobalValDef::g_offsetSort_Pitch[4].size() - 1);

            //保存螺距补偿数据
            WritePitch_To_File(5);

            WritePitchSort_To_File(5);

            WritePrePitchParam_To_File(5);
        }


        MyGlobalValDef::g_PosOrig_Pitch[5] = MyGlobalValDef::g_PosBufOrig_Pitch[5];

        MyGlobalValDef::g_offsetOrig_Pitch[5] = MyGlobalValDef::g_offsetBufOrig_Pitch[5];


        if(!(MyGlobalValDef::g_offsetOrig_Pitch[5].isEmpty()))
        {

            MyGlobalValDef::g_offsetSort_Pitch[5] = m_PitchCaucle.AdjustPitch(MyGlobalValDef::g_PosOrig_Pitch[5],MyGlobalValDef::g_offsetOrig_Pitch[5]);

            MyGlobalValDef::g_ZeroPosOffSet[5] = MyGlobalValDef::g_offsetSort_Pitch[5].at(MyGlobalValDef::g_offsetSort_Pitch[5].size() - 1);

            //保存螺距补偿数据
            WritePitch_To_File(6);

            WritePitchSort_To_File(6);

            WritePrePitchParam_To_File(6);
        }

        //下发螺补表指令

        MyGlobalValDef::g_CmdList_Pitch = m_PitchCaucle.MakeUpCmd_Pitch();

        MainWindow::g_StartToPMAC_CmdFlag = true;

        MyGlobalValDef::g_StartPitch_Flag = true;

        QStringList temp = MyGlobalValDef::g_CmdList_Pitch;
        SystemInit(0,temp);

        QString strLogInf = QString("加载下载螺距补偿参数");

        MainWindow::m_LogThread->writeLogInfo(Operate_Level,strLogInf,MainWindow::m_StrCPL);

        MainWindow::g_StartToPMAC_CmdFlag = false;

    }
    else if(btnName == "初始化")
    {
        ui->lineEdit->setFocus();
        ui->lineEdit->setSelection(0,ui->lineEdit->text().size());

        if(MainWindow::PMAC_IsConnect)
        {
//            while(MainWindow::m_bPMAC_InCommunication)
//            {
//                QApplication::processEvents();
//            }
            QString strSendData = "CLOSE P1040..1045";
            MainWindow::g_StartToPMAC_CmdFlag = true;
//            MainWindow::m_bPMAC_InCommunication = true;
//            MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommSysPitchCompensation;
            qDebug()<<"strSendData = "<< strSendData;
            emit SendData(strSendData.toLatin1(),"PMAC_CommSysPitchCompensation");

            while(MainWindow::g_StartToPMAC_CmdFlag)
            {
                QApplication::processEvents();
            }
            bool m_bDownload = false;
            for (int i = 0; i < 6; i++)
            {
                if(MyGlobalValDef::g_Pulse_Equilva[i] > -1.0)
                {
                    m_bDownload = true;
                }
                qDebug()<<QString("MyGlobalValDef::g_Pulse_Equilva[%1] ").arg(i)<< MyGlobalValDef::g_Pulse_Equilva[i];
            }
            if(m_bDownload)
            {

                //下发螺补表指令
                MyGlobalValDef::g_CmdList_Pitch = m_PitchCaucle.MakeUpCmd_Pitch();

                QStringList temp = MyGlobalValDef::g_CmdList_Pitch;
                SystemInit(0,temp);
            }
            else
            {
                emit SendPromptInfo("脉冲查询失败，不下发螺补");
                MainWindow::m_bSysPitchCompInit = true;
            }
        }
        else
        {
            MainWindow::m_bSysPitchCompInit = true;
        }
    }
    else if(btnName == "螺距导出")
    {

#ifdef Q_OS_WIN
       QString path_Save = QFileDialog::getSaveFileName(NULL,tr("保存螺补参数"),"G:/",tr("*.REN"));
#else
       QString path_Save = QFileDialog::getSaveFileName(NULL,tr("保存螺补参数"),"/udisk",tr("*.REN"));
#endif

       //获取Table里面数据
       GetPitchfromTable(m_nMotorNumber);

       m_PitchCaucle.SavePitchFile(path_Save,m_nMotorNumber);

       QString strLogInf = QString("保存螺距补偿参数到") + path_Save.split("/").last();

       MainWindow::m_LogThread->writeLogInfo(Operate_Level,strLogInf,MainWindow::m_StrCPL);

    }
    else
    {
        if(btnName == "轴+")
        {
            if(m_nMotorNumber < 8)
            {
                if(MainWindow::m_nSysMotorNumber == 3)
                {
                    if(m_nMotorNumber == 1)
                    {
                        m_nMotorNumber = 3;
                    }

                }
                else if (MainWindow::m_nSysMotorNumber == 5) {
                    if(m_nMotorNumber == 4)
                    {
                        m_nMotorNumber = 6;
                    }
                    else {
                        m_nMotorNumber++;
                    }

                }


                RemoveAllRow();

                SetPrePitchParam(m_nMotorNumber);

                AddCurAlarmData(m_nMotorNumber);
            }
        }
        if(btnName == "轴-")
        {
            if(m_nMotorNumber > 1)
            {
                if(MainWindow::m_nSysMotorNumber == 3)
                {
                    if(m_nMotorNumber == 3)
                    {
                        m_nMotorNumber = 1;
                    }

                }
                else if (MainWindow::m_nSysMotorNumber == 5) {
                    if(m_nMotorNumber == 6)
                    {
                        m_nMotorNumber = 4;
                    }
                    else {
                        m_nMotorNumber--;
                    }

                }


                RemoveAllRow();

                SetPrePitchParam(m_nMotorNumber);

                AddCurAlarmData(m_nMotorNumber);
            }
        }

        if(btnName == "设定")
        {
            qDebug() << "这是设定";

            if(m_nMotorNumber < 7)
            {
                MyGlobalValDef::g_StartPos_PreParam_Pitch[m_nMotorNumber - 1] = ui->lineEdit->text().toDouble();

                MyGlobalValDef::g_EndPos_PreParam_Pitch[m_nMotorNumber - 1] = ui->lineEdit_2->text().toDouble();

                MyGlobalValDef::g_DistVal_PreParam_Pitch[m_nMotorNumber - 1] = ui->lineEdit_3->text().toDouble();

                MyGlobalValDef::g_LaserType_PreParam_Pitch[m_nMotorNumber - 1] = ui->comboBox->currentIndex();

                MyGlobalValDef::g_InterV_Pitch[m_nMotorNumber - 1] = MyGlobalValDef::g_DistVal_PreParam_Pitch[m_nMotorNumber - 1];

                CauclePos_Laser(m_nMotorNumber);

                RemoveAllRow();

                AddCurAlarmData(m_nMotorNumber);

                QString strLogInf = QString("手动设置螺距补偿参数");

                MainWindow::m_LogThread->writeLogInfo(Operate_Level,strLogInf,MainWindow::m_StrCPL);
            }
        }

        if(m_nMotorNumber < 7)
        {
            setCurAxes(m_nMotorNumber);

            QString str_BuC_Path;

            if(btnName == "螺距导入")
            {
#ifdef Q_OS_WIN
                str_BuC_Path = QFileDialog::getOpenFileName(NULL,tr("加载螺距补偿文件"),"./",tr("Ren(*.Ren)"));
#else
                str_BuC_Path = QFileDialog::getOpenFileName(NULL,tr("加载螺距补偿文件"),"/udisk",tr("Ren(*.Ren)"));
#endif

                m_PitchCaucle.CauclePitch(str_BuC_Path,m_nMotorNumber);

                MyGlobalValDef::g_offsetSort_Pitch[m_nMotorNumber - 1] = m_PitchCaucle.AdjustPitch(MyGlobalValDef::g_PosOrig_Pitch[m_nMotorNumber - 1],MyGlobalValDef::g_offsetOrig_Pitch[m_nMotorNumber - 1]);

            }

            SetPrePitchParam2(m_nMotorNumber);

            RemoveAllRow();

            AddCurAlarmData(m_nMotorNumber);

            QString strLogInf = QString("导入") + str_BuC_Path.split("/").last() + QString("到螺距补偿参数");

            MainWindow::m_LogThread->writeLogInfo(Operate_Level,strLogInf,MainWindow::m_StrCPL);
        }

        if(btnName == "返回")
        {
            MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
            MainWindow::m_strWidghtNameNow = "系统";
            MainWindow::m_nWidghtIndexNow = 0;
        }
    }
}

void Frm_Sys_Pitch_Compensation::StateRefresh()
{

}

void Frm_Sys_Pitch_Compensation::SystemInit(int nInitStart,QStringList strSendToPMAC)   //螺补参数下载
{
    if(!MainWindow::PMAC_IsConnect)
    {
        return;
    }
    QString temp = "";
    QString strSendData = "";
    for (int i = nInitStart; i < strSendToPMAC.length(); i++)
    {
//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
//        MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommSysPitchCompensation;
        //strSendToPMAC[i] = strSendToPMAC[i] + "\r";
        qDebug()<<"strSendData"<<strSendToPMAC[i];
        if(i == strSendToPMAC.length() -1)
        {
            emit SendData(strSendToPMAC[i].toLatin1(),"PMAC_CommSysPitchCompensation",0,99999);
        }
        else {
            emit SendData(strSendToPMAC[i].toLatin1(),"PMAC_CommSysPitchCompensation");
        }

    }
    MainWindow::m_bSysPitchCompInit = true;
    return;
}

void Frm_Sys_Pitch_Compensation::TimeStart()
{
    RemoveAllRow();

    AddCurAlarmData(m_nMotorNumber);

    timer->start(200);
}

void Frm_Sys_Pitch_Compensation::TimeStop()
{
    timer->stop();
}

bool Frm_Sys_Pitch_Compensation::eventFilter(QObject *obj, QEvent *event)
{

    static bool curLeftIsSecond = false;

    static bool curReturnIsSevond = false;

    if(obj->objectName() == ui->tableView->objectName())
    {
        QKeyEvent *m_key = static_cast<QKeyEvent*> (event);

        if(m_key->key() == Qt::Key_Return)
        {
            if(obj->objectName() == ui->tableView->objectName())
            {
                if(curReturnIsSevond)
                {
                    UpdataListPitch();

                    curReturnIsSevond = false;
                }
                else {
                    curReturnIsSevond = true;
                }

                return true;
            }

        }
        else {


            if(m_key->key() == Qt::Key_Left || m_key->key() == Qt::Key_Right ||
                    m_key->key() == Qt::Key_Down || m_key->key() == Qt::Key_Up)
            {
                if (m_key->key() == Qt::Key_Left)
                {

                    if(ui->tableView->currentIndex().column()== 0)
                    {
                        if(curLeftIsSecond)
                        {
                            ui->lineEdit->setFocus();

                            ui->lineEdit->setSelection(0,ui->lineEdit->text().size());

                            curLeftIsSecond = false;
                        }
                        else {
                            curLeftIsSecond = true;
                        }

                    }
                    emit SendPromptInfo("");
                }
            }
        }

    }
    return QWidget::eventFilter(obj,event);
}


void Frm_Sys_Pitch_Compensation::setCurAxes(int AxesId)
{
    QString str;

    switch (AxesId) {
    case 1:

        str = "当前轴为轴X";

        break;

    case 2:

        str = "当前轴为轴Y";

        break;

    case 3:

        str = "当前轴为轴Z";

        break;

    case 4:

        str = "当前轴为轴A";

        break;

    case 5:

        str = "当前轴为轴B";

        break;

    case 6:

        str = "当前轴为轴C";

    default:
        break;
    }

    ui->label->setText(str);
}

void Frm_Sys_Pitch_Compensation::SetPageBackground()  //设置页面背景
{
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);

    m_sysParameter->beginGroup("system");
    QString mainGroundColor = m_sysParameter->value("mainPageGroundColor").toString();
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    int titleBarSize = m_sysParameter->value("titleBarSize").toInt();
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

    ui->frame->setStyleSheet(QString("QFrame{background-color:%1;}").arg(mainGroundColor));

    ui->tableView->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色

    ui->label_2->setStyleSheet(QString("QLabel{%1}").arg(titleBarStyle));

    //Label背景为透明,字体大
    QString str_Font_Lab = QString("color: white; font-family: %1; font-size: %2pt;")\
            .arg(fontName).arg(fontMedium);

    QString str_Lab = largeFontStyle + "background:transparent";
    ui->label->setStyleSheet(str_Lab);

    QString str_Lab2 = QString("color: %1; font-family: %2; font-size: %3pt;")\
            .arg(fontLargeColor).arg(fontName).arg(fontMedium - 5);

    ui->label_4->setStyleSheet(mediumFontStyle);
    ui->label_5->setStyleSheet(mediumFontStyle);
    ui->label_6->setStyleSheet(mediumFontStyle);
    ui->label_3->setStyleSheet(mediumFontStyle);

    QString str_Edit = QString("color: %1; height: %2px;font-family: %3; font-size: %4pt;")\
            .arg(fontLargeColor).arg(titleBarSize).arg(fontName).arg(fontMedium);

    ui->lineEdit->setStyleSheet(str_Edit);
    ui->lineEdit_2->setStyleSheet(str_Edit);
    ui->lineEdit_3->setStyleSheet(str_Edit);
    ui->comboBox->setStyleSheet(str_Edit);

    ui->tableView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->setStyleSheet(mediumFontStyle);
}

void Frm_Sys_Pitch_Compensation::AddCurAlarmData(int Axes)
{

    QList<double> m_Pos,m_Offset;

    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);

    m_sysParameter->beginGroup("system");

    QString btnGroundColor = m_sysParameter->value("btnGroundColor").toString();
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    int titleBarSize = m_sysParameter->value("titleBarSize").toInt();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    int fontLarge = m_sysParameter->value("fontLarge").toInt();
    QString spliteColor = m_sysParameter->value("spliteColor").toString();
    m_sysParameter->endGroup();


    m_Pos = MyGlobalValDef::g_PosBufOrig_Pitch[Axes -1];
    m_Offset = MyGlobalValDef::g_offsetBufOrig_Pitch[Axes-1];

    QStandardItem *m_Pos_Item1 = new QStandardItem(QString("反向间隙参数"));

    m_Pos_Item1->setTextAlignment(Qt::AlignCenter);

    m_Pos_Item1->setEditable(false);

    m_Pos_Item1->setBackground(QColor(btnGroundColor));

    m_Pos_Item1->setForeground(QBrush(QColor(255,255,255)));

    m_Pos_Item1->setSelectable(false);

    model->setItem(0,0,m_Pos_Item1);

    model->setItem(0,1,m_Pos_Item1);

    ui->tableView->setSpan(0,0,1,2);

    QStandardItem *m_Param_1 = new QStandardItem(QString("反向间隙(um)"));

    m_Param_1->setBackground(QColor(titleBarGroundColor));

    m_Param_1->setForeground(QBrush(QColor(255,255,255)));

    m_Param_1->setTextAlignment(Qt::AlignCenter);

    m_Param_1->setEditable(false);

    model->setItem(1,0,m_Param_1);

    QString strBuf = QString::number(MyGlobalValDef::g_BackLash_Pitch[Axes-1],'f',MainWindow::m_nCurrentPrecision);


    m_Param_1 = new QStandardItem(strBuf);

    m_Param_1->setTextAlignment(Qt::AlignCenter);

    model->setItem(1,1,m_Param_1);


    m_Param_1 = new QStandardItem(QString("螺补位置参数"));

    m_Param_1->setTextAlignment(Qt::AlignCenter);

    m_Param_1->setBackground(QColor(btnGroundColor));

    m_Param_1->setForeground(QBrush(QColor(255,255,255)));

    m_Param_1->setSelectable(false);



    m_Param_1->setEditable(false);

    model->setItem(2,0,m_Param_1);

    model->setItem(2,0,m_Param_1);

    ui->tableView->setSpan(2,0,1,2);


    m_Param_1 = new QStandardItem(QString("位置(mm)"));

    m_Param_1->setTextAlignment(Qt::AlignCenter);

    m_Param_1->setBackground(QColor(titleBarGroundColor));

    m_Param_1->setForeground(QBrush(QColor(255,255,255)));

     m_Param_1->setSelectable(false);



    m_Param_1->setEditable(false);

    model->setItem(3,0,m_Param_1);


    m_Param_1 = new QStandardItem(QString("补偿值(um)"));

    m_Param_1->setTextAlignment(Qt::AlignCenter);

     m_Param_1->setSelectable(false);


    m_Param_1->setBackground(QColor(titleBarGroundColor));

    m_Param_1->setForeground(QBrush(QColor(255,255,255)));

    m_Param_1->setEditable(false);

    model->setItem(3,1,m_Param_1);



    for (int i = 0; i < m_Pos.size(); ++i) {
        QStandardItem *m_Pos_Item = new QStandardItem(QString::number(m_Pos[i],'f',MainWindow::m_nCurrentPrecision));

        m_Pos_Item->setTextAlignment(Qt::AlignCenter);

        m_Pos_Item->setForeground(QBrush(QColor(192,192,192)));

        m_Pos_Item->setEditable(false);

        model->setItem(i+4,0,m_Pos_Item);

        QStandardItem *m_OffSet_Item = new QStandardItem(QString::number(m_Offset[i],'f',MainWindow::m_nCurrentPrecision));

        m_OffSet_Item->setTextAlignment(Qt::AlignCenter);

        model->setItem(i+4,1,m_OffSet_Item);
    }
}

void Frm_Sys_Pitch_Compensation::RemoveAllRow()
{
    //删除所有行
    model->removeRows(0,model->rowCount());
}

void Frm_Sys_Pitch_Compensation::AddListData()  //添加列表数据
{
    model = new QStandardItemModel();

    //为表格控件设置数据模型
    ui->tableView->setModel(model);

    //设置表头信息居中
    ui->tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    //设置最小行高为40，字符过长自动根据字符串调整行高
    ui->tableView->verticalHeader()->setMinimumHeight(40);

    ui->tableView->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    //隐藏行头
    ui->tableView->verticalHeader()->hide();
    ui->tableView->horizontalHeader()->hide();

}

void Frm_Sys_Pitch_Compensation::WritePitch_To_File(int AxesId)
{
    //获取当前EXE的绝对路径
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    str_Path_EXE = str_Path_EXE + "/PitchParam";

    QDir dirNC;
    dirNC.setPath(str_Path_EXE);

    if(!dirNC.exists())
    {
        dirNC.mkdir(str_Path_EXE);
    }

    QString str_File = QString("/Pitch_%1.txt").arg(AxesId);

    str_Path_EXE = str_Path_EXE + str_File;

    QFile fileNC;

    //

    fileNC.setFileName(str_Path_EXE);

    QList<double> m_Pos,m_Offset;

    if(fileNC.open(QIODevice::WriteOnly))
    {

        QTextStream outNC(&fileNC);

        outNC << QString::number(MyGlobalValDef::g_BackLash_Pitch[AxesId -1]) << "\n";


        if(!(MyGlobalValDef::g_PosOrig_Pitch[AxesId - 1].isEmpty()))
        {
            m_Pos = MyGlobalValDef::g_PosOrig_Pitch[AxesId-1];
        }

        if(!(MyGlobalValDef::g_offsetOrig_Pitch[AxesId - 1].isEmpty()))
        {

            m_Offset = MyGlobalValDef::g_offsetOrig_Pitch[AxesId-1];
        }


        for(int a = 0; a < MyGlobalValDef::g_PosOrig_Pitch[AxesId-1].size() + 3;a++)
        {

            QString strBuf;
            if(a == 0)
            {
                strBuf = QString::number(MyGlobalValDef::g_StartPos_Pitch[AxesId - 1],'f',3) + "\n";
            }
            else if (a == 1) {
                strBuf = QString::number(MyGlobalValDef::g_EndPos_Pitch[AxesId - 1],'f',3) + "\n";
            }
            else if (a == 2) {
                strBuf = QString::number(MyGlobalValDef::g_InterV_Pitch[AxesId - 1],'f',3) + "\n";
            }
            else {
                strBuf = QString::number(m_Pos[a-3],'f',3) + " " + QString::number(m_Offset[a-3],'f',3) + "\n";
            }

            outNC << strBuf;
        }

        fileNC.close();
    }

}

void Frm_Sys_Pitch_Compensation::GetPitchParam_Init(int AxesId)
{
    //获取当前EXE的绝对路径
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    QList<double> m_Pos;
    QList<double> m_offset;

    m_Pos.clear();
    m_offset.clear();

    QFile fileNC;

    QString str_File = QString("/PitchParam/Pitch_%1.txt").arg(AxesId);

    str_Path_EXE = str_Path_EXE + str_File;

    int LineNum = 0;

    fileNC.setFileName(str_Path_EXE);

    if(fileNC.open(QIODevice::ReadOnly))
    {
        while (!fileNC.atEnd()) {

            QString str_line = fileNC.readLine();

            if(LineNum == 0)
            {
                MyGlobalValDef::g_BackLash_Pitch[AxesId - 1] = str_line.toDouble();

            }

            else if(LineNum== 1)
            {
                MyGlobalValDef::g_StartPos_Pitch[AxesId - 1] = str_line.toDouble();

            }
            else if (LineNum == 2) {
                MyGlobalValDef::g_EndPos_Pitch[AxesId - 1] = str_line.toDouble();

            }
            else if (LineNum == 3) {
                MyGlobalValDef::g_InterV_Pitch[AxesId - 1] = str_line.toDouble();
            }
            else {
                QStringList str_Split = str_line.split(" ");

                if(str_Split.length() > 1)
                {
                    QString buf = str_Split[0];

                    double pos = buf.toDouble();

                    buf = str_Split[1];

                    double offset = buf.toDouble();

                    m_Pos.append(pos);

                    m_offset.append(offset);
                }


            }

            LineNum++;

        }

        fileNC.close();
    }

    if(!(m_Pos.isEmpty()))
    {
        MyGlobalValDef::g_PosOrig_Pitch[AxesId - 1] = m_Pos;
        MyGlobalValDef::g_PosBufOrig_Pitch[AxesId - 1] = m_Pos;
    }

    if(!(m_offset.isEmpty()))
    {
        MyGlobalValDef::g_offsetOrig_Pitch[AxesId - 1] = m_offset;

        MyGlobalValDef::g_offsetBufOrig_Pitch[AxesId - 1] = m_offset;

    }
}

void Frm_Sys_Pitch_Compensation::WritePitchSort_To_File(int AxesId)
{
    //获取当前EXE的绝对路径
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    str_Path_EXE = str_Path_EXE + "/PitchParam";

    QDir dirNC;
    dirNC.setPath(str_Path_EXE);

    if(!dirNC.exists())
    {
        dirNC.mkdir(str_Path_EXE);
    }

    QString str_File = QString("/PitchSort_%1.txt").arg(AxesId);

    str_Path_EXE = str_Path_EXE + str_File;

    QFile fileNC;

    fileNC.setFileName(str_Path_EXE);

    QList<double> m_Offset = MyGlobalValDef::g_offsetSort_Pitch[AxesId-1];

    if(fileNC.open(QIODevice::WriteOnly))
    {
        QTextStream outNC(&fileNC);

        QString strBuf;

        strBuf = QString::number(MyGlobalValDef::g_ZeroPosOffSet[AxesId - 1],'f',3) + "\n";

        outNC << strBuf;

        //outNC << QString::number(MyGlobalValDef::g_BackLash_Pitch[AxesId -1]) << "\n";

        if(!(MyGlobalValDef::g_offsetSort_Pitch[AxesId - 1].isEmpty()))
        {
            for(int a = 0; a < m_Offset.size();a++)
            {



                strBuf = QString::number(m_Offset[a],'f',3) + "\n";



                outNC << strBuf;
            }
        }


        fileNC.close();
    }
}

void Frm_Sys_Pitch_Compensation::GetPitchParamSort_Init(int AxesId)
{
    //获取当前EXE的绝对路径
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    QList<double> m_offset;

    m_offset.clear();

    str_Path_EXE = str_Path_EXE + "/PitchParam"+QString("/PitchSort_%1.txt").arg(AxesId);

    QFile fileNC;

    fileNC.setFileName(str_Path_EXE);

    int lineNum = 0;


    if(fileNC.open(QIODevice::ReadOnly))
    {
        while (!fileNC.atEnd()) {

            QString str_line = fileNC.readLine();

            if(lineNum == 0)
            {
                MyGlobalValDef::g_ZeroPosOffSet[AxesId - 1] = str_line.toDouble();
            }
            else {
                double offset = str_line.toDouble();

                m_offset.append(offset);
            }

            lineNum++;




        }

        fileNC.close();
    }
    MyGlobalValDef::g_offsetSort_Pitch[AxesId - 1] = m_offset;
}

void Frm_Sys_Pitch_Compensation::WritePrePitchParam_To_File(int AxesId)
{
    //获取当前EXE的绝对路径
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    str_Path_EXE = str_Path_EXE + "/PitchParam";

    QDir dirNC;
    dirNC.setPath(str_Path_EXE);

    if(!dirNC.exists())
    {
        dirNC.mkdir(str_Path_EXE);
    }

    QString str_File = QString("/PrePitchPara_%1.txt").arg(AxesId);

    str_Path_EXE = str_Path_EXE + str_File;

    QFile fileNC;

    fileNC.setFileName(str_Path_EXE);



    if(fileNC.open(QIODevice::WriteOnly))
    {
        QTextStream outNC(&fileNC);

        QString strBuf;

        strBuf = QString::number(MyGlobalValDef::g_StartPos_PreParam_Pitch[AxesId-1]);

        outNC << strBuf << "\n";

        strBuf = QString::number(MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId - 1]);

        outNC << strBuf << "\n";

        strBuf = QString::number(MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId - 1]);

        outNC << strBuf << "\n";

        strBuf = QString::number(MyGlobalValDef::g_LaserType_PreParam_Pitch[AxesId - 1]);

        outNC << strBuf << "\n";


        fileNC.close();
    }
}

void Frm_Sys_Pitch_Compensation::GetPrePitchParam_Init(int AxesId)
{
    //获取当前EXE的绝对路径
    QString str_Path_EXE = QCoreApplication::applicationDirPath();

    QList<double> m_Pos;
    QList<double> m_offset;

    m_Pos.clear();
    m_offset.clear();

    QFile fileNC;

    QString str_File = QString("/PitchParam/PrePitchPara_%1.txt").arg(AxesId);

    str_Path_EXE = str_Path_EXE + str_File;

    int LineNum = 0;

    fileNC.setFileName(str_Path_EXE);

    if(fileNC.open(QIODevice::ReadOnly))
    {
        while (!fileNC.atEnd()) {

            QString str_line = fileNC.readLine();

            if(LineNum== 0)
            {
                MyGlobalValDef::g_StartPos_PreParam_Pitch[AxesId - 1] = str_line.toDouble();

            }
            else if (LineNum == 1) {
                MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId - 1] = str_line.toDouble();

            }
            else if (LineNum == 2) {
                MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId - 1] = str_line.toDouble();
                MyGlobalValDef::g_InterV_Pitch[AxesId - 1] = MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId - 1];
            }
            else if (LineNum == 3) {
                MyGlobalValDef::g_LaserType_PreParam_Pitch[AxesId - 1] = str_line.toInt();
            }

            LineNum++;

        }

        fileNC.close();
    }
}

void Frm_Sys_Pitch_Compensation::SetPrePitchParam(int AxesId)
{
    ui->lineEdit->setText(QString::number(MyGlobalValDef::g_StartPos_PreParam_Pitch[AxesId-1],'f',MainWindow::m_nCurrentPrecision));

    ui->lineEdit_2->setText(QString::number(MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId-1],'f',MainWindow::m_nCurrentPrecision));

    ui->lineEdit_3->setText(QString::number(MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId-1],'f',MainWindow::m_nCurrentPrecision));

    ui->comboBox->setCurrentIndex(MyGlobalValDef::g_LaserType_PreParam_Pitch[AxesId-1]);
}

void Frm_Sys_Pitch_Compensation::SetPrePitchParam2(int AxesId)
{
    ui->lineEdit->setText(QString::number(MyGlobalValDef::g_StartPos_PreParam_Pitch[AxesId-1],'f',MainWindow::m_nCurrentPrecision));

    ui->lineEdit_2->setText(QString::number(MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId-1],'f',MainWindow::m_nCurrentPrecision));

    ui->lineEdit_3->setText(QString::number(MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId-1],'f',MainWindow::m_nCurrentPrecision));
}

void Frm_Sys_Pitch_Compensation::GetPitchfromTable(int AxesId)
{
    if(AxesId < 7)
    {
        if(!(MyGlobalValDef::g_PosOrig_Pitch[AxesId - 1].isEmpty()) && (!(MyGlobalValDef::g_offsetOrig_Pitch[AxesId - 1].isEmpty())))
        {
            QList<double> m_Pos = MyGlobalValDef::g_PosOrig_Pitch[AxesId - 1];
            QList<double> m_Offset = MyGlobalValDef::g_offsetOrig_Pitch[AxesId - 1];
            for (int i = 0; i < model->rowCount(); ++i) {
                if(i== 1)
                {
                    MyGlobalValDef::g_BackLash_Pitch[AxesId -1] = model->item(i,1)->text().toDouble();
                }

                if(i > 3)
                {
                    m_Pos[i-4] = model->item(i,0)->text().toDouble();
                    m_Offset[i-4] = model->item(i,1)->text().toDouble();
                }


            }

            MyGlobalValDef::g_PosOrig_Pitch[AxesId - 1] = m_Pos;

            MyGlobalValDef::g_offsetOrig_Pitch[AxesId - 1] = m_Offset;
        }

    }

}

void Frm_Sys_Pitch_Compensation::UpdataListPitch()
{


    QList<double> m_Pos,m_offset;
    if(m_nMotorNumber < 7)
    {
        m_Pos = MyGlobalValDef::g_PosBufOrig_Pitch[m_nMotorNumber - 1];
        m_offset = MyGlobalValDef::g_offsetBufOrig_Pitch[m_nMotorNumber - 1];

        for (int i = 0; i < model->rowCount(); ++i) {

            if(i == 1)
            {
                MyGlobalValDef::g_BackLash_Pitch[m_nMotorNumber - 1] = model->item(i,1)->text().toDouble();
            }
            if(i > 3)
            {
                m_Pos[i-4] = model->item(i,0)->text().toDouble();
                m_offset[i-4] = model->item(i,1)->text().toDouble();
            }

        }

        MyGlobalValDef::g_PosBufOrig_Pitch[m_nMotorNumber - 1] = m_Pos;
        MyGlobalValDef::g_offsetBufOrig_Pitch[m_nMotorNumber - 1] = m_offset;

        emit SendPromptInfo("修改成功");

    }

}

void Frm_Sys_Pitch_Compensation::CauclePos_Laser(int AxesId)
{

    QList<double> m_LstPos;

    QList<double> m_LstOffset;

    double m_startPos = MyGlobalValDef::g_StartPos_PreParam_Pitch[AxesId - 1];

    if(fabs(MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId - 1]) - 0.0 < 0.0001)
    {
        emit SendPromptInfo("严重错误，间隔值不允许设置为0");
        return;
    }

    if(fabs(fmod((MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId -1] - MyGlobalValDef::g_StartPos_PreParam_Pitch[AxesId -1]),MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId -1])) - 0.0 >= 0.0001)
    {
        emit SendPromptInfo("警告，当前设置的间隔距离无法计算出完整的坐标");
        return;
    }

    bool deceFlag = false;

    if((MyGlobalValDef::g_StartPos_PreParam_Pitch[AxesId - 1] - MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId - 1]) > 0.0001)
    {
        deceFlag = true;
    }
    if(deceFlag)
    {
        while (!((MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId - 1] - m_startPos) > 0.001) ) {

            m_LstPos.append(m_startPos);

            m_LstOffset.append(0.0);

            m_startPos -= MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId - 1];
        }
    }
    else {
        while (!((m_startPos - MyGlobalValDef::g_EndPos_PreParam_Pitch[AxesId - 1]) > 0.001) ) {

            m_LstPos.append(m_startPos);

            m_LstOffset.append(0.0);

            m_startPos += MyGlobalValDef::g_DistVal_PreParam_Pitch[AxesId - 1];
        }
    }

    MyGlobalValDef::g_PosBufOrig_Pitch[AxesId - 1] = m_LstPos;

    MyGlobalValDef::g_offsetBufOrig_Pitch[AxesId - 1] = m_LstOffset;

    MyGlobalValDef::g_BackLash_Pitch[AxesId -1] = 0.0;
}

void Frm_Sys_Pitch_Compensation::setPlaceholdeText()
{
    ui->lineEdit->setPlaceholderText(QString("设置螺补起始位置"));
    ui->lineEdit_2->setPlaceholderText(QString("设置螺补终点位置"));
    ui->lineEdit_3->setPlaceholderText(QString("设置螺补间隔，不能为0"));
}

void Frm_Sys_Pitch_Compensation::on_comboBox_currentIndexChanged(int index)
{
    MyGlobalValDef::g_LaserType_PreParam_Pitch[m_nMotorNumber - 1] = ui->comboBox->currentIndex();
}
