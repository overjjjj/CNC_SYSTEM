#ifndef FRM_SYS_MOTOR_DIAGNOSIS_H
#define FRM_SYS_MOTOR_DIAGNOSIS_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QStandardItem>
#include <QTextCodec>
#include <QButtonGroup>
#include "mainwindow.h"

namespace Ui {
class Frm_Sys_Motor_Diagnosis;
}

class Frm_Sys_Motor_Diagnosis : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Motor_Diagnosis(QWidget *parent = nullptr);
    ~Frm_Sys_Motor_Diagnosis();

    QTimer* timer;
    QStandardItemModel *model;

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();    //设置页面背景

    QSettings* m_sysDiagnosis;   // 诊断配置文件

    void AddControlGroup();      //添加控件组
    QButtonGroup * group_1;      //对应？返回信息的第一字     0-23 对应 23-0
    QButtonGroup * group_2;      //对应？返回信息的第二字     0-23 对应 23-0

    int  m_nMotorNumber = 1;

    void PageRefresh(int nMotorNum);      //页面刷新
    static QString m_strStatusQueryback;  // 状态查询返回
signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

private:
    Ui::Frm_Sys_Motor_Diagnosis *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_SYS_MOTOR_DIAGNOSIS_H
