

#include "frm_sys_data_collection.h"
#include "ui_frm_sys_data_collection.h"

Frm_Sys_Data_Collection::Frm_Sys_Data_Collection(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Data_Collection)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysMainAxisP =new QSettings("./system/SysMainAxisParam.ini",QSettings::IniFormat);
    m_sysMainAxisP->setIniCodec("utf-8");
    UpDataListData(4);
    SetPageBackground();
}

Frm_Sys_Data_Collection::~Frm_Sys_Data_Collection()
{
    delete ui;
}

void Frm_Sys_Data_Collection::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");

    if(btnName == "工件主轴")
    {
        m_nMotorNumber = 4;
        UpDataListData(4);
    }

    if(btnName == "刀具主轴1")
    {
        m_nMotorNumber = 5;
        UpDataListData(5);
    }

    if(btnName == "刀具主轴2")
    {
        m_nMotorNumber = 6;
        UpDataListData(6);
    }

    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_Data_Collection::StateRefresh()
{
}

void Frm_Sys_Data_Collection::TimeStart()
{
    timer->start(200);
    qDebug()<<"system_data触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Sys_Data_Collection::TimeStop()
{
    timer->stop();
    qDebug()<<"system_data触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Sys_Data_Collection::RecvData(QString RecvData)
{
    if(RecvData == "100")   //初始化下发工件主轴重启参数数据
    {
        //读取X轴重启参数的数据，并下发至面板
        m_sysMainAxisP->beginGroup("P2405");
        QString m_P2405_value = m_sysMainAxisP->value("P2405_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2406");
        QString m_P2406_value = m_sysMainAxisP->value("P2406_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2407");
        QString m_P2407_value = m_sysMainAxisP->value("P2407_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2408");
        QString m_P2408_value = m_sysMainAxisP->value("P2408_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2409");
        QString m_P2409_value = m_sysMainAxisP->value("P2409_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2410");
        QString m_P2410_value = m_sysMainAxisP->value("P2410_value").toString();
        m_sysMainAxisP->endGroup();

        QString m_P2400_value = "2016";

        QString m_strSendDataMainAxis = QString("P2405 = %1 P2406 = %2 P2407 = %3 P2408 = %4 P2409 = %5 P2410 = %6  P2400 = %7").arg(m_P2405_value)
                                     .arg(m_P2406_value).arg(m_P2407_value).arg(m_P2408_value).arg(m_P2409_value).arg(m_P2410_value).arg(m_P2400_value);

        emit SendData(m_strSendDataMainAxis.toLatin1(),"PMAC_CommSysDataCollection",0,200);  //发送参数初始化信号
    }
    else if(RecvData == "200")   //初始化下发刀具主轴1重启参数数据
    {
        //读取X轴重启参数的数据，并下发至面板
        m_sysMainAxisP->beginGroup("P2505");
        QString m_P2505_value = m_sysMainAxisP->value("P2505_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2506");
        QString m_P2506_value = m_sysMainAxisP->value("P2506_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2507");
        QString m_P2507_value = m_sysMainAxisP->value("P2507_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2508");
        QString m_P2508_value = m_sysMainAxisP->value("P2508_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2509");
        QString m_P2509_value = m_sysMainAxisP->value("P2509_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2510");
        QString m_P2510_value = m_sysMainAxisP->value("P2510_value").toString();
        m_sysMainAxisP->endGroup();

        QString m_P2500_value = "2016";

        QString m_strSendDataMainAxis = QString("P2505 = %1 P2506 = %2 P2507 = %3 P2508 = %4 P2509 = %5 P2510 = %6  P2500 = %7").arg(m_P2505_value)
                                     .arg(m_P2506_value).arg(m_P2507_value).arg(m_P2508_value).arg(m_P2509_value).arg(m_P2510_value).arg(m_P2500_value);

        emit SendData(m_strSendDataMainAxis.toLatin1(),"PMAC_CommSysDataCollection",0,300);  //发送参数初始化信号
    }
    else if(RecvData == "300")   //初始化下发刀具主轴2重启参数数据
    {
        //读取X轴重启参数的数据，并下发至面板
        m_sysMainAxisP->beginGroup("P2605");
        QString m_P2605_value = m_sysMainAxisP->value("P2605_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2606");
        QString m_P2606_value = m_sysMainAxisP->value("P2606_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2607");
        QString m_P2607_value = m_sysMainAxisP->value("P2607_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2608");
        QString m_P2608_value = m_sysMainAxisP->value("P2608_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2609");
        QString m_P2609_value = m_sysMainAxisP->value("P2609_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2610");
        QString m_P2610_value = m_sysMainAxisP->value("P2610_value").toString();
        m_sysMainAxisP->endGroup();

        QString m_P2600_value = "2016";

        QString m_strSendDataMainAxis = QString("P2605 = %1 P2606 = %2 P2607 = %3 P2608 = %4 P2609 = %5 P2610 = %6  P2600 = %7").arg(m_P2605_value)
                                     .arg(m_P2606_value).arg(m_P2607_value).arg(m_P2608_value).arg(m_P2609_value).arg(m_P2610_value).arg(m_P2600_value);

        emit SendData(m_strSendDataMainAxis.toLatin1(),"PMAC_CommSysDataCollection",0,400);  //发送参数初始化信号
    }
    else if(RecvData == "400")   //初始化下发重启参数数据结束信号
    {
        QString sendData;
        sendData ="CLOSE P2099=1 P2101=0 P2301=0";
        if(MainWindow::PMAC_IsConnect)
        {
            emit SendData(sendData.toLatin1(),"PMAC_CommSysAxisProgram",0,500);  //发送参数初始化信号
        }
    }
    else if(RecvData == "500")   //初始化下发重启参数数据结束信号,开始发送工件主轴不需要重启数据
    {
        // x轴Bit2位参数下发处理
        m_sysMainAxisP->beginGroup("P2402");
        QString m_P2402_value = m_sysMainAxisP->value("P2402_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2403");
        QString m_P2403_value = m_sysMainAxisP->value("P2403_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2404");
        QString m_P2404_value = m_sysMainAxisP->value("P2404_value").toString();
        m_sysMainAxisP->endGroup();

        QString m_P2400_value = "28";

        QString m_strSendDataMainAxis = QString("P2402 = %1 P2403 = %2 P2404 = %3 P2400 = %7").arg(m_P2402_value)
                                     .arg(m_P2403_value).arg(m_P2404_value).arg(m_P2400_value);

        emit SendData(m_strSendDataMainAxis.toLatin1(),"PMAC_CommSysDataCollection",0,600);  //发送参数初始化信号
    }
    else if(RecvData == "600")   //发送Z轴不需要重启数据
    {
        // Z轴Bit2位参数下发处理
        m_sysMainAxisP->beginGroup("P2502");
        QString m_P2502_value = m_sysMainAxisP->value("P2502_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2503");
        QString m_P2503_value = m_sysMainAxisP->value("P2503_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2504");
        QString m_P2504_value = m_sysMainAxisP->value("P2504_value").toString();
        m_sysMainAxisP->endGroup();

        QString m_P2500_value = "28";

        QString m_strSendDataMainAxis = QString("P2502 = %1 P2503 = %2 P2504 = %3 P2500 = %7").arg(m_P2502_value)
                                     .arg(m_P2503_value).arg(m_P2504_value).arg(m_P2500_value);

        emit SendData(m_strSendDataMainAxis.toLatin1(),"PMAC_CommSysDataCollection",0,700);  //发送参数初始化信号
    }
    else if(RecvData == "700")   //发送Z轴不需要重启数据
    {
        m_sysMainAxisP->beginGroup("P2602");
        QString m_P2602_value = m_sysMainAxisP->value("P2602_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2603");
        QString m_P2603_value = m_sysMainAxisP->value("P2603_value").toString();
        m_sysMainAxisP->endGroup();

        m_sysMainAxisP->beginGroup("P2604");
        QString m_P2604_value = m_sysMainAxisP->value("P2604_value").toString();
        m_sysMainAxisP->endGroup();

        QString m_P2600_value = "28";

        QString m_strSendDataMainAxis = QString("P2602 = %1 P2603 = %2 P2604 = %3 P2600 = %7").arg(m_P2602_value)
                                     .arg(m_P2603_value).arg(m_P2604_value).arg(m_P2600_value);

        emit SendData(m_strSendDataMainAxis.toLatin1(),"PMAC_CommSysDataCollection",0,800);  //发送参数初始化信号
    }
    else if(RecvData == "800")
    {
        QString sendData;
        sendData ="CLOSE P2400=0 P2500=0 P2600=0 P2401=0 P2501=0 P2601=0";
        if(MainWindow::PMAC_IsConnect)
        {
            emit SendData(sendData.toLatin1(),"PMAC_CommSysDataCollection",0,900);
        }
    }
    else if(RecvData == "10004")   //接收到轴参数下发成功信号，复位下发交互变量
    {
//        if(!m_bAxisDataSendFinishOnline_X)
//        {
//            m_bAxisDataSendFinishOnline_X = true;
//        }
    }
    else if(RecvData == "10005")   //接收到轴参数下发成功信号，复位下发交互变量
    {
//        if(!m_bAxisDataSendFinishOnline_Z)
//        {
//            m_bAxisDataSendFinishOnline_Z = true;
//        }
    }
    else if(RecvData == "10006")   //接收到轴参数下发成功信号，复位下发交互变量
    {
//        if(!m_bAxisDataSendFinishOnline_Z)
//        {
//            m_bAxisDataSendFinishOnline_Z = true;
//        }
    }

    return;
}

void Frm_Sys_Data_Collection::MotorParameterInit()
{
    QString sendData;
    sendData ="CLOSE P2400=0 P2401=0 P2500=0 P2501=0 P2600=0 P2601=0";
    if(MainWindow::PMAC_IsConnect)
    {
        emit SendData(sendData.toLatin1(),"PMAC_CommSysDataCollection",0,100);  //发送参数初始化信号
    }
    return;
}

void Frm_Sys_Data_Collection::SetPageBackground()  //设置页面背景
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

void Frm_Sys_Data_Collection::UpDataListData(int nMotorNumber)  //添加列表数据
{
    model = new QStandardItemModel();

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
    for (int i = 2 ,j = 0; i < 11; i++,j++)
    {
        if(i < 10)
        {
            m_sysMainAxisP->beginGroup(QString("P2%010%2").arg(nMotorNumber).arg(i));   //arg只能接受两位参数   %01 == %1
            _number = QString("P2%010%2").arg(nMotorNumber).arg(i);
            _name = m_sysMainAxisP->value(QString("P2%010%2_name").arg(nMotorNumber).arg(i)).toString();
            _type = m_sysMainAxisP->value(QString("P2%010%2_type").arg(nMotorNumber).arg(i)).toString();
            _min = m_sysMainAxisP->value(QString("P2%010%2_min").arg(nMotorNumber).arg(i)).toString();
            _max = m_sysMainAxisP->value(QString("P2%010%2_max").arg(nMotorNumber).arg(i)).toString();
            _value = m_sysMainAxisP->value(QString("P2%010%2_value").arg(nMotorNumber).arg(i)).toString();
            _unit = m_sysMainAxisP->value(QString("P2%010%2_unit").arg(nMotorNumber).arg(i)).toString();
            _mean = m_sysMainAxisP->value(QString("P2%010%2_mean").arg(nMotorNumber).arg(i)).toString();
            m_sysMainAxisP->endGroup();
        }
        else if(i < 100)
        {
            m_sysMainAxisP->beginGroup(QString("P2%01%2").arg(nMotorNumber).arg(i));   //arg只能接受两位参数   %01 == %1
            _number = QString("P2%01%2").arg(nMotorNumber).arg(i);
            _name = m_sysMainAxisP->value(QString("P2%01%2_name").arg(nMotorNumber).arg(i)).toString();
            _type = m_sysMainAxisP->value(QString("P2%01%2_type").arg(nMotorNumber).arg(i)).toString();
            _min = m_sysMainAxisP->value(QString("P2%01%2_min").arg(nMotorNumber).arg(i)).toString();
            _max = m_sysMainAxisP->value(QString("P2%01%2_max").arg(nMotorNumber).arg(i)).toString();
            _value = m_sysMainAxisP->value(QString("P2%01%2_value").arg(nMotorNumber).arg(i)).toString();
            _unit = m_sysMainAxisP->value(QString("P2%01%2_unit").arg(nMotorNumber).arg(i)).toString();
            _mean = m_sysMainAxisP->value(QString("P2%01%2_mean").arg(nMotorNumber).arg(i)).toString();
            m_sysMainAxisP->endGroup();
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

void Frm_Sys_Data_Collection::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        DownloadCurrentData();
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Sys_Data_Collection::DownloadCurrentData()   //下载当前数据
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
    m_sysMainAxisP->beginGroup(_number);
    QString _name = m_sysMainAxisP->value(QString("%1_name").arg(_number)).toString();

    QString _unit = m_sysMainAxisP->value(QString("%1_unit").arg(_number)).toString();
    if(_unit == "double")
    {
        double _min = m_sysMainAxisP->value(QString("%1_min").arg(_number)).toDouble();
        double _max = m_sysMainAxisP->value(QString("%1_max").arg(_number)).toDouble();

        if(_value.toDouble() < _min || _value.toDouble() > _max)
        {
            emit SendPromptInfo("写入数据超过范围，写入失败，请确认后输入");
            return;
        }
    }
    else
    {
        int _min = m_sysMainAxisP->value(QString("%1_min").arg(_number)).toInt();
        int _max = m_sysMainAxisP->value(QString("%1_max").arg(_number)).toInt();
        if(_value.toInt() < _min || _value.toInt() > _max)
        {
            emit SendPromptInfo("写入数据超过范围，写入失败，请确认后输入");
            return;
        }
    }


    m_sysMainAxisP->endGroup();

    if(_name.indexOf("重启生效") > -1)
    {
        m_sysMainAxisP->beginGroup(_number);
        m_sysMainAxisP->setValue(QString("%1_value").arg(_number),_value);
        m_sysMainAxisP->endGroup();
    }
    else
    {
        if(m_nMotorNumber == 4)  //工件主轴下发在线参数
        {

            if(m_sDataSendOnlineCindex.row() < 11)
            {
                int nBit = m_sDataSendOnlineCindex.row() - 1;
                Setbit(MainWindow::m_nMainAxis_P2400,nBit);
                Clrbit(MainWindow::m_nMainAxis_P2401,nBit);
            }
            else
            {
                Setbit(MainWindow::m_nMainAxis_P2400,m_sDataSendOnlineCindex.row());
                Clrbit(MainWindow::m_nMainAxis_P2401,m_sDataSendOnlineCindex.row());
            }

            sendData = QString("CLOSE P2400 = %1  P2401 = %2  %3 = %4").arg(MainWindow::m_nMainAxis_P2400).arg(MainWindow::m_nMainAxis_P2401).arg(_number).arg(_value);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysDataCollection",0,10004);
                m_sysMainAxisP->beginGroup(_number);
                m_sysMainAxisP->setValue(QString("%1_value").arg(_number),_value);
                m_sysMainAxisP->endGroup();
            }
        }
        else if(m_nMotorNumber == 5) //刀具主轴1下发在线参数
        {
            if(m_sDataSendOnlineCindex.row() < 11)
            {
                int nBit = m_sDataSendOnlineCindex.row() - 1;
                Setbit(MainWindow::m_nMainAxis_P2500,nBit);
                Clrbit(MainWindow::m_nMainAxis_P2501,nBit);
            }
            else
            {
                Setbit(MainWindow::m_nMainAxis_P2500,m_sDataSendOnlineCindex.row());
                Clrbit(MainWindow::m_nMainAxis_P2501,m_sDataSendOnlineCindex.row());
            }

            sendData = QString("CLOSE P2500 = %1  P2501 = %2  %3 = %4").arg(MainWindow::m_nMainAxis_P2500).arg(MainWindow::m_nMainAxis_P2501).arg(_number).arg(_value);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysDataCollection",0,10005);
                m_sysMainAxisP->beginGroup(_number);
                m_sysMainAxisP->setValue(QString("%1_value").arg(_number),_value);
                m_sysMainAxisP->endGroup();
            }
        }
        else if(m_nMotorNumber == 6) //刀具主轴2下发在线参数
        {
            if(m_sDataSendOnlineCindex.row() < 11)
            {
                int nBit = m_sDataSendOnlineCindex.row() - 1;
                Setbit(MainWindow::m_nMainAxis_P2600,nBit);
                Clrbit(MainWindow::m_nMainAxis_P2601,nBit);
            }
            else
            {
                Setbit(MainWindow::m_nMainAxis_P2600,m_sDataSendOnlineCindex.row());
                Clrbit(MainWindow::m_nMainAxis_P2601,m_sDataSendOnlineCindex.row());
            }

            sendData = QString("CLOSE P2600 = %1  P2601 = %2  %3 = %4").arg(MainWindow::m_nMainAxis_P2600).arg(MainWindow::m_nMainAxis_P2601).arg(_number).arg(_value);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysDataCollection",0,10006);
                m_sysMainAxisP->beginGroup(_number);
                m_sysMainAxisP->setValue(QString("%1_value").arg(_number),_value);
                m_sysMainAxisP->endGroup();
            }
        }

    }
    return;
}
