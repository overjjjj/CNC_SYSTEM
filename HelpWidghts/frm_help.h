#ifndef FRM_HELP_H
#define FRM_HELP_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QStandardItem>

namespace Ui {
class Frm_Help;
}

class Frm_Help : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Help(QWidget *parent = nullptr);
    ~Frm_Help();
    QTimer* timer;
    QStandardItemModel *model;
    void AddListData();  //添加列表数据

    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景

    void LoadCurAlarmList();

    //定时添加当前报警行
    void AddCurAlarmData();

    //在复位时执行
    void RemoveAllRow();

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();



private:
    Ui::Frm_Help *ui;

    bool firstFlag = true;

public:

    static QList<QString> m_ListCurAlarm;
};

#endif // FRM_HELP_H
