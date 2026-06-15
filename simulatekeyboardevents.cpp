#include "simulatekeyboardevents.h"
#include "mainwindow.h"
#include "serialcomm/simulatekeyevent.h"

SimulateKeyboardEvents::SimulateKeyboardEvents()
{

}

void SimulateKeyboardEvents::SimulateKeyboardEvent()
{
    int nKey = -1;

    if(MainWindow::m_uKeyStatus_Dir[0] == 1)
    {
        nKey = Qt::Key_Up;
    }
    else if(MainWindow::m_uKeyStatus_Dir[1] == 1)
    {
        nKey = Qt::Key_Left;
    }
    else if(MainWindow::m_uKeyStatus_Dir[2] == 1)
    {
        nKey = Qt::Key_Right;
    }
    else if(MainWindow::m_uKeyStatus_Dir[3] == 1)
    {
        nKey = Qt::Key_Down;
    }
    else if(MainWindow::m_uKeyStatus_Page[0] == 1)
    {
        nKey = Qt::Key_PageUp;
    }
    else if(MainWindow::m_uKeyStatus_Page[1] == 1)
    {
        nKey = Qt::Key_PageDown;
    }
    else if(MainWindow::m_uKeyStatus_Space == 1)
    {
        nKey = Qt::Key_Space;
        qDebug()<<"chu fa kong ge ";
    }
    else if(MainWindow::m_uKeyStatus_BackSpace == 1)
    {
        nKey = Qt::Key_Backspace;
    }
    else if(MainWindow::m_uKeyStatus_Del == 1)
    {
        nKey = Qt::Key_Delete;
    }
    else if(MainWindow::m_uKeyStatus_Tab == 1)
    {
        nKey = Qt::Key_Tab;
    }


    if(nKey < 0)
    {
        m_nBtnPressLong = -1;
        return;
    }

    if(m_nBtnPressLong != nKey)
    {
        m_nBtnPressLong = nKey;
        m_nBtnPressStartTime = QDateTime::currentDateTime();
        QWidget *receiver = QApplication::focusWidget();
        if(receiver != NULL)
        {
            if (nKey == Qt::Key_Space)
            {
#ifdef Q_OS_LINUX
                SimulateKeyEvent::send_full_key_event(KEY_SPACE);
#endif
            }
            else
            {
                QKeyEvent keyPress(QEvent::KeyPress,nKey,Qt::NoModifier);
                QKeyEvent keyRelease(QEvent::KeyRelease, nKey, Qt::NoModifier);
                QApplication::sendEvent(receiver,&keyPress);
                QApplication::sendEvent(receiver,&keyRelease);
            }
        }
        qDebug()<<"按键连击误触发";
        receiver = NULL;
        return;
    }

    if(!m_bBtnPress)
    {
        m_nCurrentTime = QDateTime::currentDateTime();
        if(m_nBtnPressStartTime.msecsTo(m_nCurrentTime) > 1000)
        {
            m_bBtnPress = true;
            m_nBtnPressStartTime = m_nCurrentTime;
        }
        else
            return;
    }

    QWidget *receiver = QApplication::focusWidget();
    if(receiver != NULL)
    {
        if (nKey == Qt::Key_Space)
        {
 #ifdef Q_OS_LINUX
            SimulateKeyEvent::send_full_key_event(KEY_SPACE);
#endif
        }
        else
        {
            QKeyEvent keyPress(QEvent::KeyPress,nKey,Qt::NoModifier);
            QKeyEvent keyRelease(QEvent::KeyRelease, nKey, Qt::NoModifier);
            QApplication::sendEvent(receiver,&keyPress);
            QApplication::sendEvent(receiver,&keyRelease);
        }
    }
    receiver = NULL;
    return;
}
