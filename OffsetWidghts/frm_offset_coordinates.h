#ifndef FRM_OFFSET_COORDINATES_H
#define FRM_OFFSET_COORDINATES_H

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
#include <QTabBar>
#include "GCodeCmd.h"

namespace Ui {
class Frm_Offset_Coordinates;
}

class Frm_Offset_Coordinates : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Offset_Coordinates(QWidget *parent = nullptr);
    ~Frm_Offset_Coordinates();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    QTableWidget* tableWidget;

    QSettings* m_ConfigG54_G59;   //G54-G59配置
    void ReadG54_G59Config(int nLevel);  //读取G54_G59配置  nLevel
    QString m_strG54_G59Name[7];  //G54_G59名称

    QList<QWidget*> widget_SubPageList;
    QList<QLabel*> lab_MinorFontList; //小字体列表
    QList<QLabel*> lab_MediumFontList; //中字体列表
    QList<QLabel*> lab_LargeFontList;  //大字体列表
    QList<QLabel*> lab_TitleList;      //标题栏列表
    QList<QFrame*>  line_SpliteList;    //分割线列表
    void AddControlList();    //添加控件列表

    QStringList m_strSendToPMAC;

    void SystemInit(int nInitStart,QStringList strSendToPMAC);   //参数初始化

    void GetDownloadData(QString* strSend,QString name_G,QString name_Motor,QString currentData);    //获取发送数据

    int  m_nLastRowNumber = -1;     // 上次行号
    int  m_nLastColumnNumber = -1;  // 上次列号
    void CheckRowOrColumnChange();  // 检查行列号改变

    QSettings* m_sysGeneral;   //
    int m_nMotorNumber = 3;   //系统轴数
    int m_nCurrentSysMotorNum = 0;   //当前系统轴数
    void MotorPosRefersh();   //电机位置刷新

    void ImportPosCompen(int nPosition);   //导入位置补偿

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

   void SetMotorNumber();    //设置轴数

private:
    Ui::Frm_Offset_Coordinates *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件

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

        QList<PL_ToolCoordOffSet> m_ToolCoordOffLst;
};

#endif // FRM_OFFSET_COORDINATES_H
