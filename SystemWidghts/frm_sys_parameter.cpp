#include "frm_sys_parameter.h"
#include "ui_frm_sys_parameter.h"
#include <QColor>

Frm_Sys_Parameter::Frm_Sys_Parameter(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Sys_Parameter)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysGeneral =new QSettings("./system/SysGeneral.ini",QSettings::IniFormat);
    m_sysGeneral->setIniCodec("utf-8");
    UpDataListData();
    SetPageBackground();
}

Frm_Sys_Parameter::~Frm_Sys_Parameter()
{
    delete ui;
}

void Frm_Sys_Parameter::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "系统";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Sys_Parameter::StateRefresh()
{

}

void Frm_Sys_Parameter::TimeStart()
{
    timer->start(200);
    qDebug()<<"system触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Sys_Parameter::TimeStop()
{
    timer->stop();
    qDebug()<<"system触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Sys_Parameter::SetPageBackground()  //设置页面背景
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

void Frm_Sys_Parameter::UpDataListData()  //添加列表数据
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
    ui->tableView->setColumnWidth(0,200);			//参数：列号, 宽度
    ui->tableView->setColumnWidth(1,834);			//参数：列号, 宽度
    ui->tableView->setColumnWidth(2,350);			//参数：列号, 宽度
    ui->tableView->setColumnWidth(3,350);			//参数：列号, 宽度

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
    m_sysGeneral->beginGroup("config");
    int I_Count = m_sysGeneral->value("I_Count").toInt();
    int I_InitialNumber = m_sysGeneral->value("I_InitialNumber").toInt();
    m_sysGeneral->endGroup();
    //往表格中添加数据
    for (int i = I_InitialNumber,j = 0; i < I_InitialNumber + I_Count; i++,j++)
    {
        m_sysGeneral->beginGroup(QString("I%1").arg(i));
        QString _number = m_sysGeneral->value(QString("I%1_number").arg(i)).toString();  // 参数号
        QString _name = m_sysGeneral->value(QString("I%1_name").arg(i)).toString();      // 参数名
        QString _type = m_sysGeneral->value(QString("I%1_type").arg(i)).toString();      // 参数类型
        QString _min = m_sysGeneral->value(QString("I%1_min").arg(i)).toString();        // 参数最小值
        QString _max = m_sysGeneral->value(QString("I%1_max").arg(i)).toString();        // 参数最大值
        QString _value = m_sysGeneral->value(QString("I%1_value").arg(i)).toString();    // 值
        QString _unit = m_sysGeneral->value(QString("I%1_unit").arg(i)).toString();      // 单位
        QString _mean = m_sysGeneral->value(QString("I%1_mean").arg(i)).toString();      // 含义
        m_sysGeneral->endGroup();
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
    }
}

void Frm_Sys_Parameter::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        DownloadCurrentData();
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Sys_Parameter::DownloadCurrentData()   //下载当前数据
{
    QString sendData;
    QString _number = "p1";
    QString _value = "3";
    QModelIndex cindex = ui->tableView->currentIndex();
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

    if(cindex.row() < m_Lst_SysP.size())
    {
        if(_value != m_Lst_SysP[cindex.row()].val)
        {
            QString strLogInf = QString("系统参数") + m_Lst_SysP[cindex.row()].name +QString("从")+ m_Lst_SysP[cindex.row()].val + QString("修改为")+_value;
            MainWindow::m_LogThread->writeLogInfo(Operate_Level,strLogInf,MainWindow::m_StrCPL);

            m_Lst_SysP[cindex.row()].val = _value;
        }
    }

    if(MainWindow::PMAC_IsConnect)
    {
//        while(MainWindow::m_bPMAC_InCommunication)
//        {
//            QApplication::processEvents();
//        }
//        MainWindow::m_bPMAC_InCommunication = true;
//        MainWindow::m_nPMAC_COMM_WidghtNow = Frm_Sys_Parameter;
        emit SendData(sendData.toLatin1(),"Frm_Sys_Parameter");
        m_sysGeneral->beginGroup(_number);
        m_sysGeneral->setValue(QString("%1_value").arg(_number),_value);
        m_sysGeneral->endGroup();
//        MainWindow::m_bPMAC_InCommunication = false;
    }
    return ;
}
