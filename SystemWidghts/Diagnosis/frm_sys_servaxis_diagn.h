#ifndef FRM_SYS_SERVAXIS_DIAGN_H
#define FRM_SYS_SERVAXIS_DIAGN_H

#include <QWidget>
#include "mainwindow.h"

namespace Ui {
class Frm_Sys_ServAxis_Diagn;
}

class Frm_Sys_ServAxis_Diagn : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_ServAxis_Diagn(QWidget *parent = nullptr);
    ~Frm_Sys_ServAxis_Diagn();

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
   Ui::Frm_Sys_ServAxis_Diagn *ui;
};


#endif // FRM_SYS_SERVAXIS_DIAGN_H
