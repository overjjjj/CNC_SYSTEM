#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QElapsedTimer>
#include <QAbstractItemView>
#include <QFrame>
#include <QHeaderView>
#include <QTableView>
#include <QTableWidget>
#include <QTreeView>
#include <QVBoxLayout>

double MainWindow::m_dMacMotorX = 0.00;//X轴机械坐标
double MainWindow::m_dMacMotorY = 0.00;//Y轴机械坐标
double MainWindow::m_dMacMotorZ = 0.00;//Z轴机械坐标
double MainWindow::m_dMacMotorA = 0.00;//A轴机械坐标
double MainWindow::m_dMacMotorB = 0.00;//B轴机械坐标
double MainWindow::m_dMacMotorC = 0.00;//C轴机械坐标
double MainWindow::m_dMacMotorU = 0.00;//U轴机械坐标
double MainWindow::m_dMacMotorV = 0.00;//V轴机械坐标
double MainWindow::m_dMacMotorW = 0.00;//W轴机械坐标

double MainWindow::m_dAbsMotorX = 0.00;//X轴绝对坐标
double MainWindow::m_dAbsMotorY = 0.00;//Y轴绝对坐标
double MainWindow::m_dAbsMotorZ = 0.00;//Z轴绝对坐标
double MainWindow::m_dAbsMotorA = 0.00;//A轴绝对坐标
double MainWindow::m_dAbsMotorB = 0.00;//B轴绝对坐标
double MainWindow::m_dAbsMotorC = 0.00;//C轴绝对坐标
double MainWindow::m_dAbsMotorU = 0.00;//U轴绝对坐标
double MainWindow::m_dAbsMotorV = 0.00;//V轴绝对坐标
double MainWindow::m_dAbsMotorW = 0.00;//W轴绝对坐标

double MainWindow::m_dRelMotorX = 0.00;//X轴相对坐标
double MainWindow::m_dRelMotorY = 0.00;//Y轴相对坐标
double MainWindow::m_dRelMotorZ = 0.00;//Z轴相对坐标
double MainWindow::m_dRelMotorA = 0.00;//A轴相对坐标
double MainWindow::m_dRelMotorB = 0.00;//B轴相对坐标
double MainWindow::m_dRelMotorC = 0.00;//C轴相对坐标
double MainWindow::m_dRelMotorU = 0.00;//U轴相对坐标
double MainWindow::m_dRelMotorV = 0.00;//V轴相对坐标
double MainWindow::m_dRelMotorW = 0.00;//W轴相对坐标

double MainWindow::m_dTailMotorX = 0.00;//X轴余程
double MainWindow::m_dTailMotorY = 0.00;//Y轴余程
double MainWindow::m_dTailMotorZ = 0.00;//Z轴余程
double MainWindow::m_dTailMotorA = 0.00;//A轴余程
double MainWindow::m_dTailMotorB = 0.00;//B轴余程
double MainWindow::m_dTailMotorC = 0.00;//C轴余程
double MainWindow::m_dTailMotorU = 0.00;//U轴余程
double MainWindow::m_dTailMotorV = 0.00;//V轴余程
double MainWindow::m_dTailMotorW = 0.00;//W轴余程

double MainWindow::m_dFeedSpeed = 0.00;           // F进给速度
double MainWindow::m_dActualFeedSpeed = 0.00;     // F实际进给速度
double MainWindow::m_dSpindleSpeed = 0.00;        // 主轴转速
double MainWindow::m_dActualSpindleSpeed = 0.00;  // 主轴实际速度
double MainWindow::m_dProcessTime = 0.00;         // 加工时间
double MainWindow::m_dProcessTimeLast = 0.00;       //上次读取加工时间
double MainWindow::m_dProcessTimeInit = 0.00;     // 每次加工完成加工时间
double MainWindow::m_dProcessTimeTotal = 0.00;    // 总共加工时间
double MainWindow::m_dUnitLenght = 0.00;          // 长度单位

int MainWindow::m_nFeedRate = 0;                  // F进给倍率
int MainWindow::m_nSpindleRate = 0;               // 主轴倍率
int MainWindow::m_nMainWidghtNow = 0;
int MainWindow::m_nWidghtIndexNow = 0;
int MainWindow::m_nWidghtIndexLast= 0;
int MainWindow::m_nPMAC_COMM_WidghtNow = -1;
//int MainWindow::m_nSystemAxesNumber= 3 ;
int MainWindow::m_nCutterNumberNow = -1;        // 当前刀具号
int MainWindow::m_nBladeEdgeNow = -1;           // 当前刀沿
int MainWindow::m_nMaxLineCodeNC = 100000;      // NC代码允许最大行数 默认100000
int MainWindow::m_nCurrentPrecision = 3;        // 当前精度 默认3
int MainWindow::m_nGCodeCurrentRunNumber = 0;   // G代码当前运行行号
int MainWindow::m_nGCodeMainDisplayNumber = 0;  // G代码主界面显示行号
int MainWindow::m_nProcessNumber = 0;           // 加工数量
int MainWindow::m_nProcessNumberInit = 0;           // 开机时加工数量
int MainWindow::m_nProcessNumberTotal = 0;      // 总加工数量
int MainWindow::m_nProcessNumberLast = 0;      // 总加工数量
int MainWindow::m_nSysMotorNumber = 0;          // 加工数量
int MainWindow::m_nGCodeProgramWay = 0;         // G代码编程方式 0 直径 1半径
int MainWindow::m_nSubroutineM303Now = 1;       //
int MainWindow::m_nSubroutineM304Now = -1;      //
int MainWindow::m_nSubroutineM305Now = -1;      //
int MainWindow::m_nSubroutineM306Now = -1;      //
int MainWindow::m_nSubroutineM303Last = 1;      //
int MainWindow::m_nSubroutineM304Last = -1;      //
int MainWindow::m_nSubroutineM305Last = -1;         //
int MainWindow::m_nSubroutineM306Last = -1;         //
int MainWindow::m_nGModalHighLineNumber = 0;       // 模态G代码高亮行号
int MainWindow::m_nSingleStage = 0;                // P5107
int MainWindow::m_nInPlaceSignal = 0;              // M5175 在位信号
int MainWindow::m_nBreakpointLineNum = 1;       // 断点行号
int MainWindow::m_nJumpModaRunningNumber = 1;  // 跳段模式运行行号

int MainWindow::m_SendCountDraw = 0;             //发送绘图列表次数

int MainWindow::m_nPLC_Model = -1;              // PLC系统模式
int MainWindow::m_nPLC_State = -1;              // PLC系统状态
int MainWindow::m_nPLC_ResponseState = -1;      // PLC响应状态
int MainWindow::m_nMaxGCodeNumber = 0;          // G代码最大行号
int MainWindow::m_nSysAxisInitNumber = 0;       // 系统轴参数初始化轴号

qint32 MainWindow::m_nPanelLight_1 = 0;         // 面板灯——1
qint32 MainWindow::m_nPanelLight_2 = 0;         // 面板灯——2
qint32 MainWindow::m_nIO_IN = 0;                // IO输入
qint32 MainWindow::m_nIO_OUT = 0;               // IO输出

qint32 MainWindow::m_nMotorStatus1_1 = 0;        // 电机状态——1_1
qint32 MainWindow::m_nMotorStatus2_1 = 0;        // 电机状态——2_1
qint32 MainWindow::m_nMotorStatus3_1 = 0;        // 电机状态——3_1
qint32 MainWindow::m_nMotorStatus4_1 = 0;        // 电机状态——4_1
qint32 MainWindow::m_nMotorStatus5_1 = 0;        // 电机状态——5_1
qint32 MainWindow::m_nMotorStatus6_1 = 0;        // 电机状态——6_1
qint32 MainWindow::m_nMotorStatus7_1 = 0;        // 电机状态——7_1
qint32 MainWindow::m_nMotorStatus8_1 = 0;        // 电机状态——8_1
qint32 MainWindow::m_nMotorStatus9_1 = 0;        // 电机状态——9_1

qint32 MainWindow::m_nMotorStatus1_2 = 0;        // 电机状态——1_2
qint32 MainWindow::m_nMotorStatus2_2 = 0;        // 电机状态——2_2
qint32 MainWindow::m_nMotorStatus3_2 = 0;        // 电机状态——3_2
qint32 MainWindow::m_nMotorStatus4_2 = 0;        // 电机状态——4_2
qint32 MainWindow::m_nMotorStatus5_2 = 0;        // 电机状态——5_2
qint32 MainWindow::m_nMotorStatus6_2 = 0;        // 电机状态——6_2
qint32 MainWindow::m_nMotorStatus7_2 = 0;        // 电机状态——7_2
qint32 MainWindow::m_nMotorStatus8_2 = 0;        // 电机状态——8_2
qint32 MainWindow::m_nMotorStatus9_2 = 0;        // 电机状态——9_2

qint32 MainWindow::m_nMessageStatus = 0;         // 报警状态
qint32 MainWindow::m_nOverallStatus = 0;         // 全局状态
qint32 MainWindow::m_nAxisX_P2100 = 0;          // X轴交互变量P2100
qint32 MainWindow::m_nAxisX_P2101 = 0;          // X轴交互变量P2101
qint32 MainWindow::m_nAxisZ_P2300 = 0;          // Z轴交互变量P2300
qint32 MainWindow::m_nAxisZ_P2301 = 0;          // Z轴交互变量P2301
qint32 MainWindow::m_nCoordinates_P2800 = 0;          // 坐标系交互变量P2400
qint32 MainWindow::m_nCoordinates_P2801 = 0;          // 坐标系轴交互变量P2401

qint32 MainWindow::m_nMainAxis_P2400 = 0;          // 工件主轴交互变量P2400
qint32 MainWindow::m_nMainAxis_P2401 = 0;          // 工件主轴交互变量P2401
qint32 MainWindow::m_nMainAxis_P2500 = 0;          // 刀具主轴1交互变量P2500
qint32 MainWindow::m_nMainAxis_P2501 = 0;          // 刀具主轴1交互变量P2501
qint32 MainWindow::m_nMainAxis_P2600 = 0;          // 刀具主轴2交互变量P2600
qint32 MainWindow::m_nMainAxis_P2601 = 0;          // 刀具主轴2交互变量P2601


QString MainWindow::m_strWidghtNameNow = " ";
QString MainWindow::m_strLoadFileName = "";
QString MainWindow::m_strLastAutoFilePath = "";
QString MainWindow::m_strMDI_FileName = "";
QString MainWindow::m_strNowProgramName = "0000000";  //当前程序名
QString MainWindow::m_strDatabaseAlarmText = "";  //数据库报警文本
QString MainWindow::m_strGraphics = "";           //画图空跑坐标数据
QString MainWindow::m_strMainCoordinateTypeLast = "绝对";           //位置主界面上一次坐标名称

QStringList MainWindow::m_listMessage;  //报警链表
QList<PL_ToolOffset> MainWindow::g_ToolOffset;      //刀偏记录

bool MainWindow::m_bWidghtIndexChange = false;
bool MainWindow::PMAC_IsConnect = false;
bool MainWindow::m_bControllerOnline = false;
bool MainWindow::m_bPMAC_Reconnect = false;
bool MainWindow::m_bPMAC_InCommunication = false;
bool MainWindow::m_bSerial_SendFlag = false;
bool MainWindow::m_bSysAdvancedDebuging = false;
bool MainWindow::m_bDatabaseAlarm = false;         // 数据库报警
bool MainWindow::m_bSerialConnectSuccess = false;  // 串口连接成功
bool MainWindow::m_bMainNumbeInit = true;          // 主界面行号初始化
bool MainWindow::m_bEnterMDI_Mode = false;         // 是否进入MDI模式
bool MainWindow::m_bSysAxisParameterInit = false;  // 系统轴参数初始化
bool MainWindow::m_bSysPitchCompInit = false;      // 螺距补偿初始化
bool MainWindow::g_StartToPMAC_CmdFlag = false;    // 螺距补偿指令下发开启标识
bool MainWindow::m_bGraphicsOptBtnUnfold = false;  // 图形操作按钮展开
bool MainWindow::m_bMainRelBtnUnfold = false;      // 位置主界面相对按钮展开
bool MainWindow::m_bMDIBtnUnfold = false;          // 位置主界面MDI按钮展开
bool MainWindow::m_bJumpSegmentsOpen = false;      // 跳段功能启用



int MainWindow::m_CPL = Manuf_Level;                //权限级别(当前默认为制造商)

QString MainWindow::m_StrCPL = "";                   //权限名称

bool MainWindow::m_Pitch_LoadFlag = false;   //螺补加载标识（false：f非螺补加载；true：螺补加载）

int MainWindow::m_CurTDRow = 0;

int MainWindow::m_nGoHomeStatus[5] = {0,0,0,0,0};             //轴回零状态(0:X,1:Y,2:Z,3:A,4:C)

bool MainWindow::m_nStartPitchFlag = false;      //下载螺补之后未执行回零标识（true:未执行回零，坐标灰色；false: 已执行回零并且Mx45为1，坐标为黑色）

uchar MainWindow::m_uKeyStatus_Fx[28] = {0,};       //F1~F28按键状态

uchar MainWindow::m_uKeyStatus_Dir[4] = {0,};       //Up Left Right Dowm

uchar MainWindow::m_uKeyStatus_Page[2] = {0,};      //PageUp PageDown

uchar MainWindow::m_uKeyStatus_Space = 0;        //Space

uchar MainWindow::m_uKeyStatus_BackSpace = 0;        //BackSpace

uchar MainWindow::m_uKeyStatus_Del = 0;          //Delete

uchar MainWindow::m_uKeyStatus_Tab = 0;          //Tab

QStringList MainWindow::m_StrListGCodeMode;     //模态G代码列表

QList<QStringList> MainWindow::m_strListModalGHighLineNumber; // 高亮模态G代码行号

MyLogThread *MainWindow::m_LogThread = nullptr;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    /*
     * 编写人员：张军委
    */
    //注册自定义结构体，（不注册自定义的结构体，无法在信号槽中传输，必须在信号槽之前定义）
    qRegisterMetaType<UART_MISO>("UART_MISO");

    this->installEventFilter(this);

    MyGlobalValDef::m_KeyVal_App_PMAC.FeedRatio = 0;
    MyGlobalValDef::m_KeyVal_App_PMAC.MainAxesRatio = 50;

    /*
     * 结束
    */
    m_MyOperationLog = new MyOperationLog(this);
    connect(this,SIGNAL(SendButtonActionLogSignal(QString,int)),m_MyOperationLog,SLOT(WriteButtonActionLog(QString,int)));

    connect(this,SIGNAL(SendButtonActionLogSignal(QString,int)),this,SLOT(WriteButtonActionLog(QString,int)));

    AddControlList();

    timer = new QTimer(this);
//    Tcpclient = new QTcpSocket(this);
    if (QSqlDatabase::contains("MyDataBase"))
    {
        database = QSqlDatabase::database("MyDataBase");
        database.close();
    }
    else
    {
        database = QSqlDatabase::addDatabase("QSQLITE","MyDataBase");
        database.setDatabaseName("MyDataBase.db");
        database.close();
    }

    connect(timer,&QTimer::timeout,this,[=](){WriteNumber();});
    PageInitialize();  //页面初始化
    ChangeChooseBtnName(m_nWidghtIndexNow);  //选择初始按钮数组
    m_strWidghtNameNow = "主界面";
    ui->stackedWidget->setCurrentWidget(MainWidght[0]);

    emit m_MainTimeStart[m_nWidghtIndexNow]();
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_OffestConfig =new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);

    //m_WorkOffConfig =new QSettings("./system/OffestConfig.ini",QSettings::IniFormat);

    SetPageBackground();   //设置页面背景
    ChangeRightButtonColor(1);
//    setWindowTitle("AL");
    setWindowFlags(Qt::FramelessWindowHint);
    setAppSize(0);

    m_MessageBox = new MyMessageBox(this);
    mySerialPort = new SerialThread();
    mySerialPort->startThread();

    myNCJudgeThread = new MyNCJudgeThread();

    myNCTranslTHread = new MyNCTranslTHread();

    /*
     * 编写人员：张军委
     */
//    connect(mySerialPort,SIGNAL(sendData_03(UART_MISO)),this,SLOT(revcData_03(UART_MISO)),Qt::QueuedConnection);

//    connect(mySerialPort,SIGNAL(sendData_ChangeFun(QString)),this,SLOT(revChangeFun(QString)),Qt::QueuedConnection);

    connect(mySerialPort,SIGNAL(sendData_03(UART_MISO)),this,SLOT(revcData_03(UART_MISO)));

    connect(mySerialPort,SIGNAL(sendData_ChangeFun(QString)),this,SLOT(revChangeFun(QString)));

     //(this,SIGNAL(sendAppToPMAC_Signal()),this,SLOT(sendAppToPMAC()),Qt::QueuedConnection);

    // connect(this,SIGNAL(sendAppToPMACByRatio()),this,SLOT(revAppToPMACByRatio()),Qt::QueuedConnection);

    connect(this,SIGNAL(sendWarning(QString)),this,SLOT(revWarning(QString)));
    /*
     * 结束
     */

//    myTcpThread = new TcpThread();
//    myTcpThread->startThread();
//    connect(myTcpThread, SIGNAL(recvDataSignal(QString)),this,SLOT(ParseTcpRecvData(QString)));
//    connect(myTcpThread, SIGNAL(sendDataSignal(QString)),this,SLOT(ParseTcpRecvData(QString)));
    timer->start(10);
//  timer->start(10);
//  m_bParameterInit = false;

    MainWindow::m_LogThread = new MyLogThread();
    MainWindow::m_LogThread->startThread();

    QTimer::singleShot(0, this, [this]() {
        TCP_IP_Connection();
        if (PMAC_IsConnect)
        {
            m_bParameterInit = true;
            ParameterInitialization();
            GCodePreproces();   //G代码预处理
        }
        else
        {
            m_bParameterInit = false;
            m_bGCodePreprocesFinish = true;
            RecvPromptInfo("控制器未连接，已进入离线界面");
        }
    });
}

MainWindow::~MainWindow()
{
    mySerialPort->exitThread();
    delete ui;
}

void MainWindow::setAppSize(int remainH)
{
    ui->lab_Widght_Name_Now->setAlignment(Qt::AlignCenter);
    ui->lab_Widght_Name_Second->setAlignment(Qt::AlignCenter);
    ui->verticalLayout_3->addWidget(ui->lab_PromptBox);
    this->setFixedSize(1024, 768);

//    //首先获取屏幕尺寸信息
//    QDesktopWidget *deskTopWidget = QApplication::desktop();
//    QRect deskRect = deskTopWidget->availableGeometry(this);
//    //设置程序尺寸(我的界面需要适应高度)
//    int titleBarH = style()->pixelMetric(QStyle::PM_TitleBarHeight); 	// 获取标题栏高度(WIndow自带)
//    int appH = deskRect.height() - remainH /*-  titleBarH*/;
////    int appW = appH*this->width() / this->height();	//根据软件的宽高比例
//    int appW = deskRect.width();
//    if(appW > 1920)
//    {
//        this->resize(1920,1080);
//    }
//    else
//    {
//        this->setFixedSize(appW, appH);  		//注意：此处设置的高度是不包含标题栏
//        setGeometry((deskRect.width() - appW) / 2, 0/*remainH / 2 + titleBarH*/, appW-1, appH-1);	//设置程序窗体在桌面的显示位置
//    }
}

void MainWindow::WriteNumber()
{
    if(PMAC_IsConnect && !m_bControllerOnline)
    {
        m_nControllerPendingTick++;
        if(m_nControllerPendingTick >= 1000)
        {
            PMAC_IsConnect = false;
            m_bControllerOnline = false;
            m_nControllerPendingTick = 0;
            if(myTcpThread != nullptr)
            {
                myTcpThread->disconnectServer();
            }
            SetConnectionState(false);
            return;
        }
    }
    else
    {
        m_nControllerPendingTick = 0;
    }

    if(m_bParameterInit && PMAC_IsConnect)
    {
        QString temp = "CLOSE P2101 P2301 P2801 P2401 P2501 P2601";  //回复超过1400添加续包指令
        TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,777);

        if(m_bInitAxisRestartDataSendFinish && m_nAxisX_P2101 == 1032195 && m_nAxisZ_P2301 == 1032195)
        {
            m_bInitAxisRestartDataSendFinish = false;
            emit SystemSendData_01("400");
        }
        if(m_bAxisRestartDataSendFinish && m_nAxisX_P2101 == 3162108 && m_nAxisZ_P2301 == 3162108)
        {
            m_bAxisRestartDataSendFinish = false;
            emit SystemSendData_01("700");
        }
        if(m_bInitMainAxisRestartDataSendFinish && m_nMainAxis_P2401 == 2016 && m_nMainAxis_P2501 == 2016 && m_nMainAxis_P2601 == 2016)
        {
            m_bInitMainAxisRestartDataSendFinish = false;
            emit SystemSendData_02("400");
        }
        if(m_bMainAxisRestartDataSendFinish && m_nMainAxis_P2401 == 28 && m_nMainAxis_P2501 == 28 && m_nMainAxis_P2601 == 28)
        {
            m_bMainAxisRestartDataSendFinish = false;
            emit SystemSendData_02("800");
        }
        if(m_bInitCoordinatesDataSendFinish && m_nCoordinates_P2801 == 1)
        {
            m_bInitCoordinatesDataSendFinish = false;
            emit SystemSendData_03("100");
            m_bParameterInit = false;
        }
        m_bParameterInit = false;
    }
    else
    {
        if(m_bGraphicsOptBtnUnfold)  //图形操作按钮
        {
            m_bGraphicsOptBtnUnfold = false;
            QVector<QString> strGraphicsChooseBtnNameLast;
            strGraphicsChooseBtnNameLast = m_strGraphicsChooseBtnName[0];
            m_strGraphicsChooseBtnName[0] = m_strGraphicsChooseBtnNameLast_0;
            m_strGraphicsChooseBtnNameLast_0 = strGraphicsChooseBtnNameLast;

            QVector<QString> strGraphicsChooseBtnPictureLast;
            strGraphicsChooseBtnPictureLast = m_strGraphicsChooseBtnPicture[0];
            m_strGraphicsChooseBtnPicture[0] = m_strGraphicsChooseBtnPictureLast_0;
            m_strGraphicsChooseBtnPictureLast_0 = strGraphicsChooseBtnPictureLast;
            btn_Graphics_form_clicked();
        }
        if(m_bMainRelBtnUnfold)   // 位置 相对坐标
        {
            QVector<QString> strMainRelChooseBtnNameLast;
            strMainRelChooseBtnNameLast = m_strMainChooseBtnName[0];
            m_strMainChooseBtnName[0] = m_strMainChooseBtnName_RelCoordinates;
            m_strMainChooseBtnName_RelCoordinates = strMainRelChooseBtnNameLast;

            QVector<QString> strMainRelChooseBtnPictureLast;
            strMainRelChooseBtnPictureLast = m_strMainChooseBtnPicture[0];
            m_strMainChooseBtnPicture[0] = m_strMainChooseBtnPicture_RelCoordinates;
            m_strMainChooseBtnPicture_RelCoordinates = strMainRelChooseBtnPictureLast;
            btn_Main_form_clicked();
            m_bMainRelBtnUnfold = false;
        }

        if(m_bMDIBtnUnfold)   // 位置 MDI按钮
        {
            QVector<QString> strMainMDIBtnNameLast;
            strMainMDIBtnNameLast = m_strMainChooseBtnName[0];
            m_strMainChooseBtnName[0] = m_strMainChooseBtnName_MDI;
            m_strMainChooseBtnName_MDI = strMainMDIBtnNameLast;

            QVector<QString> strMainMDIBtnPictureLast;
            strMainMDIBtnPictureLast = m_strMainChooseBtnPicture[0];
            m_strMainChooseBtnPicture[0] = m_strMainChooseBtnPicture_MDI;
            m_strMainChooseBtnPicture_MDI = strMainMDIBtnPictureLast;
            btn_Main_form_clicked();
            m_bMDIBtnUnfold = false;
        }
        ///此处为提示信息报警
        ///
        ///
        if(GET_BIT(m_nPLC_PromptInfo,0) == 1)
        {
            RecvPromptInfo("程序运行中不能切换模式,请暂停后再切换");
    //        if(GET_BIT(m_Val_P6473,0) == 0)
    //        {
                m_Val_P6473 = Setbit(m_Val_P6473,0);
                //qDebug() << "当前提示已触发，取消提示";
                QString strSend = QString("CLOSE P6473=%1").arg(m_Val_P6473);
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,0);
    //        }
        }
        else {
            //qDebug() << "当前提示已取消1";
            if(GET_BIT(m_Val_P6473,0) == 1)
            {
                m_bPLC_PromptInfo = true;
               // qDebug() << "当前提示已取消2";
                m_Val_P6473 = Clrbit(m_Val_P6473,0);
                m_dPLC_PromptInfoStart = QTime::currentTime();//获取系统当前的时间
            }
        }
        if(GET_BIT(m_nPLC_PromptInfo,1) == 1)
        {
            RecvPromptInfo("当前尚未回零，请优先进行回零操作");
    //        if(GET_BIT(m_Val_P6473,1) == 0)
    //        {
                m_Val_P6473 = Setbit(m_Val_P6473,1);

                QString strSend = QString("CLOSE P6473=%1").arg(m_Val_P6473);
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,0);
    //        }
        }
        else
        {
            if(GET_BIT(m_Val_P6473,1) == 1)
            {
                m_bPLC_PromptInfo = true;
                m_Val_P6473 = Clrbit(m_Val_P6473,1);
                //qDebug() << "m_Val_P6473_2 = " << m_Val_P6473;
                m_dPLC_PromptInfoStart = QTime::currentTime();//获取系统当前的时间
            }
        }

        if(GET_BIT(m_nPLC_PromptInfo,2) == 1)
        {
            RecvPromptInfo("工件未夹紧，请优先夹紧工具再进行其他操作");

    //        if(GET_BIT(m_Val_P6473,1) == 0)
    //        {
                m_Val_P6473 = Setbit(m_Val_P6473,2);

                //qDebug() << "m_Val_P6473 = " << m_Val_P6473;
                QString strSend = QString("CLOSE P6473=%1").arg(m_Val_P6473);
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,0);
    //        }
        }
        else
        {
            if(GET_BIT(m_Val_P6473,2) == 1)
            {
                m_bPLC_PromptInfo = true;
                m_Val_P6473 = Clrbit(m_Val_P6473,2);
                m_dPLC_PromptInfoStart = QTime::currentTime();//获取系统当前的时间
            }
        }

        if(m_bPLC_PromptInfo)
        {
            QTime tempEnd = QTime::currentTime();//获取系统当前的时间
            int a = m_dPLC_PromptInfoStart.secsTo(tempEnd);

            if(a > 3)
            {
                m_bPLC_PromptInfo = false;
                RecvPromptInfo(" ");
            }
        }
        PageFlush();
    }
}

void MainWindow::RecvPromptInfo(QString strInfo) //接收提示信息
{
    ui->lab_PromptBox->setText(strInfo);
}

void MainWindow::revChangeFun(QString str)
{
    //切换位置界面
    if(str == "POS")
    {
       btn_Main_form_clicked();
    }
    //切换程序界面
    else if(str == "PROG")
    {
       btn_Program_form_clicked();
    }
    //切换偏置界面
    else if (str == "OFF")
    {
       btn_Offset_form_clicked();
    }
    //切换系统界面
    else if(str == "SYS")
    {
       btn_System_form_clicked();
    }
    //切换报警界面
    else if (str == "ALM")
    {
       btn_Message_form_clicked();
    }
    //切换帮助界面
    else if(str == "HELP")
    {
       btn_Help_form_clicked();
    }
}

void MainWindow::PMACToBoardByP1092(uint32_t Buf_P1092)
{
    //手动
    if(GET_BIT(Buf_P1092,0))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,0);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,0);
    }
    //手轮
    if(GET_BIT(Buf_P1092,1))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,1);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,1);
    }
    //寸动
    if(GET_BIT(Buf_P1092,2))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,3);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,3);
    }
    //回零
    if(GET_BIT(Buf_P1092,3))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,2);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,2);
    }
    //X1
    if(GET_BIT(Buf_P1092,4))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,4);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,4);
    }
    //X10
    if(GET_BIT(Buf_P1092,5))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,5);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,5);
    }
    //X100
    if(GET_BIT(Buf_P1092,6))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,6);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,6);
    }
    //X1000
    if(GET_BIT(Buf_P1092,7))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,7);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,7);
    }
    //自动
    if(GET_BIT(Buf_P1092,8))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,9);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,9);
    }
    //MDI
    if(GET_BIT(Buf_P1092,9))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,10);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,10);
    }
    //单段
    if(GET_BIT(Buf_P1092,10))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,11);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,11);
    }
    //M01选择
    if(GET_BIT(Buf_P1092,11))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,8);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,8);
    }
    //液压打开
    if(GET_BIT(Buf_P1092,12))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,0);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,0);
    }
    //超程接触
    if(GET_BIT(Buf_P1092,13))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,13);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,13);
    }
    //程序模拟
    if(GET_BIT(Buf_P1092,14))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,14);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,14);
    }
    //面板背光
//    if(GET_BIT(Buf_P1092,15))
//    {
//        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,0);
//    }
//    else {
//        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,0);
//    }
    //排屑反转
    if(GET_BIT(Buf_P1092,16))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,5);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,5);
    }
    //排屑正转
    if(GET_BIT(Buf_P1092,17))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,4);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,4);
    }
    //刀塔反转
    if(GET_BIT(Buf_P1092,18))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,3);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,3);
    }
    //刀塔正转
    if(GET_BIT(Buf_P1092,19))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,2);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,2);
    }
    //尾座前进
    if(GET_BIT(Buf_P1092,20))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,6);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,6);
    }
    //尾座后退
    if(GET_BIT(Buf_P1092,21))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,7);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,7);
    }
    //卡盘松开
    if(GET_BIT(Buf_P1092,22))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,8);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,8);
    }
    //开关门
    if(GET_BIT(Buf_P1092,23))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,12);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,12);
    }
}

void MainWindow::PMACToBoardByP1093(uint32_t Buf_P1093)
{

    //冷却开关
    if(GET_BIT(Buf_P1093,0))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,9);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,9);
    }
    //润滑开关
    if(GET_BIT(Buf_P1093,1))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,10);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,10);
    }
    //工作灯
    if(GET_BIT(Buf_P1093,2))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,11);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,11);
    }
    //刀塔推出
    if(GET_BIT(Buf_P1093,3))
    {
        MyGlobalValDef::m_Light.light_2 = setbit(MyGlobalValDef::m_Light.light_2,1);
    }
    else {
        MyGlobalValDef::m_Light.light_2 = Clrbit(MyGlobalValDef::m_Light.light_2,1);
    }
    //主轴反转
    if(GET_BIT(Buf_P1093,4))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,9);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,9);
    }
    //主轴停止
    if(GET_BIT(Buf_P1093,5))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,10);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,10);
    }
    //主轴正转
    if(GET_BIT(Buf_P1093,6))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,11);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,11);
    }
    //复位
    if(GET_BIT(Buf_P1093,7))
    {
        MyGlobalValDef::m_Light.light_1 = setbit(MyGlobalValDef::m_Light.light_1,12);
    }
    else {
        MyGlobalValDef::m_Light.light_1 = Clrbit(MyGlobalValDef::m_Light.light_1,12);
    }
#ifdef Debug_TEST
    //Z+
    if(GET_BIT(Buf_P1093,8))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,8);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,8);
    }
    //Y+
    if(GET_BIT(Buf_P1093,9))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,9);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,9);
    }
    //4+
    if(GET_BIT(Buf_P1093,10))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,10);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,10);
    }
    //X-
    if(GET_BIT(Buf_P1093,11))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,11);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,11);
    }
    //~
    if(GET_BIT(Buf_P1093,12))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,12);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,12);
    }
    //X+
    if(GET_BIT(Buf_P1093,13))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,15);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,15);
    }
    //Z-
    if(GET_BIT(Buf_P1093,14))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,0);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,0);
    }
    //Y-
    if(GET_BIT(Buf_P1093,15))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,1);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,1);
    }
    //4-
    if(GET_BIT(Buf_P1093,16))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,2);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,2);
    }
    //5-
    if(GET_BIT(Buf_P1093,17))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,3);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,3);
    }
    //5+
    if(GET_BIT(Buf_P1093,18))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,5);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,5);
    }

#else
    //Z+
    if(GET_BIT(Buf_P1093,8))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,15);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,15);
    }
    //Y+
    if(GET_BIT(Buf_P1093,9))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,8);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,8);
    }
    //4+
    if(GET_BIT(Buf_P1093,10))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,10);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,10);
    }
    //X-
    if(GET_BIT(Buf_P1093,11))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,1);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,1);
    }
    //~
    if(GET_BIT(Buf_P1093,12))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,12);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,12);
    }
    //X+
    if(GET_BIT(Buf_P1093,13))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,9);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,9);
    }
    //Z-
    if(GET_BIT(Buf_P1093,14))
    {
        MyGlobalValDef::m_Light.light_3 = setbit(MyGlobalValDef::m_Light.light_3,11);
    }
    else {
        MyGlobalValDef::m_Light.light_3 = Clrbit(MyGlobalValDef::m_Light.light_3,11);
    }
    //Y-
    if(GET_BIT(Buf_P1093,15))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,0);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,0);
    }
    //4-
    if(GET_BIT(Buf_P1093,16))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,2);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,2);
    }
    //5-
    if(GET_BIT(Buf_P1093,17))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,3);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,3);
    }
    //5+
    if(GET_BIT(Buf_P1093,18))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,5);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,5);
    }

#endif

    //MainAxesRatioEnable
   // MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,12);
    //FeedAxesRatioEnable
   // MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,14);

}

void MainWindow::PMACToBoardByP1094(uint32_t Buf_P1094)
{
    //主轴使能
    if(GET_BIT(Buf_P1094,12))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,12);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,12);
    }
    //主轴禁能
    if(GET_BIT(Buf_P1094,13))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,13);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,13);
    }
    //进给轴使能
    if(GET_BIT(Buf_P1094,14))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,14);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,14);
    }
    //进给轴禁能
    if(GET_BIT(Buf_P1094,15))
    {
        MyGlobalValDef::m_Light.light_4 = setbit(MyGlobalValDef::m_Light.light_4,15);
    }
    else {
        MyGlobalValDef::m_Light.light_4 = Clrbit(MyGlobalValDef::m_Light.light_4,15);
    }

}

void MainWindow::PMACToBoardforPC(uint32_t Buf_P1092, uint32_t Buf_1093)
{
    //面板背光-1
    m_nPanelLight_1 = Buf_P1092;
    qint32 temp_1 = m_nPanelLight_1;
    MyGlobalValDef::m_Light.light_1 = temp_1 & 0xffff;  //发送内容一1   取0-15位

    qint32 temp_2 = m_nPanelLight_1;
    temp_2 = temp_2 >> 16;     //背光2低八位

    m_nPanelLight_2 = Buf_1093;            //面板背光-2
    qint32 temp_3 = m_nPanelLight_2;

   // qDebug() << "temp_3" << temp_3;

    bool ntemp_1 = GET_BIT(temp_3,8);
    if(ntemp_1)
    {
         temp_3 = Setbit(temp_3,7);
    }
    else
    {
         temp_3 = Clrbit(temp_3,7);
    }
    temp_3 = temp_3 & 0xff;
    temp_3 = temp_3 << 8;  //背光2高八位

    MyGlobalValDef::m_Light.light_2 = temp_2 | temp_3; //发送内容一2

    qint32 temp_4 = m_nPanelLight_2;
    qint32 temp_5 = 0;

    bool ntemp_2 = false;

    for(int i = 0; i < 8 ; i++)
    {
        ntemp_2= GET_BIT(temp_4,i+9);
        if(ntemp_2)
        {
            temp_5 = Setbit(temp_5,i);
        }
        else
        {
            temp_5 = Clrbit(temp_5,i);
        }
    }
    ntemp_2= GET_BIT(temp_4,7);
    if(ntemp_2)
    {
        temp_5 = Setbit(temp_5,8);
    }
    else
    {
        temp_5 = Clrbit(temp_5,8);
    }

    ntemp_2= GET_BIT(temp_4,17);
    if(ntemp_2)
    {
        temp_5 = Setbit(temp_5,9);
    }
    else
    {
        temp_5 = Clrbit(temp_5,9);
    }

    ntemp_2= GET_BIT(temp_4,18);
    if(ntemp_2)
    {
        temp_5 = Setbit(temp_5,10);
    }
    else
    {
        temp_5 = Clrbit(temp_5,10);
    }

    MyGlobalValDef::m_Light.light_3 = temp_5; //发送内容一3

    MyGlobalValDef::m_Light.light_4 = 0;
}

bool MainWindow::eventFilter(QObject *object, QEvent *event)
{
    if(object->objectName() == this->objectName())
    {
        QKeyEvent * m_key = static_cast<QKeyEvent*>(event);

        if(m_key->key() == Qt::Key_F2)
        {
            btn_Main_form_clicked();
            return true;
        }
    }
    return QMainWindow::eventFilter(object,event);
}

void MainWindow::mousePressEvent(QMouseEvent *event)//鼠标按下事件
{

}

//此函数专门用于第二块面板下发指令
void MainWindow::serialWriteData(UART_MOSI m_buf)
{
    QByteArray write;

    uint8_t bufVal = m_buf.head;

    write.append(QByteArray::fromHex(QByteArray::number(bufVal,16)));
    bufVal = m_buf.head >> 8;
    write.append(QByteArray::fromHex(QByteArray::number(bufVal,16)));
    write.append(QByteArray::fromHex(QByteArray::number(m_buf.dataLen,16)));
    write.append(QByteArray::fromHex(QByteArray::number(m_buf.address,16)));
    write.append(QByteArray::fromHex(QByteArray::number(m_buf.run_state,16)));

    bufVal = m_buf.data;
    write.append(QByteArray::fromHex(QByteArray::number(bufVal,16)));

    bufVal = m_buf.data >> 8;
    write.append(QByteArray::fromHex(QByteArray::number(bufVal,16)));

    bufVal = m_buf.crc_data;
    write.append(QByteArray::fromHex(QByteArray::number(bufVal,16)));

    bufVal = m_buf.crc_data>>8;
    write.append(QByteArray::fromHex(QByteArray::number(bufVal,16)));

    mySerialPort->m_serial->writeData(write);
}

void MainWindow::SimulateTriggerKeyboardEvents(int nKey)      // 模拟触发键盘事件
{
    QWidget *receiver = QApplication::focusWidget();

    if(receiver != NULL)
    {
        QKeyEvent keyPress(QEvent::KeyPress,Qt::Key_Down,Qt::NoModifier);
        QKeyEvent keyRelease(QEvent::KeyRelease, Qt::Key_Down, Qt::NoModifier);
        QApplication::sendEvent(receiver,&keyPress);
        QApplication::sendEvent(receiver,&keyRelease);
    }
    delete receiver;
    receiver = NULL;
}

void MainWindow::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    int temp = event->key();

    int temp1 = Qt::Key_Down;

    if(temp == 0x010000f1)
    {
        temp = Qt::Key_F13;
    }
    else if(temp == 0x010000A9)
    {
        temp = Qt::Key_F14;
    }
    else if(temp == 0x010000AA)
    {
        temp = Qt::Key_F15;
    }
    else if(temp == 0x010000AB)
    {
        temp = Qt::Key_F16;
    }
    else if(temp == 0x010000AC)
    {
        temp = Qt::Key_F17;
    }
    else if(temp == 0x010000AD)
    {
        temp = Qt::Key_F18;
    }
    else if(temp == 0)
    {
        temp = Qt::Key_F19;
    }
    else if(temp == 0x01000113)
    {
        temp = Qt::Key_F20;
    }

    QString temp_1;

    switch (temp) {

    case Qt::Key_F1:    //切换帮助界面

        btn_Help_form_clicked();

        break;

    case Qt::Key_F3:    //切换程序界面

        btn_Program_form_clicked();

        break;

    case Qt::Key_F4:    //切换偏置界面

        btn_Offset_form_clicked();

        break;

    case Qt::Key_F5:    //切换系统界面

        btn_System_form_clicked();

        break;

    case Qt::Key_F6:    //切换报警界面

        btn_Message_form_clicked();

        break;

    case Qt::Key_F7:    //切换图形界面

        btn_Graphics_form_clicked();

        break;

    case Qt::Key_F8:

        break;

    case Qt::Key_F9:    //向右

        ReceiveRightArrowl();

        break;

    case Qt::Key_F10:   //左10(除去向左向右按钮)

        ui->wdgt_Select_10->SetEmitEven();

        break;

    case Qt::Key_F11:   //左09(除去向左向右按钮)

        ui->wdgt_Select_09->SetEmitEven();

        break;

    case Qt::Key_F12:   //左08(除去向左向右按钮)

        ui->wdgt_Select_08->SetEmitEven();

        break;

    case Qt::Key_F13:   //左07(除去向左向右按钮)

        ui->wdgt_Select_07->SetEmitEven();

        break;

    case Qt::Key_F14:   //左06(除去向左向右按钮)

        ui->wdgt_Select_06->SetEmitEven();

        break;

    case Qt::Key_F15:   //左05(除去向左向右按钮)

        ui->wdgt_Select_05->SetEmitEven();

        break;

    case Qt::Key_F16:   //左04(除去向左向右按钮)

        ui->wdgt_Select_04->SetEmitEven();

        break;

    case Qt::Key_F17:   //左03(除去向左向右按钮)

        ui->wdgt_Select_03->SetEmitEven();

        break;

    case Qt::Key_F18:   //左02(除去向左向右按钮)

        ui->wdgt_Select_02->SetEmitEven();

        break;

    case Qt::Key_F19:   //左01(除去向左向右按钮)

        ui->wdgt_Select_01->SetEmitEven();

        break;

    case Qt::Key_F20:   //向左

        ReceiveLeftArrowl();

        break;

    case Qt::Key_F21:

        myTcpThread->disconnectServer();
        PMAC_IsConnect = false;
        m_bControllerOnline = false;
        m_nControllerPendingTick = 0;
        SetConnectionState(false);
        break;

    case Qt::Key_F22:

        break;

    case Qt::Key_F23:

        break;

    case Qt::Key_F24:

        break;

    case Qt::Key_F25:

        break;

    case Qt::Key_F26:

        break;

    case Qt::Key_F27:

        break;

    case Qt::Key_F28:

        break;

    case Qt::Key_F:
        break;

    case Qt::Key_S:
        break;

    case Qt::Key_D:
        break;
    }
}

void MainWindow::ChangeRightButtonColor(int nButton)    // 右侧按钮变色
{
    m_sysParameter->beginGroup("system");
    QString fontColor = m_sysParameter->value("fontColor").toString();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    QString fontName = m_sysParameter->value("fontName").toString();
    m_sysParameter->endGroup();
    QString btnSelected = QString("ButtonCustomControl {"
                                  "background-color: #67bdd6;"
                                  "border: 1px solid #cfe9f1;"
                                  "border-radius: 12px;"
                                  "}"
                                  "ButtonCustomControl QLabel {"
                                  "background-color: transparent;"
                                  "border: none;"
                                  "color: %1;"
                                  "font-family: %2;"
                                  "font-size: %3pt;"
                                  "}")
            .arg(fontColor).arg(fontName).arg(fontMedium);
    QString btnUnSelected = QString("ButtonCustomControl {"
                                    "background-color: #3266d3;"
                                    "border: 1px solid #729be1;"
                                    "border-radius: 12px;"
                                    "}"
                                    "ButtonCustomControl QLabel {"
                                    "background-color: transparent;"
                                    "border: none;"
                                    "color: %1;"
                                    "font-family: %2;"
                                    "font-size: %3pt;"
                                    "}")
            .arg(fontColor).arg(fontName).arg(fontMedium);
    for(int i = 10; i < 17; i++)
    {
        if(i - 10 == nButton)
        {
            wdgt_SelectList[i]->setStyleSheet(btnSelected);
        }
        else
        {
            wdgt_SelectList[i]->setStyleSheet(btnUnSelected);
        }
    }
}

void MainWindow::ChangeChooseBtnName(int nWidghtIndexNow)
{
    QVector<QString> m_strChooseBtnName;
    QVector<QString> m_strChooseBtnPicture;
    if(m_nMainWidghtNow == MainWidghts)
    {
        m_strChooseBtnName = m_strMainChooseBtnName[nWidghtIndexNow];
        m_strChooseBtnPicture = m_strMainChooseBtnPicture[nWidghtIndexNow];
        qDebug()<<m_strChooseBtnName;
    }
    else if(m_nMainWidghtNow == ProgramWidghts)
    {
        m_strChooseBtnName = m_strProgramChooseBtnName[nWidghtIndexNow];
        m_strChooseBtnPicture = m_strProgramChooseBtnPicture[nWidghtIndexNow];
        qDebug()<<m_strChooseBtnName;
    }
    else if(m_nMainWidghtNow == OffestWidghts)
    {
        m_strChooseBtnName = m_strOffestChooseBtnName[nWidghtIndexNow];
        m_strChooseBtnPicture = m_strOffestChooseBtnPicture[nWidghtIndexNow];
        qDebug()<<m_strChooseBtnName;
    }
    else if(m_nMainWidghtNow == SystemWidghts)
    {
        m_strChooseBtnName = m_strSystemChooseBtnName[nWidghtIndexNow];
        m_strChooseBtnPicture = m_strSystemChooseBtnPicture[nWidghtIndexNow];
        qDebug()<<m_strChooseBtnName;
    }
    else if(m_nMainWidghtNow == GraphicsWidghts)
    {
        m_strChooseBtnName = m_strGraphicsChooseBtnName[nWidghtIndexNow];
        m_strChooseBtnPicture = m_strGraphicsChooseBtnPicture[nWidghtIndexNow];
        qDebug()<<m_strChooseBtnName;
        qDebug()<<m_strChooseBtnPicture;
    }
    else if(m_nMainWidghtNow == MessageWidghts)
    {
        m_strChooseBtnName = m_strMessageChooseBtnName[nWidghtIndexNow];
        m_strChooseBtnPicture = m_strMessageChooseBtnPicture[nWidghtIndexNow];
        qDebug()<<m_strChooseBtnName;
    }
    else if(m_nMainWidghtNow == HelpWidghts)
    {
        m_strChooseBtnName = m_strHelpChooseBtnName[nWidghtIndexNow];
        m_strChooseBtnPicture = m_strHelpChooseBtnPicture[nWidghtIndexNow];
        qDebug()<<m_strChooseBtnName;
    }
    QList<ButtonCustomControl*> chooseButtons;
    chooseButtons << ui->wdgt_Select_01 << ui->wdgt_Select_02 << ui->wdgt_Select_03 << ui->wdgt_Select_04
                  << ui->wdgt_Select_05 << ui->wdgt_Select_06 << ui->wdgt_Select_07 << ui->wdgt_Select_08;
    for (int i = 0; i < chooseButtons.size(); ++i)
    {
        QString btnPicture = m_strChooseBtnPicture.value(m_nChooseBtnStart + i);
        QString btnName = m_strChooseBtnName.value(m_nChooseBtnStart + i);
        chooseButtons[i]->SetCustomControl(btnPicture, btnName);
        bool bVisible = !(btnName.trimmed().isEmpty() && btnPicture.trimmed().isEmpty());
        chooseButtons[i]->setVisible(bVisible);
        if (bVisible)
        {
            int nWidth = 90;
            chooseButtons[i]->setMinimumWidth(nWidth);
            chooseButtons[i]->setMaximumWidth(nWidth);
        }
        else
        {
            chooseButtons[i]->setMinimumWidth(0);
            chooseButtons[i]->setMaximumWidth(0);
        }
    }
}

void MainWindow::AddControlList()
{
    wdgt_SelectList << ui->wdgt_Select_01 << ui->wdgt_Select_02 << ui->wdgt_Select_03
                    << ui->wdgt_Select_04 << ui->wdgt_Select_05 << ui->wdgt_Select_06
                    << ui->wdgt_Select_07 << ui->wdgt_Select_08 << ui->wdgt_Select_09
                    << ui->wdgt_Select_10
                    << ui->wdgt_Help_Form << ui->wdgt_Main_Form << ui->wdgt_Program_Form
                    << ui->wdgt_Offset_Form << ui->wdgt_System_Form << ui->wdgt_Message_Form
                    << ui->wdgt_Graphics_Form ;

    m_imageVector << "left-arrow" << "absolute" << "relative" << "gear" << "blank" << "blank"\
                  << "presets" << "find" << "rewind" << "nfind" << "blank" << "right-arrow";

    ui->wdgt_Select_09->hide();
    ui->wdgt_Select_10->hide();

    for (int i = 0; i < 10; ++ i)
        wdgt_SelectList[i]->setFixedSize(90, 60);

    ui->wdgt_Select_00->setFixedSize(48, 60);
    ui->wdgt_Select_11->setFixedSize(48, 60);

    for (int i = 10; i < 17; ++i)
        wdgt_SelectList[i]->setFixedSize(84, 84);

    ui->wdgt_TBA->setFixedSize(84, 84);
}

void MainWindow::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString fontColor = m_sysParameter->value("fontColor").toString();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    QString fontName = m_sysParameter->value("fontName").toString();
    m_sysParameter->endGroup();

    QString mainPageStyle = QString("background-color: #dbe7f3;");
    QString msgBarStyle = QString("color: #4a6077;"
                                  "font-family: %1;"
                                  "font-size: %2pt;"
                                  "font-weight: 500;"
                                  "background-color: #f7fbff;"
                                  "border: 1px solid #a7c5e4;"
                                  "border-radius: 12px;"
                                  "padding: 2px 14px;")
            .arg(fontName).arg(fontMedium - 1);
    QString infoTagStyle = QString("color: %1;"
                                   "font-family: %2;"
                                   "font-size: %3pt;"
                                   "font-weight: 600;"
                                   "background-color: #6e9fd3;"
                                   "border: 1px solid #8fb5df;"
                                   "border-radius: 10px;"
                                   "padding: 2px 8px;")
            .arg(fontColor).arg(fontName).arg(fontMedium);
    QString pageTagStyle = QString("color: %1;"
                                   "font-family: %2;"
                                   "font-size: %3pt;"
                                   "font-weight: 700;"
                                   "background-color: #75a6da;"
                                   "border: 1px solid #95bee5;"
                                   "border-radius: 10px;"
                                   "padding: 2px 8px;")
            .arg(fontColor).arg(fontName).arg(fontMedium + 1);
    QString subPageTagStyle = QString("color: %1;"
                                      "font-family: %2;"
                                      "font-size: %3pt;"
                                      "font-weight: 700;"
                                      "background-color: #6b97ca;"
                                      "border: 1px solid #86add8;"
                                      "border-radius: 10px;"
                                      "padding: 2px 8px;")
            .arg(fontColor).arg(fontName).arg(fontMedium + 1);
    QString navBtnStyle = QString("ButtonCustomControl {"
                                  "background-color: #3266d3;"
                                  "border: 1px solid #729be1;"
                                  "border-radius: 12px;"
                                  "}"
                                  "ButtonCustomControl QLabel {"
                                  "background-color: transparent;"
                                  "border: none;"
                                  "color: %1;"
                                  "font-family: %2;"
                                  "font-size: %3pt;"
                                  "}")
            .arg(fontColor).arg(fontName).arg(fontMedium);
    QString actionBtnStyle = QString("ButtonCustomControl {"
                                     "background-color: #2f62cf;"
                                     "border: 1px solid #7ea6ea;"
                                     "border-radius: 12px;"
                                     "}"
                                     "ButtonCustomControl QLabel {"
                                     "background-color: transparent;"
                                     "border: none;"
                                     "color: %1;"
                                     "font-family: %2;"
                                     "font-size: %3pt;"
                                     "}")
            .arg(fontColor).arg(fontName).arg(fontMedium - 1);
    QString promptBoxStyle = QString("color: #ffe96b;"
                                     "font-family: %1;"
                                     "font-size: 14pt;"
                                     "font-weight: 600;"
                                     "background-color:#5f8fc0;"
                                     "border: 1px solid #84afd4;"
                                     "border-radius: 10px;"
                                     "padding-left: 12px;")
            .arg(fontName);
    QString dataViewStyle = QString(
                "QAbstractItemView {"
                "background-color: #ffffff;"
                "alternate-background-color: #f3f8fe;"
                "color: #17324b;"
                "border: 1px solid #9fbfe0;"
                "border-radius: 6px;"
                "gridline-color: #d4e2f0;"
                "selection-background-color: #d5e8ff;"
                "selection-color: #0f2740;"
                "outline: 0;"
                "padding: 2px;"
                "}"
                "QAbstractItemView::item {"
                "padding: 4px 6px;"
                "border: none;"
                "}"
                "QAbstractItemView::item:selected {"
                "background-color: #d5e8ff;"
                "color: #0f2740;"
                "}"
                "QScrollBar:vertical {"
                "background: #edf4fb;"
                "width: 14px;"
                "margin: 2px;"
                "border-radius: 7px;"
                "}"
                "QScrollBar::handle:vertical {"
                "background: #aac5e2;"
                "min-height: 32px;"
                "border-radius: 6px;"
                "}"
                "QScrollBar:horizontal {"
                "background: #edf4fb;"
                "height: 14px;"
                "margin: 2px;"
                "border-radius: 7px;"
                "}"
                "QScrollBar::handle:horizontal {"
                "background: #aac5e2;"
                "min-width: 32px;"
                "border-radius: 6px;"
                "}"
                "QScrollBar::add-line, QScrollBar::sub-line, QScrollBar::add-page, QScrollBar::sub-page {"
                "background: transparent;"
                "border: none;"
                "}");
    QString dataHeaderStyle = QString(
                "QHeaderView::section {"
                "background-color: #74a5d9;"
                "color: #ffffff;"
                "font-family: %1;"
                "font-size: %2pt;"
                "font-weight: 600;"
                "border: 1px solid #8fb5df;"
                "padding: 6px 8px;"
                "}")
            .arg(fontName).arg(fontMedium);

    ui->verticalLayout_4->setSpacing(6);
    ui->horizontalLayout_4->setSpacing(6);
    ui->horizontalLayout_4->setStretch(0, 15);
    ui->horizontalLayout_4->setStretch(1, 2);
    ui->horizontalLayout_4->setContentsMargins(6, 6, 6, 0);
    ui->horizontalLayout_3->setSpacing(18);
    ui->horizontalLayout_3->setStretch(0, 12);
    ui->horizontalLayout_3->setStretch(1, 0);
    ui->horizontalLayout_3->setStretch(2, 0);
    ui->horizontalLayout_3->setContentsMargins(6, 6, 6, 0);
    ui->verticalLayout_5->setSpacing(6);
    ui->verticalLayout_2->setSpacing(6);
    ui->verticalLayout_2->setContentsMargins(14, 0, 0, 0);
    ui->verticalLayout_3->setSpacing(6);
    ui->widget_3->layout()->setContentsMargins(6, 0, 6, 0);
    ui->widget_3->layout()->setSpacing(6);
    ui->widget_3->setMinimumWidth(96);
    ui->widget_3->setMaximumWidth(96);
    ui->gridLayout->setContentsMargins(4, 0, 4, 6);
    ui->gridLayout->setHorizontalSpacing(4);
    ui->gridLayout->setVerticalSpacing(0);

    ui->centralwidget->setStyleSheet(mainPageStyle);

    ui->widget_2->setMinimumHeight(74);
    ui->widget_2->setMaximumHeight(74);
    ui->widget->setMinimumHeight(72);
    ui->widget->setMaximumHeight(72);
    ui->lab_Message->setStyleSheet(msgBarStyle);
    ui->lab_Message->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    ui->lab_Message->setTextFormat(Qt::PlainText);
    ui->widget_4->setStyleSheet("QWidget#widget_4 { background-color: transparent; border: none; }");
    ui->lab_ControllerName->setStyleSheet(infoTagStyle);
    ui->lab_Widght_Name_Now->setStyleSheet(pageTagStyle);
    ui->lab_Widght_Name_Second->setStyleSheet(subPageTagStyle);
    ui->lab_Widght_Name_Now->setText("位置");
    ui->lab_Widght_Name_Second->setText("绝对");
    ui->lab_PromptBox->setStyleSheet(promptBoxStyle);
    ui->lab_PromptBox->setText("");
    ui->stackedWidget->setContentsMargins(0, 0, 0, 0);
    ui->widget_3->setStyleSheet("QWidget#widget_3 { background-color: #edf4fb; border: 1px solid #a8c6e6; border-radius: 14px; }");
    ui->widget_4->setMinimumWidth(168);
    ui->widget_4->setMaximumWidth(168);
    ui->lab_ControllerName->setAlignment(Qt::AlignCenter);
    ui->lab_Widght_Name_Now->setAlignment(Qt::AlignCenter);
    ui->lab_Widght_Name_Second->setAlignment(Qt::AlignCenter);
    ui->lab_Widght_Name_Now->setMinimumWidth(96);
    ui->lab_Widght_Name_Now->setMaximumWidth(96);
    ui->lab_Widght_Name_Second->setMinimumWidth(96);
    ui->lab_Widght_Name_Second->setMaximumWidth(96);
    ui->btn_ControllerLight->setMinimumHeight(34);
    ui->btn_ControllerLight->setMaximumHeight(34);
    ui->lab_Message->setMinimumHeight(34);
    ui->lab_Widght_Name_Now->setMinimumHeight(34);
    ui->lab_Widght_Name_Second->setMinimumHeight(34);
    ui->lab_PromptBox->setMinimumHeight(34);

    QList<ButtonCustomControl*> navButtons;
    navButtons << ui->wdgt_Help_Form << ui->wdgt_Main_Form << ui->wdgt_Program_Form
               << ui->wdgt_Offset_Form << ui->wdgt_System_Form << ui->wdgt_Message_Form
               << ui->wdgt_Graphics_Form;
    for (int i = 0; i < navButtons.size(); ++i)
    {
        navButtons[i]->setMinimumSize(78, 78);
        navButtons[i]->setMaximumSize(78, 78);
        navButtons[i]->setStyleSheet(navBtnStyle);
    }

    //设置右侧主界面按钮
    ui->wdgt_Help_Form->SetCustomControl("00-help","帮助");

    ui->wdgt_Main_Form->SetCustomControl("00-location","位置");

    ui->wdgt_Program_Form->SetCustomControl("00-program","程序");

    ui->wdgt_Offset_Form->SetCustomControl("00-bias","偏置");

    ui->wdgt_System_Form->SetCustomControl("00-system","系统");

    ui->wdgt_Message_Form->SetCustomControl("00-alarm","报警");

    ui->wdgt_Graphics_Form->SetCustomControl("00-graphics","图形");

    ui->wdgt_TBA->hide();
    if (QVBoxLayout *navLayout = qobject_cast<QVBoxLayout*>(ui->widget_3->layout()))
    {
        navLayout->removeWidget(ui->wdgt_Help_Form);
        navLayout->removeWidget(ui->wdgt_TBA);
        navLayout->addStretch(1);
        navLayout->addWidget(ui->wdgt_Help_Form);
    }


    //绑定按钮信号
    connect(ui->wdgt_Select_00,SIGNAL(LeftArrowSignal()),this,SLOT(ReceiveLeftArrowl()));   //下方左箭头
    connect(ui->wdgt_Select_11,SIGNAL(RightArrowSignal()),this,SLOT(ReceiveRightArrowl())); //下方右箭头

    for(int i = 0; i < 10; i++)     //下方十个操作按钮
    {
        connect(wdgt_SelectList[i],SIGNAL(CustomControlSignal(QString)),this,SLOT(ReceiveCustomControl(QString)));
        wdgt_SelectList[i]->setMinimumSize(90, 56);
        wdgt_SelectList[i]->setMaximumHeight(60);
        wdgt_SelectList[i]->setStyleSheet(actionBtnStyle);
    }

    connect(ui->wdgt_Help_Form,SIGNAL(RightButtonSignal()),this,SLOT(btn_Help_form_clicked()));          //主界面右侧 帮助 按钮
    connect(ui->wdgt_Main_Form,SIGNAL(RightButtonSignal()),this,SLOT(btn_Main_form_clicked()));          //主界面右侧 位置 按钮
    connect(ui->wdgt_Program_Form,SIGNAL(RightButtonSignal()),this,SLOT(btn_Program_form_clicked()));    //主界面右侧 程序 按钮
    connect(ui->wdgt_Offset_Form,SIGNAL(RightButtonSignal()),this,SLOT(btn_Offset_form_clicked()));      //主界面右侧 偏置 按钮
    connect(ui->wdgt_System_Form,SIGNAL(RightButtonSignal()),this,SLOT(btn_System_form_clicked()));      //主界面右侧 系统 按钮
    connect(ui->wdgt_Message_Form,SIGNAL(RightButtonSignal()),this,SLOT(btn_Message_form_clicked()));    //主界面右侧 报警 按钮
    connect(ui->wdgt_Graphics_Form,SIGNAL(RightButtonSignal()),this,SLOT(btn_Graphics_form_clicked()));  //主界面右侧 图形 按钮

    //设置左右箭头
    ui->wdgt_Select_00->SetCustomControl("00-left-arrow");
    ui->wdgt_Select_11->SetCustomControl("00-right-arrow");

    ui->wdgt_Select_00->setMinimumSize(48, 56);
    ui->wdgt_Select_11->setMinimumSize(48, 56);
    ui->wdgt_Select_00->setMaximumHeight(60);
    ui->wdgt_Select_11->setMaximumHeight(60);
    ui->wdgt_Select_00->setStyleSheet(actionBtnStyle);
    ui->wdgt_Select_11->setStyleSheet(actionBtnStyle);

    QList<QAbstractItemView*> itemViews = ui->stackedWidget->findChildren<QAbstractItemView*>();
    for (int i = 0; i < itemViews.size(); ++i)
    {
        QAbstractItemView *view = itemViews[i];
        view->setFrameShape(QFrame::NoFrame);
        view->setAlternatingRowColors(true);
        view->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
        view->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
        view->setStyleSheet(dataViewStyle);

        if (QTreeView *treeView = qobject_cast<QTreeView*>(view))
        {
            treeView->setIndentation(18);
            if (treeView->header())
            {
                treeView->header()->setMinimumHeight(40);
                treeView->header()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
                treeView->header()->setStyleSheet(dataHeaderStyle);
            }
        }

        if (QTableView *tableView = qobject_cast<QTableView*>(view))
        {
            tableView->setShowGrid(true);
            if (tableView->horizontalHeader())
            {
                tableView->horizontalHeader()->setMinimumHeight(40);
                tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
                tableView->horizontalHeader()->setHighlightSections(false);
                tableView->horizontalHeader()->setStyleSheet(dataHeaderStyle);
            }
            if (tableView->verticalHeader())
            {
                tableView->verticalHeader()->setDefaultSectionSize(qMax(tableView->verticalHeader()->defaultSectionSize(), 42));
                tableView->verticalHeader()->setHighlightSections(false);
                tableView->verticalHeader()->setStyleSheet(dataHeaderStyle);
            }
        }
    }
}
void MainWindow::SetConnectionState(bool bConnect)     //设置连接状态   true 已连接 false 未连接
{
    if(MainWindow::m_CPL == Manuf_Level)
    {
        ui->lab_ControllerName->setText("权限:制造商");
        MainWindow::m_StrCPL = QString("制造商");
    }
    else if (MainWindow::m_CPL == Seriver_Level)
    {
        ui->lab_ControllerName->setText("权限:维修人员");
        MainWindow::m_StrCPL = QString("维修人员");
    }
    else if (MainWindow::m_CPL == Manager_Level)
    {
        ui->lab_ControllerName->setText("权限:经理");
        MainWindow::m_StrCPL = QString("经理");
    }
    else if (MainWindow::m_CPL == Gover_Level)
    {
        ui->lab_ControllerName->setText("权限:主管");
        MainWindow::m_StrCPL = QString("主管");
    }
    else if (MainWindow::m_CPL == User_Level)
    {
        ui->lab_ControllerName->setText("权限:用户");
        MainWindow::m_StrCPL = QString("用户");
    }

    if(bConnect)
    {

        QString style = QString("background-color: #23a55a; border: 1px solid #66cb8a; border-radius: 8px; color: white; font-weight: 600; font-size: 10pt; padding: 0 6px;");
        ui->btn_ControllerLight->setStyleSheet(style);
        ui->btn_ControllerLight->setText("控制器已连接");
    }
    else
    {
        if(PMAC_IsConnect && !m_bControllerOnline)
        {
            QString style = QString("background-color: #e59f22; border: 1px solid #f0c36d; border-radius: 8px; color: white; font-weight: 600; font-size: 10pt; padding: 0 6px;");
            ui->btn_ControllerLight->setStyleSheet(style);
            ui->btn_ControllerLight->setText("控制器连接中");
        }
        else
        {
            QString style = QString("background-color: #d62828; border: 1px solid #f08b8b; border-radius: 8px; color: white; font-weight: 600; font-size: 10pt; padding: 0 6px;");
            ui->btn_ControllerLight->setStyleSheet(style);
            ui->btn_ControllerLight->setText("控制器未连接");
        }
    }
}

void MainWindow::ParameterInitialization()  //参数初始化
{
    if (!PMAC_IsConnect)
    {
        m_bParameterInit = false;
        m_bSysAxisParameterInit = true;
        m_bSysPitchCompInit = true;
        RecvPromptInfo("控制器未连接，跳过参数初始化");
        return;
    }

    m_SystemSelectBtnSignal[1]("初始化");
    qDebug()<<"轴参数设置 初始化完成";

    m_SystemSelectBtnSignal[3]("初始化");

    m_SystemSelectBtnSignal[13]("初始化");    //螺补界面

    int reconnectCount = 0;
    while(!MainWindow::m_bSysPitchCompInit && reconnectCount < 10)
    {
        QElapsedTimer waitTimer;
        waitTimer.start();
        while(!MainWindow::m_bSysPitchCompInit && PMAC_IsConnect && waitTimer.elapsed() < 5000)
        {
            QApplication::processEvents();
        }

        if(MainWindow::m_bSysPitchCompInit)
        {
            break;
        }

        reconnectCount++;
        PMAC_IsConnect = false;
        m_bControllerOnline = false;
        m_nControllerPendingTick = 0;
        SetConnectionState(false);
        if(myTcpThread != nullptr)
        {
            myTcpThread->disconnectServer();
        }
        TCP_IP_Connection();
    }

    if(!MainWindow::m_bSysPitchCompInit)
    {
        m_bParameterInit = false;
        RecvPromptInfo("控制器连接失败，跳过参数初始化");
        return;
    }

    m_OffestSelectBtnSignal[1]("初始化");   // OffestCoordinates
    qDebug()<<"OffestCoordinates 初始化完成";

    m_SystemSelectBtnSignal[0]("初始化");
    qDebug()<<"系统设置 初始化完成";

    m_OffestSelectBtnSignal[0]("初始化");   // Offest
    qDebug()<<"Offest 初始化完成";

//    while(MainWindow::m_bSysAxisParameterInit)
//    {
//        QApplication::processEvents();
//    }


    SerialPartInit();    // 串口初始化

    qDebug()<<" 初始化完成";
}

void MainWindow::SerialPartInit()          // 串口初始化
{
    if(m_bSerialConnectSuccess)
    {
        UART_MOSI temp_1;
        temp_1.head = 0x5AA5;
        temp_1.address = 0x03;
        temp_1.dataLen = 0x09;
        temp_1.run_state = RequeFeedRatio;
        temp_1.data = 0x0000;
        temp_1.crc_data = mySerialPort->m_serial->MODBUS_CRC16_v3((uint8_t*)&temp_1,7);
        m_bSerialInitRunning = true;
        serialWriteData(temp_1);

        qDebug()<<"FeedRatio Is Send";

        while(m_bSerialInitRunning)
        {
            QApplication::processEvents();
        }

        UART_MOSI temp_2;
        temp_2.head = 0x5AA5;
        temp_2.address = 0x03;
        temp_2.dataLen = 0x09;
        temp_2.run_state = RequeMainAxesRatio;
        temp_2.data = 0x0000;
        temp_2.crc_data = mySerialPort->m_serial->MODBUS_CRC16_v3((uint8_t*)&temp_2,7);
        serialWriteData(temp_2);

        qDebug()<<"MainAxesRatio Is Send";
    }
}

void MainWindow::SelectBtnSignal(int nWidghtIndexNow, QString btnName)
{
    if(btnName.trimmed() != "返回")
    {
        ui->lab_Widght_Name_Second->setText(btnName.remove(' '));    //! 设置二级界面名称
    }

    if(m_nMainWidghtNow == MainWidghts)
    {
        m_MainSelectBtnSignal[nWidghtIndexNow](btnName);
        if(btnName.trimmed() == "返回")
        {
            ui->lab_Widght_Name_Second->setText("绝对");    //! 设置二级界面名称
        }
    }
    else if(m_nMainWidghtNow == ProgramWidghts)
    {
        m_ProgramSelectBtnSignal[nWidghtIndexNow](btnName);
        if(btnName.trimmed() == "返回")
        {
            ui->lab_Widght_Name_Second->setText(" ");    //! 设置二级界面名称
        }
    }
    else if(m_nMainWidghtNow == OffestWidghts)
    {
        m_OffestSelectBtnSignal[nWidghtIndexNow](btnName);
        if(btnName.trimmed() == "返回")
        {
            ui->lab_Widght_Name_Second->setText("刀偏");    //! 设置二级界面名称
        }
    }
    else if(m_nMainWidghtNow == SystemWidghts)
    {
        m_SystemSelectBtnSignal[nWidghtIndexNow](btnName);
        if(btnName.trimmed() == "返回")
        {
            ui->lab_Widght_Name_Second->setText("系统设置");    //! 设置二级界面名称
        }
    }
    else if(m_nMainWidghtNow == GraphicsWidghts)
    {
        m_GraphicsSelectBtnSignal[nWidghtIndexNow](btnName);
        if(btnName.trimmed() == "返回")
        {
            ui->lab_Widght_Name_Second->setText("操作");    //! 设置二级界面名称
        }
    }
    else if(m_nMainWidghtNow == MessageWidghts)
    {
        m_MessageSelectBtnSignal[nWidghtIndexNow](btnName);
        if(btnName.trimmed() == "返回")
        {
            ui->lab_Widght_Name_Second->setText("报警记录");    //! 设置二级界面名称
        }
    }
    else if(m_nMainWidghtNow == HelpWidghts)
    {
        m_HelpSelectBtnSignal[nWidghtIndexNow](btnName);
        if(btnName.trimmed() == "返回")
        {
            ui->lab_Widght_Name_Second->setText("报警帮助");    //! 设置二级界面名称
        }
    }
}

void MainWindow::PageFlush()
{
    //SendAppToPMAC();
    if(m_nPageFlushCount > 2)
    {
//        SimulateTriggerKeyboardEvents(0);
        m_nPageFlushCount = 0;
        QDateTime dateTime = QDateTime::currentDateTime();//获取系统当前的时间
        QString str = dateTime.toString("yyyy-MM-dd hh:mm:ss");//格式化时间
        //ui->lab_Machine_Time->setText(str);  //str
       // ui->lab_Machine_Time->setText(str);  //str
//        ui->lab_Widght_Name_Second->setText(m_strWidghtNameNow);
//        ui->lab_Widght_Name_Second->setAlignment(Qt::AlignCenter);
        if(m_nWidghtIndexNow != m_nWidghtIndexLast)
        {
            if(m_nMainWidghtNow == MainWidghts)
            {
                if(m_nWidghtIndexLast != 0)
                {
                    emit m_MainTimeStop[m_nWidghtIndexLast]();
                }
                emit m_MainTimeStart[m_nWidghtIndexNow]();
                m_nWidghtIndexLast = m_nWidghtIndexNow;
                m_nChooseBtnStart = 0;
                ui->stackedWidget->setCurrentWidget(MainWidght[m_nWidghtIndexNow]);
            }
            else if(m_nMainWidghtNow == ProgramWidghts)
            {
                emit m_ProgramTimeStop[m_nWidghtIndexLast]();
                emit m_ProgramTimeStart[m_nWidghtIndexNow]();
                m_nWidghtIndexLast = m_nWidghtIndexNow;
                m_nChooseBtnStart = 0;
                ui->stackedWidget->setCurrentWidget(ProgramWidght[m_nWidghtIndexNow]);
            }
            else if(m_nMainWidghtNow == OffestWidghts)
            {
                emit m_OffestTimeStop[m_nWidghtIndexLast]();
                emit m_OffestTimeStart[m_nWidghtIndexNow]();
                m_nWidghtIndexLast = m_nWidghtIndexNow;
                m_nChooseBtnStart = 0;
                ui->stackedWidget->setCurrentWidget(OffestWidght[m_nWidghtIndexNow]);
            }
            else if(m_nMainWidghtNow == SystemWidghts)
            {
                emit m_SystemTimeStop[m_nWidghtIndexLast]();
                emit m_SystemTimeStart[m_nWidghtIndexNow]();
                m_nWidghtIndexLast = m_nWidghtIndexNow;
                m_nChooseBtnStart = 0;
                ui->stackedWidget->setCurrentWidget(SystemWidght[m_nWidghtIndexNow]);
            }
            else if(m_nMainWidghtNow == GraphicsWidghts)
            {
                emit m_GraphicsTimeStop[m_nWidghtIndexLast]();
                emit m_GraphicsTimeStart[m_nWidghtIndexNow]();
                m_nWidghtIndexLast = m_nWidghtIndexNow;
                m_nChooseBtnStart = 0;
                ui->stackedWidget->setCurrentWidget(GraphicsWidght[m_nWidghtIndexNow]);
            }
            else if(m_nMainWidghtNow == MessageWidghts)
            {
                emit m_MessageTimeStop[m_nWidghtIndexLast]();
                emit m_MessageTimeStart[m_nWidghtIndexNow]();
                m_nWidghtIndexLast = m_nWidghtIndexNow;
                m_nChooseBtnStart = 0;
                ui->stackedWidget->setCurrentWidget(MessageWidght[m_nWidghtIndexNow]);
            }
            else if(m_nMainWidghtNow == HelpWidghts)
            {
                emit m_HelpTimeStop[m_nWidghtIndexLast]();
                emit m_HelpTimeStart[m_nWidghtIndexNow]();
                m_nWidghtIndexLast = m_nWidghtIndexNow;
                m_nChooseBtnStart = 0;
                ui->stackedWidget->setCurrentWidget(HelpWidght[m_nWidghtIndexNow]);
            }
            ChangeChooseBtnName(m_nWidghtIndexNow);
        }
        ConnectAndQueryToPMAC();
        CycleAlarmChecking();
        CycleShowMessage();
        if(m_nPLC_LastState != m_nPLC_State)
        {
            //! 将PLC运行状态发送给画图模块
            if (m_nPLC_State == 1 || m_nPLC_State == 4 || m_nPLC_State == 0)
            {
                if(m_nPLC_State == 1)
                {
                    if(m_nPLC_LastState == 5)
                    {
                        m_PLCStatus_Draw = 4;
                    }
                    else
                    {
                        m_PLCStatus_Draw = 1;
                    }
                }
                else
                {
                    m_PLCStatus_Draw = m_nPLC_State;
                }
                emit sendPLCStatusSignal(m_PLCStatus_Draw);
            }


            m_nPLC_LastState = m_nPLC_State;
            PLC_StateChangeResponse();
        }
        if(m_bSerialConnectSuccess)
        {
            if(m_bLedStatus_DownLoad)
            {
                UART_MOSI temp_1;
                temp_1.head = 0x5AA5;
                temp_1.address =0x03;
                temp_1.dataLen = 0x09;
                temp_1.run_state = Keyled;
                temp_1.data = MyGlobalValDef::m_Light.light_1;
                temp_1.crc_data = mySerialPort->m_serial->MODBUS_CRC16_v3((uint8_t*)&temp_1,7);
                serialWriteData(temp_1);

                //qDebug() << "temp_1.data" << temp_1.data;

                m_nOldLight_1 = MyGlobalValDef::m_Light.light_1;
                usleep(50000);

                UART_MOSI temp_2;
                temp_2.head = 0x5AA5;
                temp_2.address =0x03;
                temp_2.dataLen = 0x09;
                temp_2.run_state = Keyled2;
                temp_2.data = MyGlobalValDef::m_Light.light_2;
                temp_2.crc_data = mySerialPort->m_serial->MODBUS_CRC16_v3((uint8_t*)&temp_2,7);
                serialWriteData(temp_2);

                //qDebug() << "temp_2.data" << temp_2.data;

                m_nOldLight_2= MyGlobalValDef::m_Light.light_2;

                usleep(50000);

                UART_MOSI temp_3;
                temp_3.head = 0x5AA5;
                temp_3.address =0x03;
                temp_3.dataLen = 0x09;
                temp_3.run_state = Keyled3;
                temp_3.data = MyGlobalValDef::m_Light.light_3;
                temp_3.crc_data = mySerialPort->m_serial->MODBUS_CRC16_v3((uint8_t*)&temp_3,7);
                serialWriteData(temp_3);

                //qDebug() << "temp_3.data" << temp_3.data;

                m_nOldLight_3 = MyGlobalValDef::m_Light.light_3;

                usleep(50000);


                //斜车启用
#ifdef Debug_INCLINE
                UART_MOSI temp_4;
                temp_4.head = 0x5AA5;
                temp_4.address =0x03;
                temp_4.dataLen = 0x09;
                temp_4.run_state = keyled4;
                temp_4.data = MyGlobalValDef::m_Light.light_4;
                temp_4.crc_data = mySerialPort->m_serial->MODBUS_CRC16_v3((uint8_t*)&temp_4,7);
                serialWriteData(temp_4);

                //qDebug() << "temp_4.data" << temp_4.data;

                m_nOldLight_4 = MyGlobalValDef::m_Light.light_4;

#endif

                m_bLedStatus_DownLoad = false;
            }
        }
        if(m_nPLC_Model == 0 || m_nPLC_Model == 1 || m_nPLC_Model == 4 || m_nPLC_Model == 5 || m_nPLC_Model == 6) //自动模式
        {
            if(m_bEnterMDI_Mode)
            {
                QString strSend_1 = "CLOSE M300=0 M301=0";
                TCP_Send_CMD_Online(strSend_1.toLatin1(),"MainWindow",0,0);
                m_bPLC_Resetting = true;
                m_bGCodeReset = true;
                m_bGCodeDownload = false;   //停止下载
                m_nGcodeDownloadCount = 1;
                m_nJumpModeDownloadCount = 1;
                m_bGCodeFirstDownload = true;
                m_nBufferFirstLineNumber = 0;         //缓冲区第一行
                m_nBufferGCodeEndNumber = 0;      //缓冲区G代码最后一行
                m_nGCodeCurrentRunNumber = 0;
                m_nGCodeMainDisplayNumber = 0;
                m_bMainNumbeInit = true;
                m_bDownloadParameterBeforeRunning = false;
                if(m_bOpenMacrosDownload)
                {
                    m_bMacrosDownloadFirst = true;
                }

                if(m_bTriggerLoopM99)
                {
                    m_bTriggerLoopM99 = false;
                }
                m_bPLC_Resetting = false;
                m_bGCodeReset = false;
                myNCTranslTHread->setResetFlag();
                m_bJumpSegmentsOpen = false;
               // MyGlobalValDef::g_JudgeDone = false;
                MyGlobalValDef::g_Flag_3000 = false;
                MyGlobalValDef::g_CaucleDone = false;
                m_bModeCodeDownloadFinish = false;
                MainWindow::m_SendCountDraw = 0;
                m_bGCodeErrDisplay = true;
                emit SendMDIFileSaveSingal();
//                m_strLoadFileName = m_strLastAutoFilePath;
                m_bEnterMDI_Mode = false;
                GCodePreproces();
                if(!MainWindow::m_bMDIBtnUnfold)
                {
                    MainWindow::m_bMDIBtnUnfold = true;
                }
            }
        }
        else if(m_nPLC_Model == 2) //MDI模式
        {
            if(!m_bEnterMDI_Mode)
            {
                QString strSend_1 = "CLOSE M300=0 M301=0";
                TCP_Send_CMD_Online(strSend_1.toLatin1(),"MainWindow",0,0);
//                m_strLastAutoFilePath = m_strLoadFileName;
//                m_strLoadFileName = m_strMDI_FileName;
                m_bEnterMDI_Mode = true;
//                btn_Main_form_clicked();
                if(!MainWindow::m_bMDIBtnUnfold)
                {
                    MainWindow::m_bMDIBtnUnfold = true;
                }
                qDebug() << "this is sendMDIFileLoad";
                emit SendMDIFileLoadSingal();
            }
        }
        if(MyGlobalValDef::g_CaucleDone2)
        {
            bool bTemp = false;   //宏程序
            emit SendGCodeList(MyGlobalValDef::g_GCodeLst, bTemp ? 1 : 0);

            MainWindow::m_SendCountDraw = 1;

            MyGlobalValDef::g_CaucleDone2 = false;
        }

    }
    else
    {
        m_nPageFlushCount++;
    }

    GCodeDownloadProcessing();
}
void MainWindow::GCodeDownloadProcessing()     // G代码下载处理
{
    if(MyGlobalValDef::g_ErrFlag && m_bGCodeErrDisplay)
    {
        m_bGCodeErrDisplay = false;
        if(MyGlobalValDef::g_ErrStrLst.size() > 0)
        {
            QString str = MyGlobalValDef::g_ErrStrLst[0];

            RecvPromptInfo(str);
        }
    }
    else
    {
        if(m_nModeStartGet)
        {
            if(MyGlobalValDef::g_Flag_Judge_4000 && (MyGlobalValDef::g_GMLst.size() > m_nBreakpointLineNum + 2000 || MyGlobalValDef::g_JudgeDone))
            {
                m_listGMFSTModality = MyGlobalValDef::g_GMLst;
                if(m_nBreakpointLineNum > 0)
                {
                     QString  temp;
                    if(m_listGMFSTModality[m_nBreakpointLineNum-1].trimmed() != "")
                    {
                        QString  temp = m_listGMFSTModality[m_nBreakpointLineNum-1].trimmed();
                        JumpModeCodelist = temp.split(",");
                        m_nJumpModeDownloadCount = 1;
                    }
                    m_nModeStartGet = false;
                    m_bJumpSegmentsOpen = true;
                }
            }
        }

        if(m_bJumpSegmentsOpen)
        {
            if(!MainWindow::g_StartToPMAC_CmdFlag && m_bGCodeDownload && PMAC_IsConnect && !m_bGCodeDownloading \
            && m_bGCodePreprocesFinish && !m_bOpenMacrosDownload)
            {
                if(JumpModeCodelist.length() > 0)
                {
                    if(m_nJumpModaRunningNumber > JumpModeCodelist.length() || m_nJumpModaRunningNumber == JumpModeCodelist.length() ||
                       m_listGMFSTModality[m_nBreakpointLineNum-1].trimmed() == "" || m_nJumpModeBufferGCodeEndNumber == JumpModeCodelist.length())
                    {
                        m_bCodeJumpDownload = true;
                        m_bJumpSegmentsOpen = false;
                        m_bModeCodeDownloadFinish = true;
                    }
                    else
                    {
                        if(m_nJumpModeBufferGCodeEndNumber < JumpModeCodelist.length())
                        {
                            m_bGCodeDownloading = true;
                            DownloadModality_GMFST();
                        }
                    }
                }
                else
                {
                    m_bCodeJumpDownload = true;
                    m_bJumpSegmentsOpen = false;
                    m_bModeCodeDownloadFinish = true;
                }
            }
        }

        if(m_bModeCodeDownloadFinish && MyGlobalValDef::g_Flag_3000)
        {
            QStringList temp_1 = MyGlobalValDef::g_NewGCodeLst.last().split("M301");

            QStringList temp_2 = temp_1[0].split("==");


            if(MyGlobalValDef::g_Flag_3000 && (temp_2.last().toInt() > m_nBreakpointLineNum + 2000 || MyGlobalValDef::g_CaucleDone))
            {
                if(!MainWindow::g_StartToPMAC_CmdFlag && m_bGCodeDownload && PMAC_IsConnect && !m_bGCodeDownloading \
                && m_bGCodePreprocesFinish && m_nBufferGCodeEndNumber < MyGlobalValDef::g_NewGCodeLst.length() && !m_bOpenMacrosDownload)
                {
                    if(!m_bSystemSuspend && m_bTriggerLoopM99 && m_nGCodeCurrentRunNumber < m_nTriggerLoopM99)
                    {
                        ;
                    }
                    else
                    {
                        if(!m_bSystemSuspend && m_bTriggerLoopM99 && !m_bTriggerLoopRunM99)
                        {
                            m_bTriggerLoopRunM99 = true;
                            GCodePreproces();
                            m_bTriggerLoopM99 = false;
                            m_nGcodeDownloadCount = 1;
                            m_nJumpModeDownloadCount = 1;
                            m_nBufferFirstLineNumber = 0;
                            m_nBufferGCodeEndNumber = 0;
                            QString strSend = "CLOSE M300=0 M301=0";
                            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,300);

                        }
                        if(m_bSystemSuspend)
                        {
                            m_bSystemSuspend = false;
                        }
                        if(!m_bTriggerLoopRunM99)
                        {
                            m_bGCodeRunFinish = false;
                            m_bGCodeDownloading = true;
                            DownloadCode_G();
                            GCodeIsGoingFlag = true;
                        }
                    }
                }
            }
        }
    }
}
void MainWindow::PLC_StateChangeResponse()                               // PLC状态改变响应
{
    qDebug()<<"触发响应";
    if(MainWindow::g_StartToPMAC_CmdFlag)
    {
        return;
    }

    if(m_nPLC_State == 1)   //下载请求
    {
        if(!m_bGCodeDownload)
        {
            qDebug()<<"响应下载请求_1";
            if(MyGlobalValDef::g_ResetDone)
            {
                if(!m_bPauseFlag)
                {
                    GCodePreprocesBeforeStart();
                }

            }
            m_bGCodeErrDisplay = true;
            m_nModeStartGet = true;
            QTime sendTime = QTime::currentTime();
            QString temp = "CLOSE P1097 = 1";  //响应下载请求
            TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,45);
            qDebug()<<"响应下载请求_2";
            m_bGCodeDownload = true;   //开始下载

            m_bPauseFlag = false;
        }
    }
    else if(m_bBtnStopPressConfirm && (m_nPLC_State == 2 || m_nPLC_State == 5)/* && m_nInPlaceSignal*/)  //停止下载请求
    {
        qDebug()<< "响应停止下载请求1"<<m_bBtnStopPressConfirm << m_nPLC_State << m_nInPlaceSignal;
        if(m_bGCodeDownload)
        {
            m_bMachineStopping = true;
            m_bGCodeDownload = false;   //停止下载
            QString temp = "CLOSE P5121 P5122 P5123 P5111 P5102 P5119 P5118 Q106 Q119";  //停止前记录当前状态
            TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,200);

            temp = "CLOSE P1097 = 2";  //响应停止下载请求
            TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,201);
            qDebug()<<"响应停止下载请求";
            m_bJumpSegmentsOpen = false;
            m_bModeCodeDownloadFinish = false;

            m_bPauseFlag = true;

        }
    }
    else if(m_nPLC_State == 3) //复位请求
    {
        if(!m_bGCodeReset)
        {
            m_bPLC_Resetting = true;
            m_bGCodeReset = true;
            m_bGCodeDownload = false;   //停止下载
            m_nGcodeDownloadCount = 1;
            m_nJumpModeDownloadCount = 1;
            m_bGCodeFirstDownload = true;
            m_nBufferFirstLineNumber = 0;         //缓冲区第一行
            m_nBufferGCodeEndNumber = 0;      //缓冲区G代码最后一行
            m_nGCodeCurrentRunNumber = 0;
            m_nGCodeMainDisplayNumber = 0;
            m_nJumpModeBufferGCodeEndNumber = 0;
            m_bMainNumbeInit = true;
            m_bPauseFlag = false;
            m_bDownloadParameterBeforeRunning = false;
            if(m_bOpenMacrosDownload)
            {
                m_bMacrosDownloadFirst = true;
            }
            QString temp = "CLOSE P1097 = 3";  //响应复位请求
            TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,0);

            QString strSend_1 = "CLOSE M300=0 M301=0";
            TCP_Send_CMD_Online(strSend_1.toLatin1(),"MainWindow",0,0);
            if(m_bTriggerLoopM99)
            {
                m_bTriggerLoopM99 = false;
            }
            m_bPLC_Resetting = false;
            m_bGCodeReset = false;
            myNCTranslTHread->setResetFlag();
            qDebug()<<"响应复位请求";
            m_bJumpSegmentsOpen = false;
            //MyGlobalValDef::g_JudgeDone = false;
            MyGlobalValDef::g_Flag_3000 = false;
            MyGlobalValDef::g_CaucleDone = false;
            MainWindow::m_SendCountDraw = 0;
            m_bModeCodeDownloadFinish = false;
            m_bGCodeErrDisplay = true;
            RecvPromptInfo("复位完成");
        }
    }
    if(m_nPLC_ResponseState == 4 && !m_bGCodeRunFinish) //zhubeihao
    {
        m_bGCodeRunFinish = true;
        m_bGCodeDownload = false;   //停止下载
        m_nGcodeDownloadCount = 1;
        m_nJumpModeDownloadCount = 1;
        m_bGCodeFirstDownload = true;
        m_nBufferFirstLineNumber = 0;         //缓冲区第一行
        m_nBufferGCodeEndNumber = 0;      //缓冲区G代码最后一行
        m_nGCodeCurrentRunNumber = 0;
        m_nGCodeMainDisplayNumber = 0;
        m_bModeCodeDownloadFinish = false;
        m_bMainNumbeInit = true;
        if(m_bOpenMacrosDownload)
        {
            m_bMacrosDownloadFirst = true;
        }
        if(m_bTriggerLoopM99)
        {
            m_bTriggerLoopM99 = false;
        }
        QString strSend_1 = "CLOSE M300=0 M301=0";
        TCP_Send_CMD_Online(strSend_1.toLatin1(),"MainWindow",0,0);
        qDebug()<<"响应程序完成";
        RecvPromptInfo("程序完成");
    }

    if(m_nPLC_State == 0 && TimeIsDiff)
    {
        m_dProcessTimeInit = m_dProcessTimeTotal;
       // qDebug() << "m_dProcessTimeInit = " << m_dProcessTimeInit;
        emit MainSelectButtonSignal_00(QString("保存加工信息"));
        GCodeIsGoingFlag = false;
        TimeIsDiff = false;
    }
}
//void MainWindow::ProgramRecvPlcPath(QString strPath)
//{
//    pre_compile compile;
//    m_PlcDownloadList.clear();
//    m_PlcDownloadList = compile.precompileFile(strPath);
//    PlcDownload.init(m_PlcDownloadList);
//    QByteArray cmd = PlcDownload.advance(map);
//    m_bPLC_Downloading = true;
//    TCP_Send_CMD_Online(cmd);
//}

void MainWindow::PageInitialize()   //初始化
{
    /*******************************
     * 初始界面：位置界面 七主界面之一
     * 页面标志 MainWidghts
     * 页面编号 0
    ********************************/
    MainWidght[0] = new Frm_Main;
    ui->stackedWidget->addWidget(MainWidght[0]);

    connect(this,SIGNAL(MainSelectButtonSignal_00(QString)),MainWidght[0],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(MainTimeStart_00()),MainWidght[0],SLOT(TimeStart()));
    connect(this,SIGNAL(MainTimeStop_00()),MainWidght[0],SLOT(TimeStop()));
    m_MainSelectBtnSignal.push_back(std::bind(&MainWindow::MainSelectButtonSignal_00,this,std::placeholders::_1));
    m_MainTimeStart.push_back(std::bind(&MainWindow::MainTimeStart_00,this));
    m_MainTimeStop.push_back(std::bind(&MainWindow::MainTimeStop_00,this));

    connect(MainWidght[0],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(this,SIGNAL(SendLoadingGCodeSingal()),MainWidght[0],SLOT(LoadingGCode()));
    connect(MainWidght[0],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));
    connect(MainWidght[0],SIGNAL(LoadingGCodeAgain()),this,SLOT(GCodePreproces()));
    connect(this,SIGNAL(SendMDIFileLoadSingal()),MainWidght[0],SLOT(LoadingMDICode()));
    connect(this,SIGNAL(SendMDIFileSaveSingal()),MainWidght[0],SLOT(MDIFileSave()));


    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMainChooseBtnName[0] << "绝对"<< "相对"<< "机械"
                              << "跳段"
                              << "" << "" << ""
                              << "";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMainChooseBtnPicture[0] << "main_absolute"<< "main_relative"<< "main_gear"
                                 << ""
                                 << "" << "" << ""
                                 << "";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMainChooseBtnName_RelCoordinates << "X 轴  清 除" << "Z 轴  清 除" << "全 部  清 除"
                                          << "1/2X 坐 标" << "1/2Z 坐 标" << ""
                                          << ""
                                          << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMainChooseBtnPicture_RelCoordinates << "" << "" << ""
                                             << "" << "" << ""
                                             << ""
                                             << "";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMainChooseBtnName_MDI << "MDI  输 入" << "MDI  清 空" << "MDI  加 载"
                               << "" << "" << ""
                               << ""
                               << "";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMainChooseBtnPicture_MDI << "" << "" << ""
                                  << "" << "" << ""
                                  << ""
                                  << "";

    /*******************************
     * 程序界面 七主界面之一
     * 页面标志 ProgramWidghts
     * 页面编号 0
    ********************************/
    ProgramWidght[0] = new Frm_Program;
    ui->stackedWidget->addWidget(ProgramWidght[0]);
    ProgramWidght[0]->installEventFilter(this);

    connect(this,SIGNAL(ProgramSelectButtonSignal_00(QString)),ProgramWidght[0],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(ProgramTimeStart_00()),ProgramWidght[0],SLOT(TimeStart()));
    connect(this,SIGNAL(ProgramTimeStop_00()),ProgramWidght[0],SLOT(TimeStop()));
    m_ProgramSelectBtnSignal.push_back(std::bind(&MainWindow::ProgramSelectButtonSignal_00,this,std::placeholders::_1));
    m_ProgramTimeStart.push_back(std::bind(&MainWindow::ProgramTimeStart_00,this));
    m_ProgramTimeStop.push_back(std::bind(&MainWindow::ProgramTimeStop_00,this));

    connect(ProgramWidght[0],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(ProgramWidght[0],SIGNAL(SendGcodePreprocesSignal()),this,SLOT(GCodePreproces()));
    connect(ProgramWidght[0],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));
    connect(ProgramWidght[0],SIGNAL(SendGcodeJumpSegmentsSignal(int)),this,SLOT(RecvGcodeJumpSegmentsSignal(int)));
//    connect(ProgramWidght[0],SIGNAL(SendPlcPath(QString)),this,SLOT(ProgramRecvPlcPath(QString)));

    m_strProgramChooseBtnName[0]<< "打开" << "新建" << "复制"
                                << "粘贴" << "删除" << "加载"
                                << "导 入  导 出" << "文件夹管理" ;

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strProgramChooseBtnPicture[0] << "program_open" << "program_new" << "program_copy"
                                    << "program_paste" << "program_delete" << "program_load"
                                    << "program_load" << "";


    /*******************************
     * 编辑界面 程序子界面
     * 页面标志 ProgramWidghts
     * 页面编号 1
    ********************************/
    ProgramWidght[1] = new Frm_Program_Edit;
    ui->stackedWidget->addWidget(ProgramWidght[1]);
    ProgramWidght[1]->installEventFilter(this);

    connect(this,SIGNAL(ProgramSelectButtonSignal_01(QString)),ProgramWidght[1],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(ProgramTimeStart_01()),ProgramWidght[1],SLOT(TimeStart()));
    connect(this,SIGNAL(ProgramTimeStop_01()),ProgramWidght[1],SLOT(TimeStop()));
    m_ProgramSelectBtnSignal.push_back(std::bind(&MainWindow::ProgramSelectButtonSignal_01,this,std::placeholders::_1));
    m_ProgramTimeStart.push_back(std::bind(&MainWindow::ProgramTimeStart_01,this));
    m_ProgramTimeStop.push_back(std::bind(&MainWindow::ProgramTimeStop_01,this));

    connect(ProgramWidght[1],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(ProgramWidght[1],SIGNAL(SendGcodePreprocesSignal()),this,SLOT(GCodePreproces()));
    connect(ProgramWidght[1],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));
    connect(ProgramWidght[1],SIGNAL(SendGcodeJumpSegmentsSignal(int)),this,SLOT(RecvGcodeJumpSegmentsSignal(int)));
    connect(ProgramWidght[0],SIGNAL(SendFilePath(QString)),ProgramWidght[1],SLOT(RecvFilePath(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strProgramChooseBtnName[1]<< "加载" << "搜寻" << "取代"
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strProgramChooseBtnPicture[1] << "program_load" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "";


    /*******************************
     * 导入导出界面 程序子界面
     * 页面标志 ProgramWidghts
     * 页面编号 2
    ********************************/
    ProgramWidght[2] = new Frm_Program_Import_Or_Export;
    ui->stackedWidget->addWidget(ProgramWidght[2]);
    ProgramWidght[2]->installEventFilter(this);

    connect(this,SIGNAL(ProgramSelectButtonSignal_02(QString)),ProgramWidght[2],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(ProgramTimeStart_02()),ProgramWidght[2],SLOT(TimeStart()));
    connect(this,SIGNAL(ProgramTimeStop_02()),ProgramWidght[2],SLOT(TimeStop()));
    m_ProgramSelectBtnSignal.push_back(std::bind(&MainWindow::ProgramSelectButtonSignal_02,this,std::placeholders::_1));
    m_ProgramTimeStart.push_back(std::bind(&MainWindow::ProgramTimeStart_02,this));
    m_ProgramTimeStop.push_back(std::bind(&MainWindow::ProgramTimeStop_02,this));

    connect(ProgramWidght[2],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(ProgramWidght[2],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));


    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strProgramChooseBtnName[2]<< "导入" << "导出" << "切 换  焦 点"
                                << "选 择" << "取 消  选 择" << "开 启  传 输"
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strProgramChooseBtnPicture[2] << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "";

    /*******************************
     * 文件夹管理界面 程序子界面
     * 页面标志 ProgramWidghts
     * 页面编号 3
    ********************************/
    ProgramWidght[3] = new Frm_Program_Folder_Management;
    ui->stackedWidget->addWidget(ProgramWidght[3]);
    ProgramWidght[3]->installEventFilter(this);

    connect(this,SIGNAL(ProgramSelectButtonSignal_03(QString)),ProgramWidght[3],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(ProgramTimeStart_03()),ProgramWidght[3],SLOT(TimeStart()));
    connect(this,SIGNAL(ProgramTimeStop_03()),ProgramWidght[3],SLOT(TimeStop()));
    m_ProgramSelectBtnSignal.push_back(std::bind(&MainWindow::ProgramSelectButtonSignal_03,this,std::placeholders::_1));
    m_ProgramTimeStart.push_back(std::bind(&MainWindow::ProgramTimeStart_03,this));
    m_ProgramTimeStop.push_back(std::bind(&MainWindow::ProgramTimeStop_03,this));

    connect(ProgramWidght[3],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));


    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strProgramChooseBtnName[3]<< "新建" << "删除" << ""
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strProgramChooseBtnPicture[3] << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "";

    /*******************************
     * 偏置坐标系设置界面 七主界面之一
     * 页面标志 OffestWidghts
     * 页面编号 0
    ********************************/
    OffestWidght[0] = new Frm_Offset;
    ui->stackedWidget->addWidget(OffestWidght[0]);

    connect(this,SIGNAL(OffestSelectButtonSignal_00(QString)),OffestWidght[0],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(OffestTimeStart_00()),OffestWidght[0],SLOT(TimeStart()));
    connect(this,SIGNAL(OffestTimeStop_00()),OffestWidght[0],SLOT(TimeStop()));
    m_OffestSelectBtnSignal.push_back(std::bind(&MainWindow::OffestSelectButtonSignal_00,this,std::placeholders::_1));
    m_OffestTimeStart.push_back(std::bind(&MainWindow::OffestTimeStart_00,this));
    m_OffestTimeStop.push_back(std::bind(&MainWindow::OffestTimeStop_00,this));

    connect(OffestWidght[0],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(OffestWidght[0],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnName[0] << "刀偏" << "刀 库  清 单" << "工 件  坐 标"
                                << "自定义" << "修磨" << "测量"
                                << ""
                                << "保存";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnPicture[0]  << "offset_knife" << "" << "offset_workpiece-coordinates"
                                    << "" << "" << ""
                                    << ""
                                    << "";

    /*******************************
     * 工件坐标 偏置界面子界面
     * 页面标志 OffestWidghts
     * 页面编号 1
    ********************************/
    OffestWidght[1] = new Frm_Offset_Coordinates;
    ui->stackedWidget->addWidget(OffestWidght[1]);

    connect(this,SIGNAL(OffestSelectButtonSignal_01(QString)),OffestWidght[1],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(OffestTimeStart_01()),OffestWidght[1],SLOT(TimeStart()));
    connect(this,SIGNAL(OffestTimeStop_01()),OffestWidght[1],SLOT(TimeStop()));
    m_OffestSelectBtnSignal.push_back(std::bind(&MainWindow::OffestSelectButtonSignal_01,this,std::placeholders::_1));
    m_OffestTimeStart.push_back(std::bind(&MainWindow::OffestTimeStart_01,this));
    m_OffestTimeStop.push_back(std::bind(&MainWindow::OffestTimeStop_01,this));

    connect(OffestWidght[1],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(OffestWidght[1],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnName[1] << "写入 G54" << "写入 G55" << "写入 G56"
                                << "写入 G57" << "写入 G58" << "写入 G59"
                                << "写入 EXT"
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnPicture[1]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 刀库 偏置界面子界面
     * 页面标志 OffestWidghts
     * 页面编号 2
    ********************************/
    OffestWidght[2] = new Frm_Offset_Magazine_List;
    ui->stackedWidget->addWidget(OffestWidght[2]);

    connect(OffestWidght[2],SIGNAL(SendMagazineList(QString)), OffestWidght[0], SLOT(RecvMagazineList(QString)));

    connect(this,SIGNAL(OffestSelectButtonSignal_02(QString)),OffestWidght[2],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(OffestTimeStart_02()),OffestWidght[2],SLOT(TimeStart()));
    connect(this,SIGNAL(OffestTimeStop_02()),OffestWidght[2],SLOT(TimeStop()));
    m_OffestSelectBtnSignal.push_back(std::bind(&MainWindow::OffestSelectButtonSignal_02,this,std::placeholders::_1));
    m_OffestTimeStart.push_back(std::bind(&MainWindow::OffestTimeStart_02,this));
    m_OffestTimeStop.push_back(std::bind(&MainWindow::OffestTimeStop_02,this));

    connect(OffestWidght[2],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(OffestWidght[2],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnName[2] << "新增" << "更改" << "保存"
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnPicture[2]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 自定义P 偏置界面子界面
     * 页面标志 OffestWidghts
     * 页面编号 3
    ********************************/
    OffestWidght[3] = new Frm_Offset_Custom_Variable;
    ui->stackedWidget->addWidget(OffestWidght[3]);

    connect(this,SIGNAL(OffestSelectButtonSignal_03(QString)),OffestWidght[3],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(OffestTimeStart_03()),OffestWidght[3],SLOT(TimeStart()));
    connect(this,SIGNAL(OffestTimeStop_03()),OffestWidght[3],SLOT(TimeStop()));
    m_OffestSelectBtnSignal.push_back(std::bind(&MainWindow::OffestSelectButtonSignal_03,this,std::placeholders::_1));
    m_OffestTimeStart.push_back(std::bind(&MainWindow::OffestTimeStart_03,this));
    m_OffestTimeStop.push_back(std::bind(&MainWindow::OffestTimeStop_03,this));

    connect(OffestWidght[3],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(this,SIGNAL(OffsetCustomVariableReturnData(QString)),OffestWidght[3],SLOT(ReceiveData(QString)));
    connect(OffestWidght[3],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnName[3] << "" << "" << ""
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnPicture[3]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 修磨界面 偏置界面子界面
     * 页面标志 OffestWidghts
     * 页面编号 4
    ********************************/
    OffestWidght[4] = new Frm_Offset_Grind_And_Polish;
    ui->stackedWidget->addWidget(OffestWidght[4]);

    connect(this,SIGNAL(OffestSelectButtonSignal_04(QString)),OffestWidght[4],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(OffestTimeStart_04()),OffestWidght[4],SLOT(TimeStart()));
    connect(this,SIGNAL(OffestTimeStop_04()),OffestWidght[4],SLOT(TimeStop()));
    m_OffestSelectBtnSignal.push_back(std::bind(&MainWindow::OffestSelectButtonSignal_04,this,std::placeholders::_1));
    m_OffestTimeStart.push_back(std::bind(&MainWindow::OffestTimeStart_04,this));
    m_OffestTimeStop.push_back(std::bind(&MainWindow::OffestTimeStop_04,this));

    connect(OffestWidght[4],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(OffestWidght[4],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));


    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnName[4] << "自动修磨" << "手动修磨" << "参数下载"
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnPicture[4]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 测量界面 偏置界面子界面
     * 页面标志 OffestWidghts
     * 页面编号 8
    ********************************/
    OffestWidght[5] = new Frm_Offset_Measurement;
    ui->stackedWidget->addWidget(OffestWidght[5]);

    connect(this,SIGNAL(OffestSelectButtonSignal_05(QString)),OffestWidght[5],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(OffestTimeStart_05()),OffestWidght[5],SLOT(TimeStart()));
    connect(this,SIGNAL(OffestTimeStop_05()),OffestWidght[5],SLOT(TimeStop()));
    m_OffestSelectBtnSignal.push_back(std::bind(&MainWindow::OffestSelectButtonSignal_05,this,std::placeholders::_1));
    m_OffestTimeStart.push_back(std::bind(&MainWindow::OffestTimeStart_05,this));
    m_OffestTimeStop.push_back(std::bind(&MainWindow::OffestTimeStop_05,this));

    connect(OffestWidght[5],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(OffestWidght[5],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));


    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnName[5] << "完成" << "" << ""
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strOffestChooseBtnPicture[5]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 系统界面 七主界面之一
     * 页面标志 SystemWidghts
     * 页面编号 0
    ********************************/
    SystemWidght[0] = new Frm_System;
    ui->stackedWidget->addWidget(SystemWidght[0]);

    connect(this,SIGNAL(SystemSelectButtonSignal_00(QString)),SystemWidght[0],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_00()),SystemWidght[0],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_00()),SystemWidght[0],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_00,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_00,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_00,this));

    connect(SystemWidght[0],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(SystemWidght[0],SIGNAL(SendMotorNumberChangeSignal()),OffestWidght[1],SLOT(SetMotorNumber()));
    connect(SystemWidght[0],SIGNAL(SendMotorNumberChangeSignal()),MainWidght[0],SLOT(SetMotorNumber()));
    connect(SystemWidght[0],SIGNAL(SendMotorNumberChangeSignal()),OffestWidght[0],SLOT(SetMotorNumber()));
    connect(SystemWidght[0],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[0] << "系 统  参 数" << "伺 服  参 数"
                                << "主 轴  参 数" << "坐标系" << "外 设  参 数"
                                << "诊断"    << "高 级  调 试" << "螺 距  补 偿"
                                << "";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[0]  << "system_system" << "system_axle-parameters"
                                    << "system_system" << "system_coordinates" << "system_diagnosis"
                                    << "system_diagnosis" << "" << ""
                                    << "";

    /*******************************
     * 轴参数界面 系统界面子界面
     * 页面标志 SystemWidghts
     * 页面编号 1
    ********************************/
    SystemWidght[1] = new Frm_Sys_Axis_Program;
    ui->stackedWidget->addWidget(SystemWidght[1]);

    connect(this,SIGNAL(SystemSelectButtonSignal_01(QString)),SystemWidght[1],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_01()),SystemWidght[1],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_01()),SystemWidght[1],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_01,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_01,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_01,this));

    connect(SystemWidght[1],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(SystemWidght[1],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));
    connect(this,SIGNAL(SystemSendData_01(QString)),SystemWidght[1],SLOT(RecvData(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[1] << "轴X" << "轴Z" << "轴B1"
                                << "轴B2" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[1]  << "system_motor-add" << "system_motor-add" << "system_motor-add"
                                    << "system_motor-add" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 数据采集数界面 系统界面子界面
     * 页面标志 SystemWidghts
     * 页面编号 2
    ********************************/
    SystemWidght[2] = new Frm_Sys_Data_Collection;
    ui->stackedWidget->addWidget(SystemWidght[2]);

    connect(this,SIGNAL(SystemSelectButtonSignal_02(QString)),SystemWidght[2],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_02()),SystemWidght[2],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_02()),SystemWidght[2],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_02,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_02,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_02,this));

    connect(SystemWidght[2],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(SystemWidght[2],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));
    connect(this,SIGNAL(SystemSendData_02(QString)),SystemWidght[2],SLOT(RecvData(QString)));


    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[2] << "工 件  主 轴" << "刀 具  主轴1" << "刀 具  主轴2"
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[2]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 坐标系界面 系统界面子界面
     * 页面标志 SystemWidghts
     * 页面编号 3
    ********************************/
    SystemWidght[3] = new Frm_Sys_Coordinates;
    ui->stackedWidget->addWidget(SystemWidght[3]);

    connect(this,SIGNAL(SystemSelectButtonSignal_03(QString)),SystemWidght[3],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_03()),SystemWidght[3],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_03()),SystemWidght[3],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_03,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_03,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_03,this));

    connect(SystemWidght[3],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(SystemWidght[3],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));
    connect(this,SIGNAL(SystemSendData_03(QString)),SystemWidght[3],SLOT(RecvData(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[3] << "" << "" << ""
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[3]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * FPGA界面 系统界面子界面
     * 页面标志 SystemWidghts
     * 页面编号 4
    ********************************/
    SystemWidght[4] = new Frm_Sys_FPGA;
    ui->stackedWidget->addWidget(SystemWidght[4]);

    connect(this,SIGNAL(SystemSelectButtonSignal_04(QString)),SystemWidght[4],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_04()),SystemWidght[4],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_04()),SystemWidght[4],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_04,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_04,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_04,this));

    connect(SystemWidght[4],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(SystemWidght[4],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[4] << "" << "" << ""
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[4]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 输入状态界面 系统界面子界面  Diagnosis主界面
     * 页面标志 SystemWidghts
     * 页面编号 5
    ********************************/
    SystemWidght[5] = new Frm_Sys_MainAxisStatis_Diag;
    ui->stackedWidget->addWidget(SystemWidght[5]);

    connect(this,SIGNAL(SystemSelectButtonSignal_05(QString)),SystemWidght[5],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_05()),SystemWidght[5],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_05()),SystemWidght[5],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_05,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_05,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_05,this));

    connect(SystemWidght[5],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[5] << "辅轴状态" << "外设状态" << "电机状态"
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[5]  << "system_main_axis" << "system_device" << "system_dx_motor-status"
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 输出状态界面 系统界面子界面  Diagnosis子界面
     * 页面标志 SystemWidghts
     * 页面编号 6
    ********************************/
    SystemWidght[6] = new Frm_Sys_Dev_Diagon;
    ui->stackedWidget->addWidget(SystemWidght[6]);

    connect(this,SIGNAL(SystemSelectButtonSignal_06(QString)),SystemWidght[6],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_06()),SystemWidght[6],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_06()),SystemWidght[6],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_06,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_06,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_06,this));

    connect(SystemWidght[6],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[6] << "辅轴状态" << "外设状态" << "电机状态"
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[6]  << "system_main_axis" << "system_device" << "system_dx_motor-status"
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 位置信息界面 系统界面子界面  Diagnosis子界面
     * 页面标志 SystemWidghts
     * 页面编号 7
    ********************************/
    SystemWidght[7] = new Frm_Sys_Position_Diagnosis;
    ui->stackedWidget->addWidget(SystemWidght[7]);

    connect(this,SIGNAL(SystemSelectButtonSignal_07(QString)),SystemWidght[7],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_07()),SystemWidght[7],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_07()),SystemWidght[7],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_07,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_07,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_07,this));

    connect(SystemWidght[7],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[7] << "" << "" << ""
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[7]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 电机状态界面 系统界面子界面  Diagnosis子界面
     * 页面标志 SystemWidghts
     * 页面编号 8
    ********************************/
    SystemWidght[8] = new Frm_Sys_ServAxis_Diagn;
    ui->stackedWidget->addWidget(SystemWidght[8]);

    connect(this,SIGNAL(SystemSelectButtonSignal_08(QString)),SystemWidght[8],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_08()),SystemWidght[8],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_08()),SystemWidght[8],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_08,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_08,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_08,this));

    connect(SystemWidght[8],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[8] << "辅轴状态" << "外设状态" << "电机状态"

                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[8]  << "system_main_axis" << "system_device" << "system_dx_motor-status"
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 坐标系状态界面 系统界面子界面  Diagnosis子界面
     * 页面标志 SystemWidghts
     * 页面编号 9
    ********************************/
    SystemWidght[9] = new Frm_Sys_Coordinate_Diagnosis;
    ui->stackedWidget->addWidget(SystemWidght[9]);

    connect(this,SIGNAL(SystemSelectButtonSignal_09(QString)),SystemWidght[9],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_09()),SystemWidght[9],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_09()),SystemWidght[9],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_09,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_09,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_09,this));

    connect(SystemWidght[9],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[9] << "" << "" << ""
                                << "" << "" << ""
                                << ""
                                << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[9]  << "" << "" << ""
                                    << "" << "" << ""
                                    << ""
                                    << "00-back";

    /*******************************
     * 全局状态状态界面 系统界面子界面  Diagnosis子界面
     * 页面标志 SystemWidghts
     * 页面编号 10
    ********************************/
    SystemWidght[10] = new Frm_Overall_Diagnosis;
    ui->stackedWidget->addWidget(SystemWidght[10]);

    connect(this,SIGNAL(SystemSelectButtonSignal_10(QString)),SystemWidght[10],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_10()),SystemWidght[10],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_10()),SystemWidght[10],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_10,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_10,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_10,this));

    connect(SystemWidght[10],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(this,SIGNAL(SendStatusData(QString)),SystemWidght[10],SLOT(RecvStatusData(QString)));


    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[10] << "" << "" << ""
                                 << "" << "" << ""
                                 << ""
                                 << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[10]  << "" << "" << ""
                                     << "" << "" << ""
                                     << ""
                                     << "00-back";

    /*******************************
     * 高级调试界面 系统界面子界面
     * 页面标志 SystemWidghts
     * 页面编号 11
    ********************************/
    SystemWidght[11] = new Frm_Sys_Advanced_Debug;
    ui->stackedWidget->addWidget(SystemWidght[11]);

    connect(this,SIGNAL(SystemSelectButtonSignal_11(QString)),SystemWidght[11],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_11()),SystemWidght[11],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_11()),SystemWidght[11],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_11,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_11,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_11,this));

    connect(SystemWidght[11],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(this,SIGNAL(ReturnQequestData(QString)),SystemWidght[11],SLOT(ReceiveData(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[11] << "" << "" << ""
                                 << "" << "" << ""
                                 << ""
                                 << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[11]  << "" << "" << ""
                                     << "" << "" << ""
                                     << ""
                                     << "00-back";

    /*******************************
     * 系统参数界面 系统界面子界面
     * 页面标志 SystemWidghts
     * 页面编号 12
    ********************************/
    SystemWidght[12] = new Frm_Sys_Parameter;
    ui->stackedWidget->addWidget(SystemWidght[12]);

    connect(this,SIGNAL(SystemSelectButtonSignal_12(QString)),SystemWidght[12],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_12()),SystemWidght[12],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_12()),SystemWidght[12],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_12,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_12,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_12,this));

    connect(SystemWidght[12],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
//    connect(this,SIGNAL(ReturnQequestData(QString)),SystemWidght[12],SLOT(ReceiveData(QString)));
    connect(SystemWidght[12],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[12] << "" << "" << ""
                                 << "" << "" << ""
                                 << ""
                                 << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[12]  << "" << "" << ""
                                     << "" << "" << ""
                                     << ""
                                     << "00-back";

    /*******************************
     * 螺距补偿界面 系统界面子界面
     * 页面标志 SystemWidghts
     * 页面编号 13
    ********************************/
   // qDebug() << "this is pitch";
    SystemWidght[13] = new Frm_Sys_Pitch_Compensation;
    ui->stackedWidget->addWidget(SystemWidght[13]);
    //qDebug() << "this is pitch_2";

    connect(this,SIGNAL(SystemSelectButtonSignal_13(QString)),SystemWidght[13],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(SystemTimeStart_13()),SystemWidght[13],SLOT(TimeStart()));
    connect(this,SIGNAL(SystemTimeStop_13()),SystemWidght[13],SLOT(TimeStop()));
    m_SystemSelectBtnSignal.push_back(std::bind(&MainWindow::SystemSelectButtonSignal_13,this,std::placeholders::_1));
    m_SystemTimeStart.push_back(std::bind(&MainWindow::SystemTimeStart_13,this));
    m_SystemTimeStop.push_back(std::bind(&MainWindow::SystemTimeStop_13,this));

    connect(SystemWidght[13],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(SystemWidght[13],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnName[13] << "轴+" << "轴-" << "螺 距  导 入"
                                 << "螺 距  导 出" << "加 载  补 偿" << "设 定"
                                 << ""
                                 << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strSystemChooseBtnPicture[13]  << "system_motor-add" << "system_motor-add" << "program_import"
                                     << "program_export" << "program_load" << "system_dx_loc-info"
                                     << ""
                                     << "00-back";

    /*******************************
     * 图形模拟界面 七主界面之一
     * 页面标志 GraphicsWidghts
     * 页面编号 0
    ********************************/
    GraphicsWidght[0] = new Frm_Graphics;
    ui->stackedWidget->addWidget(GraphicsWidght[0]);

    connect(this,SIGNAL(GraphicsSelectButtonSignal_00(QString)),GraphicsWidght[0],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(GraphicsTimeStart_00()),GraphicsWidght[0],SLOT(TimeStart()));
    connect(this,SIGNAL(GraphicsTimeStop_00()),GraphicsWidght[0],SLOT(TimeStop()));
    m_GraphicsSelectBtnSignal.push_back(std::bind(&MainWindow::GraphicsSelectButtonSignal_00,this,std::placeholders::_1));
    m_GraphicsTimeStart.push_back(std::bind(&MainWindow::GraphicsTimeStart_00,this));
    m_GraphicsTimeStop.push_back(std::bind(&MainWindow::GraphicsTimeStop_00,this));

    //connect(GraphicsWidght[0],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));

    connect(this,SIGNAL(SendGCodeList(QList<GCodePos>, int)),GraphicsWidght[0],SLOT(ReadGCodeList(QList<GCodePos>, int)));
    connect(this, SIGNAL(sendPathPointSignal(double, double)), GraphicsWidght[0], SLOT(setPathPointSlot(double, double)));
    connect(this, SIGNAL(sendPLCStatusSignal(int)), GraphicsWidght[0], SLOT(setPLCStatusSlot(int)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strGraphicsChooseBtnName[0] << "操作" << "图形" << "参数"
                                  << "" << "" << ""
                                  << "" << "" << "清除"
                                  << "还原";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strGraphicsChooseBtnNameLast_0 << "关闭" << "放大" << "缩小"
                                     << "上移" << "下移" << "左移"
                                     << "右移" << "" << "清除"
                                     << "还原";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strGraphicsChooseBtnPicture[0]  << "graphics_operate" << "graphics_graphics" << "graphics_parameter"
                                      << "" << "" << ""
                                      << "" << "" << ""
                                      << "";
    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strGraphicsChooseBtnPictureLast_0  << "graphics_operate" << "" << ""
                                         << "" << "" << ""
                                         << "" << "" << ""
                                         << "";


    /*******************************
     * 报警界面 七主界面之一
     * 页面标志 MessageWidghts
     * 页面编号 0
    ********************************/
    MessageWidght[0] = new Frm_Message;
    ui->stackedWidget->addWidget(MessageWidght[0]);

    connect(this,SIGNAL(MessageSelectButtonSignal_00(QString)),MessageWidght[0],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(MessageTimeStart_00()),MessageWidght[0],SLOT(TimeStart()));
    connect(this,SIGNAL(MessageTimeStop_00()),MessageWidght[0],SLOT(TimeStop()));
    m_MessageSelectBtnSignal.push_back(std::bind(&MainWindow::MessageSelectButtonSignal_00,this,std::placeholders::_1));
    m_MessageTimeStart.push_back(std::bind(&MainWindow::MessageTimeStart_00,this));
    m_MessageTimeStop.push_back(std::bind(&MainWindow::MessageTimeStop_00,this));

    connect(MessageWidght[0],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));
    connect(this,SIGNAL(SendMessageInformation(QString)),MessageWidght[0],SLOT(RecvMessageInformation(QString)));
    connect(MessageWidght[0],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMessageChooseBtnName[0] << "报警" << "报 警  列 表" << "履历"
                                 << "信 息  履 历" << "" << ""
                                 << ""
                                 << "清 除  记 录";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMessageChooseBtnPicture[0]  << "message_alarm" << "message_info" << "message_resume"
                                     << "message_resume-info" << "" << ""
                                     << ""
                                     << "";
    /*******************************
     * 报警列表界面 报警界面子界面
     * 页面标志 MessageWidghts
     * 页面编号 1
    ********************************/
    MessageWidght[1] = new Frm_Message_List;
    ui->stackedWidget->addWidget(MessageWidght[1]);

    connect(this,SIGNAL(MessageSelectButtonSignal_01(QString)),MessageWidght[1],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(MessageTimeStart_01()),MessageWidght[1],SLOT(TimeStart()));
    connect(this,SIGNAL(MessageTimeStop_01()),MessageWidght[1],SLOT(TimeStop()));
    m_MessageSelectBtnSignal.push_back(std::bind(&MainWindow::MessageSelectButtonSignal_01,this,std::placeholders::_1));
    m_MessageTimeStart.push_back(std::bind(&MainWindow::MessageTimeStart_01,this));
    m_MessageTimeStop.push_back(std::bind(&MainWindow::MessageTimeStop_01,this));

//    connect(MessageWidght[1],SIGNAL(SendData(QString)),this,SLOT(TCP_Send_CMD_Online(QString)));
    connect(MessageWidght[1],SIGNAL(SendPromptInfo(QString)),this,SLOT(RecvPromptInfo(QString)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMessageChooseBtnName[1] << "导入" << "" << ""
                                 << "" << "" << ""
                                 << ""
                                 << "返回";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strMessageChooseBtnPicture[1]  << "" << "" << ""
                                     << "" << "" << ""
                                     << ""
                                     << "00-back";

    /*******************************
     * 帮助界面 七主界面之一
     * 页面标志 HelpWidghts
     * 页面编号 0
    ********************************/
    HelpWidght[0] = new Frm_Help;
    ui->stackedWidget->addWidget(HelpWidght[0]);

    connect(this,SIGNAL(HelpSelectButtonSignal_00(QString)),HelpWidght[0],SLOT(SelectButtonSlot(QString)));
    connect(this,SIGNAL(HelpTimeStart_00()),HelpWidght[0],SLOT(TimeStart()));
    connect(this,SIGNAL(HelpTimeStop_00()),HelpWidght[0],SLOT(TimeStop()));
    m_HelpSelectBtnSignal.push_back(std::bind(&MainWindow::HelpSelectButtonSignal_00,this,std::placeholders::_1));
    m_HelpTimeStart.push_back(std::bind(&MainWindow::HelpTimeStart_00,this));
    m_HelpTimeStop.push_back(std::bind(&MainWindow::HelpTimeStop_00,this));

    connect(HelpWidght[0],SIGNAL(SendData(QByteArray,QString,int,int)),this,SLOT(TCP_Send_CMD_Online(QByteArray,QString,int,int)));

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strHelpChooseBtnName[0] << "报警" << "参数" << "操作"
                              << "" << "" << ""
                              << ""
                              << "";

    //每行三个  每个元素最长四个字  每个组最少十个元素
    m_strHelpChooseBtnPicture[0]  << "help_alarm" << "" << "help_operate"
                                  << "" << "" << ""
                                  << ""
                                  << "";
}

void MainWindow::PageTimeChange(bool TimeChange)
{
    if(TimeChange)
    {
        if(m_nMainWidghtNow == MainWidghts)
        {
            emit m_MainTimeStart[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == ProgramWidghts)
        {
            emit m_ProgramTimeStart[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == OffestWidghts)
        {
            emit m_OffestTimeStart[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == SystemWidghts)
        {
            //qDebug() << "m_nWidghtIndexNow_1"  << m_nWidghtIndexNow;
            emit m_SystemTimeStart[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == GraphicsWidghts)
        {
            emit m_GraphicsTimeStart[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == MessageWidghts)
        {
            emit m_MessageTimeStart[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == HelpWidghts)
        {
            emit HelpSelectButtonSignal_00("帮助");
            emit m_HelpTimeStart[m_nWidghtIndexNow]();
        }
    }
    else
    {
        if(m_nMainWidghtNow == MainWidghts)
        {
//            emit m_MainTimeStop[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == ProgramWidghts)
        {
            emit m_ProgramTimeStop[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == OffestWidghts)
        {
            emit m_OffestTimeStop[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == SystemWidghts)
        {
            emit m_SystemTimeStop[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == GraphicsWidghts)
        {
            emit m_GraphicsTimeStop[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == MessageWidghts)
        {
            emit m_MessageTimeStop[m_nWidghtIndexNow]();
        }
        else if(m_nMainWidghtNow == HelpWidghts)
        {
            emit m_HelpTimeStop[m_nWidghtIndexNow]();
        }
    }
}

void MainWindow::btn_Help_form_clicked()
{
    PageTimeChange(false);
    m_strWidghtNameNow = "帮助";
    ui->lab_Widght_Name_Now->setText(m_strWidghtNameNow);
    ui->lab_Widght_Name_Second->setText("报警帮助");
    m_bSysAdvancedDebuging = false;
    m_nWidghtIndexNow = 0;
    m_nWidghtIndexLast = 0;
    m_nChooseBtnStart = 0;
    m_nMainWidghtNow = HelpWidghts;
    ui->stackedWidget->setCurrentWidget(HelpWidght[0]);
    ChangeChooseBtnName(m_nWidghtIndexNow);
    PageTimeChange(true);
    ChangeRightButtonColor(0);

//    if(!m_bGCodeDownload)//开始下载
//    {
//       // GCodeIsGoingFlag = true;
//        m_bGCodeDownload = true;
//    }
//    else
//    {
//        QString strSend_1 = "&1 b1r";
//        TCP_Send_CMD_Online(strSend_1.toLatin1(),"MainWindow",0,0);
//        qDebug()<<"开始运行宏程序";
//        RecvPromptInfo("开始运行宏程序");
//    }
}

void MainWindow::btn_Main_form_clicked()
{
    PageTimeChange(false);
    m_strWidghtNameNow = "主界面";
    ui->lab_Widght_Name_Now->setText("位置");
    ui->lab_Widght_Name_Second->setText(m_strMainCoordinateTypeLast);
    m_bSysAdvancedDebuging = false;
    m_nWidghtIndexNow = 0;
    m_nWidghtIndexLast = 0;
    m_nChooseBtnStart = 0;
    m_nMainWidghtNow = MainWidghts;
    ui->stackedWidget->setCurrentWidget(MainWidght[0]);
    ChangeChooseBtnName(m_nWidghtIndexNow);
    PageTimeChange(true);
    ChangeRightButtonColor(1);
}

void MainWindow::btn_Program_form_clicked()
{
    PageTimeChange(false);
    m_strWidghtNameNow = "程序";
    ui->lab_Widght_Name_Now->setText(m_strWidghtNameNow);
    ui->lab_Widght_Name_Second->setText(" ");
    m_bSysAdvancedDebuging = false;
    m_nWidghtIndexNow = 0;
    m_nWidghtIndexLast = 0;
    m_nChooseBtnStart = 0;
    m_nMainWidghtNow = ProgramWidghts;
    ui->stackedWidget->setCurrentWidget(ProgramWidght[0]);
    ChangeChooseBtnName(m_nWidghtIndexNow);
    PageTimeChange(true);
    ChangeRightButtonColor(2);
}

void MainWindow::btn_Offset_form_clicked()
{
    PageTimeChange(false);
    m_strWidghtNameNow = "偏置坐标系";
    ui->lab_Widght_Name_Now->setText("偏置");
    ui->lab_Widght_Name_Second->setText("刀偏");
    m_bSysAdvancedDebuging = false;
    m_nWidghtIndexNow = 0;
    m_nWidghtIndexLast = 0;
    m_nChooseBtnStart = 0;
    m_nMainWidghtNow = OffestWidghts;
    ui->stackedWidget->setCurrentWidget(OffestWidght[0]);
    ChangeChooseBtnName(m_nWidghtIndexNow);
    PageTimeChange(true);
    ChangeRightButtonColor(3);
}

void MainWindow::btn_System_form_clicked()
{
    PageTimeChange(false);
    m_strWidghtNameNow = "系统";
    ui->lab_Widght_Name_Now->setText(m_strWidghtNameNow);
    ui->lab_Widght_Name_Second->setText("系统设置");
    m_nWidghtIndexNow = 0;
    m_nWidghtIndexLast = 0;
    m_nChooseBtnStart = 0;
    m_nMainWidghtNow = SystemWidghts;
    ui->stackedWidget->setCurrentWidget(SystemWidght[0]);
    ChangeChooseBtnName(m_nWidghtIndexNow);
    PageTimeChange(true);
    ChangeRightButtonColor(4);
}

void MainWindow::btn_Message_form_clicked()
{
    PageTimeChange(false);
    m_strWidghtNameNow = "报警";
    ui->lab_Widght_Name_Now->setText(m_strWidghtNameNow);
    ui->lab_Widght_Name_Second->setText("报警记录");
    m_bSysAdvancedDebuging = false;
    m_nWidghtIndexNow = 0;
    m_nWidghtIndexLast = 0;
    m_nChooseBtnStart = 0;
    m_nMainWidghtNow = MessageWidghts;
    ui->stackedWidget->setCurrentWidget(MessageWidght[0]);
    ChangeChooseBtnName(m_nWidghtIndexNow);
    PageTimeChange(true);
    ChangeRightButtonColor(5);
}

void MainWindow::btn_Graphics_form_clicked()
{
    PageTimeChange(false);
    m_strWidghtNameNow = "图形模拟";
    ui->lab_Widght_Name_Now->setText(m_strWidghtNameNow);
    ui->lab_Widght_Name_Second->setText("操作");
    m_bSysAdvancedDebuging = false;
    m_nWidghtIndexNow = 0;
    m_nWidghtIndexLast = 0;
    m_nChooseBtnStart = 0;
    m_nMainWidghtNow = GraphicsWidghts;
    ui->stackedWidget->setCurrentWidget(GraphicsWidght[0]);
    ChangeChooseBtnName(m_nWidghtIndexNow);
    PageTimeChange(true);
    ChangeRightButtonColor(6);
}

void MainWindow::ConnectAndQueryToPMAC()  // 轮询PMAC参数
{
    if(/*PMAC_IsConnect && !m_bSysAdvancedDebuging && !MainWindow::g_StartToPMAC_CmdFlag
    && !m_bPLC_Resetting &&*/ PMAC_IsConnect && !m_bGCodePreprocesDownloading)   // 连接正常，未处于高级调试即可查询实时数据
    {
//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        m_bPMAC_InCommunication = true;
        QString temp = "CLOSE P1000..1256 M300 M301 M303 M304 M305 M306 M307 M310 M145 M245 M345 M445 M545 P5107 M5175 P2100 P2101 P2300 P2301 P2400 P2401";  //回复超过1400添加续包指令
        m_bCyclicRead = true;

        TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,666);
    }
    return ;
}

void MainWindow::TCP_IP_Connection()
{
    m_sysParameter->beginGroup("system");
    QString TCP_IP = m_sysParameter->value("TCP_IP").toString();
    int TCP_Port = m_sysParameter->value("TCP_Port").toInt();
    m_sysParameter->endGroup();

//    connect(&TcpController::instance(), &TcpController::recvDataSignal, this, &MainWindow::ParseTcpRecvData);

    //服务器IP
    QString serverip = TCP_IP;
    //服务器PORT
    int serverport = TCP_Port;
    
#if 1
    myTcpThread = new TcpController;
    connect(myTcpThread, SIGNAL(recvDataSignal(QString)),this,SLOT(ParseTcpRecvData(QString)));

    while(m_nConnectFailed < 4)
    {
        if(myTcpThread->connectServer(serverip,serverport))
        {
            PMAC_IsConnect = true;
            m_bControllerOnline = false;
            m_nControllerPendingTick = 0;
            SetConnectionState(false);
            break;
        }
        else
        {
            m_nConnectFailed++;
        }
    }
    if(m_nConnectFailed == 4)
    {
        PMAC_IsConnect = false;
        m_bControllerOnline = false;
        m_nControllerPendingTick = 0;
        SetConnectionState(false);
    }
#else
    myTcpThread = new TcpThread(TCP_IP, TCP_Port);
    myTcpThread->startThread();
    connect(myTcpThread, SIGNAL(sendDataSignal(QString)),this,SLOT(ParseTcpRecvData(QString)));

    QEventLoop loop;
    connect(myTcpThread, &TcpThread::sendConnectOverSignal, &loop, &QEventLoop::quit);
    loop.exec();
    
    SetConnectionState(MainWindow::PMAC_IsConnect);
#endif
    
//    PreparationDownloadingG_code();
    m_nConnectFailed = 0;
    return ;
}
void MainWindow::TCP_IP_DisConnection()
{
    //断开服务器
    //! TcpController::instance().disconnectServer();
    PMAC_IsConnect = false;
    m_bControllerOnline = false;
    m_nControllerPendingTick = 0;
    SetConnectionState(false);
    return ;
}

bool MainWindow::TCP_Send_CMD_Online(QByteArray strSendData,QString strComWidght,int type,int id)
{
//    teststartTime = QDateTime::currentDateTime();

//    qDebug()<< "发送命令编号 = "<<m_nCurrentSendNumber;
//    qDebug()<< "strSendData = " << strSendData;
//    if(type == 0)
//    {
//       TcpController::instance().sendOlineCmd(strSendData);
//    }
//    else if(type == 1)
//    {
//        TcpController::instance().sendData(strSendData,2);
//    }
//    else if(type == 4)
//    {
//        TcpController::instance().sendData(strSendData,4);
//    }
    myTcpThread->sendData(strSendData,strComWidght,type,id);
    return true;
}

void MainWindow::ParseTcpRecvData(QString strRecv)    //解析Tcp返回数据
{
//    qDebug() << "this is ParseTCP RevData";

    QStringList recvData = strRecv.split("./_");
//    m_nCurrentSendNumber++;
//    qDebug()<<"jin  111";
    if(recvData.length() < 0)
    {
        RecvPromptInfo("通讯类返回为空，调用异常");
        return ;
    }
//    qDebug()<<"jin  222";
    if(recvData[0] != "0")
    {
        PMAC_IsConnect = false;
        m_bControllerOnline = false;
        m_nControllerPendingTick = 0;
        SetConnectionState(false);
        qDebug() << "this is recvData[0] no Zero";
        qDebug()<<" PMAC 返回   " << recvData[0].toInt();
        qDebug()<<" ID 返回   " << recvData[3];

        if (!m_bPMAC_Reconnect) {
            m_bPMAC_Reconnect = true;
            m_sysParameter->beginGroup("system");
            QString tcpIp = m_sysParameter->value("TCP_IP").toString();
            int tcpPort = m_sysParameter->value("TCP_Port").toInt();
            m_sysParameter->endGroup();

            myTcpThread->disconnectServer();
            sleep(1);
            bool reconnectOk = false;
            for(int i = 0; i < 10; ++i)
            {
                if (myTcpThread->connectServer(tcpIp, tcpPort)) {
                    reconnectOk = true;
                    break;
                }
                sleep(1);
            }
            if (reconnectOk) {
                PMAC_IsConnect = true;
                m_bControllerOnline = false;
                m_nControllerPendingTick = 0;
                SetConnectionState(false);
            } else {
                PMAC_IsConnect = false;
                m_bControllerOnline = false;
                m_nControllerPendingTick = 0;
                SetConnectionState(false);
            }

            m_bPMAC_Reconnect = false;
        }

//        m_MessageBox->ShowMessage(recvData[0].toInt());
//        MainWindow::m_bPMAC_InCommunication = false;
        return ;
    }
    if(!m_bControllerOnline)
    {
        m_bControllerOnline = true;
        m_nControllerPendingTick = 0;
        SetConnectionState(true);
    }
    if(recvData[1] != nullptr)
    {
//        qDebug()<<" chu 1111";
        ParsePMACRecvData(recvData[1],recvData[2],recvData[3]);
    }
    else
    {
        qDebug()<<" PMAC 返回为空";
    }
    return ;
}

void MainWindow::ParsePMACRecvData(QString strRecv,QString strComWidght,QString strId)
{
    if(strComWidght == "PMAC_CommMain")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommProgram")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommOffset")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommOffsetCoordinates")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
        RecvPromptInfo("修改成功");
    }
    else if(strComWidght == "PMAC_CommSystem")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysAxisProgram")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        qDebug() << "strRecv" << strRecv;
        if(strId == "100")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_01("100");
            }
            else
            {
                RecvPromptInfo("系统轴初始化参数下发失败");
            }
        }
        else if(strId == "200")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_01("300");
            }
            else
            {
                RecvPromptInfo("系统轴初始化参数下发失败");
            }
        }
        else if(strId == "300")
        {
            if(strRecv == "\u0006")
            {
                m_bInitAxisRestartDataSendFinish= true;
            }
            else
            {
                RecvPromptInfo("系统轴初始化参数下发失败");
            }
        }
        else if(strId == "400")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_01("500");
            }
            else
            {
                RecvPromptInfo("系统轴初始化参数下发失败");
            }
        }
        else if(strId == "500")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_01("600");
            }
            else
            {
                RecvPromptInfo("系统轴参数下发失败");
            }
        }
        else if(strId == "600")
        {
            if(strRecv == "\u0006")
            {
                m_bAxisRestartDataSendFinish = true;
            }
            else
            {
                RecvPromptInfo("系统轴初始化参数下发失败");
            }
        }

        else if(strId == "10001")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_01("10001");
            }
            else
            {
                RecvPromptInfo("轴参数下发失败");
            }
        }
        else if(strId == "10003")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_01("10003");
            }
            else
            {
                RecvPromptInfo("轴参数下发失败");
            }
        }
        else
        {
            RecvPromptInfo("修改成功");
        }
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysDataCollection")
    {
        m_nPMAC_COMM_WidghtNow = -1;

        if(strId == "100")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("100");
            }
            else
            {
                RecvPromptInfo("主轴初始化参数下发失败");
            }
        }
        else if(strId == "200")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("200");
            }
            else
            {
                RecvPromptInfo("主轴初始化参数下发失败");
            }
        }
        else if(strId == "300")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("300");

            }
            else
            {
                RecvPromptInfo("主轴初始化参数下发失败");
            }
        }
        else if(strId == "400")
        {
            if(strRecv == "\u0006")
            {
                m_bInitMainAxisRestartDataSendFinish= true;
            }
            else
            {
                RecvPromptInfo("主轴初始化参数下发失败");
            }
        }
        else if(strId == "500")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("500");
            }
            else
            {
                RecvPromptInfo("主轴参数下发失败");
            }
        }
        else if(strId == "600")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("600");
            }
            else
            {
                RecvPromptInfo("主轴参数下发失败");
            }
        }
        else if(strId == "700")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("700");
            }
            else
            {
                RecvPromptInfo("主轴参数下发失败");
            }
        }
        else if(strId == "800")
        {
            if(strRecv == "\u0006")
            {
                m_bMainAxisRestartDataSendFinish = true;
            }
            else
            {
                RecvPromptInfo("主轴参数下发失败");
            }
        }

        else if(strId == "10004")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("10004");
            }
            else
            {
                RecvPromptInfo("主轴参数下发失败");
            }
        }
        else if(strId == "10005")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("10005");
            }
            else
            {
                RecvPromptInfo("主轴参数下发失败");
            }
        }
        else if(strId == "10006")
        {
            if(strRecv == "\u0006")
            {
                emit SystemSendData_02("10006");
            }
            else
            {
                RecvPromptInfo("主轴参数下发失败");
            }
        }

        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysCoordinates")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
        if(strId == "100")
        {
            if(strRecv == "\u0006")
            {
                 m_bInitCoordinatesDataSendFinish = true;
            }
            else
            {
                RecvPromptInfo("坐标系初始化参数下发失败");
            }
        }
    }
    else if(strComWidght == "PMAC_CommSysFPGA")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;

    }
    else if(strComWidght == "PMAC_CommSysInDiagnosis")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysOutDiagnosis")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysPosition_Diagnosis")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysMotorDiagnosis")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysCoordinateDiagnosis")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommOverall_Diagnosis")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;


        if(strId == "0")
        {
            QString recstr = strRecv;
            emit SendStatusData(recstr);
        }

    }
    else if(strComWidght == "PMAC_CommGraphics")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommMessage")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommHelp")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysAdvancedDebug")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        emit ReturnQequestData(strRecv);
        if(strRecv.length() >= 1400 )
        {
            qDebug()<<"触发补包";
            QByteArray sendbytes;
            sendbytes.append((char)0xc0);
            sendbytes.append((char)0xc5);
            sendbytes.append((char)0x00);
            sendbytes.append((char)0x00);
            sendbytes.append((char)0x00);
            sendbytes.append((char)0x00);
            sendbytes.append((char)0x05);
            sendbytes.append((char)0x78);
            TCP_Send_CMD_Online(sendbytes,"PMAC_CommSysAdvancedDebug",3);
            return;
        }

        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommOffsetCustomVariable")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        QString recstr = strRecv;
        //打印数据
        qDebug() << recstr;
        if(recstr.length() > 50)
        {
            emit OffsetCustomVariableReturnData(recstr);
        }
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommMessageList")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "PMAC_CommSysPitchCompensation")
    {
        m_nPMAC_COMM_WidghtNow = -1;
        if(MainWindow::g_StartToPMAC_CmdFlag)
        {
            if(firstFlag)
            {
                QStringList cycleData = strRecv.split("\r");
                if(cycleData.length() > 5)
                {
                    MyGlobalValDef::g_Pulse_Equilva[0] = cycleData[0].toDouble();      //X轴的脉冲当量(cnts/mm) P1040
                    MyGlobalValDef::g_Pulse_Equilva[1] = cycleData[1].toDouble();      //Y轴的脉冲当量(cnts/mm) P1041
                    MyGlobalValDef::g_Pulse_Equilva[2] = cycleData[2].toDouble();      //Z轴的脉冲当量(cnts/mm) P1042
                    MyGlobalValDef::g_Pulse_Equilva[3] = cycleData[3].toDouble();      //A轴的脉冲当量(cnts/mm) P1043
                    MyGlobalValDef::g_Pulse_Equilva[4] = cycleData[4].toDouble();      //B轴的脉冲当量(cnts/mm) P1044
                    MyGlobalValDef::g_Pulse_Equilva[5] = cycleData[5].toDouble();      //C轴的脉冲当量(cnts/mm) P1045
                }
                MainWindow::g_StartToPMAC_CmdFlag = false;
                firstFlag = false;
            }
        }

        if(strId == "99999")
        {
            RecvPromptInfo("螺补表参数加载成功，请优先进行回零操作");
        }
//        qDebug()<<"PMAC_CommSysPitchCompensation 初始化完成";
        MainWindow::m_bPMAC_InCommunication = false;
    }
    else if(strComWidght == "MainWindow")
    {
        QString recstr = strRecv;
        //打印数据

//        qDebug()<<"strId = " << strId;
//         qDebug()<<"strRecv = " << strRecv;
        if(strId == "0")   //在线查询返回
        {
            if(recstr == "\u0006")
            {
                recstr = "PMAC默认回复";
            }
            else
            {
                 qDebug()<<"ERROR recstr = " << strRecv;
            }
        }
        else if(strId == "1")   //旋转缓冲下载返回
        {
//            if(recstr != "\u0006")
            {
//                QStringList temp = recstr.split("\u0006");


//                if(temp[0] < 1)
//                {
//                    char c = (char)temp[0].toLatin1()[0];
//                    int b = c - '0';
//                    if(b < m_nGcodeDownloadCount)
//                    {
//                        qDebug()<<"%1 下载失败"<< G_codelist[m_nBufferGCodeEndNumber - (m_nGcodeDownloadCount - b) + 1];
//                    }
//                    m_nGcodeDownloadCount = 0;
//                }
//                else
                {
                    qDebug()<<"RecvGCode = " <<  recstr;
                }
            }
        }
        else if(strId == "2")   //固定缓冲下载返回
        {
            if(m_nMacrosloadCount < m_listMacros.length())  //大文件需要补包下发暂未做
            {
                 DownloadMacrosCode(m_listMacros[0],m_listMacrosNumber[0],m_nMacrosListDownloadNumber);
            }
            else
            {
//                QString strSend = "ENA PLC 1";
//                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                QString strSend = "ENA PLC 0";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "P1099 = 1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//                WriteConfigBeforeMacrosEnd();

//                revAppToPMACByRatio();

                //m_bBeforeMacrcoStartRun = true;

//                m_dProcessTimeInit = m_dProcessTimeTotal;

//                emit MainSelectButtonSignal_00(QString("保存加工信息"));



                qDebug()<<"strId = 2 ---" << recstr;
            }
        }
        else if(strId == "3")   //固定缓冲下载返回
        {
            if(m_nMacrosListDownloadNumber < m_listMacros[0].length() -1)  //大文件需要补包下发暂未做
            {
                 DownloadMacrosCode(m_listMacros[0],m_listMacrosNumber[0],m_nMacrosListDownloadNumber);
                 return;
            }
            m_bGetGraphics = false;

            QString strSend = "";
            if(m_bCurIsG76)
            {
                strSend = "P2001=100";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");
            }
            else{
                strSend = "P2001=0";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");
            }


            //strSend = "P2000=100";
            strSend = "P2000=937.5";
            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//            strSend = "#1->0";
//            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//            strSend = "#3->0";
//            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//            strSend = "#1->4000X";
//            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//            strSend = "#3->1250Z";
//            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

            strSend = "&1 b1r";
            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,4);


        }
        else if(strId == "4")   //固定缓冲下载返回
        {
            QString strSend = "M310 P2000 P2001 M679 I7080 I7087 I602";
            TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,5);
            RecvPromptInfo("宏程序下载中.........");
        }

        else if(strId == "5")   //固定缓冲下载返回
        {
            QStringList temp = recstr.split("\r");
            qDebug()<< "temp[0] = "<< temp[0];
//            qDebug()<< "temp[1]_M393 = "<< temp[1];
//            qDebug()<< "temp[2]_M191 = "<< temp[2];
            if(temp[0].toInt() == 1)
            {
                sleep(3);
                m_strGraphics = "";
                QString strSend = "LIST GAT";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,6);
                RecvPromptInfo("画图数据加载中.......");
            }
            else
            {
                QString strSend = "M310";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,5);
//                strSend = "#1->";
//                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,5);
//                strSend = "#3->";
//                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow",0,5);
                RecvPromptInfo("宏程序下载中.........");
            }

        }
        else if(strId == "6")
        {
            m_strGraphics += strRecv;

            //qDebug()<< "m_strGraphics " << m_strGraphics;
            if(strRecv.length() >= 1400 )
            {
                qDebug()<<"触发补包";
                QByteArray sendbytes;
                sendbytes.append((char)0xc0);
                sendbytes.append((char)0xc5);
                sendbytes.append((char)0x00);
                sendbytes.append((char)0x00);
                sendbytes.append((char)0x00);
                sendbytes.append((char)0x00);
                sendbytes.append((char)0x05);
                sendbytes.append((char)0x78);

                TCP_Send_CMD_Online(sendbytes,"MainWindow",3,6);
                return;
            } else {
                qDebug()<<"-------------------eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee-";

                QList<GCodePos> temp;
                emit SendGCodeList(temp, 1);
                m_bGCodePreprocesDownloading = false;
                //斜车启用 1 不启用 0
                #if Debug_INCLINE
                QString strSend = "I7010=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7030=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7060=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7017=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7037=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7067=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I602=$68002024";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I111=32000 I311=36000 I611=0";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I112=12000 I312=12000 I612=0";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I113=120000";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I114=-1240000";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I313=550000";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I314=-5650000";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I145=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I144=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "P1095=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//                strSend = "P2000=100";
//                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//                strSend = "P2001=50";
//                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "disable plc 1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "dwell 10";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "ena plc 1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");
                qDebug()<<"99999999999999";
                #else
                QString strSend = "#1k #3k #6k";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7010=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7030=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7060=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7017=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7037=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I7067=3";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I602=$68002024";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I111=32000 I311=36000 I611=0";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I112=12000 I312=12000 I612=0";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I113=780000";            // X轴正向软限 待定(根据实际情况调整)//X+ 195  X-  -365   Z+
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I114=-1460000";          // X轴负向软限 待定(根据实际情况调整)
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I313=156250";            // Z轴正向软限 待定(根据实际情况调整)
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I314=-1250000";          // Z轴负向软限 待定(根据实际情况调整)
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I145=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "I144=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "P1095=1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//                strSend = "P2000=100";
//                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

//                strSend = "P2001=50";
//                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "disable plc 1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "dwell 10";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                strSend = "ena plc 1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");
                qDebug()<<"99999999999999";
                #endif

                QFile file;
                QString pCurrentItemPath = "./system/0_PEIZHI.txt";
                file.setFileName(pCurrentItemPath);
                qDebug()<<pCurrentItemPath;
                if(file.open(QIODevice::ReadOnly))
                {
                    QTextStream ioStream(&file);
                    ioStream.setCodec(QTextCodec::codecForName("utf-8"));
                    while(!ioStream.atEnd())
                    {
                        QString temp;
                        temp = ioStream.readLine();
                        temp = temp.trimmed();
                        if(temp != NULL)
                        {
                            qDebug()<<"temp = " << temp;
                            TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow");
                        }
                    }
                    file.close();
                }
                m_nMacrosloadCount = 1;
                m_nMacrosListDownloadNumber = 0;

                strSend = "ENA PLC 1";
                TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

                DownloadMacrosCode(m_listMacros[0],m_listMacrosNumber[0],m_nMacrosListDownloadNumber);

                RecvPromptInfo("画图数据加载完毕");
            }
        }
        else if(strId == "45")
        {
            QTime sendTime = QTime::currentTime();
            qDebug()<< "qing qiu xia zai hui fu shi jian " << sendTime;
        }
        else if(strId == "100")
        {
            m_ListValueP.clear();
            m_ListValueP = recstr.split("\r");

            qDebug() << "m_ListValueP ="<< m_ListValueP;
        }
        else if(strId == "200")  //停止前状态
        {
            QStringList temp = recstr.split("\r");

            if(temp.length() < 9)
            {
                qDebug() << "停止前状态读取数据量不对";
            }
            m_strCSSMode = temp[0];
            m_strFPRMode = temp[1];
            m_strSpindleTimeMode = temp[2];
            m_strSpindleMode = temp[3];
            m_strSpindleSet = temp[4];
            m_strSpindleSpeedValue = temp[5];
            m_strSpindleModeKey = temp[6];
            m_strFarg = temp[7];
            m_strSarg = temp[8];
            qDebug() << "停止前状态 = "<< temp;
        }
        else if(strId == "201")  //停止前状态
        {
            if(recstr == "\u0006")
            {
                if(MyGlobalValDef::g_NewGCodeLst.length() > m_nGCodeCurrentRunNumber && (MyGlobalValDef::g_NewGCodeLst[m_nGCodeCurrentRunNumber].indexOf("M0") > -1 || MyGlobalValDef::g_NewGCodeLst[m_nGCodeCurrentRunNumber].indexOf("M01") > -1
                || MyGlobalValDef::g_NewGCodeLst[m_nGCodeCurrentRunNumber].indexOf("M1") > -1))  //触发M0 M1 从下一行发送G代码
                {
                   m_nBufferFirstLineNumber = m_nGCodeCurrentRunNumber+1;
                   m_nBufferGCodeEndNumber = m_nGCodeCurrentRunNumber+1;
                   qDebug()<< "m_nBufferFirstLineNumber = " << m_nBufferFirstLineNumber;
                   qDebug()<< "m_nGCodeCurrentRunNumber = " << m_nGCodeCurrentRunNumber;

                }
                else
                {
                   m_nBufferFirstLineNumber = m_nGCodeCurrentRunNumber;
                   m_nBufferGCodeEndNumber = m_nGCodeCurrentRunNumber;
                   qDebug()<< "m_nBufferFirstLineNumber = " << m_nBufferFirstLineNumber;
                   qDebug()<< "m_nGCodeCurrentRunNumber = " << m_nGCodeCurrentRunNumber;

                }

                QString temp = "CLOSE A";  //暂停
                TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,0);

                temp = "OPEN ROT Clear";  //暂停后清空缓冲区
                TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,202);

                m_bDownloadParameterBeforeRunning = true;
                m_bMachineStopping = false;

            }
            else
            {
                 qDebug()<<"ERROR recstr = " << strRecv;
            }
        }
        else if(strId == "202")
        {
            if(recstr == "\u0006")
            {
                m_bMachineStopping = false;
            }
            else
            {
                m_bMachineStopping = false;
            }
            qDebug()<<"m_bMachineStopping recstr = " << strRecv;
        }
        else if(strId == "300")
        {
            m_bTriggerLoopRunM99 = false;
        }
        else if(strId == "666")
        {
            QStringList m_CyclicData = recstr.split("\r");
            CycleDataAssignment(m_CyclicData);
        }
        else if(strId == "777")
        {
            QStringList m_CyclicData = recstr.split("\r");

            if(m_CyclicData.length() > 5)
            {
                m_nAxisX_P2101 = m_CyclicData[0].toInt();
                m_nAxisZ_P2301 = m_CyclicData[1].toInt();
                m_nCoordinates_P2801 = m_CyclicData[2].toInt();
                m_nMainAxis_P2401 = m_CyclicData[3].toInt();
                m_nMainAxis_P2501 = m_CyclicData[4].toInt();
                m_nMainAxis_P2601 = m_CyclicData[5].toInt();
            }
        }

        MainWindow::m_bPMAC_InCommunication = false;
    }
    return ;
}

// 检测电机状态  nMotorType 电机类型  nMotorNumber 电机编号 每种电机状态两个编号
void MainWindow::CheckMotorStatus(int nMotorType, int nMotorNumber)  //
{
    qint32 nMotor = 0;
    if(nMotorType == 1)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus1_1;
        else
            nMotor = m_nMotorStatus1_2;
    }
    else if(nMotorType == 2)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus2_1;
        else
            nMotor = m_nMotorStatus2_2;
    }
    else if(nMotorType == 3)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus3_1;
        else
            nMotor = m_nMotorStatus3_2;
    }
    else if(nMotorType == 4)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus4_1;
        else
            nMotor = m_nMotorStatus4_2;
    }
    else if(nMotorType == 5)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus5_1;
        else
            nMotor = m_nMotorStatus5_2;
    }
    else if(nMotorType == 6)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus6_1;
        else
            nMotor = m_nMotorStatus6_2;
    }
    else if(nMotorType == 7)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus7_1;
        else
            nMotor = m_nMotorStatus7_2;
    }
    else if(nMotorType == 8)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus8_1;
        else
            nMotor = m_nMotorStatus8_2;
    }
    else if(nMotorType == 9)
    {
        if(nMotorNumber == 1)
            nMotor = m_nMotorStatus9_1;
        else
            nMotor = m_nMotorStatus9_2;
    }
    for (int i = 0;i < 24; i++)
    {
        bool temp = GET_BIT(nMotor,i);
        if(temp)
        {
            m_MessageBox->ShowMessage(10000*nMotorNumber + i);
        }
        else
        {
           m_MessageBox->ClearMessage(10000*nMotorNumber + i);
        }
    }
}

void MainWindow::CycleDataAssignment(QStringList cycleData)   //循环数据赋值
{
//    qDebug() << "cycleData";
    if(cycleData.length() < 277)   //返回数据缺失
    {
        qDebug() << cycleData;
        qDebug() << "cycleData.length" << cycleData.length();
        return;
    }
    m_dMacMotorA = cycleData[0].toDouble();                //    A轴机械坐标  P1000
    m_dMacMotorB = cycleData[1].toDouble();                //    B轴机械坐标  P1001
    m_dMacMotorC = cycleData[2].toDouble();                //    C轴机械坐标  P1002
    m_dMacMotorU = cycleData[3].toDouble();                //    U轴机械坐标  P1003
    m_dMacMotorV = cycleData[4].toDouble();                //    V轴机械坐标  P1004
    m_dMacMotorW = cycleData[5].toDouble();                //    W轴机械坐标  P1005
    if(m_nGCodeProgramWay == 0)
    {
        m_dMacMotorX = cycleData[6].toDouble()*2;          //    X轴机械坐标  P1006
    }
    else
    {
        m_dMacMotorX = cycleData[6].toDouble();            //    X轴机械坐标  P1006
    }
    m_dMacMotorY = cycleData[7].toDouble();                //    Y轴机械坐标  P1007
    m_dMacMotorZ = cycleData[8].toDouble();                //    Z轴机械坐标  P1008

    m_dAbsMotorA = cycleData[10].toDouble();               //    A轴绝对坐标  P1010
    m_dAbsMotorB = cycleData[11].toDouble();               //    B轴绝对坐标  P1011
    m_dAbsMotorC = cycleData[12].toDouble();               //    C轴绝对坐标  P1012
    m_dAbsMotorU = cycleData[13].toDouble();               //    U轴绝对坐标  P1013
    m_dAbsMotorV = cycleData[14].toDouble();               //    V轴绝对坐标  P1014
    m_dAbsMotorW = cycleData[15].toDouble();               //    W轴绝对坐标  P1015
    if(m_nGCodeProgramWay == 0)
    {
        m_dAbsMotorX = cycleData[16].toDouble()*2;         //    X轴绝对坐标  P1016
    }
    else
    {
        m_dAbsMotorX = cycleData[16].toDouble();           //    X轴绝对坐标  P1016
    }
    m_dAbsMotorY = cycleData[17].toDouble();               //    Y轴绝对坐标  P1017
    m_dAbsMotorZ = cycleData[18].toDouble();               //    Z轴绝对坐标  P1018

    m_dRelMotorA = cycleData[20].toDouble();               //    A轴相对坐标  P1020
    m_dRelMotorB = cycleData[21].toDouble();               //    B轴相对坐标  P1021
    m_dRelMotorC = cycleData[22].toDouble();               //    C轴相对坐标  P1022
    m_dRelMotorU = cycleData[23].toDouble();               //    U轴相对坐标  P1023
    m_dRelMotorV = cycleData[24].toDouble();               //    V轴相对坐标  P1024
    m_dRelMotorW = cycleData[25].toDouble();               //    W轴相对坐标  P1025
    if(m_nGCodeProgramWay == 0)
    {
        m_dRelMotorX = cycleData[26].toDouble()*2;         //    X轴相对坐标  P1026
    }
    else
    {
        m_dRelMotorX = cycleData[26].toDouble();           //    X轴相对坐标  P1026
    }
    m_dRelMotorY = cycleData[27].toDouble();               //    Y轴相对坐标  P1027
    m_dRelMotorZ = cycleData[28].toDouble();               //    Z轴相对坐标  P1028

    m_dTailMotorA = cycleData[30].toDouble();              //    A轴余程     P1030
    m_dTailMotorB = cycleData[31].toDouble();              //    B轴余程     P1031
    m_dTailMotorC = cycleData[32].toDouble();              //    C轴余程     P1032
    m_dTailMotorU = cycleData[33].toDouble();              //    U轴余程     P1033
    m_dTailMotorV = cycleData[34].toDouble();              //    V轴余程     P1034
    m_dTailMotorW = cycleData[35].toDouble();              //    W轴余程     P1035
    if(m_nGCodeProgramWay == 0)
    {
        m_dTailMotorX = cycleData[36].toDouble()*2;        //    X轴余程     P1036
    }
    else
    {
        m_dTailMotorX = cycleData[36].toDouble();          //    X轴余程     P1036
    }
    m_dTailMotorY = cycleData[37].toDouble();              //    Y轴余程     P1037
    m_dTailMotorZ = cycleData[38].toDouble();              //    Z轴余程     P1038


//    if(firstFlag)
//    {
//        MyGlobalValDef::g_Pulse_Equilva[0] = cycleData[40].toDouble();      //X轴的脉冲当量(cnts/mm) P1040
//        MyGlobalValDef::g_Pulse_Equilva[1] = cycleData[41].toDouble();      //Y轴的脉冲当量(cnts/mm) P1041
//        MyGlobalValDef::g_Pulse_Equilva[2] = cycleData[42].toDouble();      //Z轴的脉冲当量(cnts/mm) P1042
//        MyGlobalValDef::g_Pulse_Equilva[3] = cycleData[43].toDouble();      //A轴的脉冲当量(cnts/mm) P1043
//        MyGlobalValDef::g_Pulse_Equilva[4] = cycleData[44].toDouble();      //B轴的脉冲当量(cnts/mm) P1044
//        MyGlobalValDef::g_Pulse_Equilva[5] = cycleData[45].toDouble();      //C轴的脉冲当量(cnts/mm) P1045

//        MyGlobalValDef::g_StartPitch_Flag = true;
//        firstFlag = false;
//    }

    if (MainWindow::m_nPLC_State == 4)
        emit sendPathPointSignal(m_dAbsMotorX / (m_nGCodeProgramWay == 0 ? 2 : 1), m_dAbsMotorZ);


    if(!m_bGCodePreprocesDownloading)
    {
        m_dFeedSpeed = cycleData[50].toDouble();               // F进给速度       P1050
        m_dActualFeedSpeed = cycleData[51].toDouble();         // F实际进给速度
        m_dSpindleSpeed = cycleData[52].toDouble();            // 主轴转速
        m_dActualSpindleSpeed = cycleData[53].toDouble();      // 主轴实际速度
        m_nProcessNumber = cycleData[54].toInt();              // 加工数量
        if(m_nProcessNumber != m_nProcessNumberLast)
        {
            m_nProcessNumberTotal = m_nProcessNumberInit + m_nProcessNumber;

            m_nProcessNumberLast = m_nProcessNumber;
        }


        m_dProcessTime = cycleData[55].toDouble();             // 加工时间

//        if(GCodeIsGoingFlag)
//        {
            //qDebug() << "m_dProcessTime = " << m_dProcessTime;

            if(m_dProcessTimeLast != m_dProcessTime)
            {
                m_dProcessTimeTotal = m_dProcessTimeInit + m_dProcessTime;  //

                //qDebug() << "m_dProcessTimeTotal = " << m_dProcessTimeTotal;

                TimeIsDiff = true;

                m_dProcessTimeLast = m_dProcessTime;
            }
//        }


        m_nCutterNumberNow = cycleData[56].toInt();            // 当前刀具号
        m_nBladeEdgeNow = cycleData[57].toInt();               // 当前刀沿
        m_dUnitLenght = cycleData[58].toDouble();              // 长度单位
        m_nIO_IN = cycleData[59].toDouble();                   // IO输入
        m_nIO_OUT = cycleData[60].toDouble();                  // IO输出
    }

    m_nBtnStopPress = cycleData[66].toUInt();                  // IO输出
    bool temp = GET_BIT(m_nBtnStopPress,0);
    if(!m_bBtnStopPressConfirm)
    {
        if(temp)
        {
            m_bBtnStopPressConfirm = true;
            int ntemp;
            Setbit(ntemp,0);
            QString temp = QString("CLOSE P1067 = %1").arg(ntemp);
            qDebug()<<"ntemp = " << ntemp;
            qDebug()<<"xia fa P1067 = 1";
            TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,0);
        }
    }

    m_nMotorStatus1_1 =  cycleData[70].toUInt();               // 电机状态-1_1   P1070
    if(m_nMotorStatusLast_1_1 != m_nMotorStatus1_1)
    {
        m_nMotorStatusLast_1_1 = m_nMotorStatus1_1;
        CheckMotorStatus(1,1);
    }
    m_nMotorStatus2_1 =  cycleData[71].toUInt();               // 电机状态-2_1
    if(m_nMotorStatusLast_2_1 != m_nMotorStatus2_1)
    {
        m_nMotorStatusLast_2_1 = m_nMotorStatus2_1;
        CheckMotorStatus(2,1);
    }
    m_nMotorStatus3_1 =  cycleData[72].toUInt();               // 电机状态-3_1
    if(m_nMotorStatusLast_3_1 != m_nMotorStatus3_1)
    {
        m_nMotorStatusLast_3_1 = m_nMotorStatus3_1;
        CheckMotorStatus(3,1);
    }
    m_nMotorStatus4_1 =  cycleData[73].toUInt();               // 电机状态-4_1
    if(m_nMotorStatusLast_4_1 != m_nMotorStatus4_1)
    {
        m_nMotorStatusLast_4_1 = m_nMotorStatus4_1;
        CheckMotorStatus(4,1);
    }
    m_nMotorStatus5_1 =  cycleData[74].toUInt();               // 电机状态-5_1
    if(m_nMotorStatusLast_5_1 != m_nMotorStatus5_1)
    {
        m_nMotorStatusLast_5_1 = m_nMotorStatus5_1;
        CheckMotorStatus(5,1);
    }
    m_nMotorStatus6_1 =  cycleData[75].toUInt();              // 电机状态-6_1
    if(m_nMotorStatusLast_6_1 != m_nMotorStatus6_1)
    {
        m_nMotorStatusLast_6_1 = m_nMotorStatus6_1;
        CheckMotorStatus(6,1);
    }
    m_nMotorStatus7_1 =  cycleData[76].toUInt();              // 电机状态-7_1
    if(m_nMotorStatusLast_7_1 != m_nMotorStatus7_1)
    {
        m_nMotorStatusLast_7_1 = m_nMotorStatus7_1;
        CheckMotorStatus(7,1);
    }
    m_nMotorStatus8_1 =  cycleData[77].toUInt();              // 电机状态-8_1
    if(m_nMotorStatusLast_8_1 != m_nMotorStatus8_1)
    {
        m_nMotorStatusLast_8_1 = m_nMotorStatus8_1;
        CheckMotorStatus(8,1);
    }
    m_nMotorStatus9_1 =  cycleData[78].toUInt();              // 电机状态-9_1
    if(m_nMotorStatusLast_9_1 != m_nMotorStatus9_1)
    {
        m_nMotorStatusLast_9_1 = m_nMotorStatus9_1;
        CheckMotorStatus(9,1);
    }

    m_nMotorStatus1_2 =  cycleData[80].toUInt();              // 电机状态-1_2
    if(m_nMotorStatusLast_1_2 != m_nMotorStatus1_2)
    {
        m_nMotorStatusLast_1_2 = m_nMotorStatus1_2;
        CheckMotorStatus(1,2);
    }
    m_nMotorStatus2_2 =  cycleData[81].toUInt();              // 电机状态-2_2
    if(m_nMotorStatusLast_2_2 != m_nMotorStatus2_2)
    {
        m_nMotorStatusLast_2_2 = m_nMotorStatus2_2;
        CheckMotorStatus(2,2);
    }
    m_nMotorStatus3_2 =  cycleData[82].toUInt();              // 电机状态-3_2
    if(m_nMotorStatusLast_3_2 != m_nMotorStatus3_2)
    {
        m_nMotorStatusLast_3_2 = m_nMotorStatus3_2;
        CheckMotorStatus(3,2);
    }
    m_nMotorStatus4_2 =  cycleData[83].toUInt();              // 电机状态-4_2
    if(m_nMotorStatusLast_4_2 != m_nMotorStatus4_2)
    {
        m_nMotorStatusLast_4_2 = m_nMotorStatus4_2;
        CheckMotorStatus(4,2);
    }
    m_nMotorStatus5_2 =  cycleData[84].toUInt();              // 电机状态-5_2
    if(m_nMotorStatusLast_5_2 != m_nMotorStatus5_2)
    {
        m_nMotorStatusLast_5_2 = m_nMotorStatus5_2;
        CheckMotorStatus(5,2);
    }
    m_nMotorStatus6_2 =  cycleData[85].toUInt();              // 电机状态-6_2
    if(m_nMotorStatusLast_6_2 != m_nMotorStatus6_2)
    {
        m_nMotorStatusLast_6_2 = m_nMotorStatus6_2;
        CheckMotorStatus(6,2);
    }
    m_nMotorStatus7_2 =  cycleData[86].toUInt();              // 电机状态-7_2
    if(m_nMotorStatusLast_7_2 != m_nMotorStatus7_2)
    {
        m_nMotorStatusLast_7_2 = m_nMotorStatus7_2;
        CheckMotorStatus(7,2);
    }
    m_nMotorStatus8_2 =  cycleData[87].toUInt();              // 电机状态-8_2
    if(m_nMotorStatusLast_8_2 != m_nMotorStatus8_2)
    {
        m_nMotorStatusLast_8_2 = m_nMotorStatus8_2;
        CheckMotorStatus(8,2);
    }
    m_nMotorStatus9_2 =  cycleData[88].toUInt();              // 电机状态-9_2
    if(m_nMotorStatusLast_9_2 != m_nMotorStatus9_2)
    {
        m_nMotorStatusLast_9_2 = m_nMotorStatus9_2;
        CheckMotorStatus(9,2);
    }
    m_nPLC_PromptInfo = cycleData[89].toUInt();              // PLC提示信息 0 无提示 1 程序中下不能切换模式,请暂停后再切换

    m_nOverallStatus =  cycleData[90].toUInt();              // 全局状态
    m_nMessageStatus =  cycleData[91].toUInt();              // 全局状态
    if(m_nMessageStatusLast != m_nMessageStatus)
    {
        m_nMessageStatusLast = m_nMessageStatus;
        for (int i = 0;i < 32; i++)
        {
            bool temp = GET_BIT(m_nMessageStatus,i);
            if(temp)
            {
                m_MessageBox->ShowMessage(3000 + i);
                qDebug()<< "报警触发 " << 3000 + i;
            }
            else
            {
               m_MessageBox->ClearMessage(3000 + i);
            }
        }
    }

    MyGlobalValDef::m_KeyVal_PMAC_App.P_2092 =  cycleData[92].toUInt();       //面板背光-1
    MyGlobalValDef::m_KeyVal_PMAC_App.P_2903 =  cycleData[93].toUInt();       //面板背光-2
    MyGlobalValDef::m_KeyVal_PMAC_App.P_2094 =  cycleData[94].toInt();        //面板背光-3

//    qDebug() << "MyGlobalValDef::m_KeyVal_PMAC_App.P_1092_1 = " << MyGlobalValDef::m_KeyVal_PMAC_App.P_2092;

//    qDebug() << "MyGlobalValDef::m_KeyVal_PMAC_App.P_1093_1 = " << MyGlobalValDef::m_KeyVal_PMAC_App.P_2903;

    if((m_nOld_P1092 != MyGlobalValDef::m_KeyVal_PMAC_App.P_2092) || (m_nOld_P1093 != MyGlobalValDef::m_KeyVal_PMAC_App.P_2903) || (m_nOld_P1094 != MyGlobalValDef::m_KeyVal_PMAC_App.P_2094))
    {

       // qDebug() <<

        //面板背光-1
//        m_nPanelLight_1 = MyGlobalValDef::m_KeyVal_PMAC_App.P_2092;
//        qint32 temp_1 = m_nPanelLight_1;
//        MyGlobalValDef::m_Light.light_1 = temp_1 & 0xffff;  //发送内容一1   取0-15位

//        qint32 temp_2 = m_nPanelLight_1;
//        temp_2 = temp_2 >> 16;     //背光2低八位

//        m_nPanelLight_2 = MyGlobalValDef::m_KeyVal_PMAC_App.P_2903;            //面板背光-2
//        qint32 temp_3 = m_nPanelLight_2;

//       // qDebug() << "temp_3" << temp_3;

//        bool ntemp_1 = GET_BIT(temp_3,8);
//        if(ntemp_1)
//        {
//             temp_3 = Setbit(temp_3,7);
//        }
//        else
//        {
//             temp_3 = Clrbit(temp_3,7);
//        }
//        temp_3 = temp_3 & 0xff;
//        temp_3 = temp_3 << 8;  //背光2高八位

//        //qDebug() << "temp_3" << temp_3;

//        MyGlobalValDef::m_Light.light_2 = temp_2 | temp_3; //发送内容一2

//        qint32 temp_4 = m_nPanelLight_2;
//        qint32 temp_5 = 0;
//        //qDebug() << "temp4" << temp_4;
//        bool ntemp_2 = false;

//        //qDebug() << "temp_5" << temp_5;

//        for(int i = 0; i < 8 ; i++)
//        {
//            ntemp_2= GET_BIT(temp_4,i+9);
//            if(ntemp_2)
//            {
//                temp_5 = Setbit(temp_5,i);
//            }
//            else
//            {
//                temp_5 = Clrbit(temp_5,i);
//            }
//        }
//        ntemp_2= GET_BIT(temp_4,7);
//        if(ntemp_2)
//        {
//            temp_5 = Setbit(temp_5,8);
//        }
//        else
//        {
//            temp_5 = Clrbit(temp_5,8);
//        }

//        ntemp_2= GET_BIT(temp_4,17);
//        if(ntemp_2)
//        {
//            temp_5 = Setbit(temp_5,9);
//        }
//        else
//        {
//            temp_5 = Clrbit(temp_5,9);
//        }

//        ntemp_2= GET_BIT(temp_4,18);
//        if(ntemp_2)
//        {
//            temp_5 = Setbit(temp_5,10);
//        }
//        else
//        {
//            temp_5 = Clrbit(temp_5,10);
//        }

//       // temp_4 = temp_4 >> 9;  //背光3十六位
//       // qDebug() << "temp_5" << temp_5;
//        MyGlobalValDef::m_Light.light_3 = temp_5; //发送内容一3

//        qDebug() << "MyGlobalValDef::m_KeyVal_PMAC_App.P_1092_Buf = " << MyGlobalValDef::m_KeyVal_PMAC_App.P_2092;

//        qDebug() << "MyGlobalValDef::m_KeyVal_PMAC_App.P_1093_Buf = " << MyGlobalValDef::m_KeyVal_PMAC_App.P_2903;


        //斜车
#ifdef Debug_INCLINE
        PMACToBoardByP1092(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092);
        PMACToBoardByP1093(MyGlobalValDef::m_KeyVal_PMAC_App.P_2903);
        PMACToBoardByP1094(MyGlobalValDef::m_KeyVal_PMAC_App.P_2094);

        //平车
#else
        PMACToBoardforPC(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,MyGlobalValDef::m_KeyVal_PMAC_App.P_2903);
#endif

        m_nOld_P1092 = MyGlobalValDef::m_KeyVal_PMAC_App.P_2092;
        m_nOld_P1093 = MyGlobalValDef::m_KeyVal_PMAC_App.P_2903;

        m_nOld_P1094 = MyGlobalValDef::m_KeyVal_PMAC_App.P_2094;

      //  qDebug() << "MyGlobalValDef::m_KeyVal_PMAC_App.P_2092_Rev = " << MyGlobalValDef::m_KeyVal_PMAC_App.P_2092;

       // qDebug() << "MyGlobalValDef::m_KeyVal_PMAC_App.P_2903_Rev = " << MyGlobalValDef::m_KeyVal_PMAC_App.P_2903;

        m_bLedStatus_DownLoad = true;
    }

    m_nPLC_Model = cycleData[95].toInt();        //    PMAC系统模式  P1095
    m_nPLC_State = cycleData[96].toInt();        //    PMAC系统状态  P1096
    m_nPLC_ResponseState = cycleData[97].toInt();        //    PMAC系统状态  P1097

    if(!m_bFirstSubroutineChange)
    {
        m_nGCodeMainDisplayNumber  = cycleData[257].toInt();        //    当前运行G代码行数  M300
        if(MainWindow::m_nPLC_Model != 2)
        {
            m_nBreakpointLineNum = m_nGCodeMainDisplayNumber + 1;
        }
    }

    m_nGCodeCurrentRunNumber = cycleData[258].toInt();       //    当前运行G代码行数  M301

    m_nSubroutineM303Now = cycleData[259].toInt();            //    当前运行G代码行数  M303

    m_nSubroutineM304Now = cycleData[260].toInt();       //    当前运行G代码行数  M304

    m_nSubroutineM305Now = cycleData[261].toInt();       //    当前运行G代码行数  M305

    m_nSubroutineM306Now = cycleData[262].toInt();       //    当前运行G代码行数  M306

    if((m_nSubroutineM303Now != 0)&&(m_nSubroutineM303Now != m_nSubroutineM303Last))
    {
        m_nSubroutineM303Last = m_nSubroutineM303Now;
        qDebug()<<"m_nSubroutineM303Now " << m_nSubroutineM303Now;
        if(m_nSubroutineM303Now == 1)
        {
            m_strLoadFileName = m_strMainProgramFileName;
            m_bFirstSubroutineChange = false;
            emit SendLoadingGCodeSingal();
        }
    }

    if(m_nSubroutineM303Now == 3)
    {
        if(m_nSubroutineM304Now != m_nSubroutineM304Last || m_nSubroutineM305Now != m_nSubroutineM305Last)
        {
            m_nSubroutineM304Last = m_nSubroutineM304Now;
            m_nSubroutineM305Last = m_nSubroutineM305Now;
            QList<PL_Prog_Sub> temp = MyGlobalValDef::m_SubStrLst;

            for(int i = 0; i < temp.length(); i++)
            {
                if(m_nSubroutineM304Now == temp[i].NumPlies_Sub)
                {
                    if(m_nSubroutineM305Now == temp[i].NoSamePlies_Sub)
                    {
                        if(!m_bFirstSubroutineChange)
                        {
                            m_bFirstSubroutineChange = true;
                            m_strMainProgramFileName = m_strLoadFileName;
                        }
                        emit SendLoadingGCodeSingal();
                        break;
                    }
                }
            }
        }
    }

    if(m_bFirstSubroutineChange)
    {
        m_nGCodeMainDisplayNumber = m_nSubroutineM306Now;  //m_nGCodeMainDisplayNumber
    }
    m_nGModalHighLineNumber = cycleData[263].toInt();       //    模态G代码高亮行号  M307

    m_nJumpModaRunningNumber = cycleData[264].toInt();       //    跳段模式运行行号  M310

    MainWindow::m_nGoHomeStatus[0] = cycleData[265].toInt();             //X轴回零状态 M145

    MainWindow::m_nGoHomeStatus[1] = cycleData[266].toInt();             //Y轴回零状态 M245

    //qDebug() << "cycleData[266] = " << cycleData[266];

    MainWindow::m_nGoHomeStatus[2] = cycleData[267].toInt();             //Z轴回零状态 M345

    MainWindow::m_nGoHomeStatus[3] = cycleData[268].toInt();             //A轴回零状态 M445

    MainWindow::m_nGoHomeStatus[4] = cycleData[269].toInt();             //X轴回零状态 M545

    if(MainWindow::m_nSysMotorNumber == 3)
    {
        if((MainWindow::m_nGoHomeStatus[0] == 0) && (MainWindow::m_nGoHomeStatus[2] == 0))
        {
            MainWindow::m_nStartPitchFlag = false;
        }
    }
    else if (MainWindow::m_nSysMotorNumber == 5)
    {
        if((MainWindow::m_nGoHomeStatus[0] == 0) && (MainWindow::m_nGoHomeStatus[1] == 0) &&
           (MainWindow::m_nGoHomeStatus[2] == 0) && (MainWindow::m_nGoHomeStatus[3] == 0) &&
           (MainWindow::m_nGoHomeStatus[4] == 0))
        {
            MainWindow::m_nStartPitchFlag = false;
        }
    }

    m_nSingleStage = cycleData[270].toInt();       //    P5107
    m_nInPlaceSignal = cycleData[271].toInt();     //    M5175 在位信号

    m_nAxisX_P2100 = cycleData[272].toInt();      // X轴交互变量P2100
    m_nAxisX_P2101 = cycleData[273].toInt();      // X轴交互变量P2101
    m_nAxisZ_P2300 = cycleData[274].toInt();      // Z轴交互变量P2300
    m_nAxisZ_P2301 = cycleData[275].toInt();      // Z轴交互变量P2301
    m_nCoordinates_P2800 = cycleData[276].toInt();      // 坐标系交互变量P2800
    m_nCoordinates_P2801 = cycleData[277].toInt();      // 坐标系交互变量P2801

//    RecvPromptInfo(QString("M300 = %1").arg(m_nGCodeCurrentRunNumber));
}

void MainWindow::ReceiveCustomControl(QString lab_Name)
{
    SelectBtnSignal(m_nWidghtIndexNow,lab_Name);
}

void MainWindow::ReceiveLeftArrowl()
{
    if(m_nChooseBtnStart >= 1)
       m_nChooseBtnStart--;
    ChangeChooseBtnName(m_nWidghtIndexNow);
}

void MainWindow::ReceiveRightArrowl()
{
    QVector<QString> m_strChooseBtnName;
    if(m_nMainWidghtNow == MainWidghts)
    {
        m_strChooseBtnName = m_strMainChooseBtnName[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == ProgramWidghts)
    {
        m_strChooseBtnName = m_strProgramChooseBtnName[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == OffestWidghts)
    {
        m_strChooseBtnName = m_strOffestChooseBtnName[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == SystemWidghts)
    {
        m_strChooseBtnName = m_strSystemChooseBtnName[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == GraphicsWidghts)
    {
        m_strChooseBtnName = m_strGraphicsChooseBtnName[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == MessageWidghts)
    {
        m_strChooseBtnName = m_strMessageChooseBtnName[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == HelpWidghts)
    {
        m_strChooseBtnName = m_strHelpChooseBtnName[m_nWidghtIndexNow];
    }
    if(m_nChooseBtnStart + 8 < m_strChooseBtnName.length())
       m_nChooseBtnStart++;
//    if(m_nChooseBtnStart + 10 < m_strChooseBtnName.length())
//       m_nChooseBtnStart++;
    ChangeChooseBtnName(m_nWidghtIndexNow);
}

void MainWindow::GCodePreprocesBeforeStart()   //启动前预处理
{
    QList<Tool_Param> tempToolParam;
    for(int i = 0; i < 6; i++)
    {
        if(MainWindow::m_nSysMotorNumber < 4)
        {
            m_OffestConfig->beginGroup(QString("cutterhead_%1").arg(i));
            QString _comBoxNumber = m_OffestConfig->value("blade_edge").toString();
            QString _shapeX       = m_OffestConfig->value("shapeX").toString();
            QString _wearX        = m_OffestConfig->value("wearX").toString();
            QString _shapeZ       = m_OffestConfig->value("shapeZ").toString();
            QString _wearZ        = m_OffestConfig->value("wearZ").toString();
            QString _R            = m_OffestConfig->value("R").toString();
            m_OffestConfig->endGroup();
            Tool_Param temp;
            temp.Tool_borad = "0" + _comBoxNumber;
            temp.Tool_Comp.Tool_L_X = _shapeX.toDouble();
            temp.Tool_Comp.Tool_Worn_X = _wearX.toDouble();
            temp.Tool_Comp.Tool_L_Y = 0.00;
            temp.Tool_Comp.Tool_Worn_Y = 0.00;
            temp.Tool_Comp.Tool_L_Z = _shapeZ.toDouble();
            temp.Tool_Comp.Tool_Worn_Z = _wearZ.toDouble();
            temp.Tool_Comp.Tool_R = _R.toDouble();

            tempToolParam.append(temp);

            PL_ToolOffset m_buf;

            m_buf.ToolNum = i+1;

            m_buf.Offset_X = _shapeX.toDouble() + _wearX.toDouble();
            m_buf.Offset_Z= _shapeZ.toDouble() + _wearZ.toDouble();
            m_buf.Offset_A = 0;
            m_buf.Offset_Y = 0;
            m_buf.Offset_C = 0;

            MainWindow::g_ToolOffset.append(m_buf);
        }
        else
        {
            m_OffestConfig->beginGroup(QString("cutterhead_%1").arg(i));
            QString _comBoxNumber = m_OffestConfig->value("blade_edge").toString();
            QString _shapeX       = m_OffestConfig->value("shapeX").toString();
            QString _wearX        = m_OffestConfig->value("wearX").toString();
            QString _shapeY       = m_OffestConfig->value("shapeY").toString();
            QString _wearY        = m_OffestConfig->value("wearY").toString();
            QString _shapeZ       = m_OffestConfig->value("shapeZ").toString();
            QString _wearZ        = m_OffestConfig->value("wearZ").toString();
            QString _R            = m_OffestConfig->value("R").toString();
            m_OffestConfig->endGroup();
            if(_shapeY == "")
            {
                _shapeY = "0";
            }
            if(_wearY == "")
            {
                _wearY = "0";
            }
            Tool_Param temp;
            temp.Tool_borad = "0" + _comBoxNumber;
            temp.Tool_Comp.Tool_L_X = _shapeX.toDouble();
            temp.Tool_Comp.Tool_Worn_X = _wearX.toDouble();
            temp.Tool_Comp.Tool_L_Y = _shapeY.toDouble();
            temp.Tool_Comp.Tool_Worn_Y = _wearY.toDouble();
            temp.Tool_Comp.Tool_L_Z = _shapeZ.toDouble();
            temp.Tool_Comp.Tool_Worn_Z = _wearZ.toDouble();
            temp.Tool_Comp.Tool_R = _R.toDouble();
            tempToolParam.append(temp);

            PL_ToolOffset m_buf;

            m_buf.ToolNum = i+1;
            m_buf.Offset_X = _shapeX.toDouble() + _wearX.toDouble();
            m_buf.Offset_Y = _shapeY.toDouble() + _wearY.toDouble();
            m_buf.Offset_Z= _shapeZ.toDouble() + _wearZ.toDouble();
            m_buf.Offset_A = 0;

            m_buf.Offset_C = 0;

            MainWindow::g_ToolOffset.append(m_buf);
        }
    }
    for (int i = 0; i < 7; ++i) {
        m_OffestConfig->beginGroup("G54-G59");

        QString curWorkNum = m_OffestConfig->value(QString("name_%1").arg(i)).toString();

        PL_WorkCoord m_WorkCoordbuf;

        m_WorkCoordbuf.str_Work    = m_OffestConfig->value(curWorkNum + "_name").toString();
        m_WorkCoordbuf.OffSet_X    = m_OffestConfig->value(curWorkNum + "_X").toDouble();
        m_WorkCoordbuf.OffSet_Y    = m_OffestConfig->value(curWorkNum + "_Y").toDouble();
        m_WorkCoordbuf.OffSet_Z    = m_OffestConfig->value(curWorkNum + "_Z").toDouble();
        m_WorkCoordbuf.OffSet_A    = m_OffestConfig->value(curWorkNum + "_A").toDouble();
        m_WorkCoordbuf.OffSet_C    = m_OffestConfig->value(curWorkNum + "_C").toDouble();

        m_WorkCoordLst.append(m_WorkCoordbuf);

        m_OffestConfig->endGroup();
    }

    //G_CodeParse->InitGCode();

   // G_CodeParse->SetMachineType(m_nSysMotorNumber); //设置
    myNCTranslTHread->setToolParam(tempToolParam);  //设置刀具补偿参数
    myNCTranslTHread->SetToolOffsetParam(MainWindow::g_ToolOffset);
   // G_CodeParse->setARCParamLimit(0);          //设置圆弧弧长的最小值

    myNCTranslTHread->SetWorkCoordOffset(m_WorkCoordLst);

    myNCTranslTHread->setMachePos(MainWindow::m_dMacMotorX,MainWindow::m_dMacMotorY,MainWindow::m_dMacMotorZ,MainWindow::m_dMacMotorA,MainWindow::m_dMacMotorC);

    myNCTranslTHread->setStartFlag();
}

void  MainWindow::GCodePreproces()   //G代码预处理
{
    m_bGCodeErrDisplay = true;
    MainWindow::m_SendCountDraw = 0;
    m_CurIsTDFlag = false;
    MainWindow::m_CurTDRow = 0;
    qDebug()<<"G代码预处理开始";
    G_codelist.clear();

    m_WorkCoordLst.clear();

    MainWindow::g_ToolOffset.clear();

    if(m_strLoadFileName != NULL)
    {
        QList<Tool_Param> tempToolParam;
        for(int i = 0; i < 6; i++)
        {
            if(MainWindow::m_nSysMotorNumber < 4)
            {
                m_OffestConfig->beginGroup(QString("cutterhead_%1").arg(i));
                QString _comBoxNumber = m_OffestConfig->value("blade_edge").toString();
                QString _shapeX       = m_OffestConfig->value("shapeX").toString();
                QString _wearX        = m_OffestConfig->value("wearX").toString();
                QString _shapeZ       = m_OffestConfig->value("shapeZ").toString();
                QString _wearZ        = m_OffestConfig->value("wearZ").toString();
                QString _R            = m_OffestConfig->value("R").toString();
                m_OffestConfig->endGroup();
                Tool_Param temp;
                temp.Tool_borad = "0" + _comBoxNumber;
                temp.Tool_Comp.Tool_L_X = _shapeX.toDouble();
                temp.Tool_Comp.Tool_Worn_X = _wearX.toDouble();
                temp.Tool_Comp.Tool_L_Y = 0.00;
                temp.Tool_Comp.Tool_Worn_Y = 0.00;
                temp.Tool_Comp.Tool_L_Z = _shapeZ.toDouble();
                temp.Tool_Comp.Tool_Worn_Z = _wearZ.toDouble();
                temp.Tool_Comp.Tool_R = _R.toDouble();

                tempToolParam.append(temp);

                PL_ToolOffset m_buf;

                m_buf.ToolNum = i+1;

                m_buf.Offset_X = _shapeX.toDouble() + _wearX.toDouble();
                m_buf.Offset_Z= _shapeZ.toDouble() + _wearZ.toDouble();
                m_buf.Offset_A = 0;
                m_buf.Offset_Y = 0;
                m_buf.Offset_C = 0;

                MainWindow::g_ToolOffset.append(m_buf);
            }
            else
            {
                m_OffestConfig->beginGroup(QString("cutterhead_%1").arg(i));
                QString _comBoxNumber = m_OffestConfig->value("blade_edge").toString();
                QString _shapeX       = m_OffestConfig->value("shapeX").toString();
                QString _wearX        = m_OffestConfig->value("wearX").toString();
                QString _shapeY       = m_OffestConfig->value("shapeY").toString();
                QString _wearY        = m_OffestConfig->value("wearY").toString();
                QString _shapeZ       = m_OffestConfig->value("shapeZ").toString();
                QString _wearZ        = m_OffestConfig->value("wearZ").toString();
                QString _R            = m_OffestConfig->value("R").toString();
                m_OffestConfig->endGroup();
                if(_shapeY == "")
                {
                    _shapeY = "0";
                }
                if(_wearY == "")
                {
                    _wearY = "0";
                }
                Tool_Param temp;
                temp.Tool_borad = "0" + _comBoxNumber;
                temp.Tool_Comp.Tool_L_X = _shapeX.toDouble();
                temp.Tool_Comp.Tool_Worn_X = _wearX.toDouble();
                temp.Tool_Comp.Tool_L_Y = _shapeY.toDouble();
                temp.Tool_Comp.Tool_Worn_Y = _wearY.toDouble();
                temp.Tool_Comp.Tool_L_Z = _shapeZ.toDouble();
                temp.Tool_Comp.Tool_Worn_Z = _wearZ.toDouble();
                temp.Tool_Comp.Tool_R = _R.toDouble();
                tempToolParam.append(temp);

                PL_ToolOffset m_buf;

                m_buf.ToolNum = i+1;
                m_buf.Offset_X = _shapeX.toDouble() + _wearX.toDouble();
                m_buf.Offset_Y = _shapeY.toDouble() + _wearY.toDouble();
                m_buf.Offset_Z= _shapeZ.toDouble() + _wearZ.toDouble();
                m_buf.Offset_A = 0;

                m_buf.Offset_C = 0;

                MainWindow::g_ToolOffset.append(m_buf);
            }
        }
        for (int i = 0; i < 7; ++i) {
            m_OffestConfig->beginGroup("G54-G59");

            QString curWorkNum = m_OffestConfig->value(QString("name_%1").arg(i)).toString();

            PL_WorkCoord m_WorkCoordbuf;

            m_WorkCoordbuf.str_Work    = m_OffestConfig->value(curWorkNum + "_name").toString();
            m_WorkCoordbuf.OffSet_X    = m_OffestConfig->value(curWorkNum + "_X").toDouble();
            m_WorkCoordbuf.OffSet_Y    = m_OffestConfig->value(curWorkNum + "_Y").toDouble();
            m_WorkCoordbuf.OffSet_Z    = m_OffestConfig->value(curWorkNum + "_Z").toDouble();
            m_WorkCoordbuf.OffSet_A    = m_OffestConfig->value(curWorkNum + "_A").toDouble();
            m_WorkCoordbuf.OffSet_C    = m_OffestConfig->value(curWorkNum + "_C").toDouble();

            m_WorkCoordLst.append(m_WorkCoordbuf);

            m_OffestConfig->endGroup();
        }

        //G_CodeParse->InitGCode();

        //G_CodeParse->SetMachineType(m_nSysMotorNumber); //设置
        //G_CodeParse->setToolParam(tempToolParam);  //设置刀具补偿参数
        //G_CodeParse->SetToolOffsetParam(MainWindow::g_ToolOffset);
        //G_CodeParse->setARCParamLimit(0);          //设置圆弧弧长的最小值

        //G_CodeParse->SetWorkCoordOffset(m_WorkCoordLst);

        double AbsX  = 0.0;

        double MacX = 0.0;

        if(MainWindow::m_nGCodeProgramWay == 0)
        {
            AbsX = MainWindow::m_dAbsMotorX/2.0;
        }
        else
        {
            AbsX = MainWindow::m_dAbsMotorX;
        }

        //G_CodeParse->SetCurMechanPosParam(MainWindow::m_dMacMotorX,MainWindow::m_dMacMotorY,MainWindow::m_dMacMotorZ,MainWindow::m_dMacMotorA,MainWindow::m_dMacMotorC);

        m_bCurIsG76 = false;
        bool bTemp = false;//MacroRecognition(m_strLoadFileName);
        QString path;
        short a;
        
        QString strMacros;
        QString str_Err;
        if(m_bEnterMDI_Mode)
        {
            path =  m_strMDI_FileName;
        }
        else
        {
            path =  m_strLoadFileName;
        }
        
        QString strSubroutine = path.left(path.lastIndexOf('/'));


        int m_GCodeTypeBuf = MainWindow::m_nGCodeProgramWay == 0 ? 2 : 1;

        if(bTemp)
        {
//            QStringList listTemp_1 = path.split("/");      //本次注释为大文件修改屏蔽，请勿擅自屏蔽其余东西  2025.6.17
//            if(listTemp_1.last().indexOf(".") < 0 )
//            {
//                RecvPromptInfo(path + "加载失败,宏程序后缀不能为空");
//                return;
//            }
//            QStringList listTemp_2 = listTemp_1.last().split(".");
//            strMacros = listTemp_2.first();

//            if(m_nMacrosDownloadCount < 10)
//            {
//                G_CodeParse->SetMarProgLst(&path,QString("000%1").arg(m_nMacrosDownloadCount), strMacros, str_Err);
//                a = G_CodeParse->NCCodeCheck_Final(&path,&strSubroutine,strMacros,1,m_GCodeTypeBuf,MainWindow::m_bEnterMDI_Mode);
//            }
//            else if(m_nMacrosDownloadCount < 100)
//            {
//                G_CodeParse->SetMarProgLst(&path,QString("00%1").arg(m_nMacrosDownloadCount), strMacros, str_Err);
//                a = G_CodeParse->NCCodeCheck_Final(&path,&strSubroutine,strMacros,1,m_GCodeTypeBuf,MainWindow::m_bEnterMDI_Mode);
//            }
//            else
//            {
//                RecvPromptInfo(path + "加载失败,宏程序数不能大于100");
//            }
//        }
//        else
//        {
//            a = G_CodeParse->NCCodeCheck_Final(&path,&strSubroutine,strMacros,MainWindow::m_nCutterNumberNow,MainWindow::m_nBladeEdgeNow,MainWindow::m_bEnterMDI_Mode,0,m_GCodeTypeBuf,false,0,1,0,0,0,true,MainWindow::m_Pitch_LoadFlag);
//        }

//        if(a != 0)
//        {
//            QList<QString> err_list = G_CodeParse->GetErrorInfo();

//            if(err_list.size() > 0)
//            {
//                qDebug()<<err_list[0];
//                RecvPromptInfo(path + "加载失败  " + err_list[0]);
//            }
        }
        else
        {

            MyGlobalValDef::g_JudgeDone = false;
            MyGlobalValDef::g_Flag_Judge_4000 = false;

            myNCJudgeThread->SetMachineType(m_nSysMotorNumber);
            myNCJudgeThread->setMachePos(MainWindow::m_dMacMotorX,MainWindow::m_dMacMotorY,MainWindow::m_dMacMotorZ,MainWindow::m_dMacMotorA,MainWindow::m_dMacMotorC);
            myNCJudgeThread->setToolParam(tempToolParam);  //设置刀具补偿参数
            myNCJudgeThread->SetToolOffsetParam(MainWindow::g_ToolOffset);
           // G_CodeParse->setARCParamLimit(0);          //设置圆弧弧长的最小值

            myNCJudgeThread->SetWorkCoordOffset(m_WorkCoordLst);

            myNCJudgeThread->setNCFilePath(path,strSubroutine,strMacros,MainWindow::m_nCutterNumberNow,MainWindow::m_nBladeEdgeNow,MainWindow::m_bEnterMDI_Mode,0,m_GCodeTypeBuf,false,0,1,0,0,0,true,MainWindow::m_Pitch_LoadFlag);

            myNCJudgeThread->startFlag();
//            G_CodeParse->WriteStrPreproNC();

            m_bOpenMacrosDownload = false;
//            G_codelist =  G_CodeParse->GetNewGCodeString();  //获取预处理之后的G代码字符串

//            QList<GCodePos> temp = G_CodeParse->GetNewGcodePos();  //获取坐标信息
//            G_CodeParse->WriteGCodePosToTxt();
//            emit SendGCodeList(temp, bTemp ? 1 : 0);
//            if(m_bTriggerLoopM99)
//            {
//                 qDebug() << "m_bTriggerLoopM99 yuchuli "<< G_codelist;
//                return;
//            }

//            MainWindow::m_StrListGCodeMode.clear();

//            MainWindow::m_StrListGCodeMode = G_CodeParse->getGCodeMode();

//            MainWindow::m_strNowProgramName = G_CodeParse->getProgName();
//            m_strListModalGHighLineNumber.clear();
//            m_strListModalGHighLineNumber = G_CodeParse->getGCodeModeHigh(); //获取模态G代码信息

//            m_listGMFSTModality = G_CodeParse->getGMLst();

            if(!m_bEnterMDI_Mode)
            {
                emit SendLoadingGCodeSingal();
            }

//            MainWindow::m_nMaxGCodeNumber = G_CodeParse->getOldLineMax();

            m_bGCodeDownload = false;
            m_nGcodeDownloadCount = 1;
            m_nJumpModeDownloadCount = 1;
            m_bGCodeFirstDownload = true;
            m_nBufferFirstLineNumber = 0;         //缓冲区第一行
            m_nBufferGCodeEndNumber = 0;          //缓冲区G代码最后一行
            m_nGCodeCurrentRunNumber = 0;
            m_nGCodeMainDisplayNumber = 0;
            m_bMainNumbeInit = true;
            m_bGCodePreprocesFinish = true;
            qDebug()<<"预处理成功";
            if(m_nMainWidghtNow != MainWidghts)
            {
                m_nChooseBtnStart = 0;
                btn_Main_form_clicked();
            }
        }
    }
    return;
}

void MainWindow::RecvGcodeJumpSegmentsSignal(int nLine)
{
    return;
    m_CurIsTDFlag = true;
    qDebug()<<"G代码预处理开始";
    G_codelist.clear();
    if(m_strLoadFileName != NULL)
    {
        QList<Tool_Param> tempToolParam;
        for(int i = 0; i < 6; i++)
        {
            if(MainWindow::m_nSysMotorNumber < 4)
            {
                m_OffestConfig->beginGroup(QString("cutterhead_%1").arg(i));
                QString _comBoxNumber = m_OffestConfig->value("blade_edge").toString();
                QString _shapeX       = m_OffestConfig->value("shapeX").toString();
                QString _wearX        = m_OffestConfig->value("wearX").toString();
                QString _shapeZ       = m_OffestConfig->value("shapeZ").toString();
                QString _wearZ        = m_OffestConfig->value("wearZ").toString();
                QString _R            = m_OffestConfig->value("R").toString();
                m_OffestConfig->endGroup();
                Tool_Param temp;
                temp.Tool_borad = "0" + _comBoxNumber;
                temp.Tool_Comp.Tool_L_X = _shapeX.toDouble();
                temp.Tool_Comp.Tool_Worn_X = _wearX.toDouble();
                temp.Tool_Comp.Tool_L_Y = 0.00;
                temp.Tool_Comp.Tool_Worn_Y = 0.00;
                temp.Tool_Comp.Tool_L_Z = _shapeZ.toDouble();
                temp.Tool_Comp.Tool_Worn_Z = _wearZ.toDouble();
                temp.Tool_Comp.Tool_R = _R.toDouble();
                tempToolParam.append(temp);
            }
            else
            {
                m_OffestConfig->beginGroup(QString("cutterhead_%1").arg(i));
                QString _comBoxNumber = m_OffestConfig->value("blade_edge").toString();
                QString _shapeX       = m_OffestConfig->value("shapeX").toString();
                QString _wearX        = m_OffestConfig->value("wearX").toString();
                QString _shapeY       = m_OffestConfig->value("shapeY").toString();
                QString _wearY        = m_OffestConfig->value("wearY").toString();
                QString _shapeZ       = m_OffestConfig->value("shapeZ").toString();
                QString _wearZ        = m_OffestConfig->value("wearZ").toString();
                QString _R            = m_OffestConfig->value("R").toString();
                m_OffestConfig->endGroup();
                if(_shapeY == "")
                {
                    _shapeY = "0";
                }
                if(_wearY == "")
                {
                    _wearY = "0";
                }
                Tool_Param temp;
                temp.Tool_borad = "0" + _comBoxNumber;
                temp.Tool_Comp.Tool_L_X = _shapeX.toDouble();
                temp.Tool_Comp.Tool_Worn_X = _wearX.toDouble();
                temp.Tool_Comp.Tool_L_Y = _shapeY.toDouble();
                temp.Tool_Comp.Tool_Worn_Y = _wearY.toDouble();
                temp.Tool_Comp.Tool_L_Z = _shapeZ.toDouble();
                temp.Tool_Comp.Tool_Worn_Z = _wearZ.toDouble();
                temp.Tool_Comp.Tool_R = _R.toDouble();
                tempToolParam.append(temp);
            }

        }
        //G_CodeParse->InitGCode();

        //G_CodeParse->SetMachineType(m_nSysMotorNumber); //设置
       // G_CodeParse->setToolParam(tempToolParam);  //设置刀具补偿参数
       // G_CodeParse->setARCParamLimit(0);          //设置圆弧弧长的最小值

        bool bTemp = MacroRecognition(m_strLoadFileName);
        if(bTemp)
        {
            RecvPromptInfo("宏程序不能跳段");
            return;
        }
        QString path;
        short a;
        QString strSubroutine = "./GCode/Subroutine";
        QString strMacros;
        QString str_Err;
        if(m_bEnterMDI_Mode)
        {
            path =  m_strMDI_FileName;
        }
        else
        {
            path =  m_strLoadFileName;
        }

        //double AbsX = (MainWindow::m_nGCodeProgramWay == 0) ? m_dAbsMotorX/2.0 : m_dAbsMotorX;

        double AbsX  = 0.0;

        if(MainWindow::m_nGCodeProgramWay == 0)
        {
            AbsX = MainWindow::m_dAbsMotorX/2.0;
        }
        else
        {
            AbsX = MainWindow::m_dAbsMotorX;
        }

        //MainWindow::m_dAbsMotorZ = 50;

        //G_CodeParse->SetProgStartPos(AbsX,MainWindow::m_dAbsMotorY,MainWindow::m_dAbsMotorZ,MainWindow::m_dAbsMotorA,MainWindow::m_dAbsMotorB,MainWindow::m_dAbsMotorC);

        //int GCodeType = (m_nGCodeProgramWay == 0) ? 2 : 1;

        //a = G_CodeParse->NCCodeCheck_Final(&path,&strSubroutine,strMacros,MainWindow::m_nCutterNumberNow,MainWindow::m_nBladeEdgeNow,MainWindow::m_bEnterMDI_Mode,0,GCodeType,true,nLine);


        if(a != 0)
        {
            //QList<QString> err_list = G_CodeParse->GetErrorInfo();

           // if(err_list.size() > 0)
           // {
            //    qDebug()<<err_list[0];
           //     RecvPromptInfo(path + "加载失败  " + err_list[0]);
            //}
        }
        else
        {
           //G_CodeParse->WriteStrPreproNC();

           QString strSend = "P1099 = 0";
           TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

           m_bOpenMacrosDownload = false;

           //G_codelist =  G_CodeParse->GetNewGCodeString();  //获取预处理之后的G代码字符串

           // MainWindow::m_strNowProgramName = G_CodeParse->getProgName();

            //QList<GCodePos> temp = G_CodeParse->GetNewGcodePos();  //获取坐标信息
//            QList<QString> list =  G_CodeParse->getGCodeMode();    //获取模态G代码信息
            m_strListModalGHighLineNumber.clear();
           // m_strListModalGHighLineNumber = G_CodeParse->getGCodeModeHigh();

//            qDebug() << "New Str = "<< G_codelist;
//            qDebug() << "GCodeMode List = " << m_strListModalGHighLineNumber;
            emit SendLoadingGCodeSingal();
//            emit SendGCodeList(temp, bTemp ? 1 : 0);

            //MainWindow::m_nMaxGCodeNumber = G_CodeParse->getOldLineMax();
            m_bGCodeDownload = false;
            m_nGcodeDownloadCount = 1;
            m_nJumpModeDownloadCount = 1;
            m_bGCodeFirstDownload = true;
            m_nBufferFirstLineNumber = 0;         //缓冲区第一行
            m_nBufferGCodeEndNumber = 0;          //缓冲区G代码最后一行
            m_nGCodeCurrentRunNumber = 0;
            m_nGCodeMainDisplayNumber = 0;
            m_bMainNumbeInit = true;
            m_bGCodePreprocesFinish = true;
            qDebug()<<"预处理成功";
            if(m_nMainWidghtNow != MainWidghts)
            {
                m_nChooseBtnStart = 0;
                btn_Main_form_clicked();
            }
        }
    }
}

void MainWindow::WriteOperatLogInfo(QString str)
{
   //MainWindow::m_LogThread->writeLogInfo(Operate_Level,str,MainWindow::m_StrCPL);
}

void MainWindow::WriteWarnLogInfo(QString str)
{
    MainWindow::m_LogThread->writeLogInfo(Warn_Level,str,MainWindow::m_StrCPL);
}

void MainWindow::WriteButtonActionLog(QString strButtonAction, int m_nMode)
{
    MainWindow::m_LogThread->writeLogInfo(Operate_Level,QString("执行按下") + strButtonAction,MainWindow::m_StrCPL);
}

bool MainWindow::MacroRecognition(QString strFilePath) // 宏程序识别
{
    bool bMacroRecognition = false;
    QFile file;
    file.setFileName(strFilePath);

    if(file.open(QIODevice::ReadOnly))
    {
        QTextStream ioStream(&file);

        ioStream.setCodec(QTextCodec::codecForName("utf-8"));
        while(!ioStream.atEnd())
        {
            QString temp;
            temp = ioStream.readLine();
            temp = temp.trimmed().toUpper();
            if(temp.indexOf("IF") > -1 || temp.indexOf("WHILE") > -1
            || temp.indexOf("GOTO") > -1 || temp.indexOf("#") > -1)
            {
                bMacroRecognition = true;
            }

            if(temp.indexOf("G76") > -1)
            {
                m_bCurIsG76 = true;
            }
        }
        file.close();
    }

    return bMacroRecognition;
}

void MainWindow::DownloadMacrosCode(QStringList listProgMarCurrent, QString strMacrosNumberCurrent, int nMacrosCodeNumber)    //宏程序代码下载
{
    m_bDownloadMacrosCodeCurrent = true;
    int nLastNumber = 11000;
    int nDownload;
    QString strdownload = "";
    QByteArray byteDownload;
    QByteArray TempByte_2;
    QString strSend_1;

    if(m_bGetGraphics && nMacrosCodeNumber < 1)
    {
        strSend_1 = QString("OPEN Prog %1 clear;%2").arg(1).arg(m_nMacrosDownloadNumber);
        byteDownload.append(strSend_1.toLatin1());
        byteDownload.append((char)0x00);
        m_nMacrosDownloadNumber++;

        strSend_1 = QString(" CMD \"END GAT\";%1").arg(m_nMacrosDownloadNumber);
        m_nMacrosDownloadNumber++;
        byteDownload.append(strSend_1.toLatin1());
        byteDownload.append((char)0x00);

        strSend_1 = QString(" CMD \"DEL GAT\";%1").arg(m_nMacrosDownloadNumber);
        m_nMacrosDownloadNumber++;
        byteDownload.append(strSend_1.toLatin1());
        byteDownload.append((char)0x00);

        strSend_1 = QString(" CMD \"DEFINE GAT\";%1").arg(m_nMacrosDownloadNumber);
        m_nMacrosDownloadNumber++;
        byteDownload.append(strSend_1.toLatin1());
        byteDownload.append((char)0x00);

        strSend_1 = QString(" DWELL 0;%1").arg(m_nMacrosDownloadNumber);
        m_nMacrosDownloadNumber++;
        byteDownload.append(strSend_1.toLatin1());
        byteDownload.append((char)0x00);

        strSend_1 = QString(" CMD \"GAT\";%1").arg(m_nMacrosDownloadNumber);
        m_nMacrosDownloadNumber++;
        byteDownload.append(strSend_1.toLatin1());
        byteDownload.append((char)0x00);
    }
    else
    {
        if(nMacrosCodeNumber > 1)
        {
            strSend_1 = QString("OPEN Prog %1;%2").arg(1).arg(m_nMacrosDownloadNumber);
        }
        else
        {
            strSend_1 = QString("OPEN Prog %1 clear").arg(1).arg(m_nMacrosDownloadNumber);
        }
        byteDownload.append(strSend_1.toLatin1());
        byteDownload.append((char)0x00);
        m_nMacrosDownloadNumber++;
    }

    strdownload += strSend_1;
    qDebug()<<"byteDownload  1"<<byteDownload.size();
    for(int i = nMacrosCodeNumber; i < listProgMarCurrent.length(); i++)
    {
        QString temp = listProgMarCurrent[i];

        bool m_bHaveM30 = false;
        if(m_bGetGraphics)
        {

            //qDebug() << "\n";

            //qDebug() << "temp = " << temp;

            if(listProgMarCurrent[i].contains("F") && !listProgMarCurrent[i].contains("IF"))
            {
                QStringList listTemp = listProgMarCurrent[i].split(" ");

                temp = "";
                for(int i = 0; i < listTemp.length(); i++)
                {
                    if(listTemp[i].contains("F"))
                    {
                        listTemp[i] = "F10000";
                    }
                    if(temp != "")
                    {
                        temp += " " + listTemp[i];
                    }
                    else
                    {
                        temp = listTemp[i];
                    }
                }
            }
            if(listProgMarCurrent[i].contains(QRegExp("T0 T\\d{4}")))
            {
                //qDebug() << "\n";

                //qDebug() << "this is T0 T+4" << listProgMarCurrent[i];

                //qDebug() << "\n";

                temp = "";

                temp = listProgMarCurrent[i].remove(QRegExp(" T0 T\\d{4}"));
            }

            if(listProgMarCurrent[i].contains("Stop"))
            {
                QString strTemp;
                strTemp = QString(" CMD \"END GAT\";%1").arg(m_nMacrosDownloadNumber);
                m_nMacrosDownloadNumber++;
                byteDownload.append(strTemp.toLatin1());
                byteDownload.append((char)0x00);

                strTemp = QString(" DWELL 0;%1").arg(m_nMacrosDownloadNumber);
                m_nMacrosDownloadNumber++;
                byteDownload.append(strTemp.toLatin1());
                byteDownload.append((char)0x00);

                strTemp = QString(" M310 == 1;%1").arg(m_nMacrosDownloadNumber);
                m_nMacrosDownloadNumber++;
                byteDownload.append(strTemp.toLatin1());
                byteDownload.append((char)0x00);

                listProgMarCurrent[i] = "M30";
                strTemp = QString("%1;%2").arg(listProgMarCurrent[i]).arg(m_nMacrosDownloadNumber);
                m_nMacrosDownloadNumber++;
                m_nMacrosListDownloadNumber++;
                byteDownload.append(strTemp.toLatin1());
                byteDownload.append((char)0x00);

                m_bHaveM30 = true;
            }

            if( temp.contains("G99"))
            {
                temp.remove(" G99");

                if(temp != NULL)
                {
                    QString strtemp = QString("%1;%2").arg(temp).arg(m_nMacrosDownloadNumber);
                    m_nMacrosDownloadNumber++;
                    byteDownload.append(strtemp.toLatin1());
                    byteDownload.append((char)0x00);
                    m_bHaveM30 = true;
                }

            }
        }
        if(m_bHaveM30)
        {
            ;
        }
        else
        {
            if(temp.contains("Stop"))
            {
                temp = "M30";
            }
            strdownload.append(QString("%1;%2").arg(temp).arg(m_nMacrosDownloadNumber));
            TempByte_2 = strdownload.toLatin1().toHex();
            nDownload = TempByte_2.length()/2;
            nLastNumber = i;
            byteDownload.append(QString("%1;%2").arg(temp).arg(m_nMacrosDownloadNumber).toLatin1());
            byteDownload.append((char)0x00);
            m_nMacrosDownloadNumber++;
            m_nMacrosListDownloadNumber++;

            if(32 + nDownload > 750)  //32是指下载G代码配套添加特殊协议的长度
            {
                break;
            }
        }
        qDebug()<<"@@@@@@@@@@@@"<<listProgMarCurrent.length()<<i;
        if(i == listProgMarCurrent.length() -1)
        {
            m_bDownloadMacrosCodeCurrent = false;
            m_nMacrosloadCount = 1;
            m_nMacrosDownloadNumber = 1;
            qDebug()<<"+++++++++++++++++++++++++++++++++++wwwwwwwwwwwwwwwwwww";
        }
    }
    qDebug()<<"TempByte_2"<<TempByte_2.size();
    qDebug()<<"byteDownload 2"<<byteDownload.size();
    qDebug()<<"TempByte_2"<<TempByte_2;
    qDebug()<<"byteDownload 2"<<byteDownload;
    qDebug()<< "开始下载";
    QString strSend_3 = QString("CLOSE;%1").arg(m_nMacrosDownloadNumber);
    m_nMacrosDownloadNumber++;
    byteDownload.append(strSend_3.toLatin1());
    byteDownload.append((char)0x00);
    byteDownload.append(QString("CLOSE").toLatin1());
    byteDownload.append((char)0x00);
    qDebug()<<"byteDownload 3"<<byteDownload.size();
    if(m_bGetGraphics)
    {
//        m_bGetGraphics = false;
        qDebug() << "\n";
        qDebug() << "this is Send P1056 ......";
        qDebug() << "\n";
        m_bGCodePreprocesDownloading = true;
        TCP_Send_CMD_Online(byteDownload,"MainWindow",2,3);
    }
    else
    {
        TCP_Send_CMD_Online(byteDownload,"MainWindow",2,2);
    }

    qDebug()<< "结束下载";
}

void MainWindow::WriteConfigBeforeMacrosEnd()                           // 宏程序运行前后写入配置
{
    if(m_ListValueP.length() < 19)
    {
        qDebug()<<"m_ListValueP 数据长度异常";
        return;
    }
    QString strSend = QString("P1050=%1 P1052=%2 P1054=%3 P1055=%4 P1056=%5 P1057=%6 P2000=%7 P2001=%8 P2002=%9 P2003=%10 P2004=%11 P2005=%12 P2006=%13 P2007=%14 P2008=%15 P2009=%16 P2010=%17 P5133=%18 P5132=%19")\
                      .arg(m_ListValueP[0]).arg(m_ListValueP[1]).arg(m_ListValueP[2]).arg(m_ListValueP[3]).arg(m_ListValueP[4])
                      .arg(m_ListValueP[5]).arg(m_ListValueP[6]).arg(m_ListValueP[7]).arg(m_ListValueP[8]).arg(m_ListValueP[9])
                      .arg(m_ListValueP[10]).arg(m_ListValueP[11]).arg(m_ListValueP[12]).arg(m_ListValueP[13]).arg(m_ListValueP[14])
                      .arg(m_ListValueP[15]).arg(m_ListValueP[16]).arg(m_ListValueP[17]).arg(m_ListValueP[18]);
    TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");

    //修改时基必须要设定100%
    strSend = "%100";
    TCP_Send_CMD_Online(strSend.toLatin1(),"MainWindow");
}

void MainWindow::DownloadCode_G()    //G代码下载
{
     int nTotalBuffer = 4000;   //缓冲区总大小
     int nLastNumber = 0;
     int nResidueBuffer = 0;      //剩余缓存
     int nDownloadedBuffer = 0;  //下载G代码缓冲区大小
     int nAfterRunBuffer = 0;  //已运行G代码所释放的缓冲大小
     QByteArray byteDownload;

     for (int i = 0; i < 3; i++)
     {
         byteDownload.append((char)0x3b);   //协议头
         byteDownload.append((char)0x00);   //协议指定分隔符
     }

     QString strdownload = "";

     if(m_bGCodeFirstDownload)   //第一次下载默认缓存大于2000
     {
         qDebug()<< "触发下载";
         nResidueBuffer = 4000;
//         QString strSend_1 = "CLOSE M300=0 M301=0";
//         TCP_Send_CMD_Online(strSend_1.toLatin1(),"MainWindow");
     }
     else
     {
         //计算已下载G代码缓冲区大小
         QString strDownloadedGCode = "";

         for(int i = m_nBufferFirstLineNumber; i < m_nBufferGCodeEndNumber; i++)
         {
             strDownloadedGCode.append(MyGlobalValDef::g_NewGCodeLst[i]);
         }
         QByteArray bytDownloadedGCode = strDownloadedGCode.toLatin1().toHex();
         nDownloadedBuffer = bytDownloadedGCode.length()/2;

         //计算当前已运行G代码所释放的缓冲大小
         QString strAfterRunGCode = "";

         for(int i = m_nBufferFirstLineNumber; i < m_nGCodeCurrentRunNumber; i++)
         {
             strAfterRunGCode.append(MyGlobalValDef::g_NewGCodeLst[i]);
         }
         QByteArray bytAfterRunGCode = strAfterRunGCode.toLatin1().toHex();
         nAfterRunBuffer = bytAfterRunGCode.length()/2;

         //剩余缓冲
         nResidueBuffer = nTotalBuffer - nDownloadedBuffer + nAfterRunBuffer;
     }

     if(nResidueBuffer > 2000)
     {
         //下载1400字节以内数据
         int nDownload;
         QByteArray TempByte_2;
         QString strSend_1 = QString("OPEN ROT;%1").arg(m_nGcodeDownloadCount);

         if(m_bOpenMacrosDownload)
         {
             if(m_bMacrosDownloadFirst)
             {
                 m_bMacrosDownloadFirst = false;
                 strSend_1 = QString("OPEN Prog 1 clear;%1").arg(m_nGcodeDownloadCount);
             }
             else
             {

                 strSend_1 = QString("OPEN Prog 1;%1").arg(m_nGcodeDownloadCount);
             }
         }
         byteDownload.append(strSend_1.toLatin1());
         byteDownload.append((char)0x00);
         strdownload += strSend_1;
         m_nGcodeDownloadCount++;
         for(int i = m_nBufferGCodeEndNumber; i < MyGlobalValDef::g_NewGCodeLst.length(); i++)
         {
             if(m_bCodeJumpDownload) // G代码跳段下载
             {
                 QStringList temp_1 = MyGlobalValDef::g_NewGCodeLst[i].split("M301");
                 QStringList temp_2 = temp_1[0].split("==");
                 if(temp_2.last().toInt() < m_nBreakpointLineNum -1)
                 {
                     continue;
                 }
                 else
                 {
                     m_bCodeJumpDownload = false;
                     strdownload.append(QString("%1;%2").arg(MyGlobalValDef::g_NewGCodeLst[i]).arg(m_nGcodeDownloadCount));
                     TempByte_2 = strdownload.toLatin1().toHex();
                     nDownload = TempByte_2.length()/2;
                     nLastNumber = i;
                     byteDownload.append(QString("%1;%2").arg(MyGlobalValDef::g_NewGCodeLst[i]).arg(m_nGcodeDownloadCount).toLatin1());
                     byteDownload.append((char)0x00);
                     m_nGcodeDownloadCount++;
                     if(MyGlobalValDef::g_NewGCodeLst[i].indexOf("M99") > -1)  //触发M99 重头下载G代码
                     {
                         m_bTriggerLoopM99 = true;
                         m_nTriggerLoopM99 = i;
                         qDebug()<< "m_nTriggerLoopM99" << m_nTriggerLoopM99;
                         qDebug()<< "m_nGCodeCurrentRunNumber" << m_nGCodeCurrentRunNumber;
                         break;
                     }
                 #ifdef Debug_INCLINE
                     if(32 + nDownload > 700)  //32是指下载G代码配套添加特殊协议的长度 (斜车 700字节)
                     {
                         break;
                     }
                #else
                     if(32 + nDownload > 700)  //32是指下载G代码配套添加特殊协议的长度 (平车 700字节)
                     {
                         break;
                     }
                #endif
                 }
             }
             else
             {
                 strdownload.append(QString("%1;%2").arg(MyGlobalValDef::g_NewGCodeLst[i]).arg(m_nGcodeDownloadCount));
                 TempByte_2 = strdownload.toLatin1().toHex();
                 nDownload = TempByte_2.length()/2;
                 nLastNumber = i;
                 byteDownload.append(QString("%1;%2").arg(MyGlobalValDef::g_NewGCodeLst[i]).arg(m_nGcodeDownloadCount).toLatin1());
                 byteDownload.append((char)0x00);
                 m_nGcodeDownloadCount++;
                 if(MyGlobalValDef::g_NewGCodeLst[i].indexOf("M99") > -1)  //触发M99 重头下载G代码
                 {
                     m_bTriggerLoopM99 = true;
                     m_nTriggerLoopM99 = i;
                     qDebug()<< "m_nTriggerLoopM99" << m_nTriggerLoopM99;
                     qDebug()<< "m_nGCodeCurrentRunNumber" << m_nGCodeCurrentRunNumber;
                     break;
                 }
             #ifdef Debug_INCLINE
                 if(32 + nDownload > 700)  //32是指下载G代码配套添加特殊协议的长度 (斜车 700字节)
                 {
                     break;
                 }
            #else
                 if(32 + nDownload > 700)  //32是指下载G代码配套添加特殊协议的长度 (平车 700字节)
                 {
                     break;
                 }
            #endif
             }
         }
//         qDebug()<<"TempByte_2"<<TempByte_2.size();
//         qDebug()<<"byteDownload"<<byteDownload.size();
//         qDebug()<< "开始下载";
         QString strSend_3 = QString("CLOSE;%1").arg(m_nGcodeDownloadCount);
         m_nGcodeDownloadCount++;
         byteDownload.append(strSend_3.toLatin1());
         byteDownload.append((char)0x00);
         byteDownload.append(QString("CLOSE").toLatin1());
         byteDownload.append((char)0x00);

         //下载G代码
         m_bPMAC_RecvState = false;
         m_bPMAC_RecvGCode = true;
         TCP_Send_CMD_Online(byteDownload,"MainWindow",2);
//         qDebug()<< "当前下载行数"<< nLastNumber;
//         qDebug()<< "下载G代码缓冲区大小"<< nDownloadedBuffer;
//         qDebug()<< "已运行G代码所释放的缓冲大小"<< nAfterRunBuffer;
//         qDebug()<< "缓冲区第一行"<< m_nBufferFirstLineNumber;
//         qDebug()<< "当前运行行数"<< m_nGCodeMainDisplayNumber;
//         qDebug()<< "剩余缓冲" << nResidueBuffer;
//         qDebug()<< "strdownload"<< strdownload;

         m_nBufferGCodeEndNumber = nLastNumber+1;
         m_nBufferFirstLineNumber = m_nGCodeCurrentRunNumber;

         if(m_bGCodeFirstDownload)
         {
             m_bGCodeFirstDownload = false;
         }
         qDebug()<< "结束下载";
     }
     else
     {

     }
     m_bGCodeDownloading = false;
     return ;
}

void MainWindow::DownloadModality_GMFST()    //GMFST模态代码下载
{
     int nTotalBuffer = 4000;   //缓冲区总大小
     int nLastNumber = 0;
     int nResidueBuffer = 0;      //剩余缓存
     int nDownloadedBuffer = 0;  //下载G代码缓冲区大小
     int nAfterRunBuffer = 0;  //已运行G代码所释放的缓冲大小
     QByteArray byteDownload;

     for (int i = 0; i < 3; i++)
     {
         byteDownload.append((char)0x3b);   //协议头
         byteDownload.append((char)0x00);   //协议指定分隔符
     }

     QString strdownload = "";

     if(m_bJumpModaFirstDownload)   //第一次下载默认缓存大于2000
     {
         qDebug()<< "触发JumpMode下载";
         nResidueBuffer = 4000;
         QString strSend_1 = "CLOSE M310=0";
         TCP_Send_CMD_Online(strSend_1.toLatin1(),"MainWindow");
     }
     else
     {
         //计算已下载G代码缓冲区大小
         QString strDownloadedGCode = "";

         for(int i = m_nJumpModeBufferFirstLineNumber; i < m_nJumpModeBufferGCodeEndNumber; i++)
         {
             if(i > JumpModeCodelist.size() - 1)
             {
                 //qDebug() << "Mode Is Down 1 i = " << i;
                 //qDebug() << "JumpModeCodelist size = " << JumpModeCodelist.size();
                 //qDebug() << "JumpModeCodelist = " << JumpModeCodelist;

             }
             if(JumpModeCodelist[i].size() > 0)
             {

                 strDownloadedGCode.append(JumpModeCodelist[i]);
             }

         }
         QByteArray bytDownloadedGCode = strDownloadedGCode.toLatin1().toHex();
         nDownloadedBuffer = bytDownloadedGCode.length()/2;

         //计算当前已运行G代码所释放的缓冲大小
         QString strAfterRunGCode = "";

         for(int i = m_nJumpModeBufferFirstLineNumber; i < m_nJumpModaRunningNumber-1; i++)
         {
             if(JumpModeCodelist[i].size() > 0)
             {
                 strAfterRunGCode.append(JumpModeCodelist[i]);
             }

         }
         QByteArray bytAfterRunGCode = strAfterRunGCode.toLatin1().toHex();
         nAfterRunBuffer = bytAfterRunGCode.length()/2;

         //剩余缓冲
         nResidueBuffer = nTotalBuffer - nDownloadedBuffer + nAfterRunBuffer;
     }

     if(nResidueBuffer > 2000)
     {
         //下载1400字节以内数据
         int nDownload;
         QByteArray TempByte_2;
         QString strSend_1 = QString("OPEN ROT;%1").arg(m_nJumpModeDownloadCount);

         byteDownload.append(strSend_1.toLatin1());
         byteDownload.append((char)0x00);
         strdownload += strSend_1;
         m_nJumpModeDownloadCount++;
         for(int i = m_nJumpModeBufferGCodeEndNumber; i < JumpModeCodelist.length(); i++)
         {
             QString temp = JumpModeCodelist[i].trimmed();
             if(temp != "")
             {
                 QString strM310 = "M310==" + QString("%1").arg(i+1);
                 strdownload.append(QString("%1%2;%3").arg(strM310).arg(temp).arg(m_nJumpModeDownloadCount));
                 TempByte_2 = strdownload.toLatin1().toHex();
                 nDownload = TempByte_2.length()/2;

                 byteDownload.append(QString("%1%2;%3").arg(strM310).arg(temp).arg(m_nJumpModeDownloadCount).toLatin1());
                 byteDownload.append((char)0x00);
             }
             nLastNumber = i;
             m_nJumpModeDownloadCount++;
            #ifdef Debug_INCLINE
                if(32 + nDownload > 700)  //32是指下载G代码配套添加特殊协议的长度 (斜车 700字节)
                {
                    break;
                }
            #else
                if(32 + nDownload > 700)  //32是指下载G代码配套添加特殊协议的长度 (平车 700字节)
                {
                    break;
                }
            #endif

         }
//         qDebug()<<"TempByte_2"<<TempByte_2.size();
//         qDebug()<<"byteDownload"<<byteDownload.size();
//         qDebug()<< "开始下载";
         QString strSend_3 = QString("CLOSE;%1").arg(m_nJumpModeDownloadCount);
         m_nJumpModeDownloadCount++;
         byteDownload.append(strSend_3.toLatin1());
         byteDownload.append((char)0x00);
         byteDownload.append(QString("CLOSE").toLatin1());
         byteDownload.append((char)0x00);

         //下载G代码
         TCP_Send_CMD_Online(byteDownload,"MainWindow",2);

         m_nJumpModeBufferGCodeEndNumber = nLastNumber+1;

         if(m_nJumpModaRunningNumber > 0)
         {
             m_nJumpModeBufferFirstLineNumber = m_nJumpModaRunningNumber-1;
         }
         else
         {
             m_nJumpModeBufferFirstLineNumber = 0;
         }


         if(m_bJumpModaFirstDownload)
         {
             m_bJumpModaFirstDownload = false;
         }
     }
     else
     {

     }
     m_bGCodeDownloading = false;
     return ;
}

void MainWindow::CycleAlarmChecking()       //循环报警检查
{
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
        return ;
    }
    if(m_bDatabaseAlarm)
    {
        return ;
    }
    QSqlQuery query(database);
    query.prepare("SELECT * FROM messagelist");
    query.exec();	//执行
    int i = 0;
    while (query.next())
    {
        int _id = query.value("id").toInt();
        QString _message = query.value("message").toString();
        int _alarm = query.value("alarm").toInt();
        int _count = query.value("count").toInt();

        QString _solution = query.value("solution").toString();     //当前报警解决办法
        QString m_CurAlarmMessage = "";

        if(_alarm == 1)
        {
            if(_count == 0)
            {
                m_listMessage[i] = QString("%1_%2").arg(_id).arg(_message);

                m_CurAlarmMessage = QString("%1_%2_%3").arg(_id).arg(_message).arg(_solution);

                Frm_Help::m_ListCurAlarm[i] = m_CurAlarmMessage;

                QString sql = QString("UPDATE messagelist SET count = 1 WHERE id = %1;").arg(_id);
                if(query.exec(sql))
                {
                    qDebug()<<"设置成功";
                    QString sendMessage = QString("%1,%2").arg(_id).arg(_message);
                    emit SendMessageInformation(sendMessage);
                    //记录报警信息的日志
                    WriteWarnLogInfo(sendMessage);
                }
                else
                {
                    MainWindow::m_bDatabaseAlarm = true;
                    MainWindow::m_strDatabaseAlarmText = "数据库设置失败";
                }

            }
        }
        else
        {
            m_listMessage[i] = "";

            m_CurAlarmMessage = "";

            Frm_Help::m_ListCurAlarm[i] = m_CurAlarmMessage;
        }
        i++;
    }

}

void MainWindow::CycleShowMessage()       //循环显示报警
{
   if(m_bDatabaseAlarm)
   {
       QString alarmText = QString("\t[数据库异常,报警功能失效]->%1,请重启软件重新连接数据库").arg(m_strDatabaseAlarmText);

       MainWindow::m_LogThread->writeLogInfo(Warn_Level,alarmText,MainWindow::m_StrCPL);
       ui->lab_Message->setText(alarmText);
       return ;
   }

   for(; m_nAlarmStartCount < m_listMessage.length(); m_nAlarmStartCount++)
   {
       QString str_curAlarm_Help = Frm_Help::m_ListCurAlarm[m_nAlarmStartCount];

       QDateTime temp = QDateTime::currentDateTime();
       if(startTime.msecsTo(temp) > 60*60*1000)
       {
           startTime = QDateTime::currentDateTime();
       }
       if(m_listMessage[m_nAlarmStartCount] != "")
       {
           endTime = QDateTime::currentDateTime();
           qint64 intervalTime = startTime.msecsTo(endTime);
           if(m_bFirstAlarm || intervalTime > 2000)
           {
               m_bFirstAlarm = false;
               startTime = QDateTime::currentDateTime();

               if(str_curAlarm_Help != "")
               {
                   MainWindow::m_LogThread->writeLogInfo(Warn_Level,str_curAlarm_Help,MainWindow::m_StrCPL);
                   str_curAlarm_Help += "_" + startTime.toString("yyyy-MM-dd hh:mm:ss");
                   Frm_Help::m_ListCurAlarm[m_nAlarmStartCount] = str_curAlarm_Help;
               }
               ui->lab_Message->setText("\t"+m_listMessage[m_nAlarmStartCount]);
           }
           else
           {
               break;
           }
       }
   }

   bool bMessageCleared = true;
   for(int i = 0; i < m_listMessage.length(); i++)
   {
       if(m_listMessage[i] != "")
       {
          bMessageCleared = false;
       }
   }
   if(bMessageCleared)
   {
       ui->lab_Message->setText(" ");
   }

   if(m_nAlarmStartCount == m_listMessage.length())
   { 
       m_nAlarmStartCount = 0;
   }
}

void MainWindow::reviceKeyData(UART_MISO_GET revData)   //
{
    UART_MISO_GET temp = revData;
    if(temp.crc_err == 0)
    {
        uint32_t key_1 = KeyValueTranslations(temp.uart_miso.data & 0x00ff);
        uint32_t key_2 = KeyValueTranslations(temp.uart_miso.data & 0xff00);

        if(key_2 == 0)
        {
            QByteArray write;
            write.append(QString::number(temp.uart_miso.head,16));
            write.append(QString::number(temp.uart_miso.dataLen,16));
            write.append(QString::number(temp.uart_miso.address,16));
            write.append(QString::number(temp.uart_miso.run_state,16));
            write.append(QString::number(temp.uart_miso.data,16));
            write.append(QString::number(temp.uart_miso.crc_data,16));
            mySerialPort->m_serial->writeData(write);
            QWidget* tempWidget = GetCurrentWidgetNumber();
            Triggerkeyboardevent(tempWidget,&key_1);
        }
        else
        {
            QByteArray write;
            write.append(QString::number(temp.uart_miso.head,16));
            write.append(QString::number(temp.uart_miso.dataLen,16));
            write.append(QString::number(temp.uart_miso.address,16));
            write.append(QString::number(temp.uart_miso.run_state,16));
            write.append(QString::number(temp.uart_miso.data,16));
            write.append(QString::number(temp.uart_miso.crc_data,16));
            mySerialPort->m_serial->writeData(write);
            QWidget* tempWidget = GetCurrentWidgetNumber();
            Triggerkeyboardevent(tempWidget,&key_1,&key_2);
        }
    }
    else
    {
        qDebug() << "通讯失败";
    }
}

/*
 * 接收数据（串口通信线程，第二块面板（控制))
 * 编写人员：张军委
*/

//用于接收SerialThread发送的数据
void MainWindow::revcData_03(UART_MISO data)
{

    qDebug() << "Key Enter 111111";
    int RatioVal = 0;
    switch (data.run_state) {


    case KeyValue:      //键值控制

        //在解析函数中执行逻辑
        KeyValAnaily(data.data);

        break;

    case ModeSwitch:    //主轴转速倍率RatioVal

        qDebug()<<"MainAxesRatio Is Rev";

        RatioVal = ModeSwitchAnaliy(data.data);

        MyGlobalValDef::m_KeyVal_App_PMAC.MainAxesRatio = RatioVal;

        if(m_bSerialInitRunning)
        {
           m_bSerialInitRunning  = false;
        }

        // emit sendAppToPMACByRatio();
        revAppToPMACByRatio();

        break;

    case FeedRateSwitch:  //进给倍率RatioVal

        qDebug()<<"FeedRatio Is Rev";

        RatioVal = FeedRateSwitchAnaliy(data.data);

        MyGlobalValDef::m_KeyVal_App_PMAC.FeedRatio = RatioVal;

        if(m_bSerialInitRunning)
        {
           m_bSerialInitRunning  = false;
        }

        //emit sendAppToPMACByRatio();
        revAppToPMACByRatio();

        break;

    case ProgramLock:       //程序锁

        //程序锁打开
        if(data.data == 0x01)
        {
            qDebug() << "App Open";
        }
        //程序锁关闭
        else if(data.data == 0x02)
        {
            qDebug() << "App Close";
        }
        break;

    default:
        break;
    }
}

//解析键值（第二块面板）
void MainWindow::KeyValAnaily(uint16_t key_Val)
{
    uint16_t m_buf = key_Val;
    uint16_t m_buf2 = key_Val;
    uint8_t key_ValBuf = m_buf & 0x00FF;

    uint8_t keyInfo_Val = (m_buf2>>8) & 0x00FF;

    qDebug() << "key_ValBuf " << QString::number(key_ValBuf,16)<< "\n";

    qDebug() << "keyInfo_Val " << QString::number(keyInfo_Val,16)<< "\n";

    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = 0;
    MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = 0;
    MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = 0;

    bool bufflag[10] = {false,};

    QString warn_Str = "";

    QString oprate_Str = "";


#ifdef Debug_TEST

    switch (key_ValBuf) {

    case 0x11:      //手动
                    //互斥：手轮，寸动，回零，自动，MDI
                    //          X1,X10,X100,X1000
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);

            SendAppToPMAC();

            SendButtonActionLogSignal("手动",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "hand up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);

            SendAppToPMAC();
            SendButtonActionLogSignal("手动",0);

        }
        break;

    case 0x12:      //手轮
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

            SendAppToPMAC();
            SendButtonActionLogSignal("手轮",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "handWheel up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

            SendAppToPMAC();

            SendButtonActionLogSignal("手轮",0);
        }

        break;


    case 0x14:      //寸动
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            SendAppToPMAC();
            SendButtonActionLogSignal("寸动",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "cun dong up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            SendAppToPMAC();
            SendButtonActionLogSignal("寸动",0);

        }

        break;


    case 0x13:      //回零
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

            SendAppToPMAC();
            SendButtonActionLogSignal("回零",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "home up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

            SendAppToPMAC();
            SendButtonActionLogSignal("回零",0);

        }

        break;


    case 0x15:      //X1
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

            SendAppToPMAC();
            SendButtonActionLogSignal("X1",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "X1 up"<< "\n";


            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

            SendAppToPMAC();
            SendButtonActionLogSignal("X1",0);

        }

        break;

    case 0x16:      //X10
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("X10",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "X10 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("X10",0);

        }

        break;

    case 0x17:       //X100
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);

            SendAppToPMAC();

            SendButtonActionLogSignal("X100",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "X100 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);

            SendAppToPMAC();
            SendButtonActionLogSignal("X100",0);
        }

        break;

    case 0x18:      //X1000
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

            SendAppToPMAC();

            SendButtonActionLogSignal("X1000",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "X1000 up" << "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

            SendAppToPMAC();

            SendButtonActionLogSignal("X1000",0);

        }

        break;

    case 0x20:      //自动
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("自动",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "Auto up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("自动",0);

        }

        break;


    case 0x21:      //MDI
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("MDI",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "MDI up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("MDI",0);

        }

        break;


    case 0x22:      //单段
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("单段",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "dan duan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("单段",0);

        }

        break;


    case 0x19:      //M01选择
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("M01选择",1);


        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "dan duan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("M01选择",0);

        }


        break;


    case 0x27:      //K3
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("K3",1);


        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "K3 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("K3",0);

        }

        break;

    case 0x25:      //程序模拟
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("程序模拟",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "cheng xu mo ni up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("程序模拟",0);

        }

        break;


    case 0x26:      //面板背光
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("面板背光",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "mian ban bei guang up"<< "\n" ;

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("面板背光",0);

        }

        break;


    case 0x32:      //排屑反转
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑反转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "pai xie fan zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑反转",0);
        }

        break;


    case 0x31:      //排屑正转
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑正转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "pai xie zheng zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑正转",0);
        }

        break;


    case 0x30:      //刀塔反转
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔反转",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "dao ta fan zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔反转",0);
        }

        break;



    case 0x29:      //刀塔正转
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔正转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "dao ta zheng zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔正转",0);

        }

        break;


    case 0x33:      //尾座前进
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座前进",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "wei zuo qian jin up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座前进",0);

        }

        break;


    case 0x34:      //尾座后退
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座后退",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "wei zuo hou tui up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座后退",0);

        }

        break;


    case 0x35:      //卡盘松开
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

            SendAppToPMAC();

            SendButtonActionLogSignal("卡盘松开",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "ka pan song kai up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

            SendAppToPMAC();

            SendButtonActionLogSignal("卡盘松开",0);
        }

        break;

    case 0x39:      //开关门
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

            SendAppToPMAC();

            SendButtonActionLogSignal("开关门",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "kai guan men up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

            SendAppToPMAC();

            SendButtonActionLogSignal("开关门",0);

        }

        break;

    case 0x36:      //冷却开关
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

            SendAppToPMAC();

            SendButtonActionLogSignal("冷却开关",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "leng que kai guan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

            SendAppToPMAC();


            SendButtonActionLogSignal("冷却开关",0);

        }

        break;


    case 0x37:      //润滑开关
        //按下
        if(keyInfo_Val == 0x01)
        {

            //qDebug() << "run hua an xia"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

            SendAppToPMAC();

            SendButtonActionLogSignal("润滑开关",1);

            //qDebug() << "run hua an xia send"<< "\n";

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "run hua kai guan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

            SendAppToPMAC();

            SendButtonActionLogSignal("润滑开关",0);

           // qDebug() << "run hua song kai send"<< "\n";

        }

        break;


    case 0x38:      //工作灯
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

            SendAppToPMAC();

            SendButtonActionLogSignal("工作灯",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "gong zuo deng up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

            SendAppToPMAC();

            SendButtonActionLogSignal("工作灯",0);

        }

        break;



    case 0x28:      //K2
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

            SendAppToPMAC();

            SendButtonActionLogSignal("K2",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "K2 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

            SendAppToPMAC();

            SendButtonActionLogSignal("K2",0);

        }

        break;



    case 0x68:      //主轴反转
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴反转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "MainAxis fan zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴反转",0);

        }

        break;



    case 0x69:      //主轴停止
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴停止",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "MainAxis Stop up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴停止",0);
        }

        break;


    case 0x70:      //主轴正转
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴正转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "MainAxis zheng zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴正转",0);

        }

        break;


    case 0x51:      //Z+
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z+",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z+",0);

        }

        break;


    case 0x52:      //Y+
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y+",0);

        }

        break;


    case 0x53:      //4+
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("4+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("4+",0);
        }

        break;


    case 0x54:      //X-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("X-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("X-",0);
        }

        break;


    case 0x58:      //X+
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("X+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("X+",0);
        }

        break;


    case 0x59:      //Z-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z-",0);
        }

        break;


    case 0x60:      //Y-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y-",0);
        }

        break;


    case 0x61:      //4-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("4-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("4-",0);
        }

        break;


    case 0x23:      //复位
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,7);

            SendAppToPMAC();

            SendButtonActionLogSignal("复位",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,7);


            SendAppToPMAC();

            SendButtonActionLogSignal("复位",0);
        }

        break;


    case 0x62:      //5-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("5-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("5-",0);
        }

        break;


    case 0x64:      //5+
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("5+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("5+",0);
        }

        break;


    case 0x55:      //钥匙锁
        //按下
        if(keyInfo_Val == 0x01)
        {
            qDebug() << "当前按键为钥匙锁，状态为按下";

            SendButtonActionLogSignal("钥匙锁",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            qDebug() << "当前按键为钥匙锁，状态为释放";

            SendButtonActionLogSignal("钥匙锁",0);
        }

        break;


    case 0x56:      //启动
        //按下
        if(keyInfo_Val == 0x01)
        {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

                //在准备好与复位完成的状态下预处理下载G代码
//                if(m_nPLC_State == 0 || m_nPLC_State == 3)   //2025-5-29  更新跳段方式屏蔽
//                {
//                    if(!m_CurIsTDFlag)
//                    {
//                        GCodePreproces();
//                    }
//                    else {
//                        RecvGcodeJumpSegmentsSignal(MainWindow::m_CurTDRow);
//                    }
//                }

                if(m_bDownloadParameterBeforeRunning)
                {
                    m_bDownloadParameterBeforeRunning = false;
                    if(m_bBtnStopPressConfirm)
                    {
                        m_bBtnStopPressConfirm = false;
                    }

                    QString temp = QString("P5121=%1 P5122=%2 P5123=%3 P5111=%4 P5102=%5 P5119=%6 P5118=%7 Q106=%8 Q108=%9")\
                            .arg(m_strCSSMode).arg(m_strFPRMode).arg(m_strSpindleTimeMode).arg(m_strSpindleMode).arg(m_strSpindleSet)\
                            .arg(m_strSpindleSpeedValue).arg(m_strSpindleModeKey).arg(m_strFarg).arg(m_strSarg);  //
                    TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,0);
                    m_bGCodeDownload = true;
                    m_bSystemSuspend = true;
                }

                /*if(G_codelist.length() < 1)
                {
                    RecvPromptInfo("G代码下载不能为空");
                }
                else */if(m_bPLC_Resetting)
                {
                    RecvPromptInfo("复位进行中，请稍后再启动");
                }
                else
                {
                    SendAppToPMAC();
                }

        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "Start up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

            SendAppToPMAC();

            SendButtonActionLogSignal("启动",0);
        }

        break;



    case 0x57:      //停止
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("停止",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "Stop up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("停止",0);
        }

        break;

        //主轴倍率使能
           case 0x71:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,12);

                   qDebug() << "主轴倍率使能";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("主轴倍率使能",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,12);

                   qDebug() << "主轴倍率使能松开";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("主轴倍率使能",0);

               }

               break;

               //主轴倍率禁止
           case 0x72:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,13);

                   qDebug() << "主轴倍率禁止按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("主轴倍率禁止",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,13);

                   qDebug() << "主轴倍率禁止松开";

                   SendButtonActionLogSignal("主轴倍率禁止",0);

                   SendAppToPMAC();

               }

               break;

           //进给倍率使能
           case 0x73:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,14);

                   qDebug() << "进给倍率使能按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率使能",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,14);

                   qDebug() << "进给倍率使能松开";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率使能",0);

               }

               break;

           //进给倍率禁止
           case 0x74:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,15);

                   qDebug() << "进给倍率禁止按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率禁止",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,15);

                   qDebug() << "进给倍率禁止按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率禁止",0);

               }

               break;



    case 0xA5:      //~X+
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X+",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X+",0);
        }

        break;


    case 0xA4:      //~X-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X-",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X-",0);
        }

        break;


    case 0xA2:      //~Y+
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y+",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y+",0);
        }

        break;


    case 0xA7:      //~Y-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y-",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y-",0);
        }

        break;


    case 0xA1:      //~Z+
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z+",0);

        }

        break;


    case 0xA6:      //~Z-
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z-",0);
        }

        break;


    case 0xA3:      //~4+
       //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4+",0);
        }

        break;


    case 0xA8:      //~4-
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4-",0);
        }

        break;


    case 0xAA:      //~5+
        //按下
        if(keyInfo_Val == 0x01)
        {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5+",0);
        }

        break;


    case 0xA9:      //~5-
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5-",0);
        }

        break;


        //超程解除+X+
    case 0xb5:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X+",0);
        }

        break;

        //超程解除+X-
    case 0xb4:

       // qDebug() << "KeyIno MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = " << MyGlobalValDef::m_KeyVal_App_PMAC.P_2903;
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X-",0);
        }

        //qDebug() << "KeyIno2 MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = " << MyGlobalValDef::m_KeyVal_App_PMAC.P_2903;


        break;


        //超程解除+Y+
    case 0xb2:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y+",0);
        }


        break;

        //超程解除+Y-
    case 0xb7:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y-",0);
        }


        break;


        //超程解除+Z+
    case 0xb1:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z+",0);
        }


        break;


        //超程解除+Z-
    case 0xb6:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z-",0);
        }


        break;

        //超程解除+4+
    case 0xb3:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4+",0);
        }


        break;


        //超程解除+4-
    case 0xb8:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4-",0);
        }


        break;


        //超程解除+5+
    case 0xbA:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5+",0);
        }


        break;


        //超程解除+5-
    case 0xb9:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5-",0);
        }


        break;



    default:

        break;
    }


#else

    //斜车
#ifdef Debug_INCLINE
    switch (key_ValBuf) {

    case 0x11:      //手动
                    //互斥：手轮，寸动，回零，自动，MDI
                    //          X1,X10,X100,X1000
        //按下
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);

            SendAppToPMAC();

            SendButtonActionLogSignal("手动",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "hand up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);

            SendAppToPMAC();

            SendButtonActionLogSignal("手动",0);

        }
        break;

    case 0x12:      //手轮
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //非自动，MDI模式
            if((!bufflag[3]) && (!bufflag[4]))
            {
                //将手轮置为1，手动，寸动，回零 X1,X10,X100,X1000
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

                m_bGCodeDownload = false;

                revAppToPMAC();

                SendButtonActionLogSignal("手轮",1);

            }
            else {
                if(!m_bGCodeDownloading)
                {
                    //将手轮置为1，自动，MDI,单段，M01选择置为0
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

                    revAppToPMAC();

                    SendButtonActionLogSignal("手轮",1);
                }
                else {
                    //报警

                    warn_Str = "当前正在执行G代码下载，无法改变运动模式;请停止并复位再尝试";
                    emit sendWarning(warn_Str);
                }
            }
#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

            SendAppToPMAC();

            SendButtonActionLogSignal("手轮",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "handWheel up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

            SendAppToPMAC();

            SendButtonActionLogSignal("手轮",0);

        }

        break;


    case 0x14:      //寸动
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //手轮
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,1);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //X1
            bufflag[5] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);
            //X10
            bufflag[6] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);
            //X100
            bufflag[7] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);
            //X1000
            bufflag[8] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

            //非自动，MDI模式
            if((!bufflag[3]) && (!bufflag[4]))
            {
                //将寸动置为1，手动，寸动，回零 X1,X10,X100,X1000
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

                //X1,X10,X100,X100是否有的置为了1
                if((!bufflag[5]) && (!bufflag[6]) && (!bufflag[7]) && (!bufflag[8]))
                {
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

                }
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

                m_bGCodeDownload = false;

                SendAppToPMAC();

                SendButtonActionLogSignal("寸动",1);

            }
            else {
                if(!m_bGCodeDownloading)
                {
                    //将手轮置为1，自动，MDI,单段，M01选择置为0
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);
                    //X1,X10,X100,X100是否有的置为了1
                    if((!bufflag[5]) && (!bufflag[6]) && (!bufflag[7]) && (!bufflag[8]))
                    {
                        MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

                    }

                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

                    SendAppToPMAC();

                    SendButtonActionLogSignal("寸动",1);
                }
                else {
                    //报警

                    warn_Str = "当前正在执行G代码下载，无法改变运动模式;请停止并复位再尝试";
                    emit sendWarning(warn_Str);


                }
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            SendAppToPMAC();

            SendButtonActionLogSignal("寸动",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "cun dong up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            SendAppToPMAC();

            SendButtonActionLogSignal("寸动",0);

        }

        break;


    case 0x13:      //回零
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //手轮
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,1);
            //寸动
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //非自动，MDI模式
            if((!bufflag[3]) && (!bufflag[4]))
            {
                //将回零置为1，手动，寸动，回零 X1,X10,X100,X1000
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

                m_bGCodeDownload = false;

                SendAppToPMAC();

                SendButtonActionLogSignal("回零",1);

            }
            else {
                if(!m_bGCodeDownloading)
                {
                    //将手轮置为1，自动，MDI,单段，M01选择置为0
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

                    SendAppToPMAC();

                    SendButtonActionLogSignal("回零",1);
                }
                else {
                    //报警

                    warn_Str = "当前正在执行G代码下载，无法改变运动模式;请停止并复位再尝试";
                    emit sendWarning(warn_Str);
                }
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

            SendAppToPMAC();

            SendButtonActionLogSignal("回零",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "home up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

            SendAppToPMAC();

            SendButtonActionLogSignal("回零",0);

        }

        break;


    case 0x15:      //X1
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //只有寸动模式可以点击
            if(bufflag[1])
            {
                //将手轮置为1，手动，寸动，回零 X1,X10,X100,X1000
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

                m_bGCodeDownload = false;

                SendAppToPMAC();

                SendButtonActionLogSignal("X1",1);

            }
            else {

                //报警
                warn_Str = "当前处于非寸动模式，不允许设置寸动距离，请先选择寸动模式，再设置";
                emit sendWarning(warn_Str);
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

            SendAppToPMAC();

            SendButtonActionLogSignal("X1",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "X1 up"<< "\n";


            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

            SendAppToPMAC();

            SendButtonActionLogSignal("X1",0);

        }

        break;

    case 0x16:      //X10
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0

            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //只有寸动模式可以点击
            if(bufflag[1])
            {
                //将手轮置为1，手动，寸动，回零 X1,X10,X100,X1000
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);

                m_bGCodeDownload = false;

                SendAppToPMAC();

                SendButtonActionLogSignal("X10",1);

            }
            else {

                //报警
                warn_Str = "当前处于非寸动模式，不允许设置寸动距离，请先选择寸动模式，再设置";
                emit sendWarning(warn_Str);
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("X10",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "X10 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("X10",0);

        }

        break;

    case 0x17:       //X100
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //只有寸动模式可以点击
            if(bufflag[1])
            {
                //将手轮置为1，手动，寸动，回零 X1,X10,X100,X1000
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);

                m_bGCodeDownload = false;

                SendAppToPMAC();

                SendButtonActionLogSignal("X100",1);

            }
            else {

                //报警
                warn_Str = "当前处于非寸动模式，不允许设置寸动距离，请先选择寸动模式，再设置";
                emit sendWarning(warn_Str);
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);

            SendAppToPMAC();

            SendButtonActionLogSignal("X100",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "X100 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);

            SendAppToPMAC();

            SendButtonActionLogSignal("X100",0);
        }

        break;

    case 0x18:      //X1000
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //只有寸动模式可以点击
            if(bufflag[1])
            {
                //将手轮置为1，手动，寸动，回零 X1,X10,X100,X1000
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

                m_bGCodeDownload = false;

                SendAppToPMAC();

                SendButtonActionLogSignal("X1000",1);

            }
            else {

                //报警
                warn_Str = "当前处于非寸动模式，不允许设置寸动距离，请先选择寸动模式，再设置";
                emit sendWarning(warn_Str);
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

            SendAppToPMAC();

            SendButtonActionLogSignal("X1000",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "X1000 up" << "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

            SendAppToPMAC();

            SendButtonActionLogSignal("X1000",0);

        }

        break;

    case 0x20:      //自动
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //非MDI模式
            if((!bufflag[4]))
            {

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

                SendAppToPMAC();

            }
            else {
                //
                if(!m_bGCodeDownloading)
                {
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

                    SendAppToPMAC();
                }
                else {
                    //报警

                    warn_Str = "当前正在执行G代码下载，无法改变运动模式;请停止并复位再尝试";
                    emit sendWarning(warn_Str);
                }
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("自动",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "Auto up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("自动",0);

        }

        break;


    case 0x21:      //MDI
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //非自动模式
            if((!bufflag[3]))
            {

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);



            }
            else {
                //
                if(!m_bGCodeDownloading)
                {
                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

                    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

                    SendAppToPMAC();
                }
                else {
                    //报警

                    warn_Str = "当前正在执行G代码下载，无法改变运动模式;请停止并复位再尝试";
                    emit sendWarning(warn_Str);
                }
            }
#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("MDI",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "MDI up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("MDI",0);

        }

        break;


    case 0x22:      //单段
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零])&&((
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //单段
            bufflag[5] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

            if((bufflag[4])||((bufflag[3])))
            {
                //
                if(!m_bGCodeDownloading)
                {
                    if(!bufflag[5])
                        MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);
                    else
                        MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

                    SendAppToPMAC();
                }
                else {
                    //报警

                    warn_Str = "当前正在执行G代码下载，无法改变运动模式;请停止并复位再尝试";
                    emit sendWarning(warn_Str);
                }
            }
#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("单段",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "dan duan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("单段",0);

        }

        break;


    case 0x19:      //M01选择
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            //手动
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,0);
            //寸动
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,2);
            //回零
            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,3);
            //自动
            bufflag[3] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,8);
            //MDI
            bufflag[4] = GET_BIT(MyGlobalValDef::m_KeyVal_PMAC_App.P_2092,9);

            //单段
            bufflag[5] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

            if((bufflag[4])||((bufflag[3])))
            {
                //
                if(!m_bGCodeDownloading)
                {
                    if(!bufflag[5])
                        MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);
                    else
                        MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

                    SendAppToPMAC();
                }
                else {
                    //报警

                    warn_Str = "当前正在执行G代码下载，无法改变运动模式;请停止并复位再尝试";
                    emit sendWarning(warn_Str);
                }
            }

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("M01选择",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "dan duan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("M01选择",0);

        }


        break;


    case 0x27:      //K3
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            qDebug() << "K3 press"<< "\n";

            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

            if(!bufflag[0])
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);
            else
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

            SendAppToPMAC();

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("K3",1);


        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "K3 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("K3",0);

        }

        break;

    case 0x25:      //程序模拟
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

            if(!bufflag[0])
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);
            else
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

            SendAppToPMAC();

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("程序模拟",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "cheng xu mo ni up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("程序模拟",0);

        }

        break;


    case 0x26:      //面板背光
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

            if(!bufflag[0])
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);
            else
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("面板背光",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "mian ban bei guang up"<< "\n" ;

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("面板背光",0);

        }

        break;


    case 0x32:      //排屑反转
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);
            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);
            }

            SendAppToPMAC();

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑反转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "pai xie fan zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑反转",0);
        }

        break;


    case 0x31:      //排屑正转
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);
            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);
            }

            SendAppToPMAC();

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑正转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "pai xie zheng zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("排屑正转",0);
        }

        break;


    case 0x30:      //刀塔反转
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);
            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);
            }

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔反转",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "dao ta fan zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔反转",0);
        }

        break;



    case 0x29:      //刀塔正转
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);
            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);
            }

            SendAppToPMAC();
#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔正转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "dao ta zheng zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);

            SendAppToPMAC();

            SendButtonActionLogSignal("刀塔正转",0);

        }

        break;


    case 0x33:      //尾座前进
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);
            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);
            }

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座前进",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "wei zuo qian jin up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座前进",0);

        }

        break;


    case 0x34:      //尾座后退
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);
            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);
            }

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座后退",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "wei zuo hou tui up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);

            SendAppToPMAC();

            SendButtonActionLogSignal("尾座后退",0);

        }

        break;


    case 0x35:      //卡盘松开
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);
            }

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

            SendAppToPMAC();

            SendButtonActionLogSignal("卡盘松开",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "ka pan song kai up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

            SendAppToPMAC();

            SendButtonActionLogSignal("卡盘松开",0);
        }

        break;

    case 0x39:      //开关门
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);
            }

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

            SendAppToPMAC();

            SendButtonActionLogSignal("开关门",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "kai guan men up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

            SendAppToPMAC();

            SendButtonActionLogSignal("开关门",0);

        }

        break;

    case 0x36:      //冷却开关
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);
            }

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

            SendAppToPMAC();

            SendButtonActionLogSignal("冷却开关",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "leng que kai guan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

            SendAppToPMAC();

            SendButtonActionLogSignal("冷却开关",0);

        }

        break;


    case 0x37:      //润滑开关
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);
            }

            SendAppToPMAC();

#endif

            //qDebug() << "run hua an xia"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

            SendAppToPMAC();

            SendButtonActionLogSignal("润滑开关",1);

            //qDebug() << "run hua an xia send"<< "\n";

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "run hua kai guan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

            SendAppToPMAC();

            SendButtonActionLogSignal("润滑开关",0);

           // qDebug() << "run hua song kai send"<< "\n";

        }

        break;


    case 0x38:      //工作灯
        //按下
        if(keyInfo_Val == 0x01)
        {

#if 0

            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);
            }

            SendAppToPMAC();

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

            SendAppToPMAC();

            SendButtonActionLogSignal("工作灯",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "gong zuo deng up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

            SendAppToPMAC();

            SendButtonActionLogSignal("工作灯",0);

        }

        break;



    case 0x28:      //K2
        //按下
        if(keyInfo_Val == 0x01)
        {

#if 0

            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

            }
            else {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);
            }

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

            SendAppToPMAC();

            SendButtonActionLogSignal("K2",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "K2 up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

            SendAppToPMAC();

            SendButtonActionLogSignal("K2",0);

        }

        break;



    case 0x68:      //主轴反转
        //按下
        if(keyInfo_Val == 0x01)
        {

#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

            if(!bufflag[2])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

                SendAppToPMAC();
            }
            else {

                warn_Str = "当前主轴正在反转，请先停止再操作";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴反转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {

            //qDebug() << "MainAxis fan zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴反转",0);

        }

        break;



    case 0x69:      //主轴停止
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴停止",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "MainAxis Stop up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴停止",0);
        }

        break;


    case 0x70:      //主轴正转
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

            bufflag[2] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

            if(!bufflag[0])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

                SendAppToPMAC();
            }
            else {

                warn_Str = "当前主轴正在正转，请先停止再操作";

                emit sendWarning(warn_Str);
            }

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴正转",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            //qDebug() << "MainAxis zheng zhuan up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

            SendAppToPMAC();

            SendButtonActionLogSignal("主轴正转",0);

        }

        break;


    case 0x58:      //Z+
        //按下
        if(keyInfo_Val == 0x01)
        {

#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z+",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z+",0);

        }

        break;


    case 0x51:      //Y+
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y+",0);

        }

        break;


    case 0x53:      //4+
        //按下
        if(keyInfo_Val == 0x01)
        {

#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("4+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();
            SendButtonActionLogSignal("4+",0);
        }

        break;


    case 0x60:      //X-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("X-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("X-",0);
        }

        break;


    case 0x52:      //X+
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("X+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("X+",0);
        }

        break;


    case 0x54:      //Z-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("Z-",0);
        }

        break;


    case 0x59:      //Y-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("Y-",0);
        }

        break;


    case 0x61:      //4-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("4-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("4-",0);
        }

        break;


    case 0x23:      //复位
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,7);
            MyGlobalValDef::m_KeyVal_App_PMAC.P2002 = 1;

            SendAppToPMAC();

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,7);

            SendAppToPMAC();

            SendButtonActionLogSignal("复位",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,7);


            SendAppToPMAC();

            SendButtonActionLogSignal("复位",0);
        }

        break;


    case 0x62:      //5-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("5-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("5-",0);
        }

        break;


    case 0x64:      //5+
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("5+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("5+",0);
        }

        break;


//    case 0x54:      //急停
//        //按下
//        if(keyInfo_Val == 0x01)
//        {
//            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,21);

//            SendAppToPMAC();
//        }
//        //释放
//        else if (keyInfo_Val == 0x02) {
//            //qDebug() << "Quick stop up"<< "\n";

//            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,21);

//            SendAppToPMAC();
//        }

//        break;


    case 0x55:      //钥匙锁
        //按下
        if(keyInfo_Val == 0x01)
        {
            qDebug() << "当前按键为钥匙锁，状态为按下";

            SendButtonActionLogSignal("钥匙锁",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            qDebug() << "当前按键为钥匙锁，状态为释放";

            SendButtonActionLogSignal("钥匙锁",0);
        }

        break;


    case 0x56:      //启动
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

                //启动时设置G代码下载
                m_bGCodeDownload = true;

                SendAppToPMAC();


            }
            else {

                warn_Str = "当前未处于自动或MDI模式，无法启用启动功能";

                emit sendWarning(warn_Str);
            }

#endif
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

                //在准备好与复位完成的状态下预处理下载G代码
                if(m_nPLC_State == 0 || m_nPLC_State == 3)
                {
                    if(!m_CurIsTDFlag)
                    {
                        GCodePreproces();
                    }
                    else {
                        RecvGcodeJumpSegmentsSignal(MainWindow::m_CurTDRow);
                    }
                }

                if(m_bDownloadParameterBeforeRunning)
                {
                    m_bDownloadParameterBeforeRunning = false;
                    if(m_bBtnStopPressConfirm)
                    {
                        m_bBtnStopPressConfirm = false;
                    }

                    QString temp = QString("P5121=%1 P5122=%2 P5123=%3 P5111=%4 P5102=%5 P5119=%6 P5118=%7 Q106=%8 Q108=%9")\
                            .arg(m_strCSSMode).arg(m_strFPRMode).arg(m_strSpindleTimeMode).arg(m_strSpindleMode).arg(m_strSpindleSet)\
                            .arg(m_strSpindleSpeedValue).arg(m_strSpindleModeKey).arg(m_strFarg).arg(m_strSarg);  //
                    TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,0);
                    m_bGCodeDownload = true;
                    m_bSystemSuspend = true;
                }

                /*if(G_codelist.length() < 1)
                {
                    RecvPromptInfo("G代码下载不能为空");
                }
                else */if(m_bPLC_Resetting)
                {
                    RecvPromptInfo("复位进行中，请稍后再启动");
                }
                else
                {
                    SendAppToPMAC();

                    SendButtonActionLogSignal("复位",1);
                }

        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "Start up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

            SendAppToPMAC();

            SendButtonActionLogSignal("复位",0);
        }

        break;



    case 0x57:      //停止
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

                //启动时设置G代码下载
                m_bGCodeDownload = false;

                SendAppToPMAC();
            }
            else {

                warn_Str = "当前未处于自动或MDI模式，无法启用停止功能";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("停止",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
           // qDebug() << "Stop up"<< "\n";

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

            SendAppToPMAC();

            SendButtonActionLogSignal("停止",0);
        }

        break;

        //主轴倍率使能
           case 0x71:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,12);

                   qDebug() << "主轴倍率使能";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("主轴倍率使能",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,12);

                   qDebug() << "主轴倍率使能松开";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("主轴倍率使能",0);

               }

               break;

               //主轴倍率禁止
           case 0x72:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,13);

                   qDebug() << "主轴倍率禁止按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("主轴倍率禁止",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,13);

                   qDebug() << "主轴倍率禁止松开";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("主轴倍率禁止",0);

               }

               break;

           //进给倍率使能
           case 0x73:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,14);

                   qDebug() << "进给倍率使能按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率使能",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,14);

                   qDebug() << "进给倍率使能松开";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率使能",0);

               }

               break;

           //进给倍率禁止
           case 0x74:

               //按下
               if(keyInfo_Val == 0x01)
               {
                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,15);

                   qDebug() << "进给倍率禁止按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率禁止",1);

               }
               //释放
               else if (keyInfo_Val == 0x02) {
                   //qDebug() << "hand up"<< "\n";

                   MyGlobalValDef::m_KeyVal_App_PMAC.P_2094 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094,15);

                   qDebug() << "进给倍率禁止按下";

                   SendAppToPMAC();

                   SendButtonActionLogSignal("进给倍率禁止",0);

               }

               break;



    case 0xA2:      //~X+
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }
#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X+",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X+",0);
        }

        break;


    case 0xA7:      //~X-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }
#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X-",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~X-",0);
        }

        break;


    case 0xA1:      //~Y+
        //按下
        if(keyInfo_Val == 0x01)
        {

#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y+",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y+",0);
        }

        break;


    case 0xA6:      //~Y-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y-",1);

        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Y-",0);
        }

        break;


    case 0xA5:      //~Z+
        //按下
        if(keyInfo_Val == 0x01)
        {

#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z+",0);

        }

        break;


    case 0xA4:      //~Z-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~Z-",0);
        }

        break;


    case 0xA3:      //~4+
       //按下
        if(keyInfo_Val == 0x01)
        {

#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4+",0);
        }

        break;


    case 0xA8:      //~4-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~4-",0);
        }

        break;


    case 0xAA:      //~5+
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }
#endif

            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5+",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5+",0);
        }

        break;


    case 0xA9:      //~5-
        //按下
        if(keyInfo_Val == 0x01)
        {
#if 0
            bufflag[0] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);
            bufflag[1] = GET_BIT(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

            if(bufflag[0] || bufflag[1])
            {
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);
                MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

                SendAppToPMAC();
            }
            else
            {
                warn_Str = "当前未处于手动或寸动模式，无法执行运动";

                emit sendWarning(warn_Str);
            }

#endif
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5-",1);
        }
        //释放
        else if (keyInfo_Val == 0x02) {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

            SendAppToPMAC();

            SendButtonActionLogSignal("~5-",0);
        }

        break;


        //超程解除+X+
    case 0xb2:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X+",0);
        }

        break;

        //超程解除+X-
    case 0xb7:

       // qDebug() << "KeyIno MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = " << MyGlobalValDef::m_KeyVal_App_PMAC.P_2903;
        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+X-",0);
        }

        //qDebug() << "KeyIno2 MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = " << MyGlobalValDef::m_KeyVal_App_PMAC.P_2903;


        break;


        //超程解除+Y+
    case 0xb1:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y+",0);
        }


        break;

        //超程解除+Y-
    case 0xb6:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Y-",0);
        }


        break;


        //超程解除+Z+
    case 0xb5:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z+",0);
        }


        break;


        //超程解除+Z-
    case 0xb4:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+Z-",0);
        }


        break;

        //超程解除+4+
    case 0xb3:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4+",0);
        }


        break;


        //超程解除+4-
    case 0xb8:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+4-",0);
        }


        break;


        //超程解除+5+
    case 0xbA:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5+",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5+",0);
        }


        break;


        //超程解除+5-
    case 0xb9:

        if(keyInfo_Val == 0x01)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5-",1);
        }
        else if(keyInfo_Val == 0x02)
        {
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
            MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

            SendAppToPMAC();

            SendButtonActionLogSignal("超程解除+5-",0);
        }


        break;



    default:

        break;
    }

    //平车
#else

    switch (key_ValBuf) {

       case 0x11:      //手动
                       //互斥：手轮，寸动，回零，自动，MDI
                       //          X1,X10,X100,X1000
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);

               oprate_Str = "控制面板按下手动模式";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("手动",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "hand up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,0);

               SendAppToPMAC();

               SendButtonActionLogSignal("手动",0);

           }
           break;

       case 0x12:      //手轮
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

               oprate_Str = "控制面板按下手轮模式";

               WriteOperatLogInfo(oprate_Str);


               SendAppToPMAC();

               SendButtonActionLogSignal("手轮",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "handWheel up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,1);

               SendAppToPMAC();

               SendButtonActionLogSignal("手轮",0);

           }

           break;


       case 0x13:      //寸动
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

               oprate_Str = "控制面板按下寸动模式";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("寸动",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "cun dong up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,2);

               SendAppToPMAC();

               SendButtonActionLogSignal("寸动",0);

           }

           break;


       case 0x14:      //回零
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

               oprate_Str = "控制面板按下回零模式";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("回零",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "home up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,3);

               SendAppToPMAC();

               SendButtonActionLogSignal("回零",0);

           }

           break;


       case 0x15:      //X1
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

               oprate_Str = "控制面板按下寸动 X1倍率";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("X1",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {

               //qDebug() << "X1 up"<< "\n";


               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,4);

               SendAppToPMAC();

               SendButtonActionLogSignal("X1",0);

           }

           break;

       case 0x16:      //X10
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);

               oprate_Str = "控制面板按下寸动 X10倍率";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("X10",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {

               //qDebug() << "X10 up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,5);

               SendAppToPMAC();

               SendButtonActionLogSignal("X10",0);

           }

           break;

       case 0x17:       //X100
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);

               oprate_Str = "控制面板按下寸动 X100倍率";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("X100",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "X100 up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,6);

               SendAppToPMAC();

               SendButtonActionLogSignal("X100",0);
           }

           break;

       case 0x18:      //X1000
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

               oprate_Str = "控制面板按下寸动 X1000倍率";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("X1000",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {

               //qDebug() << "X1000 up" << "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,7);

               SendAppToPMAC();

               SendButtonActionLogSignal("X1000",0);

           }

           break;

       case 0x19:      //自动
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

               oprate_Str = "控制面板按下自动模式";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("自动",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "Auto up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,8);

               SendAppToPMAC();

               SendButtonActionLogSignal("自动",0);

           }

           break;


       case 0x20:      //MDI
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

               oprate_Str = "控制面板按下MDI模式";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("MDI",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "MDI up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,9);

               SendAppToPMAC();

               SendButtonActionLogSignal("MDI",0);

           }

           break;


       case 0x21:      //单段
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

               oprate_Str = "控制面板按下单段";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("单段",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "dan duan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,10);

               SendAppToPMAC();

               SendButtonActionLogSignal("单段",0);

           }

           break;


       case 0x22:      //M01选择
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

               oprate_Str = "控制面板按下寸动 M01选择";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("M01选择",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "dan duan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,11);

               SendAppToPMAC();

               SendButtonActionLogSignal("M01选择",0);

           }


           break;


       case 0x23:      //K3
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

               oprate_Str = "控制面板按下K3按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("K3",1);


           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "K3 up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("K3",0);

           }

           break;


       case 0x25:      //程序模拟
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

               oprate_Str = "控制面板按下程序模拟";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("K3",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "cheng xu mo ni up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,14);

               SendAppToPMAC();

               SendButtonActionLogSignal("K3",0);

           }

           break;


       case 0x26:      //面板背光
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

               oprate_Str = "控制面板按下面板背光";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("面板背光",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "mian ban bei guang up"<< "\n" ;

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,15);

               SendAppToPMAC();

               SendButtonActionLogSignal("面板背光",0);

           }

           break;


       case 0x27:      //排屑反转
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);

               oprate_Str = "控制面板按下排屑反转";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("排屑反转",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "pai xie fan zhuan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,16);

               SendAppToPMAC();

               SendButtonActionLogSignal("排屑反转",0);
           }

           break;


       case 0x28:      //排屑正转
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);

               oprate_Str = "控制面板按下排屑正转";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("排屑正转",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "pai xie zheng zhuan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,17);

               SendAppToPMAC();

               SendButtonActionLogSignal("排屑正转",0);
           }

           break;


       case 0x29:      //刀塔反转
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);

               oprate_Str = "控制面板按下刀塔反转";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("刀塔反转",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "dao ta fan zhuan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,18);

               SendAppToPMAC();

               SendButtonActionLogSignal("刀塔反转",0);
           }

           break;



       case 0x30:      //刀塔正转
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);

               oprate_Str = "控制面板按下刀塔正转";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("刀塔正转",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "dao ta zheng zhuan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,19);

               SendAppToPMAC();

               SendButtonActionLogSignal("刀塔正转",0);

           }

           break;


       case 0x31:      //尾座前进
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);

               oprate_Str = "控制面板按下尾座前进";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("尾座前进",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "wei zuo qian jin up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,20);

               SendAppToPMAC();

               SendButtonActionLogSignal("尾座前进",0);

           }

           break;


       case 0x32:      //尾座后退
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);

               oprate_Str = "控制面板按下尾座后退";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("尾座后退",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "wei zuo hou tui up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,21);

               SendAppToPMAC();

               SendButtonActionLogSignal("尾座后退",0);

           }

           break;


       case 0x33:      //卡盘松开
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

               oprate_Str = "控制面板按下卡盘松开按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("卡盘松开",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "ka pan song kai up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,22);

              SendAppToPMAC();

              SendButtonActionLogSignal("卡盘松开",0);
           }

           break;

       case 0x34:      //开关门
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

               SendAppToPMAC();

               SendButtonActionLogSignal("开关门",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "kai guan men up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,23);

              SendAppToPMAC();

              SendButtonActionLogSignal("开关门",0);

           }

           break;

       case 0x35:      //冷却开关
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

               oprate_Str = "控制面板按下冷却开关按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("冷却开关",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "leng que kai guan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,0);

               SendAppToPMAC();

               SendButtonActionLogSignal("冷却开关",0);

           }

           break;


       case 0x36:      //润滑开关
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

               oprate_Str = "控制面板按下润滑开关按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("润滑开关",1);

               //qDebug() << "run hua an xia send"<< "\n";

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "run hua kai guan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,1);

               SendAppToPMAC();

               SendButtonActionLogSignal("润滑开关",0);

              // qDebug() << "run hua song kai send"<< "\n";

           }

           break;


       case 0x37:      //工作灯
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

               oprate_Str = "控制面板按下工作灯按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("工作灯",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "gong zuo deng up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,2);

               SendAppToPMAC();

               SendButtonActionLogSignal("工作灯",0);

           }

           break;



       case 0x38:      //K2
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

               oprate_Str = "控制面板按下K2按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("K2",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "K2 up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,3);

               SendAppToPMAC();

               SendButtonActionLogSignal("K2",0);

           }

           break;



       case 0x39:      //主轴反转
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

               oprate_Str = "控制面板按下主轴反转按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("主轴反转",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {

               //qDebug() << "MainAxis fan zhuan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,4);

              SendAppToPMAC();

              SendButtonActionLogSignal("主轴反转",0);

           }

           break;



       case 0x40:      //主轴停止
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

               oprate_Str = "控制面板按下主轴停止按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("主轴停止",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "MainAxis Stop up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,5);

               SendAppToPMAC();

               SendButtonActionLogSignal("主轴停止",0);
           }

           break;


       case 0x41:      //主轴正转
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

               oprate_Str = "控制面板按下主轴正转按键";

               WriteOperatLogInfo(oprate_Str);

               SendAppToPMAC();

               SendButtonActionLogSignal("主轴正转",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "MainAxis zheng zhuan up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,6);

               SendAppToPMAC();

               SendButtonActionLogSignal("主轴正转",0);

           }

           break;


       case 0x42:      //Z+
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

               SendAppToPMAC();

               SendButtonActionLogSignal("Z+",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

              SendAppToPMAC();

              SendButtonActionLogSignal("Z+",0);

           }

           break;


       case 0x43:      //Y+
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

               SendAppToPMAC();

               SendButtonActionLogSignal("Y+",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

               SendAppToPMAC();

               SendButtonActionLogSignal("Y+",0);

           }

           break;


       case 0x44:      //4+
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

               SendAppToPMAC();

               SendButtonActionLogSignal("4+",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

               SendAppToPMAC();

               SendButtonActionLogSignal("4+",0);
           }

           break;


       case 0x45:      //X-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

               SendAppToPMAC();

               SendButtonActionLogSignal("X-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

               SendAppToPMAC();

               SendButtonActionLogSignal("X-",0);
           }

           break;


       case 0x46:      //~
           //按下

           break;


       case 0x47:      //X+
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

               SendAppToPMAC();

               SendButtonActionLogSignal("X+",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

               SendAppToPMAC();

               SendButtonActionLogSignal("X+",0);
           }

           break;


       case 0x48:      //Z-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

               SendAppToPMAC();

               SendButtonActionLogSignal("Z-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

               SendAppToPMAC();

               SendButtonActionLogSignal("Z-",0);
           }

           break;


       case 0x49:      //Y-
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

               SendAppToPMAC();

               SendButtonActionLogSignal("Y-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

               SendAppToPMAC();

               SendButtonActionLogSignal("Y-",0);
           }

           break;


       case 0x50:      //4-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

               SendAppToPMAC();

               SendButtonActionLogSignal("4-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

               SendAppToPMAC();

               SendButtonActionLogSignal("4-",0);
           }

           break;


       case 0x51:      //复位
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,7);

               SendAppToPMAC();

               SendButtonActionLogSignal("复位",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,7);


              SendAppToPMAC();

              SendButtonActionLogSignal("复位",0);
           }

           break;


       case 0x52:      //5-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

               SendAppToPMAC();

               SendButtonActionLogSignal("5-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

               SendAppToPMAC();

               SendButtonActionLogSignal("5-",0);
           }

           break;


       case 0x53:      //5+
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

               SendAppToPMAC();

               SendButtonActionLogSignal("5+",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

               SendAppToPMAC();

               SendButtonActionLogSignal("5+",0);
           }

           break;


       case 0x54:      //急停
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,21);

               SendAppToPMAC();

               SendButtonActionLogSignal("急停",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               //qDebug() << "Quick stop up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,21);

              SendAppToPMAC();

              SendButtonActionLogSignal("急停",0);
           }

           break;


       case 0x55:      //钥匙锁
           //按下
           if(keyInfo_Val == 0x01)
           {
               qDebug() << "当前按键为钥匙锁，状态为按下";

               SendButtonActionLogSignal("钥匙锁",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               qDebug() << "当前按键为钥匙锁，状态为释放";

               SendButtonActionLogSignal("钥匙锁",0);
           }

           break;


       case 0x56:      //启动

            if(m_bMachineStopping)
            {
                return;
            }
           //按下
           if(keyInfo_Val == 0x01)
           {


               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

               /*if(G_codelist.length() < 1)
               {
                   RecvPromptInfo("G代码下载不能为空");
               }
               else */if(m_bPLC_Resetting)
               {
                   RecvPromptInfo("复位进行中，请稍后再启动");
               }
               else
               {
                   //在准备好与复位完成的状态下预处理下载G代码
                   if(m_nPLC_State == 0 || m_nPLC_State == 3)
                   {
                       if(!m_CurIsTDFlag)
                       {
                           GCodePreproces();
                       }
                       else {
                           RecvGcodeJumpSegmentsSignal(MainWindow::m_CurTDRow);
                       }
                   }

                   if(m_bDownloadParameterBeforeRunning && m_nPLC_State == 5)
                   {
                       m_bDownloadParameterBeforeRunning = false;

                       QString temp = QString("CLOSE P5121=%1 P5122=%2 P5123=%3 P5111=%4 P5102=%5 P5119=%6 P5118=%7 Q106=%8 Q108=%9")\
                               .arg(m_strCSSMode).arg(m_strFPRMode).arg(m_strSpindleTimeMode).arg(m_strSpindleMode).arg(m_strSpindleSet)\
                               .arg(m_strSpindleSpeedValue).arg(m_strSpindleModeKey).arg(m_strFarg).arg(m_strSarg);  //
                       TCP_Send_CMD_Online(temp.toLatin1(),"MainWindow",0,0);
//                       m_bGCodeDownload = true;
                       m_bSystemSuspend = true;
                   }

                   if(m_bBtnStopPressConfirm)
                   {
                       m_bBtnStopPressConfirm = false;
                       qDebug() << "chu fa an xia fuwei ";
                   }
                   SendAppToPMAC();
                   SendButtonActionLogSignal("启动",1);
               }

           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "Start up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,19);

               SendAppToPMAC();

               SendButtonActionLogSignal("启动",0);
           }

           break;



       case 0x57:      //停止
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

              SendAppToPMAC();

              SendButtonActionLogSignal("停止",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
              // qDebug() << "Stop up"<< "\n";

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,20);

               SendAppToPMAC();

               SendButtonActionLogSignal("停止",0);
           }

           break;



       case 0x60:      //~X+
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~X+",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~X+",0);
           }

           break;


       case 0x61:      //~X-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~X-",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~X-",0);
           }

           break;


       case 0x62:      //~Y+
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Y+",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Y+",0);
           }

           break;


       case 0x63:      //~Y-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Y-",1);

           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Y-",0);
           }

           break;


       case 0x64:      //~Z+
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Z+",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Z+",0);

           }

           break;


       case 0x65:      //~Z-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Z-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~Z-",0);
           }

           break;


       case 0x66:      //~4+
          //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~4+",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~4+",0);
           }

           break;


       case 0x67:      //~4-
           //按下
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~4-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~4-",0);
           }

           break;


       case 0x68:      //~5+
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

              SendAppToPMAC();

              SendButtonActionLogSignal("~5+",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~5+",0);
           }

           break;


       case 0x69:      //~5-
           //按下
           if(keyInfo_Val == 0x01)
           {

               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~5-",1);
           }
           //释放
           else if (keyInfo_Val == 0x02) {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,12);

               SendAppToPMAC();

               SendButtonActionLogSignal("~5-",0);
           }

           break;


           //超程解除+X+
       case 0x70:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+X+",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,13);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+X+",0);
           }

           break;

           //超程解除+X-
       case 0x71:

          // qDebug() << "KeyIno MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = " << MyGlobalValDef::m_KeyVal_App_PMAC.P_2903;
           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+X-",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,11);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+X-",0);
           }

           //qDebug() << "KeyIno2 MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = " << MyGlobalValDef::m_KeyVal_App_PMAC.P_2903;


           break;


           //超程解除+Y+
       case 0x72:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Y+",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,9);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Y+",0);
           }


           break;

           //超程解除+Y-
       case 0x73:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Y-",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,15);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Y-",0);
           }


           break;


           //超程解除+Z+
       case 0x74:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Z+",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,8);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Z+",0);
           }


           break;


           //超程解除+Z-
       case 0x75:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Z-",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,14);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+Z-",0);
           }


           break;

           //超程解除+4+
       case 0x76:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+4+",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,10);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+4+",0);
           }


           break;


           //超程解除+4-
       case 0x77:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+4-",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,16);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+4-",0);
           }


           break;


           //超程解除+5+
       case 0x78:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

              SendAppToPMAC();

              SendButtonActionLogSignal("超程解除+5+",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,18);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+5+",0);
           }


           break;


           //超程解除+5-
       case 0x79:

           if(keyInfo_Val == 0x01)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Setbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+5-",1);
           }
           else if(keyInfo_Val == 0x02)
           {
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092,13);
               MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = Clrbit(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903,17);

               SendAppToPMAC();

               SendButtonActionLogSignal("超程解除+5-",0);
           }


           break;



       default:

           break;
       }


#endif

#endif

}

void MainWindow::SendAppToPMAC()
{
    if(MainWindow::PMAC_IsConnect)
    {
//        if(MainWindow::m_bSerial_SendFlag&&(!MainWindow::m_bPMAC_InCommunication))
        {
            //qDebug() << "this is send P2092 P2093";
//            MainWindow::m_bPMAC_InCommunication = true;
            QString str2092 = QString("%1").arg(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092);
            QString str2093 = QString("%1").arg(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903);
            QString str2094 = QString("%1").arg(MyGlobalValDef::m_KeyVal_App_PMAC.P_2094);
            QString sendData = QString("CLOSE P2092 = %1 P2093 = %2 P2094 = %3 ").arg(str2092).arg(str2093).arg(str2094);
            qDebug()<<sendData;
            TCP_Send_CMD_Online(sendData.toLatin1(),"MainWindow");
            MainWindow::m_bSerial_SendFlag = false;
        }
    }


}

//主轴倍率（第二块面板）
int MainWindow::ModeSwitchAnaliy(uint16_t key_Val)
{
    int MainAxisRatio = 50;

#ifdef Debug_TEST
        switch (key_Val) {

        case 0x1B:        //50%

            qDebug() << "MainAxis_Ratio = 50%\n";

            MainAxisRatio = 50;

            break;

        case 0x00:         //60%

            qDebug() << "MainAxis_Ratio = 60%\n";

            MainAxisRatio = 60;

            break;

        case 0x11:         //70%

            qDebug() << "MainAxis_Ratio = 70%\n";

            MainAxisRatio = 70;

            break;

        case 0x12:         //80%

            qDebug() << "MainAxis_Ratio = 80%\n";

            MainAxisRatio = 80;

            break;

        case 0x03:         //90%

            qDebug() << "MainAxis_Ratio = 90%\n";

            MainAxisRatio = 90;

            break;

        case 0x14:         //100%

            qDebug() << "MainAxis_Ratio = 100%\n";

            MainAxisRatio = 100;

            break;

        case 0x05:         //110%

            qDebug() << "MainAxis_Ratio = 110%\n";

            MainAxisRatio = 110;

            break;

        case 0x06:         //120%

            qDebug() << "MainAxis_Ratio = 120%\n";

            MainAxisRatio = 120;

            break;

        }

#else
#ifdef Debug_INCLINE

        switch (key_Val) {

        case 0x1B:        //50%

            qDebug() << "MainAxis_Ratio = 50%\n";

            MainAxisRatio = 50;

            break;

        case 0x00:         //60%

            qDebug() << "MainAxis_Ratio = 60%\n";

            MainAxisRatio = 60;

            break;

        case 0x11:         //70%

            qDebug() << "MainAxis_Ratio = 70%\n";

            MainAxisRatio = 70;

            break;

        case 0x12:         //80%

            qDebug() << "MainAxis_Ratio = 80%\n";

            MainAxisRatio = 80;

            break;

        case 0x03:         //90%

            qDebug() << "MainAxis_Ratio = 90%\n";

            MainAxisRatio = 90;

            break;

        case 0x14:         //100%

            qDebug() << "MainAxis_Ratio = 100%\n";

            MainAxisRatio = 100;

            break;

        case 0x05:         //110%

            qDebug() << "MainAxis_Ratio = 110%\n";

            MainAxisRatio = 110;

            break;

        case 0x06:         //120%

            qDebug() << "MainAxis_Ratio = 120%\n";

            MainAxisRatio = 120;

            break;

        }
#else

    switch (key_Val) {

        case 1:        //50%

            qDebug() << "MainAxis_Ratio = 50%\n";

            MainAxisRatio = 50;

            break;

        case 2:         //60%

            qDebug() << "MainAxis_Ratio = 60%\n";

            MainAxisRatio = 60;

            break;

        case 3:         //70%

            qDebug() << "MainAxis_Ratio = 70%\n";

            MainAxisRatio = 70;

            break;

        case 4:         //80%

            qDebug() << "MainAxis_Ratio = 80%\n";

            MainAxisRatio = 80;

            break;

        case 5:         //90%

            qDebug() << "MainAxis_Ratio = 90%\n";

            MainAxisRatio = 90;

            break;

        case 6:         //100%

            qDebug() << "MainAxis_Ratio = 100%\n";

            MainAxisRatio = 100;

            break;

        case 7:         //110%

            qDebug() << "MainAxis_Ratio = 110%\n";

            MainAxisRatio = 110;

            break;

        case 8:         //120%

            qDebug() << "MainAxis_Ratio = 120%\n";

            MainAxisRatio = 120;

            break;

        default:

            MainAxisRatio = 0;

            break;
        }


#endif

#endif


        return MainAxisRatio;
}

//进给倍率（第二块面板）
int MainWindow::FeedRateSwitchAnaliy(uint16_t key_Val)
{

    int AxisRatio = 0;

#ifdef Debug_INCLINE

        switch (key_Val) {

        case 0x14:         //0%

            qDebug() << "Feed_Ratio = 0%\n";

            AxisRatio = 0;

            break;

        case 0x15:         //1%

            qDebug() << "Feed_Ratio = 1%\n";

            AxisRatio = 1;

            break;

        case 0x16:         //2%

            qDebug() << "Feed_Ratio = 2%\n";

            AxisRatio = 2;

            break;

        case 0x17:         //4%

            qDebug() << "Feed_Ratio = 4%\n";

            AxisRatio = 4;

            break;

        case 0x00:         //6%

            qDebug() << "Feed_Ratio = 6%\n";

            AxisRatio = 6;

            break;

        case 0x01:         //8%

            qDebug() << "Feed_Ratio = 8%\n";

            AxisRatio = 8;

            break;

        case 0x02:         //10%

            qDebug() << "Feed_Ratio = 10%\n";

            AxisRatio = 10;

            break;

        case 0x03:         //20%

            qDebug() << "Feed_Ratio = 20%\n";

            AxisRatio = 20;

            break;

        case 0x04:         //30%

            qDebug() << "Feed_Ratio = 30%\n";

            AxisRatio = 30;

            break;

        case 0x05:         //40%

            qDebug() << "Feed_Ratio = 40%\n";

            AxisRatio = 40;

            break;


        case 0x06:         //50%

            qDebug() << "Feed_Ratio = 50%\n";

            AxisRatio = 50;

            break;


        case 0x07:         //60%

            qDebug() << "Feed_Ratio = 60%\n";

            AxisRatio = 60;

            break;


        case 0x08:         //70%

            qDebug() << "Feed_Ratio = 70%\n";

            AxisRatio = 70;

            break;


        case 0x09:         //80%

            qDebug() << "Feed_Ratio = 80%\n";

            AxisRatio = 80;

            break;

        case 0x0A:         //90%

            qDebug() << "Feed_Ratio = 90%\n";

            AxisRatio = 90;

            break;

        case 0x0B:         //100%

            qDebug() << "Feed_Ratio = 100%\n";

            AxisRatio = 100;

            break;

        case 0x0C:         //110%

            qDebug() << "Feed_Ratio = 110%\n";

            AxisRatio = 110;

            break;


        case 0X0D:         //120%

            qDebug() << "Feed_Ratio = 120%\n";

            AxisRatio = 120;

            break;
        }
#else

    switch (key_Val) {

        case 1:         //0%

            qDebug() << "Feed_Ratio = 0%\n";

            AxisRatio = 0;

            break;

        case 2:         //5%

            qDebug() << "Feed_Ratio = 5%\n";

            AxisRatio = 5;

            break;

        case 3:         //10%

            qDebug() << "Feed_Ratio = 10%\n";

            AxisRatio = 10;

            break;

        case 4:         //20%

            qDebug() << "Feed_Ratio = 20%\n";

            AxisRatio = 20;

            break;


        case 5:         //40%

            qDebug() << "Feed_Ratio = 40%\n";

            AxisRatio = 40;

            break;


        case 6:         //60%

            qDebug() << "Feed_Ratio = 60%\n";

            AxisRatio = 60;

            break;


        case 7:         //80%

            qDebug() << "Feed_Ratio = 80%\n";

            AxisRatio = 80;

            break;


        case 8:         //100%

            qDebug() << "Feed_Ratio = 100%\n";

            AxisRatio = 100;

            break;


        case 9:         //120%

            qDebug() << "Feed_Ratio = 120%\n";

            AxisRatio = 120;

            break;

        default:

            AxisRatio = 0;

            break;
        }


#endif
        return AxisRatio;

}

//接收App->PMAC下发指令
void MainWindow::revAppToPMAC()
{
    qDebug() << "this is App_PMAC rev";

    MainWindow::m_bSerial_SendFlag = true;

//    if(MainWindow::PMAC_IsConnect)
//    {
//        if(MainWindow::m_bPMAC_InCommunication)
//        {qDebug() << "this is App_PMAC rev111";}
//        else
//            {qDebug() << "this is App_PMAC rev222";}
//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
//        QString str2092 = QString("%1").arg(MyGlobalValDef::m_KeyVal_App_PMAC.P_2092);
//        QString str2093 = QString("%1").arg(MyGlobalValDef::m_KeyVal_App_PMAC.P_2903);
//        QString sendData = QString("CLOSE P2092 = %1 P2093 = %2 ").arg(str2092).arg(str2093);
//        qDebug()<<sendData;
//        TCP_Send_CMD_Online(sendData.toLatin1());
//        debugKeyInfo = true;
//    }
}



void MainWindow::revAppToPMACByRatio()
{
    qDebug() << "this is App_PMAC_Ratio rev";
    if(MainWindow::PMAC_IsConnect)
    {
//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
        m_nFeedRate = MyGlobalValDef::m_KeyVal_App_PMAC.FeedRatio;
        m_nSpindleRate = MyGlobalValDef::m_KeyVal_App_PMAC.MainAxesRatio;
        QString sendData = QString("CLOSE P2000 = %1 P2001 = %2 ").arg(m_nFeedRate).arg(m_nSpindleRate);
        qDebug()<<sendData;
        TCP_Send_CMD_Online(sendData.toLatin1(),"MainWindow");
//        debugKeyInfo = true;
    }
}

//互斥报警
void MainWindow::revWarning(QString warn_str)
{

}

void MainWindow::InitGlobal()
{
    MyGlobalValDef::m_KeyVal_App_PMAC.P_2092 = 0;
    MyGlobalValDef::m_KeyVal_App_PMAC.P_2903 = 0;

}

/*
 * 结束
*/


QWidget* MainWindow::GetCurrentWidgetNumber()
{
    if(m_nMainWidghtNow == MainWidghts)
    {
        return MainWidght[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == ProgramWidghts)
    {
        return ProgramWidght[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == OffestWidghts)
    {
        return OffestWidght[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == SystemWidghts)
    {
        return SystemWidght[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == GraphicsWidghts)
    {
        return GraphicsWidght[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == MessageWidghts)
    {
        return MessageWidght[m_nWidghtIndexNow];
    }
    else if(m_nMainWidghtNow == HelpWidghts)
    {
        return HelpWidght[m_nWidghtIndexNow];
    }
}

void MainWindow::Triggerkeyboardevent(QWidget* tempWidget,uint32_t *key_1,uint32_t *key_2)      //触发键盘事件   nMode 1 单键触发 2 组合键触发  shift alt ctrl
{
    if(key_2 == nullptr)
    {
        QWidget *temp = QApplication::focusWidget();
        if((*key_1 > (int)'A' && *key_1 < (int)'Z') || (*key_1 > (int)'0' && *key_1 < (int)'9')
            || *key_1 == (int)'.' || *key_1 == (int)'*' || *key_1 == (int)'/' || *key_1 == (int)'+'
            || *key_1 == (int)'-' || *key_1 == (int)'[' || *key_1 == (int)']' || *key_1 == (int)';'
            || *key_1 == (int)',')
        {
            QString tempkey = QString(*key_1);
            QKeyEvent KeyPress(QEvent::KeyPress, *key_1, Qt::NoModifier,tempkey);
            QCoreApplication::sendEvent(temp, &KeyPress);
        }
        else
        {
            QKeyEvent KeyPress(QEvent::KeyPress, *key_1, Qt::NoModifier);
            QCoreApplication::sendEvent(temp, &KeyPress);
        }
    }
    else
    {
//        按键模式
//        NoModifier           = 0x00000000,
//        ShiftModifier        = 0x02000000,
//        ControlModifier      = 0x04000000,
//        AltModifier          = 0x08000000,
//        MetaModifier         = 0x10000000,
//        KeypadModifier       = 0x20000000,
//        GroupSwitchModifier  = 0x40000000,
//        // Do not extend the mask to include 0x01000000
//        KeyboardModifierMask = 0xfe000000
        if(*key_2 == Qt::Key_Shift)
        {
            QWidget *temp = QApplication::focusWidget();
            QKeyEvent KeyPress(QEvent::KeyPress, *key_1, Qt::ShiftModifier);
            QCoreApplication::sendEvent(temp, &KeyPress);
        }
        else if(*key_2 == Qt::Key_Control)
        {
            QWidget *temp = QApplication::focusWidget();
            QKeyEvent KeyPress(QEvent::KeyPress, *key_1, Qt::ControlModifier);
            QCoreApplication::sendEvent(temp, &KeyPress);
        }
        else if(*key_2 == Qt::Key_Alt)
        {
            QWidget *temp = QApplication::focusWidget();
            QKeyEvent KeyPress(QEvent::KeyPress, *key_1, Qt::AltModifier);
            QCoreApplication::sendEvent(temp, &KeyPress);
        }
        else
        {}
    }
}

uint32_t MainWindow::KeyValueTranslations(uint16_t nKeyValue)   //键值转换
{
    if(nKeyValue > 0x29 && nKeyValue < 0x5B)
    {
        return nKeyValue;
    }

    switch (nKeyValue)
    {
        case 0xA0:return Qt::Key_Tab;                           //QT::Key_Tab          Tab
        case 0xA1:return Qt::Key_Semicolon;                     //QT::Key_Semicolon    ;
        case 0xA2:return Qt::Key_Backspace;                     //QT::Key_Backspace    回退
        case 0xA3:return Qt::Key_Shift;                         //QT::Key_Shift        Shift
        case 0xA4:return Qt::Key_Control;                       //QT::Key_Control      Ctrl
        case 0xA5:return Qt::Key_Alt;                           //QT::Key_Alt          Alt
        case 0xA6:return Qt::Key_Backslash;                     //QT::Key_Backslash    "\"
        case 0xA7:return Qt::Key_BraceLeft;                     //QT::Key_BracketLeft  [
        case 0xA8:return Qt::Key_BraceRight;                    //QT::Key_BracketRight ]
        case 0xA9:return Qt::Key_Comma;                         //QT::Key_Comma        ,
        case 0xAA:return Qt::Key_Minus;                         //QT::Key_Minus        -
        case 0xAB:return Qt::Key_Space;                         //QT::Key_Space        空格
        case 0xAC:return Qt::Key_Shift;                         //QT::Key_Shift        Shift
        case 0xAD:return 0xFF;                                  //QT::                 ALARM     ?
        case 0xAE:return Qt::Key_Return;                        //QT::Key_Return       INPUT
        case 0xAF:return 0xFF;                                  //QT::                 CHANEL    ?
        case 0xB0:return 0xFF;                                  //QT::                 HELP      ?
        case 0xB1:return 0x2f;                                  //QT::Key_Slash        /
        case 0xB2:return Qt::Key_Backspace;                     //QT::Key_Backspace    回退
        case 0xB3:return 0xFF;                                  //QT::                 MEMU      ?
        case 0xB4:return Qt::Key_Up	;                           //QT::Key_Up           ↑
        case 0xB5:return Qt::Key_PageUp;                        //QT::Key_PageUp       PAGE UP
        case 0xB6:return Qt::Key_Asterisk;                      //QT::Key_Asterisk     *
        case 0xB7:return Qt::Key_Delete;                        //QT::Key_Delete       DEL
        case 0xB8:return Qt::Key_Left;                          //QT::Key_Left         ←
        case 0xB9:return 0xFF;                                  //QT::                 CYC       ?
        case 0xBA:return Qt::Key_Right;                         //QT::Key_Right        →
        case 0xBB:return Qt::Key_Minus;                         //QT::Key_Minus        -
        case 0xBC:return Qt::Key_Insert;                        //QT::0x01000006       INSERT
        case 0xBD:return Qt::Key_End;                           //QT::Key_End          END
        case 0xBE:return Qt::Key_Down;                          //QT::Key_Down          ↓
        case 0xBF:return Qt::Key_PageDown;                      //QT::Key_PageDown     PAGE DOWN
        case 0xC0:return Qt::Key_Minus;                         //QT::Key_Minus        -
        case 0xC1:return Qt::Key_Period;                        //QT::Key_Period	     .
        case 0xC2:return Qt::Key_Plus;                          //QT::Key_Plus	       +
        case 0xC3:return Qt::Key_Return;                        //QT::Key_Return	     INPUT
        case 0xC4:return Qt::Key_F1;                            //QT::Key_F1	         F1
        case 0xC5:return Qt::Key_F2;                            //QT::Key_F2	         F2
        case 0xC6:return Qt::Key_F3;                            //QT::Key_F3	         F3
        case 0xC7:return Qt::Key_F4;                            //QT::Key_F4	         F4
        case 0xC8:return Qt::Key_F5;                            //QT::Key_F5	         F5
        case 0xC9:return Qt::Key_F6;                            //QT::Key_F6	         F6
        case 0xCA:return Qt::Key_F7;                            //QT::Key_F7	         F7
        case 0xCB:return Qt::Key_F8;                            //QT::Key_F8	         F8
        case 0xCC:return Qt::Key_F9;                            //QT::Key_F9	         F9
        case 0xCD:return Qt::Key_F10;                           //QT::Key_F10	         F10
        case 0xCE:return Qt::Key_F11;                           //QT::Key_F11	         F11
        case 0xCF:return Qt::Key_F12;                           //QT::Key_F12	         F12
        case 0xD0:return Qt::Key_F13;                           //QT::Key_F13	         F13
        case 0xD1:return Qt::Key_F14;                           //QT::Key_F14	         F14
        case 0xD2:return Qt::Key_F15;                           //QT::Key_F15	         F15
        case 0xD3:return Qt::Key_F16;                           //QT::Key_F16	         F16
        case 0xD4:return Qt::Key_F17;                           //QT::Key_F17	         F17
        case 0xD5:return Qt::Key_F18;                           //QT::Key_F18	         F18
        case 0xD6:return Qt::Key_F19;                           //QT::Key_F19	         F19
        case 0xD7:return Qt::Key_F20;                           //QT::Key_F20	         F20
        case 0xD8:return Qt::Key_F21;                           //QT::Key_F21	         F21
        case 0xD9:return Qt::Key_F22;                           //QT::Key_F22	         F22
        case 0xDA:return Qt::Key_F23;                           //QT::Key_F23	         F23
        case 0xDB:return Qt::Key_F24;                           //QT::Key_F24	         F24
        case 0xDC:return Qt::Key_F25;                           //QT::Key_F25	         F25
        case 0xDD:return Qt::Key_F26;                           //QT::Key_F26	         F26
        case 0xDE:return Qt::Key_F27;                           //QT::Key_F27	         F27
        case 0xDF:return Qt::Key_F28;                           //QT::Key_F28	         F28
        case 0x30:return Qt::Key_0;                             //QT::Key_0              0
        case 0x31:return Qt::Key_1;                             //QT::Key_1              1
        case 0x32:return Qt::Key_2;                             //QT::Key_2              2
        case 0x33:return Qt::Key_3;                             //QT::Key_3              3
        case 0x34:return Qt::Key_4;                             //QT::Key_4              4
        case 0x35:return Qt::Key_5;                             //QT::Key_5              5
        case 0x36:return Qt::Key_6;                             //QT::Key_6              6
        case 0x37:return Qt::Key_7;                             //QT::Key_7              7
        case 0x38:return Qt::Key_8;                             //QT::Key_8              8
        case 0x39:return Qt::Key_9;                             //QT::Key_9              9
    }
    return 0;
}

