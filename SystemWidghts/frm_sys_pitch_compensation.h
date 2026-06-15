 #ifndef FRM_SYS_PITCH_COMPENSATION_H
#define FRM_SYS_PITCH_COMPENSATION_H

#include <QWidget>
#include "mainwindow.h"
#include "./Pitch/mypitchcaucle.h"
#include <QStandardItem>
#include <QSettings>

namespace Ui {
class Frm_Sys_Pitch_Compensation;
}

class Frm_Sys_Pitch_Compensation : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Pitch_Compensation(QWidget *parent = nullptr);
    ~Frm_Sys_Pitch_Compensation();

    QTimer* timer;
    void AddListData();  //添加列表数据

    void SetPageBackground();  //设置页面背景

    //定时添加当前报警行
    void AddCurAlarmData(int Axes);

    //在复位时执行
    void RemoveAllRow();

    //保存当前的螺距补偿参数
    void WritePitch_To_File(int AxesId);
    //初始化时读取螺补参数
    void GetPitchParam_Init(int AxesId);

    //void WriteZeroOffset_To_File(int AxesId);

    //保存当前的螺距补偿参数
    void WritePitchSort_To_File(int AxesId);
    //初始化时读取螺补参数
    void GetPitchParamSort_Init(int AxesId);


    //保存当前螺距补偿前置参数
    void WritePrePitchParam_To_File(int AxesId);

    void GetPrePitchParam_Init(int AxesId);

    void SetPrePitchParam(int AxesId);

    void SetPrePitchParam2(int AxesId);

    void SystemInit(int nInitStart,QStringList strSendToPMAC);   //参数初始化
     //读取当前螺距补偿值
    void GetPitchfromTable(int AxesId);

    //更新数据
    void UpdataListPitch();


    void CauclePos_Laser(int AxesId);

    void setPlaceholdeText();


signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息

public slots:

    void SelectButtonSlot(QString btnName);
    void StateRefresh();
    void TimeStart();
    void TimeStop();


protected:
    //事件过滤器（过滤Return事件）
    bool eventFilter(QObject *obj, QEvent *event);


private slots:
    void on_comboBox_currentIndexChanged(int index);

private:

    void setCurAxes(int AxesId);

private:
    Ui::Frm_Sys_Pitch_Compensation *ui;


    int  m_nMotorNumber = 1;

    MyPitchCaucle m_PitchCaucle;

    QStandardItemModel *model;

    QSettings* m_sysParameter;   //系统配置文件
};

#endif // FRM_SYS_PITCH_COMPENSATION_H
