#include "frm_message_list.h"
#include "ui_frm_message_list.h"

Frm_Message_List::Frm_Message_List(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Message_List)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat); 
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
    SetPageBackground();
    UpDataListData();
}

Frm_Message_List::~Frm_Message_List()
{
    delete ui;
}

void Frm_Message_List::SelectButtonSlot(QString btnName)
{
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "报警";
        MainWindow::m_nWidghtIndexNow = 0;
    }
    if(btnName == "导入")
    {
        ImportFile();
    }
}

void Frm_Message_List::StateRefresh()
{

}

void Frm_Message_List::TimeStart()
{
    timer->start(200);
    qDebug()<<"Message_List触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Message_List::TimeStop()
{
    timer->stop();
    qDebug()<<"Message_List触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Message_List::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        DatabaseUpdata();
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Message_List::SetPageBackground()  //设置页面背景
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
    ui->tableWidget->horizontalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle)); //设置表头背景色
    ui->tableWidget->verticalHeader()->setStyleSheet(QString("QHeaderView::section{%1}").arg(titleBarStyle));
    ui->tableWidget->setStyleSheet(QString("QTableCornerButton::section{%1}").arg(titleBarStyle));
    ui->tableWidget->setStyleSheet(mediumFontStyle);
}

void Frm_Message_List::UpDataListData()  //添加列表数据
{
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
    }
    QSqlQuery query(database);
    QString sql = QString("select count(*) from messagelist");
    if(!query.exec(sql))
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "查询行数失败";
        return ;
    }
    query.next();
    m_nConfigNumber = query.value(0).toInt();
    ui->tableWidget->setRowCount(m_nConfigNumber);
    ui->tableWidget->setColumnCount(4);
    QStringList header;
    header<<"ID"<<"报警内容"<<"是否报警"<<"报警时状态";
    ui->tableWidget->setHorizontalHeaderLabels(header);
    //设置表头信息居中
    ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    //设置列宽
//    ui->tableWidget->setColumnWidth(0,900);			//参数：列号，宽度
//    ui->tableWidget->setColumnWidth(1,900);			//参数：列号，宽度
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);  //列宽自适应

    query.prepare("SELECT * FROM messagelist");
    query.exec();	//执行
    int m_nCount = 0;
    while (query.next())
    {
        if(!(m_nCount < m_nConfigNumber))
        {
            m_nConfigNumber++;
            ui->tableWidget->setRowCount(m_nConfigNumber);
        }
        int _id = query.value("id").toInt();
        QString _message = query.value("message").toString();
        int _enable = query.value("enable").toInt();
        int _state = query.value("state").toInt();
        ui->tableWidget->setItem(m_nCount, 0, new QTableWidgetItem(QString::number(_id)));
        ui->tableWidget->setItem(m_nCount, 1, new QTableWidgetItem(_message));
        ui->tableWidget->setItem(m_nCount, 2, new QTableWidgetItem(QString::number(_enable)));
        ui->tableWidget->setItem(m_nCount, 3, new QTableWidgetItem(QString::number(_state)));
        QTableWidgetItem* pItem_1 = ui->tableWidget->item(m_nCount, 0);
        pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        QTableWidgetItem* pItem_2 = ui->tableWidget->item(m_nCount, 1);
        pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
        m_nCount++;
        MainWindow::m_listMessage.append("");

        QString m_CurAlarmMessage = "";
        Frm_Help::m_ListCurAlarm.append(m_CurAlarmMessage);
    }
}

void Frm_Message_List::ImportFile() // 导入文件
{
    QString  m_strImportPath =  QFileDialog::getOpenFileName(this, "getExistingDirectory", "F:\\","(*)");
    QFileInfo FileInfo(m_strImportPath);
    QStringList TempList;
    if (FileInfo.isFile())//如果是文件
    {
        QFile file;
        file.setFileName(m_strImportPath);
        if(file.open(QIODevice::ReadOnly))
        {
            QTextStream ioStream(&file);
            ioStream.setCodec(QTextCodec::codecForName("utf-8"));
            while(!ioStream.atEnd())
            {
                QString temp;
                temp = ioStream.readLine();
                temp = temp.trimmed();
                TempList.append(temp);
            }
            file.close();
        }
        m_nConfigNumber = TempList.length();
        ui->tableWidget->setRowCount(m_nConfigNumber);
        if (!database.open())
        {
            MainWindow::m_bDatabaseAlarm = true;
            MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
            return ;
        }
        QSqlQuery query(database);
        QString sql = QString("DELETE FROM messagelist;");
        if(!query.exec(sql))
        {
            MainWindow::m_bDatabaseAlarm = true;
            MainWindow::m_strDatabaseAlarmText = "设置数据失败";
            return ;
        }
        for (int i = 0; i < TempList.length(); i++)
        {
            QStringList temp = TempList[i].split(",");
            ui->tableWidget->setItem(i, 0, new QTableWidgetItem(temp[0]));
            ui->tableWidget->setItem(i, 1, new QTableWidgetItem(temp[1]));
            ui->tableWidget->setItem(i, 2, new QTableWidgetItem(temp[2]));
            ui->tableWidget->setItem(i, 3, new QTableWidgetItem(temp[3]));
            QTableWidgetItem* pItem_1 = ui->tableWidget->item(i, 0);
            pItem_1->setFlags(pItem_1->flags() & (~Qt::ItemIsEditable));   //设置不可编辑
            QTableWidgetItem* pItem_2 = ui->tableWidget->item(i, 1);
            pItem_2->setFlags(pItem_2->flags() & (~Qt::ItemIsEditable));   //设置不可编辑

            QString sql = QString("INSERT INTO messagelist VALUES(%1,\"%2\",%3,%4);").arg(temp[0])\
                    .arg(temp[1]).arg(temp[2]).arg(temp[3]);
            if(!query.exec(sql))
            {
                MainWindow::m_bDatabaseAlarm = true;
                MainWindow::m_strDatabaseAlarmText = "设置数据失败";
                return ;
            }
        }
    }
}

void Frm_Message_List::DatabaseUpdata() // 数控库更新数据
{
    int RowCount = ui->tableWidget->currentRow();
    QString strID = ui->tableWidget->item(RowCount,0)->text();
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
        return ;
    }
    QSqlQuery query(database);
    QString _enable = ui->tableWidget->item(RowCount,2)->text();
    QString _state = ui->tableWidget->item(RowCount,3)->text();

    int temp_1 = _enable.toInt();
    int temp_2 = _state.toInt();
    if((temp_1 != 0 && temp_1 != 1) || (temp_2 != 0 && temp_2 != 1))
    {
        emit SendPromptInfo("输入错误,是否报警与报警时状态只能为0或1,即将重置为0,请重新修改");
        ui->tableWidget->item(RowCount,2)->setText("0");
        ui->tableWidget->item(RowCount,3)->setText("0");
        QString sql = QString("UPDATE messagelist SET enable = %1, state = %2 WHERE id = %3;").arg(0)\
                .arg(0).arg(strID);
        if(!query.exec(sql))
        {
            MainWindow::m_bDatabaseAlarm = true;
            MainWindow::m_strDatabaseAlarmText = "更新数据库失败";
        }
        return ;
    }
    QString sql = QString("UPDATE messagelist SET enable = %1, state = %2 WHERE id = %3;").arg(_enable)\
            .arg(_state).arg(strID);
    if(!query.exec(sql))
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "更新数据库失败";
        return ;
    }
}
