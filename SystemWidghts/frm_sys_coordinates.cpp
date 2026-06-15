#include "frm_sys_coordinates.h"
#include "ui_frm_sys_coordinates.h"

Frm_Sys_Coordinates::Frm_Sys_Coordinates(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Coordinates)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysCoordinates =new QSettings("./system/SysCoordinates.ini",QSettings::IniFormat);
    m_sysCoordinates->setIniCodec("utf-8");
    UpDataListData();
    SetPageBackground();
}

Frm_Sys_Coordinates::~Frm_Sys_Coordinates()
{
    delete ui;
}

void Frm_Sys_Coordinates::SelectButtonSlot(QString btnName)
{
    if(btnName == "初始化")
    {
//        MainWindow::m_bSysAxisParameterInit = true;
        CoordinatesParameterInit();
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_Coordinates::StateRefresh()
{
    if(m_bCoordinatesDataSendFinishOnline)
    {
        int m_nBit = 0;
        m_nBit = GET_BIT(MainWindow::m_nCoordinates_P2801,m_sDataSendOnlineCindex.row());
        if(m_nBit == 1)
        {
            m_bCoordinatesDataSendFinishOnline = false;
            Clrbit(MainWindow::m_nCoordinates_P2800,m_sDataSendOnlineCindex.row());
            Clrbit(MainWindow::m_nCoordinates_P2801,m_sDataSendOnlineCindex.row());
            QString sendData = QString("CLOSE P2800 = %1  P2801 = %2").arg(MainWindow::m_nCoordinates_P2800).arg(MainWindow::m_nCoordinates_P2801);
            if(MainWindow::PMAC_IsConnect)
            {
                emit SendData(sendData.toLatin1(),"PMAC_CommSysCoordinates");
            }
        }
    }
}

void Frm_Sys_Coordinates::TimeStart()
{
    timer->start(200);
    qDebug()<<"system_coord触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Sys_Coordinates::TimeStop()
{
    timer->stop();
    qDebug()<<"system_coord触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Sys_Coordinates::SetPageBackground()  //设置页面背景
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

void Frm_Sys_Coordinates::CoordinatesParameterInit()    //坐标系参数初始化
{
    // 坐标系轴Bit0位参数下发处理
    m_sysCoordinates->beginGroup("P2802");
    QString m_P2802_value = m_sysCoordinates->value("P2802_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,0);
    Clrbit(MainWindow::m_nCoordinates_P2801,0);

    // 坐标系轴Bit1位参数下发处理
    m_sysCoordinates->beginGroup("P2803");
    QString m_P2803_value = m_sysCoordinates->value("P2803_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,1);
    Clrbit(MainWindow::m_nCoordinates_P2801,1);

    // 坐标系轴Bit2位参数下发处理
    m_sysCoordinates->beginGroup("P2804");
    QString m_P2804_value = m_sysCoordinates->value("P2804_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,2);
    Clrbit(MainWindow::m_nCoordinates_P2801,2);

    // 坐标系轴Bit3位参数下发处理
    m_sysCoordinates->beginGroup("P2805");
    QString m_P2805_value = m_sysCoordinates->value("P2806_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,3);
    Clrbit(MainWindow::m_nCoordinates_P2801,3);

    // 坐标系轴Bit4位参数下发处理
    m_sysCoordinates->beginGroup("P2806");
    QString m_P2806_value = m_sysCoordinates->value("P2806_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,4);
    Clrbit(MainWindow::m_nCoordinates_P2801,4);

    // 坐标系轴Bit5位参数下发处理
    m_sysCoordinates->beginGroup("P2807");
    QString m_P2807_value = m_sysCoordinates->value("P2807_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,5);
    Clrbit(MainWindow::m_nCoordinates_P2801,5);

    // 坐标系轴Bit6位参数下发处理
    m_sysCoordinates->beginGroup("P2808");
    QString m_P2808_value = m_sysCoordinates->value("P2808_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,6);
    Clrbit(MainWindow::m_nCoordinates_P2801,6);

    // 坐标系轴Bit7位参数下发处理
    m_sysCoordinates->beginGroup("P2809");
    QString m_P2809_value = m_sysCoordinates->value("P2809_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,7);
    Clrbit(MainWindow::m_nCoordinates_P2801,7);

    // 坐标系轴Bit8位参数下发处理
    m_sysCoordinates->beginGroup("P2810");
    QString m_P2810_value = m_sysCoordinates->value("P2810_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,8);
    Clrbit(MainWindow::m_nCoordinates_P2801,8);

    // 坐标系轴Bit9位参数下发处理
    m_sysCoordinates->beginGroup("P2811");
    QString m_P2811_value = m_sysCoordinates->value("P2811_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,9);
    Clrbit(MainWindow::m_nCoordinates_P2801,9);

    // 坐标系轴Bit10位参数下发处理
    m_sysCoordinates->beginGroup("P2812");
    QString m_P2812_value = m_sysCoordinates->value("P2812_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,10);
    Clrbit(MainWindow::m_nCoordinates_P2801,10);

    // 坐标系轴Bit11位参数下发处理
    m_sysCoordinates->beginGroup("P2813");
    QString m_P2813_value = m_sysCoordinates->value("P2813_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,11);
    Clrbit(MainWindow::m_nCoordinates_P2801,11);

    // 坐标系轴Bit12位参数下发处理
    m_sysCoordinates->beginGroup("P2814");
    QString m_P2814_value = m_sysCoordinates->value("P2814_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,12);
    Clrbit(MainWindow::m_nCoordinates_P2801,12);

    // 坐标系轴Bit13位参数下发处理
    m_sysCoordinates->beginGroup("P2815");
    QString m_P2815_value = m_sysCoordinates->value("P2815_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,13);
    Clrbit(MainWindow::m_nCoordinates_P2801,13);

    // 坐标系轴Bit14位参数下发处理
    m_sysCoordinates->beginGroup("P2816");
    QString m_P2816_value = m_sysCoordinates->value("P2816_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,14);
    Clrbit(MainWindow::m_nCoordinates_P2801,14);

    // 坐标系轴Bit15位参数下发处理
    m_sysCoordinates->beginGroup("P2817");
    QString m_P2817_value = m_sysCoordinates->value("P2817_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,15);
    Clrbit(MainWindow::m_nCoordinates_P2801,15);

    // 坐标系轴Bit16位参数下发处理
    m_sysCoordinates->beginGroup("P2818");
    QString m_P2818_value = m_sysCoordinates->value("P2818_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,16);
    Clrbit(MainWindow::m_nCoordinates_P2801,16);

    // 坐标系轴Bit17位参数下发处理
    m_sysCoordinates->beginGroup("P2819");
    QString m_P2819_value = m_sysCoordinates->value("P2819_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,17);
    Clrbit(MainWindow::m_nCoordinates_P2801,17);

    // 坐标系轴Bit18位参数下发处理
    m_sysCoordinates->beginGroup("P2820");
    QString m_P2820_value = m_sysCoordinates->value("P2820_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,18);
    Clrbit(MainWindow::m_nCoordinates_P2801,18);

    // 坐标系轴Bit19位参数下发处理
    m_sysCoordinates->beginGroup("P2821");
    QString m_P2821_value = m_sysCoordinates->value("P2821_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,19);
    Clrbit(MainWindow::m_nCoordinates_P2801,19);

    // 坐标系轴Bit20位参数下发处理
    m_sysCoordinates->beginGroup("P2822");
    QString m_P2822_value = m_sysCoordinates->value("P2822_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,20);
    Clrbit(MainWindow::m_nCoordinates_P2801,20);

    // 坐标系轴Bit21位参数下发处理
    m_sysCoordinates->beginGroup("P2823");
    QString m_P2823_value = m_sysCoordinates->value("P2823_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,21);
    Clrbit(MainWindow::m_nCoordinates_P2801,21);

    // 坐标系轴Bit22位参数下发处理
    m_sysCoordinates->beginGroup("P2824");
    QString m_P2824_value = m_sysCoordinates->value("P2824_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,22);
    Clrbit(MainWindow::m_nCoordinates_P2801,22);

    // 坐标系轴Bit23位参数下发处理
    m_sysCoordinates->beginGroup("P2825");
    QString m_P2825_value = m_sysCoordinates->value("P2825_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,23);
    Clrbit(MainWindow::m_nCoordinates_P2801,23);

    // 坐标系轴Bit24位参数下发处理
    m_sysCoordinates->beginGroup("P2826");
    QString m_P2826_value = m_sysCoordinates->value("P2826_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,24);
    Clrbit(MainWindow::m_nCoordinates_P2801,24);

    // 坐标系轴Bit25位参数下发处理
    m_sysCoordinates->beginGroup("P2827");
    QString m_P2827_value = m_sysCoordinates->value("P2827_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,25);
    Clrbit(MainWindow::m_nCoordinates_P2801,25);

    // 坐标系轴Bit26位参数下发处理
    m_sysCoordinates->beginGroup("P2828");
    QString m_P2828_value = m_sysCoordinates->value("P2828_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,26);
    Clrbit(MainWindow::m_nCoordinates_P2801,26);

    // 坐标系轴Bit27位参数下发处理
    m_sysCoordinates->beginGroup("P2829");
    QString m_P2829_value = m_sysCoordinates->value("P2829_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,27);
    Clrbit(MainWindow::m_nCoordinates_P2801,27);

    // 坐标系轴Bit28位参数下发处理
    m_sysCoordinates->beginGroup("P2830");
    QString m_P2830_value = m_sysCoordinates->value("P2830_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,28);
    Clrbit(MainWindow::m_nCoordinates_P2801,28);

    // 坐标系轴Bit29位参数下发处理
    m_sysCoordinates->beginGroup("P2831");
    QString m_P2831_value = m_sysCoordinates->value("P2831_value").toString();
    m_sysCoordinates->endGroup();
    Setbit(MainWindow::m_nCoordinates_P2800,29);
    Clrbit(MainWindow::m_nCoordinates_P2801,29);


    QString m_strSendData = QString("P2800 = %1 P2801 = %2 \
                                     P2802 = %3 P2803 = %4 P2804 = %5 P2805 = %6  P2806 = %7 P2807 = %8 P2808 = %9 P2809 = %10 P2810 = %11 P2811 = %12 \
                                     P2812 = %13 P2813 = %14 P2814 = %15 P2815 = %16 P2816 = %17 P2817 = %18 P2818 = %19 P2819 = %20 P2820 = %21 P2821 = %22 \
                                     P2822 = %23 P2823 = %24 P2824 = %25 P2825 = %26 P2826 = %27 P2827 = %28 P2828 = %29 P2829 = %30 P2830 = %31 P2831 = %32")
    .arg(MainWindow::m_nCoordinates_P2800).arg(MainWindow::m_nCoordinates_P2801)
    .arg(m_P2802_value).arg(m_P2803_value).arg(m_P2804_value).arg(m_P2805_value).arg(m_P2806_value).arg(m_P2807_value).arg(m_P2808_value).arg(m_P2809_value).arg(m_P2810_value).arg(m_P2811_value)
    .arg(m_P2812_value).arg(m_P2813_value).arg(m_P2814_value).arg(m_P2815_value).arg(m_P2816_value).arg(m_P2817_value).arg(m_P2818_value).arg(m_P2819_value).arg(m_P2820_value).arg(m_P2821_value)
    .arg(m_P2822_value).arg(m_P2823_value).arg(m_P2824_value).arg(m_P2825_value).arg(m_P2826_value).arg(m_P2827_value).arg(m_P2828_value).arg(m_P2829_value).arg(m_P2830_value).arg(m_P2831_value);

    emit SendData(m_strSendData.toLatin1(),"PMAC_CommSysCoordinates",0,100);  //发送参数初始化信号
}

void Frm_Sys_Coordinates::UpDataListData()  //添加列表数据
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
    for (int i = 2 ,j = 0; i < 32; i++,j++)
    {
        if(i < 10)
        {
            m_sysCoordinates->beginGroup(QString("P280%1").arg(i));   //
            _number = QString("P280%1").arg(i);
            _name = m_sysCoordinates->value(QString("P280%1_name").arg(i)).toString();
            _type = m_sysCoordinates->value(QString("P280%1_type").arg(i)).toString();
            _min = m_sysCoordinates->value(QString("P280%1_min").arg(i)).toString();
            _max = m_sysCoordinates->value(QString("P280%1_max").arg(i)).toString();
            _value = m_sysCoordinates->value(QString("P280%1_value").arg(i)).toString();
            _unit = m_sysCoordinates->value(QString("P280%1_unit").arg(i)).toString();
            _mean = m_sysCoordinates->value(QString("P280%1_mean").arg(i)).toString();
            m_sysCoordinates->endGroup();
        }
        else if(i < 100)
        {
            m_sysCoordinates->beginGroup(QString("P28%1").arg(i));   //
            _number = QString("P28%1").arg(i);
            _name = m_sysCoordinates->value(QString("P28%1_name").arg(i)).toString();
            _type = m_sysCoordinates->value(QString("P28%1_type").arg(i)).toString();
            _min = m_sysCoordinates->value(QString("P28%1_min").arg(i)).toString();
            _max = m_sysCoordinates->value(QString("P28%1_max").arg(i)).toString();
            _value = m_sysCoordinates->value(QString("P28%1_value").arg(i)).toString();
            _unit = m_sysCoordinates->value(QString("P28%1_unit").arg(i)).toString();
            _mean = m_sysCoordinates->value(QString("P28%1_mean").arg(i)).toString();
            m_sysCoordinates->endGroup();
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

void Frm_Sys_Coordinates::RecvData(QString RecvData)  //接收数据
{
    if(RecvData == "100")   //初始化下发X轴重启参数数据
    {
        QString sendData;
        sendData ="CLOSE P2800=0 P2801=0";
        if(MainWindow::PMAC_IsConnect)
        {
            emit SendData(sendData.toLatin1(),"PMAC_CommSysCoordinates");  //发送参数初始化信号
        }
    }
    if(RecvData == "10001")
    {
        if(!m_bCoordinatesDataSendFinishOnline)
        {
            m_bCoordinatesDataSendFinishOnline = true;
        }
    }
    return;
}

void Frm_Sys_Coordinates::keyPressEvent(QKeyEvent *event) //键盘按下事件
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

void Frm_Sys_Coordinates::DownloadCurrentData()   //下载当前数据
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
        emit SendPromptInfo("当前数据不能为空");
        return ;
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
    m_sysCoordinates->beginGroup(_number);
    QString _name = m_sysCoordinates->value(QString("%1_name").arg(_number)).toString();

    QString _unit = m_sysCoordinates->value(QString("%1_unit").arg(_number)).toString();
    if(_unit == "double")
    {
        double _min = m_sysCoordinates->value(QString("%1_min").arg(_number)).toDouble();
        double _max = m_sysCoordinates->value(QString("%1_max").arg(_number)).toDouble();

        if(_value.toDouble() < _min || _value.toDouble() > _max)
        {
            emit SendPromptInfo("写入数据超过范围，写入失败，请确认后输入");
            return;
        }
    }
    else
    {
        int _min = m_sysCoordinates->value(QString("%1_min").arg(_number)).toInt();
        int _max = m_sysCoordinates->value(QString("%1_max").arg(_number)).toInt();
        if(_value.toInt() < _min || _value.toInt() > _max)
        {
            emit SendPromptInfo("写入数据超过范围，写入失败，请确认后输入");
            return;
        }
    }


    m_sysCoordinates->endGroup();


    Setbit(MainWindow::m_nCoordinates_P2800,m_sDataSendOnlineCindex.row());
    Clrbit(MainWindow::m_nCoordinates_P2801,m_sDataSendOnlineCindex.row());


    sendData = QString("CLOSE P2800 = %1  P2801 = %2  %3 = %4").arg(MainWindow::m_nCoordinates_P2800).arg(MainWindow::m_nCoordinates_P2801).arg(_number).arg(_value);
    if(MainWindow::PMAC_IsConnect)
    {
        emit SendData(sendData.toLatin1(),"PMAC_CommSysCoordinates",0,10001);
        m_sysCoordinates->beginGroup(_number);
        m_sysCoordinates->setValue(QString("%1_value").arg(_number),_value);
        m_sysCoordinates->endGroup();
    }
    return ;
}

