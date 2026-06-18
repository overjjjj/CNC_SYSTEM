#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QTcpSocket>
#include <QMessageBox>
#include <QButtonGroup>
#include <QApplication>
#include <QDesktopWidget>
#include <QtDebug>
//#include <QAxWidget>
#include <QHBoxLayout>
#include <QDesktopServices>
#include <QUrl>
#include <QDateTime>

#include "MainWidghts/frm_main.h"
#include "ProgramWidghts/frm_program.h"
#include "ProgramWidghts/frm_program_edit.h"
#include "ProgramWidghts/frm_program_import_or_export.h"
#include "ProgramWidghts/frm_program_folder_management.h"

#include "OffsetWidghts/frm_offset.h"
#include "OffsetWidghts/frm_offset_coordinates.h"
#include "OffsetWidghts/frm_offset_magazine_list.h"
#include "OffsetWidghts/frm_offset_custom_variable.h"
#include "OffsetWidghts/frm_offset_grind_and_polish.h"
#include "OffsetWidghts/frm_offset_measurement.h"

#include "SystemWidghts/frm_system.h"
#include "SystemWidghts/frm_sys_parameter.h"
#include "SystemWidghts/frm_sys_axis_program.h"
#include "SystemWidghts/frm_sys_data_collection.h"
#include "SystemWidghts/frm_sys_coordinates.h"
#include "SystemWidghts/frm_sys_fpga.h"
#include "SystemWidghts/frm_sys_advanced_debug.h"
#include "SystemWidghts/Diagnosis/frm_sys_in_diagnosis.h"
#include "SystemWidghts/Diagnosis/frm_sys_out_diagnosis.h"
#include "SystemWidghts/Diagnosis/frm_sys_position_diagnosis.h"
#include "SystemWidghts/Diagnosis/frm_sys_motor_diagnosis.h"
#include "SystemWidghts/Diagnosis/frm_sys_coordinate_diagnosis.h"
#include "SystemWidghts/Diagnosis/frm_overall_diagnosis.h"
#include "SystemWidghts/Diagnosis/frm_sys_panel_diagnosis.h"
#include "SystemWidghts/frm_sys_pitch_compensation.h"

#include "GraphicsWidghts/frm_graphics.h"
#include "MessageWidghts/frm_message.h"
#include "MessageWidghts/frm_message_list.h"
#include "HelpWidghts/frm_help.h"
#include "tcpclient/tcpcontroller.h"
#include "tcpclient/tcpthread.h"

#include "mynctraslate.h"
#include "mymessagebox.h"
//#include "mythread.h"
#include "MyHmiKeyInfo.h"
#include "serialcomm/myserialport.h"
#include "serialcomm/serialthread.h"
#include "myglobalvaldef.h"
#include "PlcDownloader.h"
#include "mynctranslthread.h"
#include "myncjudgethread.h"

#include "LogThread/mylogthread.h"

#include "SystemWidghts/Diagnosis/frm_sys_mainaxisstatis_diag.h"
#include "SystemWidghts/Diagnosis/frm_sys_dev_diagon.h"
#include "SystemWidghts/Diagnosis/frm_sys_servaxis_diagn.h"

#include <unistd.h>

#include <stdio.h>

#include "myoperationlog.h"

//斜车启用
#if 0
    #ifndef Debug_INCLINE

    #define Debug_INCLINE 1

    #endif
#endif

//test
#if 0

    #ifndef Debug_TEST

    #define Debug_TEST 1

    #endif

#endif

#define MainWidghts      0
#define ProgramWidghts   1
#define OffestWidghts    2
#define SystemWidghts    3
#define GraphicsWidghts  4
#define MessageWidghts   5
#define HelpWidghts      6

#define PMAC_CommMain  100
#define PMAC_CommProgram 101
#define PMAC_CommOffset 102
#define PMAC_CommOffsetCoordinates 103
#define PMAC_CommSystem 104
#define PMAC_CommSysAxisProgram 105
#define PMAC_CommSysDataCollection 106
#define PMAC_CommSysCoordinates 107
#define PMAC_CommSysFPGA 108
#define PMAC_CommSysInDiagnosis 109
#define PMAC_CommSysOutDiagnosis 110
#define PMAC_CommSysPosition_Diagnosis 111
#define PMAC_CommSysMotorDiagnosis 112
#define PMAC_CommSysCoordinateDiagnosis 113
#define PMAC_CommOverall_Diagnosis 114
#define PMAC_CommGraphics 115
#define PMAC_CommMessage 116
#define PMAC_CommHelp 117
#define PMAC_CommSysAdvancedDebug 118
#define PMAC_CommOffsetCustomVariable 119
#define PMAC_CommMessageList 120
#define PMAC_CommSysPitchCompensation 121
#define PMAC_CommProgramEdit 122
#define PMAC_CommProgramImportOrExport 123
#define PMAC_CommProgramFolderManagement 124
#define PMAC_CommOffsetGrindAndPolish 125
#define PMAC_CommOffsetMeasurement 126


#define PMAC_SEND_ONLINE_CMD  0x40BF00000000

/*
 * 编写人员：张军委
*/
//获取第bit位
#define GET_BIT(x,bit) ((x&(1<<bit))>>bit)

//将某一位置为1
#define Setbit(x,bit) (x |= (1<<bit))

//将某一位置为0
#define Clrbit(x,bit) (x &= ~(1<<bit))

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    //全局变量
    static int m_nMainWidghtNow;           // 当前主窗体编号
    static int m_nWidghtIndexNow;          // 当前窗体编号
    static int m_nWidghtIndexLast;         // 上一窗体编号
    static int m_nPMAC_COMM_WidghtNow;     // PMAC当前通讯窗口
    //static int m_nSystemAxesNumber;      // 系统轴数
    static int m_nCutterNumberNow;         // 当前刀具号  T
    static int m_nBladeEdgeNow;            // 当前刀沿    D
    static int m_nMaxLineCodeNC;           // NC代码允许最大行数
    static int m_nCurrentPrecision;        // 当前精度
    static int m_nGCodeMainDisplayNumber;  // G代码主界面显示行号   M300
    static int m_nGCodeCurrentRunNumber;   // G代码当前运行行号    M301
    static int m_nProcessNumber;           // 加工数量
    static int m_nProcessNumberLast;       // 上次读取的加工数量
    static int m_nProcessNumberTotal;      // 总加工数量
    static int m_nProcessNumberInit;       // 每次开机读取的数量
    static int m_nSysMotorNumber;          // 系统轴数
    static int m_nFeedRate;                // F进给倍率
    static int m_nSpindleRate;             // 主轴倍率
    static int m_nPLC_Model;               // PLC系统模式 0 手动 1 自动 2 MDI 4 回零 5 手轮 6 寸动
    static int m_nPLC_State;               // PLC系统状态 0 准备好 1 程序下载请求 2 程序停止请求 3 请求复位 4 运行中 5暂停  6 程序完成 7 急停 8 请求完成
    static int m_nPLC_ResponseState;       // PLC响应状态 1 下载已响应 2 停止已响应 3 复位已响应 4 完成已响应
    static int m_nMaxGCodeNumber;          // G代码最大行号
    static int m_nSysAxisInitNumber;       // 系统轴参数初始化轴号
    static int m_nGCodeProgramWay;         // G代码编程方式 0 直径 1半径
    static int m_nSubroutineM303Now;       //
    static int m_nSubroutineM304Now;       //
    static int m_nSubroutineM305Now;       //
    static int m_nSubroutineM306Now;       //
    static int m_nSubroutineM303Last;      //
    static int m_nSubroutineM304Last;      //
    static int m_nSubroutineM305Last;      //
    static int m_nSubroutineM306Last;      //
    static int m_nGModalHighLineNumber;    // 模态G代码高亮行号
    static int m_nGoHomeStatus[5];         // 轴回零状态(0:X,1:Y,2:Z,3:A,4:C)
    static int m_nSingleStage;             // P5107
    static int m_nInPlaceSignal;           // M5175 在位信号
    static int m_nBreakpointLineNum;       // 断点行号
    static int m_nJumpModaRunningNumber;   // 跳段模式运行行号

    static int m_SendCountDraw;             //发送绘图列表次数


    static bool m_bWidghtIndexChange;      // 窗体编号是否更改
    static bool PMAC_IsConnect;            // PMAC 链接成功
    static bool m_bControllerOnline;       // 控制器已收到有效响应
    static bool m_bPMAC_InCommunication;   // PMAC 通讯中
    static bool m_bPMAC_Reconnect;         // 与PMAC重连中
    static bool m_bSysAdvancedDebuging;    // 系统高级调试中
    static bool m_bDatabaseAlarm;          // 数据库报警
    static bool m_bSerialConnectSuccess;   // 串口连接成功
    static bool m_bMainNumbeInit;          // 主界面行号初始化
    static bool m_bEnterMDI_Mode;          // 是否进入MDI模式
    static bool m_bSysAxisParameterInit;   // 系统轴参数初始化
    static bool m_bSysPitchCompInit;       // 螺距补偿初始化
    static bool g_StartToPMAC_CmdFlag;     // 螺距补偿指令下发开启标识
    static bool m_bGraphicsOptBtnUnfold;   // 图形操作按钮展开
    static bool m_bMainRelBtnUnfold;       // 位置主界面相对按钮展开
    static bool m_bMDIBtnUnfold;           // 位置主界面MDI按钮展开
    static bool m_bJumpSegmentsOpen;       // 跳段功能启用

    static double m_dMacMotorX;            // X轴机械坐标
    static double m_dMacMotorY;            // Y轴机械坐标
    static double m_dMacMotorZ;            // Z轴机械坐标
    static double m_dMacMotorA;            // A轴机械坐标
    static double m_dMacMotorB;            // B轴机械坐标
    static double m_dMacMotorC;            // C轴机械坐标
    static double m_dMacMotorU;            // U轴机械坐标
    static double m_dMacMotorV;            // V轴机械坐标
    static double m_dMacMotorW;            // W轴机械坐标

    static double m_dAbsMotorX;            // X轴绝对坐标
    static double m_dAbsMotorY;            // Y轴机械坐标
    static double m_dAbsMotorZ;            // Z轴绝对坐标
    static double m_dAbsMotorA;            // A轴绝对坐标
    static double m_dAbsMotorB;            // B轴机械坐标
    static double m_dAbsMotorC;            // C轴绝对坐标
    static double m_dAbsMotorU;            // U轴机械坐标
    static double m_dAbsMotorV;            // V轴机械坐标
    static double m_dAbsMotorW;            // W轴机械坐标

    static double m_dRelMotorX;            // X轴相对坐标
    static double m_dRelMotorY;            // Y轴机械坐标
    static double m_dRelMotorZ;            // Z轴相对坐标
    static double m_dRelMotorA;            // A轴相对坐标
    static double m_dRelMotorB;            // B轴机械坐标
    static double m_dRelMotorC;            // C轴相对坐标
    static double m_dRelMotorU;            // U轴机械坐标
    static double m_dRelMotorV;            // V轴机械坐标
    static double m_dRelMotorW;            // W轴机械坐标

    static double m_dTailMotorX;           // X轴余程坐标
    static double m_dTailMotorY;           // Y轴余程坐标
    static double m_dTailMotorZ;           // Z轴余程坐标
    static double m_dTailMotorA;           // A轴余程坐标
    static double m_dTailMotorB;           // B轴余程坐标
    static double m_dTailMotorC;           // C轴余程坐标
    static double m_dTailMotorU;           // U轴余程坐标
    static double m_dTailMotorV;           // V轴余程坐标
    static double m_dTailMotorW;           // W轴余程坐标

    static double m_dFeedSpeed;            // F进给速度
    static double m_dActualFeedSpeed;      // F实际进给速度
    static double m_dSpindleSpeed;         // 主轴转速
    static double m_dActualSpindleSpeed;   // 主轴实际速度
    static double m_dProcessTime;          // 加工时间
    static double m_dProcessTimeLast;       //上次读取加工时间
    static double m_dProcessTimeInit;       //每次加工完成的时间
    static double m_dProcessTimeTotal;      //总加工时间
    static double m_dUnitLenght;           // 长度单位

    static qint32 m_nPanelLight_1;         // 面板灯——1
    static qint32 m_nPanelLight_2;         // 面板灯——2
    static qint32 m_nIO_IN;                // IO输入
    static qint32 m_nIO_OUT;               // IO输出

    static qint32 m_nMotorStatus1_1;       // 电机状态——1_1
    static qint32 m_nMotorStatus2_1;       // 电机状态——2_1
    static qint32 m_nMotorStatus3_1;       // 电机状态——3_1
    static qint32 m_nMotorStatus4_1;       // 电机状态——4_1
    static qint32 m_nMotorStatus5_1;       // 电机状态——5_1
    static qint32 m_nMotorStatus6_1;       // 电机状态——6_1
    static qint32 m_nMotorStatus7_1;       // 电机状态——7_1
    static qint32 m_nMotorStatus8_1;       // 电机状态——8_1
    static qint32 m_nMotorStatus9_1;       // 电机状态——9_1
    static qint32 m_nMotorStatus1_2;       // 电机状态——1_2
    static qint32 m_nMotorStatus2_2;       // 电机状态——2_2
    static qint32 m_nMotorStatus3_2;       // 电机状态——3_2
    static qint32 m_nMotorStatus4_2;       // 电机状态——4_2
    static qint32 m_nMotorStatus5_2;       // 电机状态——5_2
    static qint32 m_nMotorStatus6_2;       // 电机状态——6_2
    static qint32 m_nMotorStatus7_2;       // 电机状态——7_2
    static qint32 m_nMotorStatus8_2;       // 电机状态——8_2
    static qint32 m_nMotorStatus9_2;       // 电机状态——9_2

    static qint32 m_nMessageStatus;        // 报警状态
    static qint32 m_nOverallStatus;        // 全局状态
    static qint32 m_nAxisX_P2100;          // X轴交互变量P2100
    static qint32 m_nAxisX_P2101;          // X轴交互变量P2101
    static qint32 m_nAxisZ_P2300;          // Z轴交互变量P2300
    static qint32 m_nAxisZ_P2301;          // Z轴交互变量P2301

    static qint32 m_nMainAxis_P2400;          // 工件主轴交互变量P2400
    static qint32 m_nMainAxis_P2401;          // 工件主轴交互变量P2401
    static qint32 m_nMainAxis_P2500;          // 刀具主轴1交互变量P2500
    static qint32 m_nMainAxis_P2501;          // 刀具主轴1交互变量P2501
    static qint32 m_nMainAxis_P2600;          // 刀具主轴2交互变量P2600
    static qint32 m_nMainAxis_P2601;          // 刀具主轴2交互变量P2601

    static qint32 m_nCoordinates_P2800;          // 坐标系交互变量P2400
    static qint32 m_nCoordinates_P2801;          // 坐标系轴交互变量P2401

    static QString m_strWidghtNameNow;     // 当前窗体名
    static QString m_strLoadFileName;      // 加载文件名
    static QString m_strLastAutoFilePath;  // 前一次自动文件路径
    static QString m_strMDI_FileName;      // MDI文件名
    static QString m_strNowProgramName;    // 当前程序名
    static QString m_strDatabaseAlarmText; // 数据库报警文本
    static QString m_strGraphics;          // 画图空跑坐标数据
    static QString m_strMainCoordinateTypeLast;// 位置主界面上一次坐标名称

    static QStringList m_listMessage;      // 报警链表

    static QList<PL_ToolOffset> g_ToolOffset;      //刀偏

    static MyLogThread *m_LogThread;

    static bool m_bSerial_SendFlag;

    static QStringList m_StrListGCodeMode;          //模态G代码列表
    
    static QList<QStringList> m_strListModalGHighLineNumber; // 高亮模态G代码行号

    static int m_CPL;                       //权限级别(当前默认为制造商)

    static QString m_StrCPL;                //权限名称

    static bool m_Pitch_LoadFlag;   //螺补加载标识（false：f非螺补加载；true：螺补加载）

    static int Mx_45[5];

    static bool m_nStartPitchFlag;      //下载螺补之后未执行回零标识（true:未执行回零，坐标灰色；false: 已执行回零并且Mx45为1，坐标为黑色）

    static uchar m_uKeyStatus_Fx[28];       //F1~F28按键状态

    static uchar m_uKeyStatus_Dir[4];       //Up Left Right Dowm

    static uchar m_uKeyStatus_Page[2];      //PageUp PageDown

    static uchar m_uKeyStatus_Space;        //Space

    static uchar m_uKeyStatus_BackSpace;        //BackSpace

    static uchar m_uKeyStatus_Del;          //Delete

    static uchar m_uKeyStatus_Tab;          //Tab

    //主（位置）界面集合
    QWidget* MainWidght[20];  //主（位置）界面总集合
    QVector<QString> m_strMainChooseBtnName[20];     //主（位置）界面按钮名称预存数组  每个组最少十个元素
    QVector<QString> m_strMainChooseBtnPicture[20];  //主（位置）界面按钮图片预存数组  每个组最少十个元素
    QVector<std::function<void(QString)>> m_MainSelectBtnSignal;
    QVector<std::function<void()>> m_MainTimeStart;
    QVector<std::function<void()>> m_MainTimeStop;

    QVector<QString> m_strMainChooseBtnName_RelCoordinates;     // 主（位置）界面相对坐标名称按钮组
    QVector<QString> m_strMainChooseBtnPicture_RelCoordinates;  // 主（位置）界面相对坐标图片按钮组

    QVector<QString> m_strMainChooseBtnName_MDI;     // 主（位置）界面MDI按钮组
    QVector<QString> m_strMainChooseBtnPicture_MDI;  // 主（位置）界面MDI按钮组

    //程序界面集合
    QWidget* ProgramWidght[20];  //程序界面总集合
    QVector<QString> m_strProgramChooseBtnName[20];     //程序界面按钮名称预存数组  每个组最少十个元素
    QVector<QString> m_strProgramChooseBtnPicture[20];  //程序界面按钮图片预存数组  每个组最少十个元素
    QVector<std::function<void(QString)>> m_ProgramSelectBtnSignal;
    QVector<std::function<void()>> m_ProgramTimeStart;
    QVector<std::function<void()>> m_ProgramTimeStop;

    //偏置界面集合
    QWidget* OffestWidght[20];  //偏置界面总集合
    QVector<QString> m_strOffestChooseBtnName[20];     //偏置界面按钮名称预存数组  每个组最少十个元素
    QVector<QString> m_strOffestChooseBtnPicture[20];  //偏置界面按钮图片预存数组  每个组最少十个元素
    QVector<std::function<void(QString)>> m_OffestSelectBtnSignal;
    QVector<std::function<void()>> m_OffestTimeStart;
    QVector<std::function<void()>> m_OffestTimeStop;

    //系统界面集合
    QWidget* SystemWidght[20];  //系统界面总集合
    QVector<QString> m_strSystemChooseBtnName[20];     //系统界面按钮名称预存数组  每个组最少十个元素
    QVector<QString> m_strSystemChooseBtnPicture[20];  //系统界面按钮图片预存数组  每个组最少十个元素
    QVector<std::function<void(QString)>> m_SystemSelectBtnSignal;
    QVector<std::function<void()>> m_SystemTimeStart;
    QVector<std::function<void()>> m_SystemTimeStop;

    //图形界面集合
    QWidget* GraphicsWidght[20];  //图形界面总集合
    QVector<QString> m_strGraphicsChooseBtnName[20];     //图形界面按钮名称预存数组  每个组最少十个元素
    QVector<QString> m_strGraphicsChooseBtnPicture[20];  //图形界面按钮图片预存数组  每个组最少十个元素
    QVector<std::function<void(QString)>> m_GraphicsSelectBtnSignal;
    QVector<std::function<void()>> m_GraphicsTimeStart;
    QVector<std::function<void()>> m_GraphicsTimeStop;

    QVector<QString> m_strGraphicsChooseBtnNameLast_0;     //图形主界面按钮前一次名称
    QVector<QString> m_strGraphicsChooseBtnPictureLast_0;  //图形主界面按钮前一次图片

    //报警界面集合
    QWidget* MessageWidght[20];  //报警界面总集合
    QVector<QString> m_strMessageChooseBtnName[20];     //报警界面按钮名称预存数组  每个组最少十个元素
    QVector<QString> m_strMessageChooseBtnPicture[20];  //报警界面按钮图片预存数组  每个组最少十个元素
    QVector<std::function<void(QString)>> m_MessageSelectBtnSignal;
    QVector<std::function<void()>> m_MessageTimeStart;
    QVector<std::function<void()>> m_MessageTimeStop;

    //帮助界面集合
    QWidget* HelpWidght[20];  //帮助总集合
    QVector<QString> m_strHelpChooseBtnName[20];     //帮助界面按钮名称预存数组  每个组最少十个元素
    QVector<QString> m_strHelpChooseBtnPicture[20];  //帮助界面按钮图片预存数组  每个组最少十个元素
    QVector<std::function<void(QString)>> m_HelpSelectBtnSignal;
    QVector<std::function<void()>> m_HelpTimeStart;
    QVector<std::function<void()>> m_HelpTimeStop;

    QList<QWidget*> wdgt_SelectList;       // 窗体 列表
    QList<QLabel*> lab_SelectList;         // 标签 列表
    QButtonGroup * btn_SelectGroup;        // 按钮组
    QSettings* m_sysParameter;             // 系统配置文件
    QSettings* m_OffestConfig;             // 刀具配置
    //MyNCTraslate* G_CodeParse;             // 声明G代码解析对象
//    QTcpSocket *Tcpclient;                 // TCP
    QTimer *timer;                         // Timer
    SerialThread* mySerialPort;            // 串口
#if 0
    TcpThread* myTcpThread;                // TCP
#else
    TcpController *myTcpThread = nullptr;
#endif

    MyNCJudgeThread* myNCJudgeThread;       // G代码语法检测线程
    MyNCTranslTHread* myNCTranslTHread;     // G代码计算线程

    MyMessageBox* m_MessageBox;            // 报警
    MyOperationLog* m_MyOperationLog;      //操作日志
    QStringList G_codelist;               // G代码列表
    QStringList JumpModeCodelist;         // 跳段模式代码列表
    QSqlDatabase database;                 // 数据库

    QDateTime startTime;                   // 报警开始计时
    QDateTime endTime;                     // 报警结束计时
    QDateTime teststartTime;               // 报警开始计时  测试用
    QDateTime testendTime;                 // 报警结束计时  测试用

    bool firstFlag = true;

    int m_nLastWidghts = -1;               // 上一界面序号
    int m_nChooseBtnStart = 0;             // 初始按钮序号
    int m_nConnectFailed = 0;              // 连接失败计数
    int m_nManualConnectAttempt = 0;       // 手动连接尝试次数
    bool m_bAutoConnectStopped = false;    // 自动连接失败过多后停止自动重连
    bool m_bManualConnecting = false;      // 手动连接流程进行中
    int m_nControllerPendingTick = 0;      // 控制器在线确认等待计数
    int m_nAlarmStartCount = 0;            // 报警开始计数
    int m_nPageFlushCount = 0;             // 页面刷新计数，达到次数才刷新界面，获取PMAC心跳数据
    int m_nCurrentSendNumber = 0;          // 测试发送行号
    int m_nBufferFirstLineNumber = 0;      // 缓冲区第一行
    int m_nBufferGCodeEndNumber = 0;       // 缓冲区G代码最后一行
    int m_nGcodeDownloadCount = 1;         // G代码下载行数计数
    int m_nJumpModeDownloadCount = 1;      // G代码下载行数计数
    int m_nPLC_LastState = -1;             // PLC前一次状态
    int m_nMacrosloadCount = 1;            // 当前宏程序下载行数计数
    int strMacrosNumberCurrent = 1;        // 当前宏程序号
    int m_nTriggerLoopM99 = -1;            // M99触发循环 记录行号
    int m_nMacrosDownloadCount = 1;        // 宏程序下计数
    int m_nMacrosDownloadMax = 100;        // 宏程序最大下载数
    int m_nMacrosDownloadNumber = 0;       //
    int m_nMacrosListDownloadNumber = 0;   // 
    int m_nMacrosNumberCurrent = 0;
    int m_nPLC_PromptInfo = 0;             // PLC提示信息 0 无提示 1 程序中下不能切换模式,请暂停后再切换  P1089
    int m_nJumpModeBufferFirstLineNumber = 0;      // 跳段模式下缓冲区第一行
    int m_nJumpModeBufferGCodeEndNumber = 0;       // 跳段模式下缓冲区G代码最后一行

    QList<PL_Prog_Mar> m_ProgMarCurrent;   // 当前使用中宏程序预处理列表
    QList<QStringList> m_listMacros; // 宏程序列表
    QStringList m_listMacrosNumber;        // 宏程序号列表
    QStringList m_listMacrosName;        // 宏程序名列表
    QStringList m_listGMFSTModality;     // GMFTS模态表
    bool m_bMacrosExist = false;                   // 宏程序存在
    bool m_bDownloadMacrosCodeCurrent = false;
    bool m_bGetGraphics = false;

    bool m_bMacrosDownloading = false;     // 宏程序下载中
    bool m_bOpenMacrosDownload = false;    // 开启宏程序下载
    bool m_bMacrosDownloadFirst = false;   // 第一次宏程序下载
    bool m_bCyclicRead = false;
    bool m_bFirstAlarm = true;             // 首次报警标志
    bool m_bGCodePreprocesFinish  = false; // G代码预处理完毕
    bool m_bPMAC_RecvGCode = false;        // PMAC返回 G代码
    bool m_bPMAC_RecvState = true;         // PMAC返回 状态查询
    bool m_bGCodeFirstDownload = true;     // G代码第一次下载信号
    bool m_bGCodeDownloading = false;      // G代码下载中信号
    bool m_bGCodeDownload = false;         // 是否下载G代码
    bool m_bGCodeRunFinish = false;        // 是否完成运行G代码
    bool m_bGCodeReset = false;            // 是否复位G代码
    bool m_bLedStatus_DownLoad = false;    // 灯亮状态
    bool m_bSerialInitRunning = false;     // 串口初始化进行中
    bool m_bPLC_Resetting = false;         // 复位进行中
    bool m_bGCodePreprocesDownloading = false;  //预处理下载中
    bool m_bGCodePreprocesRunning = false;      //预处理运行中
    bool m_bBeforeMacrcoStartRun = false;
    bool m_bJumpModaFirstDownload = true;     // 跳段模式第一次下载信号
    bool m_bCodeJumpDownload = false;     // G代码跳段下载


    bool m_CurIsTDFlag = false;
    bool m_bCurIsG76 = false;
    static int m_CurTDRow;
    bool m_bTriggerLoopM99 = false;        // M99触发循环
    bool m_bTriggerLoopRunM99 = false;        // M99触发循环kaishi
    bool m_bSystemSuspend = false;         // 系统暂停
    bool m_bDownloadParameterBeforeRunning = false;  //启动前下载参数
    bool m_bPLC_PromptInfo = false;
    bool m_bBtnStopPressConfirm = false;   // 暂停按键按下确认
    bool m_bMachineStopping = false;       // 系统暂停中
    bool m_nModeStartGet = false;          // 模态开始获取
    bool m_bParameterInit = false;         // 参数初始化标志
    bool m_bInitAxisRestartDataSendFinish = false;    // 初始化轴重启参数发送完成
    bool m_bAxisRestartDataSendFinish = false;    // 初始化轴参数发送完成

    bool m_bInitMainAxisRestartDataSendFinish = false;    // 初始化主轴重启参数发送完成
    bool m_bMainAxisRestartDataSendFinish = false;    // 初始化主轴参数发送完成

    bool m_bInitCoordinatesDataSendFinish = false;    // 初始化坐标系参数发送完成

    uint16_t m_nOldLight_1 = 0;
    uint16_t m_nOldLight_2 = 0;
    uint16_t m_nOldLight_3 = 0;
    uint16_t m_nOldLight_4 = 0;

    //记录上个周期的灯亮数据
    uint32_t m_nOld_P1092 = 0;
    uint32_t m_nOld_P1093 = 0;
    uint32_t m_nOld_P1094 = 0;

    qint32 m_nMotorStatusLast_1_1 = 0;        // 上次电机状态——1_1
    qint32 m_nMotorStatusLast_2_1 = 0;        // 上次电机状态——2_1
    qint32 m_nMotorStatusLast_3_1 = 0;        // 上次电机状态——3_1
    qint32 m_nMotorStatusLast_4_1 = 0;        // 上次电机状态——4_1
    qint32 m_nMotorStatusLast_5_1 = 0;        // 上次电机状态——5_1
    qint32 m_nMotorStatusLast_6_1 = 0;        // 上次电机状态——6_1
    qint32 m_nMotorStatusLast_7_1 = 0;        // 上次电机状态——7_1
    qint32 m_nMotorStatusLast_8_1 = 0;        // 上次电机状态——8_1
    qint32 m_nMotorStatusLast_9_1 = 0;        // 上次电机状态——9_1
    qint32 m_nMotorStatusLast_1_2 = 0;        // 上次电机状态——1_2
    qint32 m_nMotorStatusLast_2_2 = 0;        // 上次电机状态——2_2
    qint32 m_nMotorStatusLast_3_2 = 0;        // 上次电机状态——3_2
    qint32 m_nMotorStatusLast_4_2 = 0;        // 上次电机状态——4_2
    qint32 m_nMotorStatusLast_5_2 = 0;        // 上次电机状态——5_2
    qint32 m_nMotorStatusLast_6_2 = 0;        // 上次电机状态——6_2
    qint32 m_nMotorStatusLast_7_2 = 0;        // 上次电机状态——7_2
    qint32 m_nMotorStatusLast_8_2 = 0;        // 上次电机状态——8_2
    qint32 m_nMotorStatusLast_9_2 = 0;        // 上次电机状态——9_2
    qint32 m_nMessageStatusLast = 0;          // 上次报警状态
    qint32 m_nBtnStopPress = 0;               // 暂停按键按下 暂停按键按下  0x10 按键按下   0x01 确认下

    QString m_strCSSMode = "";                // PLC停止前记录状态 P5121
    QString m_strFPRMode = "";                // PLC停止前记录状态 P5122
    QString m_strSpindleTimeMode = "";        // PLC停止前记录状态 P5123
    QString m_strSpindleMode = "";            // PLC停止前记录状态 P5111
    QString m_strSpindleSet = "";             // PLC停止前记录状态 P5102
    QString m_strSpindleSpeedValue = "";      // PLC停止前记录状态 P5119
    QString m_strSpindleModeKey = "";         // PLC停止前记录状态 P5118
    QString m_strFarg = "";                   // PLC停止前记录状态 Q106
    QString m_strSarg = "";                   // PLC停止前记录状态 Q108

    QList<PL_WorkCoord> m_WorkCoordLst;

    QString m_strMainProgramFileName = "";
    bool m_bFirstSubroutineChange = false;

    QTime m_dPLC_PromptInfoStart;

    int m_Val_P6473 = 0; //用于告诉PLC将提示信息清空标识 （按照bit位置）


    /***************PLC下载****************/
    QStringList m_PlcDownloadList;
    PlcDownloader PlcDownload;
    QMap<int,int> map;
//    bool m_bPLC_Downloading = false;
    /***************PLC下载****************/

    void ChangeChooseBtnName(int nWidghtIndexNow);                // 按钮组切换
    void AddControlList();                                        // 添加控件列表
    void SelectBtnSignal(int nWidghtIndexNow,QString btnName);    // 选择界面按钮信号
    void PageFlush();                                             // 页面刷新
    void PageInitialize();                                        // 页面初始化
    void PageTimeChange(bool TimeChange);                         // 页面定时器改变  TRUE 当前界面定时器开启 FALSE 前一界面定时器关闭
    void SetPageBackground();                                     // 设置页面背景
    void setAppSize(int remainH);                                 // 设置界面尺寸
    void ConnectAndQueryToPMAC();                                 // 轮询PMAC参数
    void TCP_IP_Connection();                                     // TCP连接
    bool TryTcpConnectionOnce();                                  // 单次TCP连接尝试
    void TCP_IP_DisConnection();                                  // TCP断开连接
    void CycleDataAssignment(QStringList cycleData);              // 循环数据赋值

    void ParsePMACRecvData(QString strRecv,QString strComWidght,QString strId);                      // 解析PMAC返回数据
    void ChangeRightButtonColor(int nButton);                     // 右侧按钮变色
    void DownloadCode_G();                                        // G代码下载
    void CycleAlarmChecking();                                    // 循环报警检查
    void CycleShowMessage();                                      // 循环显示报警
    void SetConnectionState(bool bConnect);                       // 设置连接状态   true 已连接 false 未连接
    void SetControllerDisconnected(bool stopAutoConnect);          // 设置控制器离线状态
    void UpdateHeaderTitleStyle();                                 // 根据标题长度调整顶部标题显示
    void ParameterInitialization();                               // 参数初始化
    void CheckMotorStatus(int nMotorType, int nMotorNumber);      // 检测电机状态  nMotorType 电机类型  nMotorNumber 电机编号 每种电机状态两个编号
    void SerialPartInit();                                        // 串口初始化
    void PLC_StateChangeResponse();                               // PLC状态改变响应
    void DownloadModality_GMFST();                                // GMFST模态代码下载

    void DownloadMacrosCode(QStringList listProgMarCurrent,QString strMacrosNumber, int nMacrosCodeNumber = 0); // 宏程序代码下载

    void SimulateTriggerKeyboardEvents(int nKey);      // 模拟触发键盘事件

    uint32_t KeyValueTranslations(uint16_t nKeyValue);            // 键值转换
    QWidget* GetCurrentWidgetNumber();
    void Triggerkeyboardevent(QWidget* tempWidget,uint32_t *key_1,uint32_t *key_2 = nullptr); // 触发键盘事件

    bool MacroRecognition(QString strFilePath);                   // 宏程序识别

//    void ReadConfigBeforeMacrosRun();                             // 宏程序运行前读取配置
    void WriteConfigBeforeMacrosEnd();                            // 宏程序运行前后写入配置
//    QStringList m_ListVariableP;
    QStringList m_ListValueP;

    bool GCodeIsGoingFlag = false;

    bool TimeIsDiff = false;

   // bool setG6473Flag = false;


    void GCodePreprocesBeforeStart();   //启动前预处理

    void GCodeDownloadProcessing();     // G代码下载处理

    bool m_bModeCodeDownloadFinish = false;

    bool m_bGCodeErrDisplay = true;


 signals:
    void MainSelectButtonSignal_00(QString btnName);
    void MainTimeStart_00();
    void MainTimeStop_00();
    void SendLoadingGCodeSingal();
    void SendMDIFileSaveSingal();
    void SendMDIFileLoadSingal();


    void ProgramSelectButtonSignal_00(QString btnName);
    void ProgramTimeStart_00();
    void ProgramTimeStop_00();

    void ProgramSelectButtonSignal_01(QString btnName);
    void ProgramTimeStart_01();
    void ProgramTimeStop_01();

    void ProgramSelectButtonSignal_02(QString btnName);
    void ProgramTimeStart_02();
    void ProgramTimeStop_02();

    void ProgramSelectButtonSignal_03(QString btnName);
    void ProgramTimeStart_03();
    void ProgramTimeStop_03();

    void OffestSelectButtonSignal_00(QString btnName);
    void OffestTimeStart_00();
    void OffestTimeStop_00();

    void OffestSelectButtonSignal_01(QString btnName);
    void OffestTimeStart_01();
    void OffestTimeStop_01();

    void OffestSelectButtonSignal_02(QString btnName);
    void OffestTimeStart_02();
    void OffestTimeStop_02();

    void OffestSelectButtonSignal_03(QString btnName);
    void OffestTimeStart_03();
    void OffestTimeStop_03();
    void OffsetCustomVariableReturnData(QString strRecv);

    void OffestSelectButtonSignal_04(QString btnName);
    void OffestTimeStart_04();
    void OffestTimeStop_04();

    void OffestSelectButtonSignal_05(QString btnName);
    void OffestTimeStart_05();
    void OffestTimeStop_05();

    void SystemSelectButtonSignal_00(QString btnName);
    void SystemTimeStart_00();
    void SystemTimeStop_00();

    void SystemSelectButtonSignal_01(QString btnName);
    void SystemTimeStart_01();
    void SystemTimeStop_01();
    void SystemSendData_01(QString SendData);

    void SystemSelectButtonSignal_02(QString btnName);
    void SystemTimeStart_02();
    void SystemTimeStop_02();
    void SystemSendData_02(QString SendData);

    void SystemSelectButtonSignal_03(QString btnName);
    void SystemTimeStart_03();
    void SystemTimeStop_03();
    void SystemSendData_03(QString SendData);

    void SystemSelectButtonSignal_04(QString btnName);
    void SystemTimeStart_04();
    void SystemTimeStop_04();

    void SystemSelectButtonSignal_05(QString btnName);
    void SystemTimeStart_05();
    void SystemTimeStop_05();

    void SystemSelectButtonSignal_06(QString btnName);
    void SystemTimeStart_06();
    void SystemTimeStop_06();

    void SystemSelectButtonSignal_07(QString btnName);
    void SystemTimeStart_07();
    void SystemTimeStop_07();

    void SystemSelectButtonSignal_08(QString btnName);
    void SystemTimeStart_08();
    void SystemTimeStop_08();

    void SystemSelectButtonSignal_09(QString btnName);
    void SystemTimeStart_09();
    void SystemTimeStop_09();

    void SystemSelectButtonSignal_10(QString btnName);
    void SystemTimeStart_10();
    void SystemTimeStop_10();
    void SendStatusData(QString strSend);

    void SystemSelectButtonSignal_11(QString btnName);
    void SystemTimeStart_11();
    void SystemTimeStop_11();
    void ReturnQequestData(QString);

    void SystemSelectButtonSignal_12(QString btnName);
    void SystemTimeStart_12();
    void SystemTimeStop_12();
//    void ReturnQequestData(QString);

    void SystemSelectButtonSignal_13(QString btnName);
    void SystemTimeStart_13();
    void SystemTimeStop_13();

    void SystemSelectButtonSignal_14(QString btnName);
    void SystemTimeStart_14();
    void SystemTimeStop_14();

    void GraphicsSelectButtonSignal_00(QString btnName);
    void GraphicsTimeStart_00();
    void GraphicsTimeStop_00();
    void SendGCodeList(QList<GCodePos> list, int type);  //! 0 normal | 1 hong
    void sendPathPointSignal(double x, double z);
    void sendPLCStatusSignal(int status);

    void MessageSelectButtonSignal_00(QString btnName);
    void MessageTimeStart_00();
    void MessageTimeStop_00();
    void SendMessageInformation(QString send);

    void MessageSelectButtonSignal_01(QString btnName);
    void MessageTimeStart_01();
    void MessageTimeStop_01();

    void HelpSelectButtonSignal_00(QString btnName);
    void HelpTimeStart_00();
    void HelpTimeStop_00();

    //启动App->PMAC下发指令(按键事件)
    void sendAppToPMAC_Signal();

    //启动App->PMAC下发指令(旋钮事件)
    void sendAppToPMACByRatio();

    //发送互斥报警信息
    void sendWarning(QString warn_str);

    void SendButtonActionLogSignal(QString strOperation, int nMode);

private slots:

    void WriteNumber();

    void btn_Help_form_clicked();

    void btn_Main_form_clicked();

    void btn_Program_form_clicked();

    void btn_Offset_form_clicked();

    void btn_System_form_clicked();

    void btn_Message_form_clicked();

    void btn_Graphics_form_clicked();

    bool TCP_Send_CMD_Online(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

    void ReceiveCustomControl(QString lab_Name);  //接收自定义控件信号
    void ReceiveLeftArrowl();     //接收左箭头信号
    void ReceiveRightArrowl();    //接收右箭头信号

    void ParseTcpRecvData(QString strRecv);                       // 解析Tcp返回数据
    void ManualConnectController();                                // 手动连接控制器
    void ManualConnectAttempt();                                   // 手动连接单次尝试

    void GCodePreproces();   //准备下载G代码

    void reviceKeyData(UART_MISO_GET revData);

    /*
     * 接收数据（串口通信线程，第二块面板（控制))
     * 编写人员：张军委
    */
    //用于接收第二块面板数据
    void revcData_03(UART_MISO data);

    //解析键值（第二块面板）
    void KeyValAnaily(uint16_t key_Val);

    //sendData
    void SendAppToPMAC();

    //主轴倍率（第二块面板）
    int ModeSwitchAnaliy(uint16_t key_Val);

    //进给倍率（第二块面板）
    int FeedRateSwitchAnaliy(uint16_t key_Val);

    //接收App->PMAC下发指令
    void revAppToPMAC();

    //启动App->PMAC下发指令(旋钮事件)
    void revAppToPMACByRatio();

    //互斥报警
    void revWarning(QString warn_str);

    //
    void InitGlobal();

    void RecvPromptInfo(QString strInfo); //接收提示信息
//    void ProgramRecvPlcPath(QString strPath); //接收PLC文件地址

    //接受按键切换界面

    void revChangeFun(QString str);

    //P1092 点灯
    void PMACToBoardByP1092(uint32_t Buf_P1092);

    //P1093点灯
    void PMACToBoardByP1093(uint32_t Buf_P1093);

    //P1094点灯
    void PMACToBoardByP1094(uint32_t Buf_P1094);

    //平车点灯
    void PMACToBoardforPC(uint32_t Buf_P1092, uint32_t Buf_1093);

    void RecvGcodeJumpSegmentsSignal(int nLine);  //接收G代码跳段信号

    void WriteOperatLogInfo(QString str);

    void WriteWarnLogInfo(QString str);

    void WriteButtonActionLog(QString strButtonAction, int m_nMode);
private:
    Ui::MainWindow *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
    bool eventFilter(QObject *object, QEvent *event);
    void mousePressEvent(QMouseEvent *event);//鼠标按下事件
    //此函数专门用于第二块面板下发指令
    void serialWriteData(UART_MOSI m_buf);

private:
    QVector<QString> m_imageVector;

    int m_btnNormalRed = 0;
    int m_btnNormalGreen = 0;
    int m_btnNormalBlue = 0;

    int m_btnSelectRed = 255;
    int m_btnSelectGreen = 255;
    int m_btnSelectBlue = 255;

    int m_PLCStatus_Draw = 0;
    bool m_bPauseFlag = false;



};
#endif // MAINWINDOW_H
