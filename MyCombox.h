#ifndef MYCOMBOX_H
#define MYCOMBOX_H

#include <QObject>
#include <QComboBox>
#include <QKeyEvent>

#include <QtSerialPort/QSerialPortInfo>
#include <QtSerialPort/QSerialPort>

class MyCombox : public QComboBox
{
    Q_OBJECT
public:
    explicit MyCombox(QObject *parent = nullptr);

//    void hidePopup();
//    void showPopup();

signals:

private:
    void keyPressEvent(QKeyEvent *event); //键盘按下事件

protected:
    //事件过滤器（过滤Return事件）
    bool eventFilter(QObject *obj, QEvent *event);

};

#endif // MYCOMBOX_H
