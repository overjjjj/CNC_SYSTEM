#ifndef FRM_SYS_FPGA_H
#define FRM_SYS_FPGA_H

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
class Frm_Sys_FPGA;
}

class Frm_Sys_FPGA : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_FPGA(QWidget *parent = nullptr);
    ~Frm_Sys_FPGA();
    QTimer* timer;
    QStandardItemModel *model;
    void UpDataListData();  //更新列表数据

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QSettings* m_sysFPGA;   //FPGA参数

    void DownloadCurrentData();   //下载当前数据

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

private:
    Ui::Frm_Sys_FPGA *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_SYS_FPGA_H
