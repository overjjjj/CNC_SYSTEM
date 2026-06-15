#ifndef FRM_OFFSET_MAGAZINE_LIST_H
#define FRM_OFFSET_MAGAZINE_LIST_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QComboBox>
#include <QSignalMapper>
#include <QKeyEvent>
#include "mainwindow.h"

namespace Ui {
class Frm_Offset_Magazine_List;
}

class Frm_Offset_Magazine_List : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Offset_Magazine_List(QWidget *parent = nullptr);
    ~Frm_Offset_Magazine_List();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QTableWidget* tableWidget;

    QSettings* m_CutToolConfig;      //刀库配置
    int m_nToolNumber;                 //刀具数

    void ReadCutterheadConfig();  //读取刀库配置
    void SetCutterheadTableWidget();

    bool m_bAddToolNumber = false; //是否新增刀具
    void AddToolNumber();  //新增刀具

    bool m_bChangeToolParameter = false; //是否更改刀具参数
    void ChangeToolParameter(); //更改刀具参数
    void SaveToolNumber(); //保存刀具

signals:
    void SendMagazineList(QString strList);
    void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
    void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

private:
    Ui::Frm_Offset_Magazine_List *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_OFFSET_MAGAZINE_LIST_H
