#ifndef FRM_SYS_POSITION_DIAGNOSIS_H
#define FRM_SYS_POSITION_DIAGNOSIS_H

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
#include <QButtonGroup>

namespace Ui {
class Frm_Sys_Position_Diagnosis;
}

class Frm_Sys_Position_Diagnosis : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Position_Diagnosis(QWidget *parent = nullptr);
    ~Frm_Sys_Position_Diagnosis();

    QTimer* timer;
    QStandardItemModel *model;

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();    //设置页面背景

    QSettings* m_sysDiagnosis;   //系统配置文件

    void AddControlGroup();      //添加控件组
    QButtonGroup * ButtonGroup;

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();


private:
    Ui::Frm_Sys_Position_Diagnosis *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_SYS_POSITION_DIAGNOSIS_H
