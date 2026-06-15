#ifndef FRM_SYS_PARAMETER_H
#define FRM_SYS_PARAMETER_H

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
#include <QKeyEvent>
#include <QInputDialog>

namespace Ui {
class Frm_Sys_Parameter;
}

class Frm_Sys_Parameter : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Parameter(QWidget *parent = nullptr);
    ~Frm_Sys_Parameter();
    QTimer* timer;
    QStandardItemModel *model;
    void UpDataListData();  //添加列表数据
    QSettings* m_sysGeneral;   //系统页内容配置

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景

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
    Ui::Frm_Sys_Parameter *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件

    typedef struct Sys_Param
    {

        QString name;

        QString val;

    }PL_Sys_Param;



    QList<PL_Sys_Param> m_Lst_SysP;
};

#endif // FRM_SYS_PARAMETER_H
