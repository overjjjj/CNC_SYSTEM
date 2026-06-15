#ifndef FRM_MESSAGE_LIST_H
#define FRM_MESSAGE_LIST_H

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
#include <QDateTime>

namespace Ui {
class Frm_Message_List;
}

class Frm_Message_List : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Message_List(QWidget *parent = nullptr);
    ~Frm_Message_List();

    QTimer* timer;
    QStandardItemModel *model;
    void UpDataListData();  //添加列表数据
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    int m_nConfigNumber;
    QSqlDatabase database;
    void ImportFile(); // 导入文件
    void DatabaseUpdata(); // 数控库更新数据
    QDateTime startTime;
    QDateTime endTime;

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

private:
    Ui::Frm_Message_List *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_MESSAGE_LIST_H
