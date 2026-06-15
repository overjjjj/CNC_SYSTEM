#ifndef FRM_TOOL_MAGAZINE_POP_UP_H
#define FRM_TOOL_MAGAZINE_POP_UP_H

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
class Frm_Tool_Magazine_Pop_Up;
}

class Frm_Tool_Magazine_Pop_Up : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Tool_Magazine_Pop_Up(QWidget *parent = nullptr);
    ~Frm_Tool_Magazine_Pop_Up();

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QTableWidget* tableWidget;
    void ReadCutterheadConfig();  //读取刀库配置

    QSettings* m_CutToolConfig;      //刀库配置
    void SetCutterheadTableWidget();
    int m_nToolNumber = 0;

    QTableWidgetItem *checkBox[32];

    int m_nOffsetRow = -1;
    QString m_strToolName = "";

    void CheckBoxSetSate();

signals:
   void SendToolMgzPopUpData(int nRow, QString strToolName);

public slots:
   void RecvOffsetRow(int nRow, QString strToolName);

private:
    Ui::Frm_Tool_Magazine_Pop_Up *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_TOOL_MAGAZINE_POP_UP_H
