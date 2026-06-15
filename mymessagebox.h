#ifndef MYMESSAGEBOX_H
#define MYMESSAGEBOX_H

#include <QObject>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QTextCodec>
#include <QFile>
#include <QMessageBox>

class MyMessageBox : public QObject
{
    Q_OBJECT
public:
    explicit MyMessageBox(QObject *parent = nullptr);
    ~MyMessageBox();

    QSqlDatabase database;
    void InitializeAlarmStatus(); //初始化报警
    bool CheckingAlarmStatus(int MessageID);            //检查报警状态， true 报警 false 不报警
    bool ShowMessage(int MessageID,int state = 1);      //展示报警
    bool ClearMessage(int MessageID);                   //清除报警
signals:


};

#endif // MYMESSAGEBOX_H
