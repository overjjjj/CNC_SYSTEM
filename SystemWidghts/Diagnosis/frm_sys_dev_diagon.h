#ifndef FRM_SYS_DEV_DIAGON_H
#define FRM_SYS_DEV_DIAGON_H

#include <QWidget>
#include "mainwindow.h"

namespace Ui {
class Frm_Sys_Dev_Diagon;
}

class Frm_Sys_Dev_Diagon : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Dev_Diagon(QWidget *parent = nullptr);
    ~Frm_Sys_Dev_Diagon();

    QTimer* timer;

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();    //设置页面背景

    void setwidgetStyle(QString strStyle);

    void setStatus_Lab();

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

private:
    Ui::Frm_Sys_Dev_Diagon *ui;
};

#endif // FRM_SYS_DEV_DIAGON_H
