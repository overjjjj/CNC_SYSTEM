#ifndef FRM_SYS_MAINAXISSTATIS_DIAG_H
#define FRM_SYS_MAINAXISSTATIS_DIAG_H

#include <QWidget>
#include "mainwindow.h"

namespace Ui {
class Frm_Sys_MainAxisStatis_Diag;
}

class Frm_Sys_MainAxisStatis_Diag : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_MainAxisStatis_Diag(QWidget *parent = nullptr);
    ~Frm_Sys_MainAxisStatis_Diag();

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
    Ui::Frm_Sys_MainAxisStatis_Diag *ui;
};

#endif // FRM_SYS_MAINAXISSTATIS_DIAG_H
