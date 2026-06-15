#ifndef FRM_GRAPHICS_H
#define FRM_GRAPHICS_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QMessageBox>
#include <QButtonGroup>
#include "mainwindow.h"
#include "GraphicsWidghts/TwoDimensionalGraphics/graphwidget.h"


namespace Ui {
class Frm_Graphics;
}

class Frm_Graphics : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Graphics(QWidget *parent = nullptr);
    ~Frm_Graphics();
    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景

    QList<QLabel*> lab_SelectList;    //  标签 列表
    void AddControlList();
    /**
     * @brief 解析空跑G代码后通过LIST GAT获得的运行坐标
     * @param pos [in] 需要解析的坐标拼接成一个QString字符串
     */
    void parseFakePos(QString &pos);

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);

public slots:
    void SelectButtonSlot(QString btnName);
    void StateRefresh();
    void TimeStart();
    void TimeStop();
    void ReadGCodeList(QList<GCodePos> list, int type);
    void setPathPointSlot(double x, double z);
    void setPLCStatusSlot(int status);

protected:
    bool eventFilter(QObject *object, QEvent *event) override;
    virtual void keyPressEvent(QKeyEvent *event) override;

private:
    long int hexstrtoNeg12(QString strNumber);
    long int hexstrtoNeg6(QString strNumber);

private:
    Ui::Frm_Graphics *ui;
};

#endif // FRM_GRAPHICS_H
