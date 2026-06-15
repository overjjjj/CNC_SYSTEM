#include "frm_sys_axis_program.h"
#include "ui_frm_sys_axis_program.h"

Frm_Sys_Axis_Program::Frm_Sys_Axis_Program(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Axis_Program)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysAxisProgram =new QSettings("./system/SysAxisProgram.ini",QSettings::IniFormat);
    model = new QStandardItemModel();
    m_sysAxisProgram->setIniCodec("utf-8");
    UpDataListData(m_nMotorNumber);
    SetPageBackground();
}

Frm_Sys_Axis_Program::~Frm_Sys_Axis_Program()
{
    delete ui;
}

void Frm_Sys_Axis_Program::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");

    if(btnName == "初始化")
    {
        MainWindow::m_bSysAxisParameterInit = true;
        MotorParameterInit();
    }
    if(btnName == "轴X")
    {
       m_nMotorNumber = 0;
       UpDataListData(m_nMotorNumber);
    }
    if(btnName == "轴Z")
    {
       m_nMotorNumber = 1;
       UpDataListData(m_nMotorNumber);
    }
    if(btnName == "轴B1")
    {
        m_nMotorNumber = 2;
        UpDataListData(m_nMotorNumber);
    }

    if(btnName == "轴B2")
    {
        m_nMotorNumber = 3;
        UpDataListData(m_nMotorNumber);
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_Axis_Program::StateRefresh()
{
    if(m_bAxisDataSendFinishOnline_X)
    {
        int m_nBit = 0;
        if(m_sDataSendOnlineCindex.row() == 0)
        {
            m_nBit = GET_BIT(MainWindow::m_nAxisX_P2101,19);
        }
        else if(m_sDataSendOnlineCindex.row() < 20)
        {
            int nBit = m_sDataSendOnlineCindex.row() - 1;
            m_nBit = GET_BIT(MainWindow::m_nAxisX_P2101,nBit);
        }
        else
        {
             m_nBit = GET_BIT(MainWindow::m_nAxisX_P2101,m_sDataSendOnlineCindex.row());
        }
        if(m_nBit == 1)
        {
            m_bAxisDataSendFinishOnline_X = false;
            if(m_sDataSendOnlineCindex.row() == 0)
            {
                Clrbit(MainWindow::m_nAxisX_P2100,19);
                Clrbit(MainWindow::m_nAxisX_P2101,19);
            }
            else if(m_sDataSendOnlineCindex.row() < 20)
            {
                int nBit = m_sDataSendOnlineCindex.row() - 1;
                Clrbit(MainWindow::m_nAxisX_P2100,nBit);
                Clrbit(MainWindow::m_nAxisX_P2101,nBit);
            }
            else
            {
                Clrbit(MainWindow::m_nAxisX_P2100,m_sDataSendOnlineCindex.row());
                Clrbit(MainWindow::m_nAxisX_P2101,m_sDataSendOnlineCindex.row());
            }

            QString sendData = QString("CLOSE P2100 = %1  P2101 = %2").arg(MainWindow::m_nAxisX_P2100).arg(MainWindow::m_nAxisX_P2101);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram");
            }
        }
    }

    if(m_bAxisDataSendFinishOnline_Z)
    {
        int m_nBit = 0;
        if(m_sDataSendOnlineCindex.row() == 0)
        {
            m_nBit = GET_BIT(MainWindow::m_nAxisZ_P2301,19);
        }
        else if(m_sDataSendOnlineCindex.row() < 20)
        {
            int nBit = m_sDataSendOnlineCindex.row() - 1;
            m_nBit = GET_BIT(MainWindow::m_nAxisZ_P2301,nBit);
        }
        else
        {
             m_nBit = GET_BIT(MainWindow::m_nAxisZ_P2301,m_sDataSendOnlineCindex.row());
        }
        if(m_nBit == 1)
        {
            m_bAxisDataSendFinishOnline_Z = false;
            if(m_sDataSendOnlineCindex.row() == 0)
            {
                Clrbit(MainWindow::m_nAxisZ_P2300,19);
                Clrbit(MainWindow::m_nAxisZ_P2301,19);
            }
            else if(m_sDataSendOnlineCindex.row() < 20)
            {
                int nBit = m_sDataSendOnlineCindex.row() - 1;
                Clrbit(MainWindow::m_nAxisZ_P2300,nBit);
                Clrbit(MainWindow::m_nAxisZ_P2301,nBit);
            }
            else
            {
                Clrbit(MainWindow::m_nAxisZ_P2300,m_sDataSendOnlineCindex.row());
                Clrbit(MainWindow::m_nAxisZ_P2301,m_sDataSendOnlineCindex.row());
            }

            QString sendData = QString("CLOSE P2300 = %1  P2301 = %2").arg(MainWindow::m_nAxisZ_P2300).arg(MainWindow::m_nAxisZ_P2301);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram");
            }
        }
    }
}

void Frm_Sys_Axis_Program::TimeStart()
{
    timer->start(200);
//    MotorParameterInit();
//    MainWindow::m_bSysAxisParameterInit = false;
    qDebug()<<"system_axis触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Sys_Axis_Program::TimeStop()
{
    timer->stop();
    qDebug()<<"system_axis触发线程停止";
    emit SendPromptInfo("");
}
void Frm_Sys_Axis_Program::MotorParameterInit()    //轴参数初始化
{
    QString sendData;
    sendData ="CLOSE P2099=0 P2101=0 P2301=0";
    if(MainWindow::PMAC_IsConnect)
    {
        emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram",0,100);  //发送参数初始化信号
    }
    return;
}

void Frm_Sys_Axis_Program::RecvData(QString RecvData)  //接收初始化数据
{
    if(RecvData == "100")   //初始化下发X轴重启参数数据
    {
        //读取X轴重启参数的数据，并下发至面板
        m_sysAxisProgram->beginGroup("P2102");
        QString m_P2102_value = m_sysAxisProgram->value("P2102_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2103");
        QString m_P2103_value = m_sysAxisProgram->value("P2103_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2116");
        QString m_P2116_value = m_sysAxisProgram->value("P2116_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2117");
        QString m_P2117_value = m_sysAxisProgram->value("P2117_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2118");
        QString m_P2118_value = m_sysAxisProgram->value("P2118_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2119");
        QString m_P2119_value = m_sysAxisProgram->value("P2119_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2120");
        QString m_P2120_value = m_sysAxisProgram->value("P2120_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P1040");
        QString m_P1040_value = m_sysAxisProgram->value("P1040_value").toString();
        m_sysAxisProgram->endGroup();

        QString m_P2100_value = "1032195";

        QString m_strSendDataAxisX = QString("P2102 = %1 P2103 = %2 P2116 = %3 P2117 = %4 P2118 = %5 P2119 = %6  P2120 = %7 P1040 = %8 P2100 = %9").arg(m_P2102_value)
                                     .arg(m_P2103_value).arg(m_P2116_value).arg(m_P2117_value).arg(m_P2118_value).arg(m_P2119_value).arg(m_P2120_value).arg(m_P1040_value).arg(m_P2100_value);

        emit SendData(m_strSendDataAxisX.toLatin1(),"PMAC_CommSysAxisProgram",0,200);  //发送参数初始化信号
    }
    else if(RecvData == "300")   //初始化下发Z轴重启参数数据
    {
        //读取X轴重启参数的数据，并下发至面板
        m_sysAxisProgram->beginGroup("P2302");
        QString m_P2302_value = m_sysAxisProgram->value("P2302_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2303");
        QString m_P2303_value = m_sysAxisProgram->value("P2303_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2316");
        QString m_P2316_value = m_sysAxisProgram->value("P2316_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2317");
        QString m_P2317_value = m_sysAxisProgram->value("P2317_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2318");
        QString m_P2318_value = m_sysAxisProgram->value("P2318_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2319");
        QString m_P2319_value = m_sysAxisProgram->value("P2319_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P2320");
        QString m_P2320_value = m_sysAxisProgram->value("P2320_value").toString();
        m_sysAxisProgram->endGroup();

        m_sysAxisProgram->beginGroup("P1042");
        QString m_P1042_value = m_sysAxisProgram->value("P1042_value").toString();
        m_sysAxisProgram->endGroup();

        QString m_P2300_value = "1032195";

        QString m_strSendDataAxisZ = QString("P2302 = %1 P2303 = %2 P2316 = %3 P2317 = %4 P2318 = %5 P2319 = %6  P2320 = %7 P1042 = %8 P2300 = %9").arg(m_P2302_value)
                                     .arg(m_P2303_value).arg(m_P2316_value).arg(m_P2317_value).arg(m_P2318_value).arg(m_P2319_value).arg(m_P2320_value).arg(m_P1042_value).arg(m_P2300_value);

        emit SendData(m_strSendDataAxisZ.toLatin1(),"PMAC_CommSysAxisProgram",0,300);  //发送参数初始化信号
    }
    else if(RecvData == "400")   //初始化下发重启参数数据结束信号
    {
        QString sendData;
        sendData ="CLOSE P2099=1 P2101=0 P2301=0";
        if(MainWindow::PMAC_IsConnect)
        {
            emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram",0,400);  //发送参数初始化信号
        }
    }
    else if(RecvData == "500")   //初始化下发重启参数数据结束信号,开始发送X轴不需要重启数据
    {
        // x轴Bit2位参数下发处理
        m_sysAxisProgram->beginGroup("P2104");
        QString m_P2104_value = m_sysAxisProgram->value("P2104_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,2);
        Clrbit(MainWindow::m_nAxisX_P2101,2);

        // x轴Bit3位参数下发处理
        m_sysAxisProgram->beginGroup("P2105");
        QString m_P2105_value = m_sysAxisProgram->value("P2105_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,3);
        Clrbit(MainWindow::m_nAxisX_P2101,3);

        // x轴Bit4位参数下发处理
        m_sysAxisProgram->beginGroup("P2106");
        QString m_P2106_value = m_sysAxisProgram->value("P2106_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,4);
        Clrbit(MainWindow::m_nAxisX_P2101,4);

        // x轴Bit5位参数下发处理
        m_sysAxisProgram->beginGroup("P2107");
        QString m_P2107_value = m_sysAxisProgram->value("P2107_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,5);
        Clrbit(MainWindow::m_nAxisX_P2101,5);

        // x轴Bit6位参数下发处理
        m_sysAxisProgram->beginGroup("P2108");
        QString m_P2108_value = m_sysAxisProgram->value("P2108_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,6);
        Clrbit(MainWindow::m_nAxisX_P2101,6);

        // x轴Bit7位参数下发处理
        m_sysAxisProgram->beginGroup("P2109");
        QString m_P2109_value = m_sysAxisProgram->value("P2109_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,7);
        Clrbit(MainWindow::m_nAxisX_P2101,7);

        // x轴Bit8位参数下发处理
        m_sysAxisProgram->beginGroup("P2110");
        QString m_P2110_value = m_sysAxisProgram->value("P2110_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,8);
        Clrbit(MainWindow::m_nAxisX_P2101,8);

        // x轴Bit9位参数下发处理
        m_sysAxisProgram->beginGroup("P2111");
        QString m_P2111_value = m_sysAxisProgram->value("P2111_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,9);
        Clrbit(MainWindow::m_nAxisX_P2101,9);

        // x轴Bit10位参数下发处理
        m_sysAxisProgram->beginGroup("P2112");
        QString m_P2112_value = m_sysAxisProgram->value("P2112_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,10);
        Clrbit(MainWindow::m_nAxisX_P2101,10);

        // x轴Bit11位参数下发处理
        m_sysAxisProgram->beginGroup("P2113");
        QString m_P2113_value = m_sysAxisProgram->value("P2113_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,11);
        Clrbit(MainWindow::m_nAxisX_P2101,11);

        // x轴Bit12位参数下发处理
        m_sysAxisProgram->beginGroup("P2114");
        QString m_P2114_value = m_sysAxisProgram->value("P2114_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,12);
        Clrbit(MainWindow::m_nAxisX_P2101,12);

        // x轴Bit13位参数下发处理
        m_sysAxisProgram->beginGroup("P2115");
        QString m_P2115_value = m_sysAxisProgram->value("P2115_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,13);
        Clrbit(MainWindow::m_nAxisX_P2101,13);

        // x轴Bit20位参数下发处理
        m_sysAxisProgram->beginGroup("P2121");
        QString m_P2121_value = m_sysAxisProgram->value("P2121_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,20);
        Clrbit(MainWindow::m_nAxisX_P2101,20);

        // x轴Bit21位参数下发处理
        m_sysAxisProgram->beginGroup("P2122");
        QString m_P2122_value = m_sysAxisProgram->value("P2122_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisX_P2100,21);
        Clrbit(MainWindow::m_nAxisX_P2101,21);

        QString m_strSendDataAxisX = QString("P2100 = %1 P2101 = %2 P2104 = %3 P2105 = %4 P2106 = %5 P2107 = %6  P2108 = %7 P2109 = %8 P2110 = %9 P2111 = %10 P2112 = %11 \
                                              P2113 = %12 P2114 = %13  P2115 = %14 P2121 = %15 P2122 = %16").arg(MainWindow::m_nAxisX_P2100).arg(MainWindow::m_nAxisX_P2101)
        .arg(m_P2104_value).arg(m_P2105_value).arg(m_P2106_value).arg(m_P2107_value).arg(m_P2108_value).arg(m_P2109_value).arg(m_P2110_value).arg(m_P2111_value).arg(m_P2112_value)
        .arg(m_P2113_value).arg(m_P2114_value).arg(m_P2115_value).arg(m_P2121_value).arg(m_P2122_value);

        emit SendData(m_strSendDataAxisX.toLatin1(),"PMAC_CommSysAxisProgram",0,500);  //发送参数初始化信号
    }
    else if(RecvData == "600")   //发送Z轴不需要重启数据
    {
        // Z轴Bit2位参数下发处理
        m_sysAxisProgram->beginGroup("P2304");
        QString m_P2304_value = m_sysAxisProgram->value("P2304_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,2);
        Clrbit(MainWindow::m_nAxisZ_P2301,2);

        // Z轴Bit3位参数下发处理
        m_sysAxisProgram->beginGroup("P2305");
        QString m_P2305_value = m_sysAxisProgram->value("P2305_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,3);
        Clrbit(MainWindow::m_nAxisZ_P2301,3);

        // Z轴Bit4位参数下发处理
        m_sysAxisProgram->beginGroup("P2306");
        QString m_P2306_value = m_sysAxisProgram->value("P2306_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,4);
        Clrbit(MainWindow::m_nAxisZ_P2301,4);

        // Z轴Bit5位参数下发处理
        m_sysAxisProgram->beginGroup("P2307");
        QString m_P2307_value = m_sysAxisProgram->value("P2307_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,5);
        Clrbit(MainWindow::m_nAxisZ_P2301,5);

        // Z轴Bit6位参数下发处理
        m_sysAxisProgram->beginGroup("P2308");
        QString m_P2308_value = m_sysAxisProgram->value("P2308_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,6);
        Clrbit(MainWindow::m_nAxisZ_P2301,6);

        // Z轴Bit7位参数下发处理
        m_sysAxisProgram->beginGroup("P2309");
        QString m_P2309_value = m_sysAxisProgram->value("P2309_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,7);
        Clrbit(MainWindow::m_nAxisZ_P2301,7);

        // Z轴Bit8位参数下发处理
        m_sysAxisProgram->beginGroup("P2310");
        QString m_P2310_value = m_sysAxisProgram->value("P2310_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,8);
        Clrbit(MainWindow::m_nAxisZ_P2301,8);

        // Z轴Bit9位参数下发处理
        m_sysAxisProgram->beginGroup("P2311");
        QString m_P2311_value = m_sysAxisProgram->value("P2311_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,9);
        Clrbit(MainWindow::m_nAxisZ_P2301,9);

        // Z轴Bit10位参数下发处理
        m_sysAxisProgram->beginGroup("P2312");
        QString m_P2312_value = m_sysAxisProgram->value("P2312_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,10);
        Clrbit(MainWindow::m_nAxisZ_P2301,10);

        // Z轴Bit11位参数下发处理
        m_sysAxisProgram->beginGroup("P2313");
        QString m_P2313_value = m_sysAxisProgram->value("P2313_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,11);
        Clrbit(MainWindow::m_nAxisZ_P2301,11);

        // Z轴Bit12位参数下发处理
        m_sysAxisProgram->beginGroup("P2314");
        QString m_P2314_value = m_sysAxisProgram->value("P2314_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,12);
        Clrbit(MainWindow::m_nAxisZ_P2301,12);

        // Z轴Bit13位参数下发处理
        m_sysAxisProgram->beginGroup("P2315");
        QString m_P2315_value = m_sysAxisProgram->value("P2315_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,13);
        Clrbit(MainWindow::m_nAxisZ_P2301,13);

        // Z轴Bit20位参数下发处理
        m_sysAxisProgram->beginGroup("P2321");
        QString m_P2321_value = m_sysAxisProgram->value("P2321_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,20);
        Clrbit(MainWindow::m_nAxisZ_P2301,20);

        // Z轴Bit21位参数下发处理
        m_sysAxisProgram->beginGroup("P2322");
        QString m_P2322_value = m_sysAxisProgram->value("P2322_value").toString();
        m_sysAxisProgram->endGroup();
        Setbit(MainWindow::m_nAxisZ_P2300,21);
        Clrbit(MainWindow::m_nAxisZ_P2301,21);

        QString m_strSendDataAxisZ = QString("P2300 = %1 P2301 = %2 P2304 = %3 P2305 = %4 P2306 = %5 P2307 = %6  P2308 = %7 P2309 = %8 P2310 = %9 P2311 = %10 P2312 = %11 \
                                              P2313 = %12 P2314 = %13  P2315 = %14 P2321 = %15 P2322 = %16").arg(MainWindow::m_nAxisZ_P2300).arg(MainWindow::m_nAxisZ_P2301)
        .arg(m_P2304_value).arg(m_P2305_value).arg(m_P2306_value).arg(m_P2307_value).arg(m_P2308_value).arg(m_P2309_value).arg(m_P2310_value).arg(m_P2311_value).arg(m_P2312_value)
        .arg(m_P2313_value).arg(m_P2314_value).arg(m_P2315_value).arg(m_P2321_value).arg(m_P2322_value);

        emit SendData(m_strSendDataAxisZ.toLatin1(),"PMAC_CommSysAxisProgram",0,600);  //发送参数初始化信号
    }
    else if(RecvData == "700")   //发送Z轴不需要重启数据
    {
        QString sendData;
        sendData ="CLOSE P2100=0 P2300=0 P2101=0 P2301=0";
        if(MainWindow::PMAC_IsConnect)
        {
            emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram",0,700);
        }
    }
    else if(RecvData == "10001")   //接收到轴参数下发成功信号，复位下发交互变量
    {
        if(!m_bAxisDataSendFinishOnline_X)
        {
            m_bAxisDataSendFinishOnline_X = true;
        }
    }
    else if(RecvData == "10003")   //接收到轴参数下发成功信号，复位下发交互变量
    {
        if(!m_bAxisDataSendFinishOnline_Z)
        {
            m_bAxisDataSendFinishOnline_Z = true;
        }
    }
    return;
}

void Frm_Sys_Axis_Program::SetPageBackground()  //设置页面背景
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

    ui->tableView->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    //    ui->tableView->verticalHeader()->setMinimumSectionSize(10);
    //    for(int i=0;i<model->rowCount();i++)
    //    {
    //      ui->tableView->verticalHeader()->resizeSection(i, fontMedium*2);
    //    }

    ui->tableView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->setStyleSheet(mediumFontStyle);
}

void Frm_Sys_Axis_Program::UpDataListData(int nMotorNumber)  //更新列表数据
{
    model->clear();
    //设置表头列名
    model->setHorizontalHeaderItem(0, new QStandardItem(QObject::tr("参数号")));
    model->setHorizontalHeaderItem(1, new QStandardItem(QObject::tr("参数名")));
    model->setHorizontalHeaderItem(2, new QStandardItem(QObject::tr("值")));
    model->setHorizontalHeaderItem(3, new QStandardItem(QObject::tr("单位")));
    //为表格控件设置数据模型
    ui->tableView->setModel(model);
    //设置表头信息居中
    ui->tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    //设置列宽
    ui->tableView->setColumnWidth(0,200);			//参数：列号，宽度
    ui->tableView->setColumnWidth(1,834);			//参数：列号，宽度
    ui->tableView->setColumnWidth(2,350);			//参数：列号，宽度
    ui->tableView->setColumnWidth(3,350);			//参数：列号，宽度

    //隐藏行头
    ui->tableView->verticalHeader()->hide();
    //设置表格选中时为整行选中
    //ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    //设置表格的单元可编辑
    ui->tableView->setEditTriggers(QAbstractItemView::CurrentChanged);
    //设置单选
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    //设置多选
    //ui->tableView->setSelectionMode(QAbstractItemView::MultiSelection);

    QString _number;
    QString _name;
    QString _type;
    QString _min;
    QString _max;
    QString _value;
    QString _unit;
    QString _mean;
    //往表格中添加数据
    for (int i = 1 ,j = 0; i < 24; i++,j++)
    {
        if(i == 1)   // 电机每毫米脉冲数（重启生效）  该参数与其它数据不同单独处理
        {
            if(nMotorNumber == 0)
            {
                m_sysAxisProgram->beginGroup(QString("P1040"));
                _number = "P1040";
                _name = m_sysAxisProgram->value(QString("P1040_name")).toString();
                _type = m_sysAxisProgram->value(QString("P1040_type")).toString();
                _min = m_sysAxisProgram->value(QString("P1040_min")).toString();
                _max = m_sysAxisProgram->value(QString("P1040_max")).toString();
                _value = m_sysAxisProgram->value(QString("P1040_value")).toString();
                _unit = m_sysAxisProgram->value(QString("P1040_unit")).toString();
                _mean = m_sysAxisProgram->value(QString("P1040_mean")).toString();
                m_sysAxisProgram->endGroup();
            }
            if(nMotorNumber == 1)
            {
                m_sysAxisProgram->beginGroup(QString("P1041"));
                _number = "P1041";
                _name = m_sysAxisProgram->value(QString("P1041_name")).toString();
                _type = m_sysAxisProgram->value(QString("P1041_type")).toString();
                _min = m_sysAxisProgram->value(QString("P1041_min")).toString();
                _max = m_sysAxisProgram->value(QString("P1041_max")).toString();
                _value = m_sysAxisProgram->value(QString("P1041_value")).toString();
                _unit = m_sysAxisProgram->value(QString("P1041_unit")).toString();
                _mean = m_sysAxisProgram->value(QString("P1041_mean")).toString();
                m_sysAxisProgram->endGroup();
            }
            if(nMotorNumber == 2)
            {
                m_sysAxisProgram->beginGroup(QString("P1042"));
                _number = "P1042";
                _name = m_sysAxisProgram->value(QString("P1042_name")).toString();
                _type = m_sysAxisProgram->value(QString("P1042_type")).toString();
                _min = m_sysAxisProgram->value(QString("P1042_min")).toString();
                _max = m_sysAxisProgram->value(QString("P1042_max")).toString();
                _value = m_sysAxisProgram->value(QString("P1042_value")).toString();
                _unit = m_sysAxisProgram->value(QString("P1042_unit")).toString();
                _mean = m_sysAxisProgram->value(QString("P1042_mean")).toString();
                m_sysAxisProgram->endGroup();
            }
            if(nMotorNumber == 3)
            {
                m_sysAxisProgram->beginGroup(QString("P1043"));
                _number = "P1043";
                _name = m_sysAxisProgram->value(QString("P1043_name")).toString();
                _type = m_sysAxisProgram->value(QString("P1043_type")).toString();
                _min = m_sysAxisProgram->value(QString("P1043_min")).toString();
                _max = m_sysAxisProgram->value(QString("P1043_max")).toString();
                _value = m_sysAxisProgram->value(QString("P1043_value")).toString();
                _unit = m_sysAxisProgram->value(QString("P1043_unit")).toString();
                _mean = m_sysAxisProgram->value(QString("P1043_mean")).toString();
                m_sysAxisProgram->endGroup();
            }

        }
        else if(i < 10)
        {
            m_sysAxisProgram->beginGroup(QString("P2%010%2").arg(nMotorNumber).arg(i));   //arg只能接受两位参数   %01 == %1
            _number = QString("P2%010%2").arg(nMotorNumber).arg(i);
            _name = m_sysAxisProgram->value(QString("P2%010%2_name").arg(nMotorNumber).arg(i)).toString();
            _type = m_sysAxisProgram->value(QString("P2%010%2_type").arg(nMotorNumber).arg(i)).toString();
            _min = m_sysAxisProgram->value(QString("P2%010%2_min").arg(nMotorNumber).arg(i)).toString();
            _max = m_sysAxisProgram->value(QString("P2%010%2_max").arg(nMotorNumber).arg(i)).toString();
            _value = m_sysAxisProgram->value(QString("P2%010%2_value").arg(nMotorNumber).arg(i)).toString();
            _unit = m_sysAxisProgram->value(QString("P2%010%2_unit").arg(nMotorNumber).arg(i)).toString();
            _mean = m_sysAxisProgram->value(QString("P2%010%2_mean").arg(nMotorNumber).arg(i)).toString();
            m_sysAxisProgram->endGroup();
        }
        else if(i < 100)
        {
            m_sysAxisProgram->beginGroup(QString("P2%01%2").arg(nMotorNumber).arg(i));   //arg只能接受两位参数   %01 == %1
            _number = QString("P2%01%2").arg(nMotorNumber).arg(i);
            _name = m_sysAxisProgram->value(QString("P2%01%2_name").arg(nMotorNumber).arg(i)).toString();
            _type = m_sysAxisProgram->value(QString("P2%01%2_type").arg(nMotorNumber).arg(i)).toString();
            _min = m_sysAxisProgram->value(QString("P2%01%2_min").arg(nMotorNumber).arg(i)).toString();
            _max = m_sysAxisProgram->value(QString("P2%01%2_max").arg(nMotorNumber).arg(i)).toString();
            _value = m_sysAxisProgram->value(QString("P2%01%2_value").arg(nMotorNumber).arg(i)).toString();
            _unit = m_sysAxisProgram->value(QString("P2%01%2_unit").arg(nMotorNumber).arg(i)).toString();
            _mean = m_sysAxisProgram->value(QString("P2%01%2_mean").arg(nMotorNumber).arg(i)).toString();
            m_sysAxisProgram->endGroup();
        }

        model->setItem(j, 0, new QStandardItem(_number));
        model->setItem(j, 1, new QStandardItem(_name));
        model->setItem(j, 2, new QStandardItem(_value));
        model->setItem(j, 3, new QStandardItem(_unit));
        model->item(j,0)->setEditable(false);
        model->item(j,1)->setEditable(false);
        model->item(j,3)->setEditable(false);

    }

}

void Frm_Sys_Axis_Program::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        QModelIndex cindex=  ui->tableView->currentIndex();
        if(cindex.column() == 2)
        {
            DownloadCurrentData();
        }
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Sys_Axis_Program::DownloadCurrentData()   //下载当前数据
{
    QString sendData;
    QString _number;
    QString _value;
    m_sDataSendOnlineCindex =  ui->tableView->currentIndex();
    QModelIndex pindex;
    pindex = model->index(m_sDataSendOnlineCindex.row(),2);
    _value = model->data(pindex).toString();
    if(_value.isEmpty())
    {
        emit SendPromptInfo("写入数据不能为空");
        return;
    }

    QByteArray btr = _value.toLatin1();
    for(int i = 0;i<btr.size();i++)
    {
        if(btr[i]<'0' || btr[i]>'9')
        {
            emit SendPromptInfo("写入失败,只能输入数字0~9");
            return;
        }
    }

    pindex = model->index(m_sDataSendOnlineCindex.row(),0);
    _number = model->data(pindex).toString();
    m_sysAxisProgram->beginGroup(_number);
    QString _name = m_sysAxisProgram->value(QString("%1_name").arg(_number)).toString();

    QString _unit = m_sysAxisProgram->value(QString("%1_unit").arg(_number)).toString();
    if(_unit == "double")
    {
        double _min = m_sysAxisProgram->value(QString("%1_min").arg(_number)).toDouble();
        double _max = m_sysAxisProgram->value(QString("%1_max").arg(_number)).toDouble();

        if(_value.toDouble() < _min || _value.toDouble() > _max)
        {
            emit SendPromptInfo("写入数据超过范围，写入失败，请确认后输入");
            return;
        }
    }
    else
    {
        int _min = m_sysAxisProgram->value(QString("%1_min").arg(_number)).toInt();
        int _max = m_sysAxisProgram->value(QString("%1_max").arg(_number)).toInt();
        if(_value.toInt() < _min || _value.toInt() > _max)
        {
            emit SendPromptInfo("写入数据超过范围，写入失败，请确认后输入");
            return;
        }
    }


    m_sysAxisProgram->endGroup();

    if(_name.indexOf("重启生效") > -1)
    {
        m_sysAxisProgram->beginGroup(_number);
        m_sysAxisProgram->setValue(QString("%1_value").arg(_number),_value);
        m_sysAxisProgram->endGroup();
    }
    else
    {
        if(m_nMotorNumber == 1)  //X轴下发在线参数
        {
            if(m_sDataSendOnlineCindex.row() == 0)
            {
                Setbit(MainWindow::m_nAxisX_P2100,19);
                Clrbit(MainWindow::m_nAxisX_P2101,19);
            }
            else if(m_sDataSendOnlineCindex.row() < 20)
            {
                int nBit = m_sDataSendOnlineCindex.row() - 1;
                Setbit(MainWindow::m_nAxisX_P2100,nBit);
                Clrbit(MainWindow::m_nAxisX_P2101,nBit);
            }
            else
            {
                Setbit(MainWindow::m_nAxisX_P2100,m_sDataSendOnlineCindex.row());
                Clrbit(MainWindow::m_nAxisX_P2101,m_sDataSendOnlineCindex.row());
            }

            sendData = QString("CLOSE P2100 = %1  P2101 = %2  %3 = %4").arg(MainWindow::m_nAxisX_P2100).arg(MainWindow::m_nAxisX_P2101).arg(_number).arg(_value);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram",0,10001);
                m_sysAxisProgram->beginGroup(_number);
                m_sysAxisProgram->setValue(QString("%1_value").arg(_number),_value);
                m_sysAxisProgram->endGroup();
            }
        }
        else if(m_nMotorNumber == 3) //Z轴下发在线参数
        {
            if(m_sDataSendOnlineCindex.row() == 0)
            {
                Setbit(MainWindow::m_nAxisZ_P2300,19);
                Clrbit(MainWindow::m_nAxisZ_P2301,19);
            }
            else if(m_sDataSendOnlineCindex.row() < 20)
            {
                int nBit = m_sDataSendOnlineCindex.row() - 1;
                Setbit(MainWindow::m_nAxisZ_P2300,nBit);
                Clrbit(MainWindow::m_nAxisZ_P2301,nBit);
            }
            else
            {
                Setbit(MainWindow::m_nAxisZ_P2300,m_sDataSendOnlineCindex.row());
                Clrbit(MainWindow::m_nAxisZ_P2301,m_sDataSendOnlineCindex.row());
            }

            sendData = QString("CLOSE P2100 = %1  P2101 = %2  %3 = %4").arg(MainWindow::m_nAxisX_P2100).arg(MainWindow::m_nAxisX_P2101).arg(_number).arg(_value);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram",0,10003);
                m_sysAxisProgram->beginGroup(_number);
                m_sysAxisProgram->setValue(QString("%1_value").arg(_number),_value);
                m_sysAxisProgram->endGroup();
            }
        }

    }
    return;
}
