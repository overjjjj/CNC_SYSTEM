#ifndef FRM_SYS_AXIS_PROGRAM_H
#define FRM_SYS_AXIS_PROGRAM_H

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
class Frm_Sys_Axis_Program;
}

class Frm_Sys_Axis_Program : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Axis_Program(QWidget *parent = nullptr);
    ~Frm_Sys_Axis_Program();

    QTimer* timer;
    QStandardItemModel *model;
    void  UpDataListData(int nMotorNumber);  //更新列表数据

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景


    QSettings* m_sysAxisProgram;   //系统页内容配置

    int  m_nMotorNumber = 0;      // 轴编号 X轴 1   Z轴 3
    int  m_nMotorLastNumber = 0;

    bool m_bAxisDataSendFinishOnline_X = false;    // X轴在线参数发送完毕
    bool m_bAxisDataSendFinishOnline_Z = false;    // Z轴在线参数发送完毕

    QModelIndex m_sDataSendOnlineCindex;   // 在线下发当前选中单元格


    void DownloadCurrentData();   //下载当前数据

    void MotorParameterInit();    //轴参数初始化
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
    Ui::Frm_Sys_Axis_Program *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_SYS_AXIS_PROGRAM_H
