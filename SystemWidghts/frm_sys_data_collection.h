#ifndef FRM_SYS_DATA_COLLECTION_H
#define FRM_SYS_DATA_COLLECTION_H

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
class Frm_Sys_Data_Collection;
}

class Frm_Sys_Data_Collection : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Data_Collection(QWidget *parent = nullptr);
    ~Frm_Sys_Data_Collection();
    QTimer* timer;
    QStandardItemModel *model;
    void UpDataListData(int nMotorNumber);  //更新列表数据

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QSettings* m_sysMainAxisP;   //主轴参数

    void DownloadCurrentData();   //下载当前数据

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void RecvData(QString RecvData);  //接收数据

   void MotorParameterInit();    //轴参数初始化

private:
    Ui::Frm_Sys_Data_Collection *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件


    int  m_nMotorNumber = 0;
    int  m_nMotorLastNumber = 0;

    QModelIndex m_sDataSendOnlineCindex;   // 在线下发当前选中单元格
};

#endif // FRM_SYS_DATA_COLLECTION_H
