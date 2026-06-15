#ifndef FRM_OVERALL_DIAGNOSIS_H
#define FRM_OVERALL_DIAGNOSIS_H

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
class Frm_Overall_Diagnosis;
}

class Frm_Overall_Diagnosis : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Overall_Diagnosis(QWidget *parent = nullptr);
    ~Frm_Overall_Diagnosis();

    QTimer* timer;
    QStandardItemModel *model;

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();    //设置页面背景

    QSettings* m_sysDiagnosis;   // 诊断配置文件

    void AddControlGroup();      //添加控件组
    QButtonGroup * group_1;      //对应？？？返回信息的第一字    0-23 对应 23-0
    QButtonGroup * group_2;      //对应？？？返回信息的第二字    0-23 对应 23-0

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

   void RecvStatusData(QString strRecv);

private:
    Ui::Frm_Overall_Diagnosis *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_OVERALL_DIAGNOSIS_H
