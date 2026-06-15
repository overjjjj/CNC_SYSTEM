#ifndef FRM_MAIN_H
#define FRM_MAIN_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QTextBlock>
#include "mainwindow.h"
#include <QFrame>
#include "simulatekeyboardevents.h"

namespace Ui {
class Frm_Main;
}

class Frm_Main : public QWidget,SimulateKeyboardEvents
{
    Q_OBJECT

public:
    explicit Frm_Main(QWidget *parent = nullptr);
    ~Frm_Main();
    QTimer* timer;
    QString m_strLoadFileName = "";

    QSettings* m_sysParameter;   //系统配置文件
    QSettings* m_sysGeneral;   //
    QSettings* m_CutToolConfig;   //
    QSettings* m_MachineParam;      //加工信息
    void SetPageBackground();  //设置页面背景

    void PresetsProcessParameter();  //预设加工参数

    int m_nFindCodeRowNumber = 0;
    void ProgramSearch();  //程序查找

    void SetQTextEditHighlight(int nRow);  //设置文本某行高亮

    int m_nWidgetNumber = 0;

    QList<QWidget*> widget_SubPageList;
    QList<QLabel*> lab_MinorFontList;    //小字体列表
    QList<QLabel*> lab_MinorFontList_gray;    //小字体列表
    QList<QLabel*> lab_MediumFontList; //中字体列表
    QList<QLabel*> lab_MediumFontList_gray; //中字体列表
    QList<QLabel*> lab_LargeFontList;  //大字体列表
    QList<QLabel*> lab_TitleList;      //标题栏列表
    QList<QFrame*> line_SpliteList;    //分割线列表

    void AddControlList();    //添加控件列表
    int m_nTest = 0;

    int m_nGCodeRunNumLast = -1;

    void ReadConfigMachine();   //读取加工信息

    void SaveConfigMachine();   //保存加工信息

    void TDFS_Refresh();   //TDFS数据刷新
    void MotorPosRefersh(); //电机位置刷新
    int ntemp = 0;
    int m_nLineNumber = 0;
    int m_nMotorNumber = 3;   //系统轴数
    QStringList m_lsModeCode; //模态代码列表

    void IsHighLightModeCode(QStringList strList);   //是否高亮模态G代码
    QStringList m_strListHighModeGLast;              // 取消前一次高亮
    QString m_strLastHighLightModeCode = "";

    int m_nCutterNumberLast = -1;
    int m_nGModalHighLineNumberLast = -1;

    /******************** 编辑模式 *************************/
    bool m_bEnterEdit = false;  //是否进入编辑模式
    void EnterEdit_Mode();      //进入编辑模式
    void SaveExitEdit_Mode();       //保存退出编辑模式

    QString Sec_To_Time_Str(double sec);     //将秒转时分秒

    void CancelLastHighlight();   // 取消前一次高亮

    bool m_bHighlight = false;   // 程序高亮标志

    void JumpSegments(); // 跳段

    void MergeCopiesFiles(QString filePath,QStringList* listCopiesFiles);   // 合并副本文件

    QStringList strlistGCode;
    int  m_nCurrentLineNumStart = -1;  //当前起始行号
    int  m_nCurrentLineNumEnd = -1;    //当前结束行号
    int  m_nLastLineNumEnd = -1;    //前一次结束行号


signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString);
   void LoadingGCodeAgain();      //重新加载G代码

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void SetMotorNumber();    //设置轴数
   void LoadingGCode();      //加载G代码

   //初始化坐标位置颜色
   void setPosControlColor();

   void MDIFileSave();         // MDI文件保存
   void LoadingMDICode();      //加载MDI代码


private:
    Ui::Frm_Main *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件

    bool eventFilter(QObject *watched, QEvent *event);

    QString MinorFontStyle;

    QString mediumFontStyle;

    QString mediumFontStyle_gray;

    QString MinorFontStyle_gray;

};

#endif // FRM_MAIN_H
