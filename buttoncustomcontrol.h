#ifndef BUTTONCUSTOMCONTROL_H
#define BUTTONCUSTOMCONTROL_H

#include <QWidget>
#include <QMouseEvent>
#include <QDebug>
#include <QResizeEvent>

namespace Ui {
class ButtonCustomControl;
}

class ButtonCustomControl : public QWidget
{
    Q_OBJECT

public:
    explicit ButtonCustomControl(QWidget *parent = nullptr);
    ~ButtonCustomControl();

    int a=3;

    void SetCustomControl(QString labPicture, QString labName = nullptr);

    void SetEmitEven();

signals:
   void CustomControlSignal(QString lab_Name);
   void LeftArrowSignal();
   void RightArrowSignal();
   void RightButtonSignal();

private:
    Ui::ButtonCustomControl *ui;
    QString m_labPicture;
    QString m_labName;
    void mousePressEvent(QMouseEvent *event);//鼠标按下事件
    void resizeEvent(QResizeEvent *event);
    void UpdatePicture();

};

#endif // BUTTONCUSTOMCONTROL_H
