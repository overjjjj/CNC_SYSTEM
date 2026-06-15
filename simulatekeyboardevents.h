#ifndef SIMULATEKEYBOARDEVENTS_H
#define SIMULATEKEYBOARDEVENTS_H

#include <QKeyEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QWidget>
#include <QApplication>
#include <QDateTime>

class SimulateKeyboardEvents
{
public:
    SimulateKeyboardEvents();

    void SimulateKeyboardEvent();   //模拟键盘事件


    int m_nBtnPressLong = -1;
    bool m_bBtnPress = false;           // 按键按下标志
    QDateTime m_nBtnPressStartTime;         // 按键按下开始时间
    QDateTime m_nCurrentTime;               // 当前时间


};

#endif // SIMULATEKEYBOARDEVENTS_H
