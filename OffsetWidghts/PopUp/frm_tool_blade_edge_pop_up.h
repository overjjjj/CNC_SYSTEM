#ifndef FRM_TOOL_BLADE_EDGE_POP_UP_H
#define FRM_TOOL_BLADE_EDGE_POP_UP_H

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
#include <QStandardItem>

namespace Ui {
class Frm_Tool_Blade_Edge_Pop_Up;
}

class Frm_Tool_Blade_Edge_Pop_Up : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Tool_Blade_Edge_Pop_Up(QWidget *parent = nullptr);
    ~Frm_Tool_Blade_Edge_Pop_Up();

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QTableWidget* tableWidget;
    void ReadCutterheadConfig();  //读取刀库配置

    QSettings* m_CutToolConfig;      //刀库配置
    void SetCutterheadTableWidget();
    QTableWidgetItem *checkBox[32];

    int m_nMaxBladeEdge = 0;   //最大刀沿
    QString m_strToolName = "";
    int m_nOffsetRow = -1;
    QString m_strBladeEdge = "";

    void CheckBoxSetSate();

signals:
   void SendBladeEdgePopUpData(int nRow, QString strBladeEdge);
   void SendPromptInfo(QString strMessage);  //发送提示信息

public slots:
   void RecvOffsetRow(int nRow, QString strToolName);

private:
    Ui::Frm_Tool_Blade_Edge_Pop_Up *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_TOOL_BLADE_EDGE_POP_UP_H
