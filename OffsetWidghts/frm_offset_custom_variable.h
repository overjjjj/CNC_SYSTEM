#ifndef FRM_OFFSET_CUSTOM_VARIABLE_H
#define FRM_OFFSET_CUSTOM_VARIABLE_H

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
class Frm_Offset_Custom_Variable;
}

class Frm_Offset_Custom_Variable : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Offset_Custom_Variable(QWidget *parent = nullptr);
    ~Frm_Offset_Custom_Variable();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QTableWidget* tableWidget;

    void SetCustomVariableForm();   //设置自定义变量表格
    void ReadCustomVariable();      //读取自定义变量


signals:
    void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
    void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void ReceiveData(QString strRecv);  //接收返回数据
private:
    Ui::Frm_Offset_Custom_Variable *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_OFFSET_CUSTOM_VARIABLE_H
