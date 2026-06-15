#ifndef FRM_MESSAGE_H
#define FRM_MESSAGE_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QDateTime>
#include <QStandardItem>
#include "mainwindow.h"



typedef struct alarmData
{
    int       alarm_id   = -1;  //报警ID
    QString   alarm_info = "";  //报警信息
    QString   alarm_time = "";  //报警时间

}_alarmData;

namespace Ui {
class Frm_Message;
}

class Frm_Message : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Message(QWidget *parent = nullptr);
    ~Frm_Message();
    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景

    QTableView* tableView;

    QSqlDatabase database;
    bool AddAlarmHistory(alarmData data,QString tableName = "alarmhistory"); //添加报警记录
    int m_ntest_id = 0;
    int m_nAlarmCount = 0;

    void ReadAlarmHistory(); //读取报警记录
    void CleanMessageHistory(); //清除报警记录

    QStandardItemModel *model;
    int number = 0;


signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void RecvMessageInformation(QString Recv);  //接收返回数据


private:
    Ui::Frm_Message *ui;
};

#endif // FRM_MESSAGE_H
