#ifndef FRM_SYS_COORDINATES_H
#define FRM_SYS_COORDINATES_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QStandardItem>
#include <QTextCodec>
#include "mainwindow.h"

namespace Ui {
class Frm_Sys_Coordinates;
}

class Frm_Sys_Coordinates : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Coordinates(QWidget *parent = nullptr);
    ~Frm_Sys_Coordinates();
    QTimer* timer;
    QStandardItemModel *model;
    void UpDataListData();  //更新列表数据

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景

    QSettings* m_sysCoordinates;   //坐标系变量

    bool m_bCoordinatesDataSendFinishOnline = false;    // 坐标系在线参数发送完毕

    QModelIndex m_sDataSendOnlineCindex;   // 在线下发当前选中单元格


    void DownloadCurrentData();   //下载当前数据

    void CoordinatesParameterInit();    //坐标系参数初始化

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void RecvData(QString RecvData);  //接收数据

private:
    Ui::Frm_Sys_Coordinates *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_SYS_COORDINATES_H
