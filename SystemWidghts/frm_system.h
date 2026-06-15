#ifndef FRM_SYSTEM_H
#define FRM_SYSTEM_H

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
#include "MyCombox.h"

namespace Ui {
class Frm_System;
}

class Frm_System : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_System(QWidget *parent = nullptr);
    ~Frm_System();
    QTimer* timer;
    QStandardItemModel *model;
    void AddListData();  //添加列表数据
    QSettings* m_sysGeneral;   //系统页内容配置

    QSettings* m_sysParameter;   //系统配置文件
    QSettings* m_CutToolConfig;   //刀库配置文件

    void SetPageBackground();  //设置页面背景

    MyCombox *ConfigComBox[19]; //Combox需要根据实际数量参数大小设置

    void ReadConfig();  //读取配置
    int m_nConfigNumber;



    void UpDataListData();  //更新列表数据

    QInputDialog* Idialog;

    double m_dManualSpeed = 0.0;         // 手动模式速度
    double m_dManualFastSpeed = 0.0;     // 手动模式快速速度
    double m_dZeroingSpeed = 0.0;        // 回零模式速度
    double m_dHandwheelSpeed = 0.0;      // 手轮模式速度
    double m_dMaxSpindeSpeed = 0.0;      // 主轴最大转速
    int m_nChuckValid = 0;               // 卡盘有效 1 夹紧有效 0 松开有效
    double m_dMaxManualSpeed = 0.0;      // 手动模式最大速度
    double m_dMaxAutoSpeed = 0.0;        // 自动模式最大速度
    double m_dToolSpeed = 0.0;           // 刀塔转速
    int m_nGCodeProgramWay = 0;          // G代码编程方式
    int m_n;

    int  m_nLastRowNumber = -1;     // 上次行号
    int  m_nLastColumnNumber = -1;  // 上次列号
    void CheckRowOrColumnChange();  // 检查行列号改变

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendMotorNumberChangeSignal();
   void SendPromptInfo(QString strInfo); //发送提示信息


public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void ComboBoxChange(int nidex);
   void ChangeToSysAdvanced();

private:
    Ui::Frm_System *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_SYSTEM_H
