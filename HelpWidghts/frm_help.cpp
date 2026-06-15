#include "frm_help.h"
#include "ui_frm_help.h"

QList<QString> Frm_Help::m_ListCurAlarm;

Frm_Help::Frm_Help(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Help)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    AddListData();
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    SetPageBackground();
}

Frm_Help::~Frm_Help()
{
    delete ui;
}

void Frm_Help::SelectButtonSlot(QString btnName)
{
    if(btnName == "帮助")
    {
        //qDebug() << "this is 帮助";
        LoadCurAlarmList();
    }
}

void Frm_Help::StateRefresh()
{
}

void Frm_Help::TimeStart()
{
    timer->start(200);
}

void Frm_Help::TimeStop()
{
    timer->stop();
    qDebug()<<"触发线程停止";
}

void Frm_Help::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    int subPageGroundRed = m_sysParameter->value("subPageGroundRed").toInt();
    int subPageGroundGreen = m_sysParameter->value("subPageGroundGreen").toInt();
    int subPageGroundBlue = m_sysParameter->value("subPageGroundBlue").toInt();
    QString subPageGround = m_sysParameter->value("messageBarGroundColor").toString();
    int fontsize_1 = m_sysParameter->value("fontSize_1").toInt();
    int fontsize_2 = m_sysParameter->value("fontSize_2").toInt();
    int fontsize_3 = m_sysParameter->value("fontSize_3").toInt();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    m_sysParameter->endGroup();

    //设置背景
    QColor groundColor;
    groundColor.setRgb(subPageGroundRed,subPageGroundGreen,subPageGroundBlue);
    QPalette   pal = this->palette();
    pal.setBrush(QPalette::Window,groundColor);

    //设置字体
    QFont ft;
    ft.setFamily(fontName);  //设置字体为宋体
    ft.setPointSize(fontsize_1);
    QPalette   pal_ft = this->palette();
    pal_ft.setBrush(QPalette::WindowText,QColor(fontColor));
    QString ftColor = QString("color: %1; background-color: rgb(%2, %3, %4);").arg(fontColor)\
                              .arg(subPageGroundRed)\
                              .arg(subPageGroundGreen)\
                              .arg(subPageGroundBlue);
    this->setStyleSheet(ftColor);

    QString strHeader = QString("QHeaderView::section{background:%1;color:white;}").arg(subPageGround);
    ui->tableView->horizontalHeader()->setStyleSheet(strHeader);//skyblue设置表头背景色
    ui->tableView->verticalHeader()->setMinimumSectionSize(10);
    for(int i=0;i<model->rowCount();i++)
    {
      ui->tableView->verticalHeader()->resizeSection(i,30);
    }
}

void Frm_Help::LoadCurAlarmList()
{
    RemoveAllRow();

    AddCurAlarmData();
}

void Frm_Help::AddCurAlarmData()
{

    int TableViewCount = 0;

    for (int i = 0; i < Frm_Help::m_ListCurAlarm.size(); ++i) {

        if(Frm_Help::m_ListCurAlarm[i] != "")
        {
            QString str_Message= Frm_Help::m_ListCurAlarm[i];

            QStringList str_Split = str_Message.split("_");

            if(str_Split.size() > 3)
            {
                QString str_Id = str_Split[0];
                QString str_Message2 = str_Split[1];
                QString str_DateTime = str_Split[3];
                QString str_Solution = str_Split[2];


                QStandardItem *m_Id_StandItem = new QStandardItem(str_Id);

                m_Id_StandItem->setTextAlignment(Qt::AlignCenter);

                model->setItem(TableViewCount,0,m_Id_StandItem);

                QStandardItem *m_Message_StandItem = new QStandardItem(str_Message2);

                m_Message_StandItem->setTextAlignment(Qt::AlignCenter);

                model->setItem(TableViewCount,1,m_Message_StandItem);

                QStandardItem *m_DateTime_StandItem = new QStandardItem(str_DateTime);

                m_DateTime_StandItem->setTextAlignment(Qt::AlignCenter);

                model->setItem(TableViewCount,2,m_DateTime_StandItem);

                QStandardItem *m_Solution_StandItem = new QStandardItem(str_Solution);

                m_Solution_StandItem->setTextAlignment(Qt::AlignCenter);

                model->setItem(TableViewCount,3,m_Solution_StandItem);

                TableViewCount++;
                if(firstFlag)
                {
                    ui->tableView->selectRow(0);
                    firstFlag = false;
                }

            }
        }
    }
}

void Frm_Help::RemoveAllRow()
{
    //删除所有行

    model->removeRows(0,model->rowCount());

    firstFlag = true;
}

void Frm_Help::AddListData()  //添加列表数据
{
    model = new QStandardItemModel();

    //设置表头列名
    model->setHorizontalHeaderItem(0, new QStandardItem(QObject::tr("报警号")));
    model->setHorizontalHeaderItem(1, new QStandardItem(QObject::tr("报警详情")));
    model->setHorizontalHeaderItem(2,new QStandardItem(QObject::tr("报警时间")));
    model->setHorizontalHeaderItem(3, new QStandardItem(QObject::tr("解决办法")));

    //内容过长自动换行
    //ui->tableView->res


    //为表格控件设置数据模型
    ui->tableView->setModel(model);
    //设置表头信息居中
    ui->tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableView->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Fixed);

    ui->tableView->setColumnWidth(0,100);       //设置column0(第1列)的固定宽度为50（Id）
    ui->tableView->horizontalHeader()->setSectionResizeMode(2,QHeaderView::Fixed);
    ui->tableView->setColumnWidth(2,250);       //设置column0(第3列)的固定宽度为100

    //设置最小行高为40，字符过长自动根据字符串调整行高
    ui->tableView->verticalHeader()->setMinimumHeight(40);

    ui->tableView->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    //隐藏行头
    ui->tableView->verticalHeader()->hide();
    //设置表格选中时为整行选中
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    //设置表格的单元为只读属性，即不能编辑
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    //设置单选
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    //设置多选
    //ui->tableView->setSelectionMode(QAbstractItemView::MultiSelection);

}
