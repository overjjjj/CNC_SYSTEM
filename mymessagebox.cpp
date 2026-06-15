#include "mymessagebox.h"
#include "mainwindow.h"

MyMessageBox::MyMessageBox(QObject *parent) : QObject(parent)
{
    InitializeAlarmStatus();
}

MyMessageBox::~MyMessageBox()
{

}

void MyMessageBox::InitializeAlarmStatus() //初始化报警
{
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
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
        return ;
    }
    QSqlQuery query(database);
    QString sql = QString("UPDATE messagelist SET alarm = 0, count = 0;");
    if(!query.exec(sql))
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "数据库报警初始化失败";
        return ;
    }
}

bool MyMessageBox::CheckingAlarmStatus(int MessageID)    //检查报警状态， true 报警 false 不报警
{
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败";
        return false;
    }
    QSqlQuery query(database);
    QString sql = QString("SELECT * FROM messagelist WHERE id = %1;").arg(MessageID);
    if(query.exec(sql))
    {
        if(query.value("enable") == "1")
        {
            if(query.value("alarm") == "0")
                return true;
        }
    }
    else
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "数据库查询数据失败";
        return false;
    }
    return false;
}

bool MyMessageBox::ShowMessage(int MessageID,int state)      //展示报警
{
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败，报警功能失效";
        return false;
    }
    QSqlQuery query(database);
    QString sql = QString("SELECT * FROM messagelist WHERE id = %1;").arg(MessageID);
    if(query.exec(sql))
    {
        if(query.next())
        {
            if(query.value("enable").toInt() == 0)
            {
//                qDebug()<<"报警不启用";
                return true;
            }
            if(query.value("state").toInt() == state)
            {
                sql = QString("UPDATE messagelist SET alarm = 1 WHERE id = %1;").arg(MessageID);
                if(!query.exec(sql))
                {
                    MainWindow::m_bDatabaseAlarm = true;
                    MainWindow::m_strDatabaseAlarmText = "数据库设置报警失败";
                    return false;
                }
            }
        }
    }
    else
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "数据库查询数据失败";
        return false;
    }
    return true;
}

bool MyMessageBox::ClearMessage(int MessageID)                   //清除报警
{
    if (!database.open())
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "打开数据库失败，报警功能失效";
        return false;
    }
    QSqlQuery query(database);
    QString sql = QString("SELECT * FROM messagelist WHERE id = %1;").arg(MessageID);
    if(query.exec(sql))
    {
        if(query.next())
        {
            sql = QString("UPDATE messagelist SET alarm = 0, count = 0 WHERE id = %1;").arg(MessageID);
            if(!query.exec(sql))
            {
                MainWindow::m_bDatabaseAlarm = true;
                MainWindow::m_strDatabaseAlarmText = "数据库清除报警失败";
                return false;
            }
        }
    }
    else
    {
        MainWindow::m_bDatabaseAlarm = true;
        MainWindow::m_strDatabaseAlarmText = "数据库查询数据失败";
        return false;
    }
    return true;
}
