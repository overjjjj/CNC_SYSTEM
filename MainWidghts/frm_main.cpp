#include "frm_main.h"
#include "ui_frm_main.h"
#include <QTextDocument>


Frm_Main::Frm_Main(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Main)
{
    ui->setupUi(this);

    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysGeneral =new QSettings("./system/SysSetting.ini",QSettings::IniFormat);
    m_sysGeneral->setIniCodec(QTextCodec::codecForName("utf-8"));
    m_CutToolConfig =new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);

    m_MachineParam = new QSettings("./system/MachineParam.ini",QSettings::IniFormat);

    ReadConfigMachine();

    m_CutToolConfig->setIniCodec("utf-8");

    SetMotorNumber();

    AddControlList();

    SetPageBackground();

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});

    ui->tEdit_Code->installEventFilter(this);
}

Frm_Main::~Frm_Main()
{
    delete ui;
}

void Frm_Main::SelectButtonSlot(QString btnName)
{
    btnName = btnName.trimmed();
    if(btnName == "绝对")
    {
        ui->lab_Coordinate_Type->setText("绝对坐标");
        ui->lab_Coordinate_Type->setAlignment(Qt::AlignCenter);
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "主界面";
        MainWindow::m_nWidghtIndexNow = 0;
        m_nWidgetNumber = 0;
        MainWindow::m_strMainCoordinateTypeLast = "绝对";
    }
    if(btnName == "相对")
    {
        ui->lab_Coordinate_Type->setText("相对坐标");
        ui->lab_Coordinate_Type->setAlignment(Qt::AlignCenter);
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "实际位置";
        MainWindow::m_nWidghtIndexNow = 0;
        m_nWidgetNumber = 1;
        MainWindow::m_strMainCoordinateTypeLast = "相对";
    }
    if(btnName == "机械")
    {
        ui->lab_Coordinate_Type->setText("机械坐标");
        ui->lab_Coordinate_Type->setAlignment(Qt::AlignCenter);
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "实际位置";
        MainWindow::m_nWidghtIndexNow = 0;
        m_nWidgetNumber = 2;
        MainWindow::m_strMainCoordinateTypeLast = "机械";
    }
    if(btnName == "程序查找")
    {
        ProgramSearch();
    }

    if(btnName == "保存加工信息")
    {
        SaveConfigMachine();
    }

    if(btnName == "MDI输入")
    {
        if(!MainWindow::m_bEnterMDI_Mode)
        {
            emit SendPromptInfo("MDI模式下才能编辑");
            return;
        }

//        if(!MainWindow::m_bMDIBtnUnfold)
//        {
//            MainWindow::m_bMDIBtnUnfold = true;
//        }

        EnterEdit_Mode();
    }
    if(btnName == "MDI加载")
    {
        if(MainWindow::m_nPLC_State == 4)
        {
            emit SendPromptInfo("程序运行中下不能加载");
            return;
        }
        SaveExitEdit_Mode();
    }
    if(btnName == "MDI清空")
    {
        ui->tEdit_Code->clear();
        MDIFileSave();
    }

    if(btnName == "保存")
    {
        if(m_bEnterEdit)
        {
            SaveExitEdit_Mode();
            emit SendPromptInfo("保存退出编辑模式成功");
        }
        else
        {
            emit SendPromptInfo("未开启编辑模式");
        }
    }

    if (btnName == "相对")
    {
        if(!MainWindow::m_bMainRelBtnUnfold)
        {
            MainWindow::m_bMainRelBtnUnfold = true;
        }
    }

    if(btnName == "跳段")
    {
        JumpSegments(); //跳段

    }

    if(btnName == "返回")
    {
        if(!MainWindow::m_bMainRelBtnUnfold)
        {
            MainWindow::m_bMainRelBtnUnfold = true;
        }
    }

    if(btnName == "X轴清除")
    {
        QString strSendData = "P5103=$800000" ;
        emit SendData(strSendData.toLatin1(),"PMAC_CommMain");
    }

    if(btnName == "Z轴清除")
    {
        QString strSendData = "P5103=$2000000" ;
        emit SendData(strSendData.toLatin1(),"PMAC_CommMain");
    }

    if(btnName == "全部清除")
    {
        QString strSendData = "P5103=$2800000" ;
        emit SendData(strSendData.toLatin1(),"PMAC_CommMain");
    }

    if(btnName == "1/2X坐标")
    {
        double dRelMotorX = MainWindow::m_dRelMotorX;
        QString strSendData = QString("P1026 = %1").arg(dRelMotorX);
        emit SendData(strSendData.toLatin1(),"PMAC_CommMain");
    }

    if(btnName == "1/2Z坐标")
    {
        double dRelMotorZ = MainWindow::m_dRelMotorZ;
        QString strSendData = QString("P1028 = %1").arg(dRelMotorZ);
        emit SendData(strSendData.toLatin1(),"PMAC_CommMain");
    }
}
void Frm_Main::MDIFileSave()         // MDI文件保存
{
    QString temp = ui->tEdit_Code->toPlainText();
    QFile file;
    file.setFileName(MainWindow::m_strMDI_FileName);
    if(file.open(QIODevice::WriteOnly))
    {
        QTextStream outStream(&file);
        outStream.setCodec(QTextCodec::codecForName("utf-8"));
        outStream << temp;
        file.close();
    }
}

void Frm_Main::StateRefresh()
{
    SimulateKeyboardEvent();
    TDFS_Refresh();
    MotorPosRefersh();
    setPosControlColor();

    if(MainWindow::m_nPLC_State == 4)
    {
        if( (MainWindow::m_strListModalGHighLineNumber.length() > MainWindow::m_nGModalHighLineNumber) && (MainWindow::m_nGModalHighLineNumber > -1))
        {
            if(MainWindow::m_strListModalGHighLineNumber.length() > 1 )
            {
                if((m_nGModalHighLineNumberLast != MainWindow::m_nGModalHighLineNumber))
                {
                    m_nGModalHighLineNumberLast = MainWindow::m_nGModalHighLineNumber;
                    IsHighLightModeCode(MainWindow::m_strListModalGHighLineNumber[MainWindow::m_nGModalHighLineNumber]);
                }
            }
            else if (MainWindow::m_strListModalGHighLineNumber.length() == 1) {
                m_nGModalHighLineNumberLast = MainWindow::m_nGModalHighLineNumber;
                IsHighLightModeCode(MainWindow::m_strListModalGHighLineNumber[MainWindow::m_nGModalHighLineNumber]);
            }
        }
    }

    if(MainWindow::m_nPLC_ResponseState == 4 || MainWindow::m_nPLC_State == 0)
    {
        if(m_bHighlight)
        {
            m_bHighlight = false;
            CancelLastHighlight();
        }
    }

    if(MainWindow::m_nPLC_Model != 2 || (MainWindow::m_nPLC_Model == 2 && MainWindow::m_nPLC_State == 4))
    {
        if(ui->tEdit_Code->document()->lineCount() > MainWindow::m_nBreakpointLineNum - 1)
        {
            SetQTextEditHighlight(MainWindow::m_nBreakpointLineNum - 1);
            QTextCursor cursor = ui->tEdit_Code->textCursor();
            int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 行号从0开始，所以需要加1
            if(lineNumber < strlistGCode.length() && lineNumber == m_nCurrentLineNumEnd - 1)
            {
                ui->tEdit_Code->clear();

                for (int i = m_nCurrentLineNumStart; i < m_nCurrentLineNumEnd; i++)
                {
                    ui->tEdit_Code->append(strlistGCode[i]);
                }
                m_nCurrentLineNumStart += 1;
                m_nCurrentLineNumEnd += 1;
            }
        }

    }

    ui->lEdit_Breakpoint_Line_Num->setText(QString("%1").arg(MainWindow::m_nBreakpointLineNum));
}

void Frm_Main::LoadingMDICode()      //加载MDI代码
{
    ui->tEdit_Code->clear();
    qDebug()<<"ui->tEdit_Code ";
    QFile file;
    file.setFileName(MainWindow::m_strMDI_FileName);
    ui->lab_Directory->setText("PROG: MDI.NC");
    if(file.open(QIODevice::ReadOnly))
    {
        QTextStream ioStream(&file);

        ioStream.setCodec(QTextCodec::codecForName("utf-8"));
        ui->tEdit_Code->setText("");
        while(!ioStream.atEnd())
        {
            QString temp;
            temp = ioStream.readLine();
            temp = temp.trimmed();

            ui->tEdit_Code->append(temp);
        }
        file.close();
    }
    QString tEditText = ui->tEdit_Code->toPlainText();
    if(tEditText != NULL)
    {
        SetQTextEditHighlight(0);
    }
    emit LoadingGCodeAgain();

    ui->tEdit_Code->setReadOnly(true);
}

void Frm_Main::EnterEdit_Mode()     //进入编辑模式
{
    ui->tEdit_Code->setReadOnly(false);
    ui->tEdit_Code->setFocus();
    QTextBlock block =  ui->tEdit_Code->document()->findBlockByNumber(0);  //获取移动至哪行
    QTextCursor tc = ui->tEdit_Code->textCursor();
    int Position = block.position();  //获取光标移动位置
    tc.setPosition(Position,QTextCursor::MoveAnchor);  //设置光标移动位置及移动方式
    ui->tEdit_Code->setTextCursor(tc);   //光标移动到指定位置
    m_bEnterEdit = true;
    emit SendPromptInfo(" ");
}

void Frm_Main::SaveExitEdit_Mode()      //退出编辑模式
{
    MDIFileSave();
    ui->tEdit_Code->setReadOnly(true);
    emit LoadingGCodeAgain();
    m_bEnterEdit = false;
    emit SendPromptInfo("加载完成");
}

QString Frm_Main::Sec_To_Time_Str(double sec)
{
    int m_hour(0),m_min(0),m_sec(0);
    m_hour = sec / 3600;
    m_min = (sec-m_hour * 3600) / 60;
    m_sec = sec-m_hour * 3600-m_min * 60;

    QString str_h("00"),str_m("00"),str_s("00");

    if(m_hour < 10)
    {
        str_h = "0" + QString::number(m_hour);
    }
    else {
        str_h = QString::number(m_hour);
    }

    if(m_min < 10)
    {
        str_m = "0" + QString::number(m_min);
    }
    else {
        str_m = QString::number(m_min);
    }

    if(m_sec < 10)
    {
        str_s = "0" + QString::number(m_sec);
    }
    else {
        str_s = QString::number(m_sec);
    }

    return (str_h + ":" + str_m+":" + str_s);
}

void Frm_Main::keyPressEvent(QKeyEvent *event) //键盘按下事件
{

    if(event->key()==Qt::Key_Return)
    {

    }
    return QWidget::keyPressEvent(event);
}

bool Frm_Main::eventFilter(QObject *watched, QEvent *event)
{
    if(m_bEnterEdit)
    {
        if(watched->objectName() == ui->tEdit_Code->objectName())
        {
            if(event->type() == QEvent::KeyPress)
            {
                QKeyEvent *event_Key = static_cast<QKeyEvent*> (event);
                if(event_Key->key() == Qt::Key_A || event_Key->key() == Qt::Key_B ||
                   event_Key->key() == Qt::Key_C || event_Key->key() == Qt::Key_D ||
                   event_Key->key() == Qt::Key_E || event_Key->key() == Qt::Key_F ||
                   event_Key->key() == Qt::Key_G ||
                   event_Key->key() == Qt::Key_H || event_Key->key() == Qt::Key_I ||
                   event_Key->key() == Qt::Key_J || event_Key->key() == Qt::Key_K ||
                   event_Key->key() == Qt::Key_L || event_Key->key() == Qt::Key_M ||
                   event_Key->key() == Qt::Key_N ||
                   event_Key->key() == Qt::Key_O || event_Key->key() == Qt::Key_P ||
                   event_Key->key() == Qt::Key_Q ||
                   event_Key->key() == Qt::Key_R || event_Key->key() == Qt::Key_S ||
                   event_Key->key() == Qt::Key_T ||
                   event_Key->key() == Qt::Key_U || event_Key->key() == Qt::Key_V ||
                   event_Key->key() == Qt::Key_W ||
                   event_Key->key() == Qt::Key_X || event_Key->key() == Qt::Key_Y ||
                   event_Key->key() == Qt::Key_Z)
                {
                    QTextCursor m_textCursor = ui->tEdit_Code->textCursor();
                    int row = m_textCursor.blockNumber();
                    QTextDocument *m_TextDocum = ui->tEdit_Code->document();
                    QString str = m_TextDocum->findBlockByNumber(row).text();
                    if(m_textCursor.columnNumber() > 0)
                    {
                        QChar ch = str.at(m_textCursor.columnNumber() - 1);
                        if(ch != ' ')
                        {
                            ui->tEdit_Code->insertPlainText(" ");
                        }
                    }
                }
            }
        }
    }
    return QWidget::eventFilter(watched,event);
}

void Frm_Main::TDFS_Refresh()   //TDFS数据刷新
{
    ui->lab_Model_Number->setText(MainWindow::m_strNowProgramName);

    ui->lab_Process_Number->setText(QString::number(MainWindow::m_nProcessNumber));
    ui->lab_Process_Number_Total->setText(QString::number(MainWindow::m_nProcessNumberTotal));
    ui->lab_Process_Time->setText(Sec_To_Time_Str(MainWindow::m_dProcessTime));
    ui->lab_Process_Time_Total->setText(Sec_To_Time_Str(MainWindow::m_dProcessTimeTotal));

    if(MainWindow::m_nCutterNumberNow == -1)
    {
         ui->lab_T_Number->setText("");
         ui->lab_Tool->setText("");
    }
    else
    {
        if(m_nCutterNumberLast != MainWindow::m_nCutterNumberNow)
        {
            m_nCutterNumberLast = MainWindow::m_nCutterNumberNow;
            m_CutToolConfig->beginGroup("CutterNumberNow");
            m_CutToolConfig->setValue("m_nCutterNumberNow", m_nCutterNumberLast);
            m_CutToolConfig->endGroup();
            m_CutToolConfig->beginGroup(QString("cutterhead_%1").arg(m_nCutterNumberLast - 1));
            QString _comBoxName = m_CutToolConfig->value("name").toString();
            m_CutToolConfig->endGroup();
            ui->lab_T_Number->setText(QString("%1").arg(m_nCutterNumberLast));
            ui->lab_Tool->setText(_comBoxName);
        }
    }

    ui->lab_D_Number->setText(QString("%1").arg(MainWindow::m_nBladeEdgeNow));              // 当前刀沿    D

    ui->lab_F_SetSpeed->setText(QString("%1").arg(MainWindow::m_dFeedSpeed));               // 目标进给速度

    ui->lab_F_ActualSpeed->setText(QString("%1").arg(MainWindow::m_dActualFeedSpeed));      // 实际进给速度

    ui->lab_F_Percentage->setText(QString("%1%").arg(MainWindow::m_nFeedRate));              // 进给倍率
    ui->lab_F_Percentage->setAlignment(Qt::AlignCenter);

    ui->lab_S_SetSpeed->setText(QString("%1").arg(MainWindow::m_dSpindleSpeed));            // 主轴转速

    ui->lab_S_ActualSpeed->setText(QString("%1").arg(MainWindow::m_dActualSpindleSpeed));   // 主轴实际速度

    ui->lab_S_Percentage->setText(QString("%1%").arg(MainWindow::m_nSpindleRate));           // 进给倍率
    ui->lab_S_Percentage->setAlignment(Qt::AlignCenter);

    ui->progressBar->setMinimum(0);
    ui->progressBar->setMaximum(100);
    if(MainWindow::m_nMaxGCodeNumber < 1)
    {
        MainWindow::m_nMaxGCodeNumber = 1;
    }

    int nProgressValue = 0;
    if(MainWindow::m_nMaxGCodeNumber > 0)
    {
        nProgressValue = MainWindow::m_nGCodeMainDisplayNumber * 100 / MainWindow::m_nMaxGCodeNumber;
    }
    if(nProgressValue < 0)
    {
        nProgressValue = 0;
    }
    else if(nProgressValue > 100)
    {
        nProgressValue = 100;
    }
    ui->progressBar->setValue(nProgressValue);
    ui->progressBar->setAlignment(Qt::AlignRight | Qt::AlignVCenter);                       // 对齐方式
    QPalette Temp;
    Temp.setColor(QPalette::Text,Qt::green);
    ui->progressBar->setPalette(Temp);
}

void Frm_Main::MotorPosRefersh() //电机位置刷新
{
    if(m_nWidgetNumber == 0) //绝对
    {
        if(MainWindow::m_nSysMotorNumber  > 1)
        {
            ui->lab_ABS_X->setText(QString::number(MainWindow::m_dAbsMotorX,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_X->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_X->setText(QString::number(MainWindow::m_dTailMotorX,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_X->setAlignment(Qt::AlignCenter);

            ui->lab_ABS_Z->setText(QString::number(MainWindow::m_dAbsMotorZ,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_Z->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_Z->setText(QString::number(MainWindow::m_dTailMotorZ,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_Z->setAlignment(Qt::AlignCenter);

            ui->lab_ABS_C->setText(QString::number(MainWindow::m_dAbsMotorC,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_C->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_C->setText(QString::number(MainWindow::m_dTailMotorC,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_C->setAlignment(Qt::AlignCenter);

            if(MainWindow::m_nSysMotorNumber  > 2)
            {
                ui->lab_ABS_A->setText(QString::number(MainWindow::m_dAbsMotorA,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_ABS_A->setAlignment(Qt::AlignCenter);

                ui->lab_RemainderMV_A->setText(QString::number(MainWindow::m_dTailMotorA,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_RemainderMV_A->setAlignment(Qt::AlignCenter);

                if(MainWindow::m_nSysMotorNumber  > 3)
                {
                    ui->lab_ABS_Y->setText(QString::number(MainWindow::m_dAbsMotorY,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_ABS_Y->setAlignment(Qt::AlignCenter);

                    ui->lab_RemainderMV_Y->setText(QString::number(MainWindow::m_dTailMotorY,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_RemainderMV_Y->setAlignment(Qt::AlignCenter);

                    if(MainWindow::m_nSysMotorNumber  > 4)
                    {
                        ui->lab_ABS_B->setText(QString::number(MainWindow::m_dAbsMotorB,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_ABS_B->setAlignment(Qt::AlignCenter);

                        ui->lab_RemainderMV_B->setText(QString::number(MainWindow::m_dTailMotorB,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_RemainderMV_B->setAlignment(Qt::AlignCenter);

                        if(MainWindow::m_nSysMotorNumber  > 5)
                        {
                            ui->lab_ABS_U->setText(QString::number(MainWindow::m_dAbsMotorU,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_ABS_U->setAlignment(Qt::AlignCenter);

                            ui->lab_RemainderMV_U->setText(QString::number(MainWindow::m_dTailMotorU,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_RemainderMV_U->setAlignment(Qt::AlignCenter);

                            if(MainWindow::m_nSysMotorNumber  > 6)
                            {
                                ui->lab_ABS_V->setText(QString::number(MainWindow::m_dAbsMotorV,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_ABS_V->setAlignment(Qt::AlignCenter);

                                ui->lab_RemainderMV_V->setText(QString::number(MainWindow::m_dTailMotorV,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_RemainderMV_V->setAlignment(Qt::AlignCenter);

                                if(MainWindow::m_nSysMotorNumber  > 7)
                                {
                                    ui->lab_ABS_W->setText(QString::number(MainWindow::m_dAbsMotorW,'f',MainWindow::m_nCurrentPrecision));
                                    ui->lab_ABS_W->setAlignment(Qt::AlignCenter);

                                    ui->lab_RemainderMV_W->setText(QString::number(MainWindow::m_dTailMotorW,'f',MainWindow::m_nCurrentPrecision));
                                    ui->lab_RemainderMV_W->setAlignment(Qt::AlignCenter);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    else if(m_nWidgetNumber == 1) //相对
    {
        if(MainWindow::m_nSysMotorNumber  > 1)
        {
            ui->lab_ABS_X->setText(QString::number(MainWindow::m_dRelMotorX,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_X->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_X->setText(QString::number(MainWindow::m_dTailMotorX,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_X->setAlignment(Qt::AlignCenter);

            ui->lab_ABS_Z->setText(QString::number(MainWindow::m_dRelMotorZ,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_Z->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_Z->setText(QString::number(MainWindow::m_dTailMotorZ,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_Z->setAlignment(Qt::AlignCenter);

            ui->lab_ABS_C->setText(QString::number(MainWindow::m_dRelMotorC,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_C->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_C->setText(QString::number(MainWindow::m_dTailMotorC,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_C->setAlignment(Qt::AlignCenter);

            if(MainWindow::m_nSysMotorNumber  > 2)
            {
                ui->lab_ABS_A->setText(QString::number(MainWindow::m_dRelMotorA,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_ABS_A->setAlignment(Qt::AlignCenter);

                ui->lab_RemainderMV_A->setText(QString::number(MainWindow::m_dTailMotorA,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_RemainderMV_A->setAlignment(Qt::AlignCenter);

                if(MainWindow::m_nSysMotorNumber  > 3)
                {
                    ui->lab_ABS_Y->setText(QString::number(MainWindow::m_dRelMotorY,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_ABS_Y->setAlignment(Qt::AlignCenter);

                    ui->lab_RemainderMV_Y->setText(QString::number(MainWindow::m_dTailMotorY,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_RemainderMV_Y->setAlignment(Qt::AlignCenter);

                    if(MainWindow::m_nSysMotorNumber  > 4)
                    {
                        ui->lab_ABS_B->setText(QString::number(MainWindow::m_dRelMotorB,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_ABS_B->setAlignment(Qt::AlignCenter);

                        ui->lab_RemainderMV_B->setText(QString::number(MainWindow::m_dTailMotorB,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_RemainderMV_B->setAlignment(Qt::AlignCenter);

                        if(MainWindow::m_nSysMotorNumber  > 5)
                        {
                            ui->lab_ABS_U->setText(QString::number(MainWindow::m_dRelMotorU,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_ABS_U->setAlignment(Qt::AlignCenter);

                            ui->lab_RemainderMV_U->setText(QString::number(MainWindow::m_dTailMotorU,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_RemainderMV_U->setAlignment(Qt::AlignCenter);

                            if(MainWindow::m_nSysMotorNumber  > 6)
                            {
                                ui->lab_ABS_V->setText(QString::number(MainWindow::m_dRelMotorV,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_ABS_V->setAlignment(Qt::AlignCenter);

                                ui->lab_RemainderMV_V->setText(QString::number(MainWindow::m_dTailMotorV,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_RemainderMV_V->setAlignment(Qt::AlignCenter);

                                if(MainWindow::m_nSysMotorNumber  > 7)
                                {
                                    ui->lab_ABS_W->setText(QString::number(MainWindow::m_dRelMotorW,'f',MainWindow::m_nCurrentPrecision));
                                    ui->lab_ABS_W->setAlignment(Qt::AlignCenter);

                                    ui->lab_RemainderMV_W->setText(QString::number(MainWindow::m_dTailMotorW,'f',MainWindow::m_nCurrentPrecision));
                                    ui->lab_RemainderMV_W->setAlignment(Qt::AlignCenter);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    else if(m_nWidgetNumber == 2) //机械
    {
        if(MainWindow::m_nSysMotorNumber  > 1 )
        {
            ui->lab_ABS_X->setText(QString::number(MainWindow::m_dMacMotorX,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_X->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_X->setText(QString::number(MainWindow::m_dTailMotorX,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_X->setAlignment(Qt::AlignCenter);

            ui->lab_ABS_Z->setText(QString::number(MainWindow::m_dMacMotorZ,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_Z->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_Z->setText(QString::number(MainWindow::m_dTailMotorZ,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_Z->setAlignment(Qt::AlignCenter);

            ui->lab_ABS_C->setText(QString::number(MainWindow::m_dMacMotorC,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_ABS_C->setAlignment(Qt::AlignCenter);

            ui->lab_RemainderMV_C->setText(QString::number(MainWindow::m_dTailMotorC,'f',MainWindow::m_nCurrentPrecision));
            ui->lab_RemainderMV_C->setAlignment(Qt::AlignCenter);

            if(MainWindow::m_nSysMotorNumber  > 2 )
            {
                ui->lab_ABS_A->setText(QString::number(MainWindow::m_dMacMotorA,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_ABS_A->setAlignment(Qt::AlignCenter);

                ui->lab_RemainderMV_A->setText(QString::number(MainWindow::m_dTailMotorA,'f',MainWindow::m_nCurrentPrecision));
                ui->lab_RemainderMV_A->setAlignment(Qt::AlignCenter);
                if(MainWindow::m_nSysMotorNumber  > 3 )
                {
                    ui->lab_ABS_Y->setText(QString::number(MainWindow::m_dMacMotorY,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_ABS_Y->setAlignment(Qt::AlignCenter);

                    ui->lab_RemainderMV_Y->setText(QString::number(MainWindow::m_dTailMotorY,'f',MainWindow::m_nCurrentPrecision));
                    ui->lab_RemainderMV_Y->setAlignment(Qt::AlignCenter);
                    if(MainWindow::m_nSysMotorNumber  > 4 )
                    {
                        ui->lab_ABS_B->setText(QString::number(MainWindow::m_dMacMotorB,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_ABS_B->setAlignment(Qt::AlignCenter);

                        ui->lab_RemainderMV_B->setText(QString::number(MainWindow::m_dTailMotorB,'f',MainWindow::m_nCurrentPrecision));
                        ui->lab_RemainderMV_B->setAlignment(Qt::AlignCenter);
                        if(MainWindow::m_nSysMotorNumber  > 5 )
                        {
                            ui->lab_ABS_U->setText(QString::number(MainWindow::m_dMacMotorU,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_ABS_U->setAlignment(Qt::AlignCenter);

                            ui->lab_RemainderMV_U->setText(QString::number(MainWindow::m_dTailMotorU,'f',MainWindow::m_nCurrentPrecision));
                            ui->lab_RemainderMV_U->setAlignment(Qt::AlignCenter);
                            if(MainWindow::m_nSysMotorNumber  > 6 )
                            {
                                ui->lab_ABS_V->setText(QString::number(MainWindow::m_dMacMotorV,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_ABS_V->setAlignment(Qt::AlignCenter);

                                ui->lab_RemainderMV_V->setText(QString::number(MainWindow::m_dTailMotorV,'f',MainWindow::m_nCurrentPrecision));
                                ui->lab_RemainderMV_V->setAlignment(Qt::AlignCenter);
                                if(MainWindow::m_nSysMotorNumber  > 7 )
                                {
                                    ui->lab_ABS_W->setText(QString::number(MainWindow::m_dMacMotorW,'f',MainWindow::m_nCurrentPrecision));
                                    ui->lab_ABS_W->setAlignment(Qt::AlignCenter);

                                    ui->lab_RemainderMV_W->setText(QString::number(MainWindow::m_dTailMotorW,'f',MainWindow::m_nCurrentPrecision));
                                    ui->lab_RemainderMV_W->setAlignment(Qt::AlignCenter);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
void Frm_Main::TimeStart()
{
    timer->start(80);

    qDebug()<<"main触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Main::TimeStop()
{
    timer->stop();
    qDebug()<<"main触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Main::AddControlList()    //添加控件列表
{
    widget_SubPageList << ui->widget_3 << ui->widget_4 << ui->widget_8 << ui->widget_9;

    lab_LargeFontList  << ui->lab_Model_Name << ui->lab_T_Name << ui->lab_F_Name
                       << ui->lab_D_Name  << ui->lab_D_Number  << ui->lab_Model_Number
                       << ui->lab_S_Number    << ui->lab_T_Number   << ui->lab_F_SetSpeed
                       << ui->lab_F_ActualSpeed  << ui->lab_S_SetSpeed   << ui->lab_S_ActualSpeed
                       << ui->lab_Tool << ui->lab_Tool_Name;

    lab_MediumFontList << ui->lab_ABS_Name_X  << ui->lab_ABS_Name_Y << ui->lab_ABS_Name_Z
                       << ui->lab_Process_Number_Name << ui->lab_Process_Number
                       << ui->lab_Process_Time_Name << ui->lab_Process_Time
                       << ui->lab_F_Uint << ui->lab_F_Percentage << ui->lab_S_Name << ui->lab_S_Percentage
                       << ui->lab_Process_Number_Name_2 << ui->lab_Process_Number_Total
                       << ui->lab_Process_Time_Name_2 << ui->lab_Process_Time_Total << ui->lab_Breakpoint_Line_Num;

    if(MainWindow::m_nSysMotorNumber == 3)
    {
        lab_MediumFontList_gray << ui->lab_ABS_X << ui->lab_ABS_Z
                                << ui->lab_RemainderMV_X << ui->lab_RemainderMV_Z;
    }
    else if (MainWindow::m_nSysMotorNumber == 5) {
        lab_MediumFontList_gray << ui->lab_ABS_X << ui->lab_ABS_Y << ui->lab_ABS_Z
                                << ui->lab_RemainderMV_X << ui->lab_RemainderMV_Y << ui->lab_RemainderMV_Z;
    }

    lab_MinorFontList  << ui->lab_ABS_Name_A << ui->lab_ABS_A << ui->lab_RemainderMV_A
                       << ui->lab_ABS_Name_B << ui->lab_ABS_B << ui->lab_RemainderMV_B
                       << ui->lab_ABS_Name_C << ui->lab_ABS_C << ui->lab_RemainderMV_C
                       << ui->lab_ABS_Name_U << ui->lab_ABS_U << ui->lab_RemainderMV_U
                       << ui->lab_ABS_Name_V << ui->lab_ABS_V << ui->lab_RemainderMV_V
                       << ui->lab_ABS_Name_W << ui->lab_ABS_W << ui->lab_RemainderMV_W;


    lab_TitleList << ui->lab_G_Code_Name << ui->lab_Coordinate_Type << ui->label_Remain_Move
                  << ui->lab_model << ui->lab_Process_Inform << ui->lab_Directory
                  << ui->lab_T_F_S;

    line_SpliteList << ui->line_1 << ui->line_2 << ui->line_3 << ui->line_4
                    << ui->line_5 << ui->line_6 << ui->line_7 << ui->line_8
                    << ui->line_9;
}

void Frm_Main::ReadConfigMachine()
{
    m_MachineParam->beginGroup("Machine");

    MainWindow::m_nProcessNumberInit = m_MachineParam->value("MachineNumTotal").toInt();
    MainWindow::m_nProcessNumberTotal = MainWindow::m_nProcessNumberInit;
    MainWindow::m_dProcessTimeTotal   = m_MachineParam->value("MachineTimeTotal").toDouble();
    MainWindow::m_dProcessTimeInit = MainWindow::m_dProcessTimeTotal;

    qDebug() << "this is 读取加工信息";

    qDebug() << "MainWindow::m_dProcessTimeTotal = " << MainWindow::m_dProcessTimeTotal;

    m_MachineParam->endGroup();
}

void Frm_Main::SaveConfigMachine()
{
    m_MachineParam->beginGroup("Machine");

    qDebug() << "this is 保存加工信息";

    QString m_nProcessNumStr = QString::number(MainWindow::m_nProcessNumberTotal);

    m_MachineParam->setValue(QString("MachineNumTotal"),m_nProcessNumStr);

    qDebug() << "this is  MainWindow::m_dProcessTimeTotal = " << MainWindow::m_dProcessTimeTotal;

    QString m_nProcessTimeStr = QString::number(MainWindow::m_dProcessTimeTotal);

    qDebug() << "this is m_nProcessTimeStr = " <<m_nProcessTimeStr;

    m_MachineParam->setValue(QString("MachineTimeTotal"),m_nProcessTimeStr);

    m_MachineParam->endGroup();
}

void Frm_Main::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");

    QString fontName = m_sysParameter->value("fontName").toString();
    m_sysParameter->endGroup();

    m_sysParameter->beginGroup("frm_main");
    MainWindow::m_strLoadFileName = m_sysParameter->value("loadFileName").toString();
    MainWindow::m_strMDI_FileName = m_sysParameter->value("MDIFileName").toString();
    m_sysParameter->endGroup();

    QString panelStyleTemplate = QString("QWidget#%1 { background-color: #f8fbff; border: 1px solid #84afd4; border-radius: 6px; }");
    QString spliteStyle = QString("background-color: #c6d9ec;");
    QString titleBarStyle = QString("color: #ffffff; font-family: %1; font-size: 13pt; font-weight: 600; background-color:#6fa1d6; padding: 3px 8px;")
                                    .arg(fontName);

    QString largeFontStyle = QString("color: #17283b; font-family: %1; font-size: 22pt; font-weight: 600;")
                                    .arg(fontName);
    QString tfsPrimaryStyle = QString("color: #17283b; font-family: %1; font-size: 14pt; font-weight: 600;")
                                    .arg(fontName);
    QString tfsSecondaryStyle = QString("color: #2f3f52; font-family: %1; font-size: 12pt;")
                                    .arg(fontName);
    QString tfsToolTitleStyle = QString("color: #2f3f52; font-family: %1; font-size: 13pt; font-weight: 600;")
                                    .arg(fontName);

    mediumFontStyle = QString("color: #2f3f52; font-family: %1; font-size: 15pt;")
                                    .arg(fontName);

    mediumFontStyle_gray = QString("color: #6f8092; font-family: %1; font-size: 15pt;")
                                    .arg(fontName);

    MinorFontStyle = QString("color: #45617c; font-family: %1; font-size: 13pt;")
                                    .arg(fontName);

    MinorFontStyle_gray = QString("color: #7f90a1; font-family: %1; font-size: 13pt;")
                                    .arg(fontName);
    QString infoNameStyle = QString("color: #5a6f84; font-family: %1; font-size: 12pt; font-weight: 500;")
                                    .arg(fontName);
    QString valueBoxStyle = QString("background-color: #ffffff; border: 1px solid #9fbfe0; border-radius: 6px; color: #17324b; font-family: %1; font-size: 14pt; font-weight: 600; padding: 1px 8px;")
                                    .arg(fontName);
    QString valueBoxLargeStyle = QString("background-color: #ffffff; border: 1px solid #9fbfe0; border-radius: 6px; color: #17324b; font-family: %1; font-size: 18pt; font-weight: 700; padding: 2px 10px;")
                                    .arg(fontName);
    QString valueBoxSmallStyle = QString("background-color: #ffffff; border: 1px solid #9fbfe0; border-radius: 6px; color: #17324b; font-family: %1; font-size: 13pt; font-weight: 600; padding: 1px 8px;")
                                    .arg(fontName);
    QString tagBoxStyle = QString("background-color: #ffffff; border: 1px solid #9fbfe0; border-radius: 6px; color: #244966; font-family: %1; font-size: 13pt; font-weight: 600; padding: 1px 6px;")
                                    .arg(fontName);

    ui->gridLayout_4->setSpacing(8);
    ui->gridLayout_4->setColumnStretch(0, 5);
    ui->gridLayout_4->setColumnStretch(1, 7);
    ui->gridLayout_4->setRowStretch(0, 4);
    ui->gridLayout_4->setRowStretch(1, 6);
    ui->horizontalLayout_6->setSpacing(8);
    ui->horizontalLayout->setSpacing(8);
    ui->horizontalLayout->setContentsMargins(10, 10, 10, 10);
    ui->verticalLayout_5->setSpacing(8);
    ui->verticalLayout_6->setSpacing(8);
    ui->verticalLayout_3->setSpacing(4);
    ui->verticalLayout_4->setSpacing(8);
    ui->verticalLayout_3->setStretch(0, 1);
    ui->verticalLayout_3->setStretch(2, 2);
    ui->verticalLayout_3->setStretch(4, 2);
    ui->verticalLayout_3->setStretch(6, 3);
    ui->verticalLayout_2->setStretch(0, 3);
    ui->verticalLayout_2->setStretch(1, 1);
    ui->verticalLayout_2->setSpacing(2);
    ui->horizontalLayout_7->setContentsMargins(6, 4, 6, 4);
    ui->horizontalLayout_2->setContentsMargins(6, 0, 6, 0);
    ui->gridLayout_3->setContentsMargins(8, 6, 8, 6);
    ui->gridLayout_3->setHorizontalSpacing(10);
    ui->gridLayout_3->setVerticalSpacing(8);
    ui->gridLayout_6->setContentsMargins(10, 4, 10, 4);
    ui->gridLayout_6->setHorizontalSpacing(8);
    ui->gridLayout_6->setVerticalSpacing(4);
    ui->gridLayout_6->setRowMinimumHeight(0, 26);
    ui->gridLayout_6->setRowMinimumHeight(1, 24);
    ui->gridLayout_2->setContentsMargins(10, 4, 10, 4);
    ui->gridLayout_2->setHorizontalSpacing(8);
    ui->gridLayout_2->setVerticalSpacing(4);
    ui->gridLayout_2->setRowMinimumHeight(0, 24);
    ui->gridLayout_2->setRowMinimumHeight(1, 24);
    ui->gridLayout_5->setContentsMargins(10, 4, 10, 2);
    ui->gridLayout_5->setHorizontalSpacing(8);
    ui->gridLayout_5->setVerticalSpacing(4);
    ui->gridLayout_5->setRowMinimumHeight(0, 24);
    ui->gridLayout_5->setRowMinimumHeight(1, 24);
    ui->gridLayout->setContentsMargins(10, 8, 10, 10);
    ui->gridLayout->setHorizontalSpacing(10);
    ui->gridLayout->setVerticalSpacing(8);
    ui->gridLayout_7->setContentsMargins(12, 10, 12, 10);
    ui->gridLayout_7->setHorizontalSpacing(10);
    ui->gridLayout_7->setVerticalSpacing(8);

    for (int i = 0; i < widget_SubPageList.size(); i ++)
        widget_SubPageList.at(i)->setStyleSheet(panelStyleTemplate.arg(widget_SubPageList.at(i)->objectName()));

    for (int i = 0; i < lab_TitleList.size(); i ++)
        lab_TitleList.at(i)->setStyleSheet(titleBarStyle);

    for (int i = 0; i < lab_LargeFontList.size(); i ++)
        lab_LargeFontList.at(i)->setStyleSheet(largeFontStyle);

    for (int i = 0; i < lab_MediumFontList.size(); i ++)
        lab_MediumFontList.at(i)->setStyleSheet(mediumFontStyle);

    for (int i = 0; i < lab_MediumFontList_gray.size(); i ++)
        lab_MediumFontList_gray.at(i)->setStyleSheet(mediumFontStyle_gray);

    for (int i = 0; i < lab_MinorFontList.size(); i ++)
        lab_MinorFontList.at(i)->setStyleSheet(MinorFontStyle);

    for (int i = 0; i < line_SpliteList.size(); i ++)
        line_SpliteList.at(i)->setStyleSheet(spliteStyle);

    ui->lab_model->setText("模式");
    ui->lab_Process_Inform->setText("加工信息");
    ui->lab_Breakpoint_Line_Num->setText("断点行号");
    ui->lab_Tool_Name->setText("刀具名称");
    ui->lab_S_Name->setText("主轴");
    ui->tEdit_model->setStyleSheet(QString("background-color: #ffffff; border: none; color: #2f3f52; font-family: %1; font-size: 14pt; padding: 6px;").arg(fontName));
    ui->tEdit_Code->setStyleSheet(QString("background-color: #ffffff; border: none; color: #17283b; font-family: %1; font-size: 15pt; padding: 8px; selection-background-color: #80cbc4;").arg(fontName));
    ui->lab_G_Code_Name->setAlignment(Qt::AlignCenter);
    ui->lab_Coordinate_Type->setAlignment(Qt::AlignCenter);
    ui->label_Remain_Move->setAlignment(Qt::AlignCenter);
    ui->lab_Directory->setMinimumHeight(34);
    ui->lab_T_F_S->setMinimumHeight(34);
    ui->lab_model->setMinimumHeight(34);
    ui->lab_Process_Inform->setMinimumHeight(34);
    ui->lab_Model_Number->setMinimumHeight(38);
    ui->lab_Tool->setMinimumHeight(26);
    ui->lab_Tool_Name->setMinimumHeight(26);
    ui->lab_T_Name->setStyleSheet(tfsPrimaryStyle);
    ui->lab_D_Name->setStyleSheet(tfsPrimaryStyle);
    ui->lab_F_Name->setStyleSheet(tfsPrimaryStyle);
    ui->lab_S_Number->setStyleSheet(tfsPrimaryStyle);
    ui->lab_T_Number->setStyleSheet(tfsPrimaryStyle);
    ui->lab_D_Number->setStyleSheet(tfsPrimaryStyle);
    ui->lab_F_SetSpeed->setStyleSheet(tfsPrimaryStyle);
    ui->lab_F_ActualSpeed->setStyleSheet(tfsPrimaryStyle);
    ui->lab_S_SetSpeed->setStyleSheet(tfsPrimaryStyle);
    ui->lab_S_ActualSpeed->setStyleSheet(tfsPrimaryStyle);
    ui->lab_Tool_Name->setStyleSheet(tfsToolTitleStyle);
    ui->lab_Tool->setStyleSheet(tfsToolTitleStyle);
    ui->lab_F_Uint->setStyleSheet(tfsSecondaryStyle);
    ui->lab_F_Percentage->setStyleSheet(tfsSecondaryStyle);
    ui->lab_S_Name->setStyleSheet(tfsSecondaryStyle);
    ui->lab_S_Percentage->setStyleSheet(tfsSecondaryStyle);
    ui->lab_Tool_Name->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ui->lab_Tool->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    ui->lab_T_Number->setAlignment(Qt::AlignCenter);
    ui->lab_D_Number->setAlignment(Qt::AlignCenter);
    ui->lab_F_SetSpeed->setAlignment(Qt::AlignCenter);
    ui->lab_F_ActualSpeed->setAlignment(Qt::AlignCenter);
    ui->lab_S_SetSpeed->setAlignment(Qt::AlignCenter);
    ui->lab_S_ActualSpeed->setAlignment(Qt::AlignCenter);
    ui->tEdit_model->setMinimumHeight(120);
    ui->tEdit_Code->setLineWrapMode(QTextEdit::NoWrap);
    ui->tEdit_Code->setCursorWidth(18);   //设置光标大小
    ui->tEdit_Code->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->progressBar->setMinimumHeight(14);
    ui->progressBar->setMaximumHeight(14);
    ui->progressBar->setTextVisible(false);
    ui->progressBar->setStyleSheet("QProgressBar { background-color: #d6e2ef; border: 0px; border-radius: 4px; text-align: center; color: #27496d; } QProgressBar::chunk { background-color: #5bbad2; border-radius: 4px; }");

    ui->lEdit_Breakpoint_Line_Num->setEnabled(false);
    ui->lEdit_Breakpoint_Line_Num->setStyleSheet(QString("background-color:#ffe66d; border: 1px solid #e3bf32; border-radius: 4px; color: #264653; font-family: %1; font-size: 15pt; font-weight: 600;").arg(fontName));
    ui->lEdit_Breakpoint_Line_Num->setAlignment(Qt::AlignCenter);
    ui->lEdit_Breakpoint_Line_Num->setMinimumHeight(36);
    ui->lEdit_Breakpoint_Line_Num->setMinimumWidth(96);

    QList<QLabel*> processNameLabels;
    processNameLabels << ui->lab_Process_Number_Name << ui->lab_Process_Time_Name
                      << ui->lab_Process_Number_Name_2 << ui->lab_Process_Time_Name_2
                      << ui->lab_Breakpoint_Line_Num << ui->lab_Tool_Name << ui->lab_S_Name
                      << ui->lab_F_Uint;
    for (int i = 0; i < processNameLabels.size(); ++i)
        processNameLabels[i]->setStyleSheet(infoNameStyle);

    QList<QLabel*> processValueLabels;
    processValueLabels << ui->lab_Process_Number << ui->lab_Process_Time
                       << ui->lab_Process_Number_Total << ui->lab_Process_Time_Total
                       << ui->lab_Tool << ui->lab_F_Percentage << ui->lab_S_Percentage;
    for (int i = 0; i < processValueLabels.size(); ++i)
        processValueLabels[i]->setStyleSheet(valueBoxSmallStyle);

    QList<QLabel*> tfsValueLabels;
    tfsValueLabels << ui->lab_T_Number << ui->lab_D_Number << ui->lab_F_SetSpeed
                   << ui->lab_F_ActualSpeed << ui->lab_S_SetSpeed << ui->lab_S_ActualSpeed;
    for (int i = 0; i < tfsValueLabels.size(); ++i)
        tfsValueLabels[i]->setStyleSheet(valueBoxStyle);

    QList<QLabel*> tfsTagLabels;
    tfsTagLabels << ui->lab_T_Name << ui->lab_D_Name << ui->lab_F_Name << ui->lab_S_Number;
    for (int i = 0; i < tfsTagLabels.size(); ++i)
        tfsTagLabels[i]->setStyleSheet(tagBoxStyle);

    ui->lab_Model_Name->setStyleSheet(tagBoxStyle);
    ui->lab_Model_Number->setStyleSheet(valueBoxLargeStyle);

    QList<QLabel*> coordNameLabels;
    coordNameLabels << ui->lab_ABS_Name_X << ui->lab_ABS_Name_Y << ui->lab_ABS_Name_Z
                    << ui->lab_ABS_Name_A << ui->lab_ABS_Name_B << ui->lab_ABS_Name_C
                    << ui->lab_ABS_Name_U << ui->lab_ABS_Name_V << ui->lab_ABS_Name_W;
    for (int i = 0; i < coordNameLabels.size(); ++i)
        coordNameLabels[i]->setStyleSheet(tagBoxStyle);

    QList<QLabel*> coordValueLabels;
    coordValueLabels << ui->lab_ABS_X << ui->lab_ABS_Y << ui->lab_ABS_Z << ui->lab_ABS_A << ui->lab_ABS_B
                     << ui->lab_ABS_C << ui->lab_ABS_U << ui->lab_ABS_V << ui->lab_ABS_W
                     << ui->lab_RemainderMV_X << ui->lab_RemainderMV_Y << ui->lab_RemainderMV_Z
                     << ui->lab_RemainderMV_A << ui->lab_RemainderMV_B << ui->lab_RemainderMV_C
                     << ui->lab_RemainderMV_U << ui->lab_RemainderMV_V << ui->lab_RemainderMV_W;
    for (int i = 0; i < coordValueLabels.size(); ++i)
        coordValueLabels[i]->setStyleSheet(valueBoxStyle);
}

void Frm_Main::PresetsProcessParameter()  //预设加工参数
{

}

void Frm_Main::ProgramSearch()  //程序查找
{
    if(MainWindow::m_strLoadFileName != nullptr)
    {
        bool bRet = false;
        QString strFindCode_N = QInputDialog::getText(this, "程序查找", "查找内容", QLineEdit::Normal, "", &bRet);
        if(strFindCode_N != nullptr)
        {
            QFile file;
            file.setFileName(MainWindow::m_strLoadFileName);
            if(file.open(QIODevice::ReadOnly))
            {
                m_nFindCodeRowNumber = 0;
                QTextStream ioStream(&file);
                ioStream.setCodec(QTextCodec::codecForName("utf-8"));
                while(!ioStream.atEnd())
                {
                    QString temp;
                    temp = ioStream.readLine();
                    temp = temp.trimmed();
                    if(temp.indexOf(strFindCode_N) > -1)
                    {
                        break;
                    }
                    m_nFindCodeRowNumber++;
                }
                file.close();
            }
            SetQTextEditHighlight(m_nFindCodeRowNumber);
        }
    }
}

void Frm_Main::SetQTextEditHighlight(int nRow)  //设置文本某行高亮
{
     QTextBlock block =  ui->tEdit_Code->document()->findBlockByNumber(nRow);  //获取移动至哪行
    QTextCursor tc = ui->tEdit_Code->textCursor();
    int Position = block.position();  //获取光标移动位置
    tc.setPosition(Position,QTextCursor::MoveAnchor);  //设置光标移动位置及移动方式
    ui->tEdit_Code->setTextCursor(tc);   //光标移动到指定位置

    QList<QTextEdit::ExtraSelection> extraSelection;
    //高亮配置
    QTextEdit::ExtraSelection line;
    line.format.setBackground(QColor("#4ecb71"));
    line.format.setProperty(QTextFormat::FullWidthSelection, true);
    line.cursor = ui->tEdit_Code->textCursor();
    line.cursor.clearSelection();
    extraSelection.append(line);
    ui->tEdit_Code->setExtraSelections(extraSelection);

    if(nRow > 3)
    {
        if(nRow < MainWindow::m_nMaxGCodeNumber-4)
        {
            QTextBlock block =  ui->tEdit_Code->document()->findBlockByNumber(nRow+5);  //使高亮居中
            QTextCursor tc = ui->tEdit_Code->textCursor();
            int Position = block.position();  //获取光标移动位置
            tc.setPosition(Position,QTextCursor::MoveAnchor);  //设置光标移动位置及移动方式
            ui->tEdit_Code->setTextCursor(tc);   //光标移动到指定位置
        }
        else
        {
            QTextBlock block =  ui->tEdit_Code->document()->findBlockByNumber(nRow);
            QTextCursor tc = ui->tEdit_Code->textCursor();
            int Position = block.position();  //获取光标移动位置
            tc.setPosition(Position,QTextCursor::MoveAnchor);  //设置光标移动位置及移动方式
            ui->tEdit_Code->setTextCursor(tc);   //光标移动到指定位置
        }
    }
    return;
}

void Frm_Main::SetMotorNumber()  //设置轴数
{
    m_sysGeneral->beginGroup("config_6");
    MainWindow::m_nSysMotorNumber  = m_sysGeneral->value("cfg_Data0").toInt();
    m_sysGeneral->endGroup();

    ui->lab_ABS_Name_X->setVisible(true);
    ui->lab_ABS_X->setVisible(true);
    ui->lab_RemainderMV_X->setVisible(true);

    ui->lab_ABS_Name_Y->setVisible(true);
    ui->lab_ABS_Y->setVisible(true);
    ui->lab_RemainderMV_Y->setVisible(true);

    ui->lab_ABS_Name_Z->setVisible(true);
    ui->lab_ABS_Z->setVisible(true);
    ui->lab_RemainderMV_Z->setVisible(true);

    ui->lab_ABS_Name_A->setVisible(true);
    ui->lab_ABS_A->setVisible(true);
    ui->lab_RemainderMV_A->setVisible(true);

    ui->lab_ABS_Name_B->setVisible(true);
    ui->lab_ABS_B->setVisible(true);
    ui->lab_RemainderMV_B->setVisible(true);

    ui->lab_ABS_Name_C->setVisible(true);
    ui->lab_ABS_C->setVisible(true);
    ui->lab_RemainderMV_C->setVisible(true);

    ui->lab_ABS_Name_U->setVisible(true);
    ui->lab_ABS_U->setVisible(true);
    ui->lab_RemainderMV_U->setVisible(true);

    ui->lab_ABS_Name_V->setVisible(true);
    ui->lab_ABS_V->setVisible(true);
    ui->lab_RemainderMV_V->setVisible(true);

    ui->lab_ABS_Name_W->setVisible(true);
    ui->lab_ABS_W->setVisible(true);
    ui->lab_RemainderMV_W->setVisible(true);

    if(MainWindow::m_nSysMotorNumber  < 8)
    {
        ui->lab_ABS_Name_W->setVisible(false);
        ui->lab_ABS_W->setVisible(false);
        ui->lab_RemainderMV_W->setVisible(false);
        if(MainWindow::m_nSysMotorNumber  < 7)
        {
            ui->lab_ABS_Name_V->setVisible(false);
            ui->lab_ABS_V->setVisible(false);
            ui->lab_RemainderMV_V->setVisible(false);
            if(MainWindow::m_nSysMotorNumber  < 6)
            {
                ui->lab_ABS_Name_U->setVisible(false);
                ui->lab_ABS_U->setVisible(false);
                ui->lab_RemainderMV_U->setVisible(false);
                if(MainWindow::m_nSysMotorNumber  < 5)
                {
                    ui->lab_ABS_Name_B->setVisible(false);
                    ui->lab_ABS_B->setVisible(false);
                    ui->lab_RemainderMV_B->setVisible(false);
                    if(MainWindow::m_nSysMotorNumber  < 4)
                    {
                        ui->lab_ABS_Name_Y->setVisible(false);
                        ui->lab_ABS_Y->setVisible(false);
                        ui->lab_RemainderMV_Y->setVisible(false);
                        if(MainWindow::m_nSysMotorNumber  < 3)
                        {
                            ui->lab_ABS_Name_A->setVisible(false);
                            ui->lab_ABS_A->setVisible(false);
                            ui->lab_RemainderMV_A->setVisible(false);
                        }
                    }
                }
            }
        }
    }
}

void Frm_Main::LoadingGCode()      //加载G代码
{
    ui->tEdit_Code->clear();
    strlistGCode.clear();
    m_strLoadFileName = MainWindow::m_strLoadFileName;
    QStringList strDisPlay = m_strLoadFileName.split("/");
    ui->lab_Directory->setText("PROG: " + strDisPlay.last());
    QFile file;
    file.setFileName(m_strLoadFileName);
    QString temp;
    if(file.open(QIODevice::ReadOnly))
    {
        QTextStream ioStream(&file);
        ioStream.setCodec(QTextCodec::codecForName("utf-8"));
        ui->tEdit_Code->setText("");

        while(!ioStream.atEnd())
        {
            temp = ioStream.readLine();
            if(temp.indexOf("\n") > -1)
            {
                temp = temp.replace(QString("\n"), QString(""));
            }
            if(temp.indexOf("\r") > -1)
            {
                temp = temp.replace(QString("\r"), QString(""));
            }
            strlistGCode.append(temp);
        }
        if(strlistGCode.length() == 0)
        {
            strlistGCode.append(" ");
        }
        file.close();
    }
//#ifdef Q_OS_LINUX
//   strlistGCode =  temp.split("\r");
//#endif
//   strlistGCode =  temp.split("\n");

   MergeCopiesFiles(m_strLoadFileName,&strlistGCode);

//    qDebug()<<"m_listCurentFile = "<<m_listCurentFile;

   if(strlistGCode.length() > 0)
   {
       m_nCurrentLineNumStart = 0;
       m_nCurrentLineNumEnd = strlistGCode.length() > 1000 ?  1000 : strlistGCode.length();
       MainWindow::m_nMaxGCodeNumber = strlistGCode.length();

       for (int i = 0; i < m_nCurrentLineNumEnd; i++)
       {
           ui->tEdit_Code->append(strlistGCode[i]);
       }
   }

   ui->tEdit_Code->setFocus();
   ui->tEdit_Code->moveCursor(QTextCursor::Start);

//    m_strLastHighLightModeCode = "";
//    //解析模态G代码列表
//    m_lsModeCode.clear();
//    ui->tEdit_model->clear();
//    QStringList listTemp;

//    m_lsModeCode = MainWindow::m_StrListGCodeMode;

//    qDebug()<< "m_lsModeCode = " << m_lsModeCode;
//    int number = 0;
//    int maxline = m_lsModeCode.length() > 20 ? 6 : 4;
//    for (int i = 0; i < m_lsModeCode.length(); i++)
//    {
//        if(number < maxline)
//        {
//            QString write = m_lsModeCode[i] + " ";
//            ui->tEdit_model->insertPlainText(write);
//            number++;
//        }
//        else
//        {
//            QString write = m_lsModeCode[i] + " ";
//            ui->tEdit_model->append(write);
//            number = 0;
//        }
//    }
}
void Frm_Main::MergeCopiesFiles(QString filePath,QStringList* listCopiesFiles)   // 合并副本文件
{
    QFile file;
    QStringList listSavePath = filePath.split(".");
    file.setFileName(listSavePath[0] + ".HMF");
    QStringList m_listLineNum;
    QStringList m_listMode;
    QStringList m_listText;

    QFileInfo fileinfo(listSavePath[0] + ".HMF");
    if(fileinfo.isFile())
    {
        if(file.open(QIODevice::ReadOnly))
        {
            QTextStream ioStream(&file);
            ioStream.setCodec(QTextCodec::codecForName("utf-8"));
            QString temp;
            QStringList ListTemp;
            while(!ioStream.atEnd())
            {
                temp = ioStream.readLine();
                if(temp.indexOf("\n") > -1)
                {
                    temp = temp.replace(QString("\n"), QString(""));
                }
                if(temp.indexOf("\r") > -1)
                {
                    temp = temp.replace(QString("\r"), QString(""));
                }
                ListTemp.append(temp);
            }
            file.close();

            for (int i = 0; i < ListTemp.length(); i++)
            {
                if(ListTemp[i].indexOf("./_") > -1)
                {
                    QStringList ListTemp_1 =  ListTemp[i].split("./_");
                    if(ListTemp_1.length() == 3)
                    {
                        m_listLineNum.append(ListTemp_1[0]);
                        m_listMode.append(ListTemp_1[1]);
                        m_listText.append(ListTemp_1[2]);
                    }
                    else
                    {
                        qDebug()<<"文件副本异常main ListTemp_1 " << ListTemp_1;
                        emit SendPromptInfo("文件副本异常");
                    }
                }
            }
        }
        if(m_listLineNum.length() > 0)
        {
            for (int i = 0; i < m_listLineNum.length(); i++)
            {
                if(m_listText[i].indexOf("\n") > -1)
                {
                    m_listText[i] = m_listText[i].replace(QString("\n"), QString(""));
                }
                if(m_listText[i].indexOf("\r") > -1)
                {
                    m_listText[i] = m_listText[i].replace(QString("\r"), QString(""));
                }
                if(m_listMode[i] == "1")
                {
                    qDebug()<<"m_listLineNum[i].toInt() = " <<m_listLineNum[i].toInt();
                    listCopiesFiles->removeAt(m_listLineNum[i].toInt());
                }
                else if(m_listMode[i] == "2")
                {
                    listCopiesFiles->replace(m_listLineNum[i].toInt(),m_listText[i]);
                }
                else if(m_listMode[i] == "3")
                {
                    listCopiesFiles->insert(m_listLineNum[i].toInt(),m_listText[i]);
                }
            }
        }
    }
}
void Frm_Main::setPosControlColor()
{
    if(MainWindow::m_nSysMotorNumber == 3)
    {
        if(MainWindow::m_nStartPitchFlag == false)
        {
            if(MainWindow::m_nGoHomeStatus[0] == 1)
            {
                ui->lab_ABS_X->setStyleSheet(mediumFontStyle);
                ui->lab_RemainderMV_X->setStyleSheet(mediumFontStyle);
            }
            if (MainWindow::m_nGoHomeStatus[2] == 1)
            {
                ui->lab_ABS_Z->setStyleSheet(mediumFontStyle);
                ui->lab_RemainderMV_Z->setStyleSheet(mediumFontStyle);
            }
        }
        else
        {
            ui->lab_ABS_X->setStyleSheet(mediumFontStyle_gray);
            ui->lab_RemainderMV_X->setStyleSheet(mediumFontStyle_gray);
            ui->lab_ABS_Z->setStyleSheet(mediumFontStyle_gray);
            ui->lab_RemainderMV_Z->setStyleSheet(mediumFontStyle_gray);
        }

    }
    else if(MainWindow::m_nSysMotorNumber == 5)
    {
        if(MainWindow::m_nStartPitchFlag == true)
        {
            if(MainWindow::m_nGoHomeStatus[0] == 1)
            {
                ui->lab_ABS_X->setStyleSheet(mediumFontStyle);
                ui->lab_RemainderMV_X->setStyleSheet(mediumFontStyle);
            }
            if(MainWindow::m_nGoHomeStatus[1] == 1)
            {
                ui->lab_ABS_Y->setStyleSheet(mediumFontStyle);
                ui->lab_RemainderMV_Y->setStyleSheet(mediumFontStyle);
            }
            if (MainWindow::m_nGoHomeStatus[2] == 1)
            {
                ui->lab_ABS_Z->setStyleSheet(mediumFontStyle);
                ui->lab_RemainderMV_Z->setStyleSheet(mediumFontStyle);
            }
            if (MainWindow::m_nGoHomeStatus[3] == 1)
            {
                ui->lab_ABS_A->setStyleSheet(mediumFontStyle);
                ui->lab_RemainderMV_A->setStyleSheet(mediumFontStyle);
            }
            if (MainWindow::m_nGoHomeStatus[4] == 1)
            {
                ui->lab_ABS_C->setStyleSheet(mediumFontStyle);
                ui->lab_RemainderMV_C->setStyleSheet(mediumFontStyle);
            }
        }
        else
        {
            ui->lab_ABS_X->setStyleSheet(mediumFontStyle_gray);
            ui->lab_RemainderMV_X->setStyleSheet(mediumFontStyle_gray);
            ui->lab_ABS_Y->setStyleSheet(mediumFontStyle_gray);
            ui->lab_RemainderMV_Y->setStyleSheet(mediumFontStyle_gray);
            ui->lab_ABS_Z->setStyleSheet(mediumFontStyle_gray);
            ui->lab_RemainderMV_Z->setStyleSheet(mediumFontStyle_gray);
            ui->lab_ABS_A->setStyleSheet(mediumFontStyle_gray);
            ui->lab_RemainderMV_A->setStyleSheet(mediumFontStyle_gray);
            ui->lab_ABS_C->setStyleSheet(mediumFontStyle_gray);
            ui->lab_RemainderMV_C->setStyleSheet(mediumFontStyle_gray);
        }
    }
}

void Frm_Main::JumpSegments() //跳段
{
    if(MainWindow::PMAC_IsConnect && MainWindow::m_nPLC_State != 0)
    {
        emit SendPromptInfo("请复位后再跳段G代码");
        return ;
    }

    if(MainWindow::m_nPLC_Model == 2)
    {
        emit SendPromptInfo("MDI不能跳段");
        return ;
    }

    bool bRet = false;
    QString text = QInputDialog::getText(this, "跳段","跳段行号", QLineEdit::Normal, "", &bRet);
    text = text.trimmed();

    bool isInt;
    text.toInt(&isInt);
    if(!isInt)
    {
        emit SendPromptInfo("请输入整数跳段");
        return ;
    }

    if (bRet && !text.isEmpty())
    {
        if(text.toInt() < 1)
        {
            emit SendPromptInfo("请输入一个大于0的数字跳段,请重新输入");
            return ;
        }

        if(text.toInt() > MainWindow::m_nMaxGCodeNumber + 1)
        {
            emit SendPromptInfo("输入值超当前G代码行数上限,请重新输入");
            return ;
        }

        if(text.toInt() + 1000 < MainWindow::m_nMaxGCodeNumber)
        {
            m_nCurrentLineNumStart += text.toInt();
            m_nCurrentLineNumEnd += text.toInt();

            ui->tEdit_Code->clear();

            for (int i = m_nCurrentLineNumStart; i < m_nCurrentLineNumEnd; i++)
            {
                ui->tEdit_Code->append(strlistGCode[i]);
            }
        }
        else
        {
            SetQTextEditHighlight(text.toInt());
        }
        QString send = QString("M300 = %1").arg(text.toInt() - 1);
        emit SendData(send.toLatin1(),"PMAC_CommMain");
    }
    return ;
}

void Frm_Main::CancelLastHighlight()  // 取消前一次高亮
{
    for (int i = 0; i < m_strListHighModeGLast.size(); ++i)   // 取消前一次高亮
    {
        QTextDocument *document = ui->tEdit_model->document();
        QTextCursor highlight_cursor(document);
        QTextCursor cursor(document);
        //开始
        cursor.beginEditBlock();
        QTextCharFormat color_format(highlight_cursor.charFormat());
        color_format.setForeground(Qt::black);
        while (!highlight_cursor.isNull() && !highlight_cursor.atEnd())
        {
            //查找指定的文本，匹配整个单词
            highlight_cursor = document->find(m_strListHighModeGLast[i], highlight_cursor, QTextDocument::FindWholeWords);
            if (!highlight_cursor.isNull())
            {
                //qDebug()<<"取消高亮" << m_strListHighModeGLast[i];
                highlight_cursor.mergeCharFormat(color_format);
            }
        }
        cursor.endEditBlock();
    }
    m_strListHighModeGLast.clear();
}

void Frm_Main::IsHighLightModeCode(QStringList strList)   //是否高亮模态G代码
{
    if(strList.length() > 0)
    {
        CancelLastHighlight();
        for (int i = 0; i < strList.length(); ++i)
        {
            QString strModeG = "";
            if(strList[i].indexOf(".") > -1)   //模态G补0
            {
                int i = strList[i].indexOf(".");
                if(i < 2)
                {
                    strModeG = "G0" + strList[i];
                }
                else
                {
                    strModeG = "G" + strList[i];
                }
            }
            else
            {
                if(strList[i].length() < 2)
                {
                    strModeG = "G0" + strList[i];
                }
                else
                {
                    strModeG = "G" + strList[i];
                }
            }

            QTextDocument *document = ui->tEdit_model->document();
            QTextCursor highlight_cursor(document);
            QTextCursor cursor(document);
            //开始
            cursor.beginEditBlock();
            QTextCharFormat color_format(highlight_cursor.charFormat());
            color_format.setForeground(Qt::green);
            while (!highlight_cursor.isNull() && !highlight_cursor.atEnd())
            {
                //查找指定的文本，匹配整个单词
                highlight_cursor = document->find(strModeG, highlight_cursor, QTextDocument::FindWholeWords);
                if (!highlight_cursor.isNull())
                {
                    m_strListHighModeGLast.append(strModeG);
                    highlight_cursor.mergeCharFormat(color_format);
                    if(!m_bHighlight)
                    {
                        m_bHighlight = true;
                    }
                }
            }
            cursor.endEditBlock();
        }
    }
}
