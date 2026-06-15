#ifndef FRM_SYS_ADVANCED_DEBUG_H
#define FRM_SYS_ADVANCED_DEBUG_H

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
#define setbit(x,y) x|=(1<<y) //将X的第Y位置1
#define clrbit(x,y) x&=~(1<<y) //将X的第Y位清0
//获取第bit位
#define GET_BIT(x,bit) ((x&(1<<bit))>>bit)

namespace Ui {
class Frm_Sys_Advanced_Debug;
}

class Frm_Sys_Advanced_Debug : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Advanced_Debug(QWidget *parent = nullptr);
    ~Frm_Sys_Advanced_Debug();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QString m_strSendCmdCurrent = "";   //当前发送命令

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void ReceiveData(QString strRecv);

private slots:
   void on_btn_Sign_Exclamation_clicked();

   void on_btn_Sign_At_clicked();

   void on_btn_Sign_Hsah_clicked();

   void on_btn_Sign_Dollar_clicked();

   void on_btn_Sign_Percent_clicked();

   void on_btn_Sign_Caret_clicked();

   void on_btn_Sign_Ampersand_clicked();

   void on_btn_Sign_Asterisk_clicked();

   void on_btn_Sign_Open_Parenthesis_clicked();

   void on_btn_Sign_Close_Parenthesis_clicked();

private:
    Ui::Frm_Sys_Advanced_Debug *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_SYS_ADVANCED_DEBUG_H
