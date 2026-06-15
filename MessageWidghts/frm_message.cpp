#include "frm_message.h"
#include "ui_frm_message.h"

Frm_Message::Frm_Message(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Message)
{
    ui->setupUi(this);
    timer = new QTimer;
    model = new QStandardItemModel();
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

    tableView = ui->tableView;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    SetPageBackground();

    ReadAlarmHistory();
}

Frm_Message::~Frm_Message()
{
    delete ui;
}

void Frm_Message::SelectButtonSlot(QString btnName)
{
    btnName = btnName.remove(" ");
    if(btnName == "报警")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "报警";
        MainWindow::m_nWidghtIndexNow = 0;
    }
    if(btnName == "报警列表")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "报警列表";
        MainWindow::m_nWidghtIndexNow = 1;
    }
    if(btnName == "清除记录")
    {
       CleanMessageHistory();
    }
}

void Frm_Message::StateRefresh()
{

}

void Frm_Message::TimeStart()
{
    timer->start(200);
    qDebug()<<"Message触发线程开始";
}

void Frm_Message::TimeStop()
{
    timer->stop();
    qDebug()<<"Message触发线程停止";
}

void Frm_Message::SetPageBackground()  //设置页面背景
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

    tableView->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    tableView->verticalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    tableView->verticalHeader()->setMinimumSectionSize(30);
    for(int i = 0; i < model->rowCount(); i++)
    {
      tableView->verticalHeader()->resizeSection(i,30);
    }
    tableView->setStyleSheet(mediumFontStyle);

//    tableView->verticalHeader()->setStyleSheet("QHeaderView::section{background:blue;}");
//    tableView->setStyleSheet("QTableCornerButton::section{background:black;}");

    model->setHorizontalHeaderItem(0, new QStandardItem(QObject::tr("ID")));
    model->setHorizontalHeaderItem(1, new QStandardItem(QObject::tr("报警信息")));
    model->setHorizontalHeaderItem(2, new QStandardItem(QObject::tr("报警时间")));
    tableView->setModel(model);

    tableView->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    //设置列宽
//    tableView->setColumnWidth(0,200);			//参数：列号，宽度
//    tableView->setColumnWidth(1,1100);			//参数：列号，宽度
//    tableView->setColumnWidth(2,400);			//参数：列号，宽度
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//    tableView->verticalHeader()->setDefaultSectionSize(20);
}

void Frm_Message::RecvMessageInformation(QString Recv)  //接收返回数据
{
    QStringList temp = Recv.split(",");
    if(temp.length() < 2)
    {
        QMessageBox::information(0,"提示","主界面传入报警记录异常");
        return;
    }
    alarmData data;
    data.alarm_id = temp[0].toInt();
    QDateTime dateTime= QDateTime::currentDateTime();//获取系统当前的时间
    data.alarm_info = temp[1];
    data.alarm_time = dateTime.toString("yyyy-MM-dd hh:mm:ss");
    qDebug()<<data.alarm_id << data.alarm_info << data.alarm_time;
    AddAlarmHistory(data);
}

bool Frm_Message::AddAlarmHistory(alarmData data,QString tableName) //添加报警记录
{
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
        return false;
    }
    else
    {
        m_sysParameter->beginGroup("frm_Message");
        int id = m_sysParameter->value("message_ID").toInt();
        m_sysParameter->endGroup();
        QSqlQuery query(database);
        QString sql = QString("select 1 from %1").arg(tableName);
        if(!query.exec(sql))
        {
            if(!query.exec(QString("create table %1(message_ID int,iformation vachar,time vachar);").arg(tableName)))
            {
                MainWindow::m_bDatabaseAlarm = true;
                MainWindow::m_strDatabaseAlarmText = "表创建失败";
                return false;
            }
        }
        QString mInsertStr = QString("INSERT INTO %1 VALUES(\"%2\",\"%3\",\"%4\");")\
                           .arg(tableName)/*.arg(id)*/.arg(data.alarm_id).arg(data.alarm_info).arg(data.alarm_time);
//        qDebug() <<"mInsertStr" << mInsertStr;
        query.prepare(mInsertStr);
        if(!query.exec())
        {
            qDebug()<<"query error :"<<query.lastError();
            MainWindow::m_bDatabaseAlarm = true;
            MainWindow::m_strDatabaseAlarmText = "写入数据失败";
            return false;
        }
        else
        {
//            m_sysParameter->beginGroup("frm_Message");
//            id++;
//            m_sysParameter->setValue("message_ID",QString::number(id,10));
//            m_sysParameter->endGroup();
//            qDebug()<<"insert data success!";
        }
        database.close();
        model->setItem(m_nAlarmCount, 0, new QStandardItem(QString::number(data.alarm_id)));
        model->setItem(m_nAlarmCount, 1, new QStandardItem(data.alarm_info));
        model->setItem(m_nAlarmCount, 2, new QStandardItem(data.alarm_time));
        tableView->scrollToBottom();
        m_nAlarmCount++;
    }
    return true;
}

void Frm_Message::ReadAlarmHistory() //读取报警记录
{
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
    }
    else
    {
        QSqlQuery query(database);	//执行操作类对象
        //查询数据
        query.prepare("SELECT * FROM alarmhistory");
        query.exec();	//执行
        while (query.next())
        {
            alarmData data;
            data.alarm_id =   query.value("message_ID").toInt();
            data.alarm_info = query.value("iformation").toString();
            data.alarm_time = query.value("time").toString();
            model->setItem(m_nAlarmCount, 0, new QStandardItem(QString::number(data.alarm_id)));
            model->setItem(m_nAlarmCount, 1, new QStandardItem(data.alarm_info));
            model->setItem(m_nAlarmCount, 2, new QStandardItem(data.alarm_time));
            m_nAlarmCount++;
        }
    }
}

void Frm_Message::CleanMessageHistory() //清除报警记录
{
    QSqlQuery query(database);
    QString sql = QString("DELETE FROM alarmhistory;");
    if(!query.exec(sql))
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "删除数据库失败";
        return ;
    }
//    m_sysParameter->beginGroup("frm_Message");
//    m_sysParameter->setValue("message_ID",0);
//    m_sysParameter->endGroup();
    model->clear();
}
