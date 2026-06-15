#include "frm_sys_fpga.h"
#include "ui_frm_sys_fpga.h"

Frm_Sys_FPGA::Frm_Sys_FPGA(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_FPGA)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysFPGA =new QSettings("./system/SysExtDev.ini",QSettings::IniFormat);
    m_sysFPGA->setIniCodec("utf-8");
    UpDataListData();
    SetPageBackground();
}

Frm_Sys_FPGA::~Frm_Sys_FPGA()
{
    delete ui;
}

void Frm_Sys_FPGA::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_FPGA::StateRefresh()
{


}

void Frm_Sys_FPGA::TimeStart()
{
    timer->start(200);
    qDebug()<<"system_fpga 触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Sys_FPGA::TimeStop()
{
    timer->stop();
    qDebug()<<"system_fpga 触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Sys_FPGA::SetPageBackground()  //设置页面背景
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

void Frm_Sys_FPGA::UpDataListData()  //添加列表数据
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
    m_sysFPGA->beginGroup("2700-1");
    QString _name = m_sysFPGA->value("2700_name").toString();
    int _paramNum = m_sysFPGA->value("2700_value").toInt();

    m_sysFPGA->endGroup();
//    QStandardItem * _pitem = new QStandardItem(_name);
//    _pitem->setBackground(QBrush(QColor(135,206,250)));
//    _pitem->setTextAlignment(Qt::AlignCenter);
//    model->setItem(0, 0, _pitem);
//    ui->tableView->setSpan(0,0,1,4);



    int I_InitialNumber = 2700,I_Count=_paramNum;
    int j =0;
    //往表格中添加数据
    for (int i = I_InitialNumber; i < I_InitialNumber + I_Count; i++)
    {
        m_sysFPGA->beginGroup(QString("%1").arg(i));
        QString _number = m_sysFPGA->value(QString("%1_number").arg(i)).toString();
        QString _name = m_sysFPGA->value(QString("%1_name").arg(i)).toString();
        QString _type = m_sysFPGA->value(QString("%1_type").arg(i)).toString();
        QString _min = m_sysFPGA->value(QString("%1_min").arg(i)).toString();
        QString _max = m_sysFPGA->value(QString("%1_max").arg(i)).toString();
        QString _value = m_sysFPGA->value(QString("%1_value").arg(i)).toString();
        QString _unit = m_sysFPGA->value(QString("%1_unit").arg(i)).toString();
        QString _mean = m_sysFPGA->value(QString("%1_mean").arg(i)).toString();
        m_sysFPGA->endGroup();
        model->setItem(j, 0, new QStandardItem(_number));
        model->setItem(j, 1, new QStandardItem(_name));
        model->setItem(j, 2, new QStandardItem(_value));
        if(_unit.length() > 4)
        {
            _unit = " ";
        }
        model->setItem(j, 3, new QStandardItem(_unit));
        model->item(j,0)->setEditable(false);
        model->item(j,1)->setEditable(false);
        model->item(j,3)->setEditable(false);
        j++;
    }

    I_InitialNumber = 2720;
    I_Count=_paramNum;
    //往表格中添加数据
    for (int i = I_InitialNumber; i < I_InitialNumber + I_Count; i++)
    {
        m_sysFPGA->beginGroup(QString("%1").arg(i));
        QString _number = m_sysFPGA->value(QString("%1_number").arg(i)).toString();
        QString _name = m_sysFPGA->value(QString("%1_name").arg(i)).toString();
        QString _type = m_sysFPGA->value(QString("%1_type").arg(i)).toString();
        QString _min = m_sysFPGA->value(QString("%1_min").arg(i)).toString();
        QString _max = m_sysFPGA->value(QString("%1_max").arg(i)).toString();
        QString _value = m_sysFPGA->value(QString("%1_value").arg(i)).toString();
        QString _unit = m_sysFPGA->value(QString("%1_unit").arg(i)).toString();
        QString _mean = m_sysFPGA->value(QString("%1_mean").arg(i)).toString();
        m_sysFPGA->endGroup();
        model->setItem(j, 0, new QStandardItem(_number));
        model->setItem(j, 1, new QStandardItem(_name));
        model->setItem(j, 2, new QStandardItem(_value));
        if(_unit.length() > 4)
        {
            _unit = " ";
        }
        model->setItem(j, 3, new QStandardItem(_unit));
        model->item(j,0)->setEditable(false);
        model->item(j,1)->setEditable(false);
        model->item(j,3)->setEditable(false);
        j++;
    }

    I_InitialNumber = 2740;
    I_Count=_paramNum;
    //往表格中添加数据
    for (int i = I_InitialNumber; i < I_InitialNumber + I_Count; i++)
    {
        m_sysFPGA->beginGroup(QString("%1").arg(i));
        QString _number = m_sysFPGA->value(QString("%1_number").arg(i)).toString();
        QString _name = m_sysFPGA->value(QString("%1_name").arg(i)).toString();
        QString _type = m_sysFPGA->value(QString("%1_type").arg(i)).toString();
        QString _min = m_sysFPGA->value(QString("%1_min").arg(i)).toString();
        QString _max = m_sysFPGA->value(QString("%1_max").arg(i)).toString();
        QString _value = m_sysFPGA->value(QString("%1_value").arg(i)).toString();
        QString _unit = m_sysFPGA->value(QString("%1_unit").arg(i)).toString();
        QString _mean = m_sysFPGA->value(QString("%1_mean").arg(i)).toString();
        m_sysFPGA->endGroup();
        model->setItem(j, 0, new QStandardItem(_number));
        model->setItem(j, 1, new QStandardItem(_name));
        model->setItem(j, 2, new QStandardItem(_value));
        if(_unit.length() > 4)
        {
            _unit = " ";
        }
        model->setItem(j, 3, new QStandardItem(_unit));
        model->item(j,0)->setEditable(false);
        model->item(j,1)->setEditable(false);
        model->item(j,3)->setEditable(false);
        j++;
    }
}

void Frm_Sys_FPGA::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        DownloadCurrentData();
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Sys_FPGA::DownloadCurrentData()   //下载当前数据
{
    QString sendData;
    QString _number;
    QString _value;
    QModelIndex cindex=  ui->tableView->currentIndex();
    QModelIndex pindex;
    pindex = model->index(cindex.row(),2);
    _value = model->data(pindex).toString();
    if(_value.isEmpty())
    {
//        QMessageBox::information(0,"提示","currentData 不能为空");
        emit SendPromptInfo("当前数据不能为空");
        return ;
    }
//    else
//    {
//        QMessageBox::information(0,"提示",QString("currentData is: + %1").arg(_value));
//    }
    pindex = model->index(cindex.row(),0);
    _number = model->data(pindex).toString();
    sendData = QString("CLOSE %1 = %2").arg(_number).arg(_value);
    if(MainWindow::PMAC_IsConnect)
    {
//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
////        qDebug()<<sendData;
//        MainWindow::m_nPMAC_COMM_WidghtNow = PMAC_CommSysFPGA;
        emit SendData(sendData.toLatin1(),"PMAC_CommSysFPGA");
        m_sysFPGA->beginGroup(_number);
        m_sysFPGA->setValue(QString("%1_value").arg(_number),_value);
        m_sysFPGA->endGroup();
//        MainWindow::m_bPMAC_InCommunication = false;
    }
    return ;
}
