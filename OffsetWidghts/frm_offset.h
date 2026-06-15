#ifndef FRM_OFFSET_H
#define FRM_OFFSET_H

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
#include "MyCombox.h"
#include "OffsetWidghts/PopUp/frm_tool_magazine_pop_up.h"
#include "OffsetWidghts/PopUp/frm_tool_blade_edge_pop_up.h"
#include "GCodeCmd.h"


namespace Ui {
class Frm_Offset;
}
typedef struct Magazine
{
    QString m_strToolName;  //刀具名
    int m_nMaxBladeEdge;    //最大刀沿
}_magazine;

class Frm_Offset : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Offset(QWidget *parent = nullptr);
    ~Frm_Offset();

    QList<QWidget*> widget_SubPageList;
    QList<QLabel*> lab_MinorFontList; //小字体列表
    QList<QLabel*> lab_MediumFontList; //中字体列表
    QList<QLabel*> lab_LargeFontList;  //大字体列表
    QList<QLabel*> lab_TitleList;      //标题栏列表
    QList<QFrame*>  line_SpliteList;    //分割线列表
    void AddControlList();    //添加控件列表
    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    QSettings* m_sysGeneral;   //

    void SetPageBackground();  //设置页面背景
    QTableWidget* tableWidget;
    int m_nTableRow = 6;  //列表行数

    QSettings* m_CutToolConfig;   //刀库配置
    int m_nToolNumber;    //刀具数
    QString m_strCutterhead[16];  //刀盘使用中
    void ReadCutterheadConfig();  //读取刀盘配置

    Magazine* magazine;
    void SetCutterheadTableWidget(int nLevel);     //设置刀盘列表

    Frm_Tool_Magazine_Pop_Up* ToolMgzPopUp;

    Frm_Tool_Blade_Edge_Pop_Up* BladeEdgePopUp;

    int m_nMotorNumber = 3;   //系统轴数
    int m_nCurrentSysMotorNum = 0;   //当前系统轴数
    void MotorPosRefersh(); //电机位置刷新

    void SaveDownload();  //  保存下发
    void WriteZ0();    //  写入Z0

    //void SaveToolOffSetToLst(PL_ToolOffset toolOffset);

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息
   void SendRowToMgzPopup(int nRow, QString strToolName);
   void SendRowToBladeEdgePopup(int nRow, QString strToolName);

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void ComboBoxChange(int nIndex);
   void RecvMagazineList(QString strList);
   void SetMotorNumber();    //设置轴数
   void RecvToolMgzPopUpData(int nRow, QString strToolName);  //接收刀库弹窗数据
   void RecvBladeEdgePopUpData(int nRow, QString strBladeEdge);  //接收刀沿弹窗数据
   void RecvPromptInfo(QString strMessage);  //接收提示信息

private:
    Ui::Frm_Offset *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件

    bool eventFilter(QObject *watched, QEvent *event);

    bool stringContainsLetter(const QString &str) {
           for (QChar c : str) {
               if (c.isLetter()) {
                   return true; // 如果找到至少一个字母，返回true
               }
           }
           return false; // 如果没有找到字母，返回false
       }

       bool hasSingleChar(const QString &str,QChar charbuf) {
           int count = 0;
           for (QChar c : str) {
               if (c == charbuf) {
                   count++;
                   if (count > 1) {
                       return false; // 发现多于一个字符，直接返回false
                   }
               }
           }
           return count == 1; // 返回count的最终状态
       }

private:

    QList<PL_ToolOffsetParam> m_ToolOffSetLst;
};

#endif // FRM_OFFSET_H
