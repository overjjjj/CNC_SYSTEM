#include "serialthread.h"
#include "mainwindow.h"

#include "simulatekeyevent.h"
#ifdef Q_OS_LINUX
#include <linux/input-event-codes.h>
#endif


SerialThread::SerialThread(QObject *parent)
    :QThread(parent)
{
    m_runFlag = false;
    m_serial = new MySerialPort;
    connect(this, &SerialThread::finished, this, &SerialThread::deleteLater);
}

SerialThread::~SerialThread()
{
    m_runFlag = false;
    this->wait();
    this->deleteLater();
}

void SerialThread::run()
{

    if (m_serial->OpenSerP("/dev/ttyS3", QSerialPort::Baud115200, QSerialPort::Data8) == OpenSP_Err) {
        m_runFlag = false;
        MainWindow::m_bSerialConnectSuccess  =false;
        return;
    }

#ifdef Q_OS_LINUX
    if (SimulateKeyEvent::init_dev("/dev/uinput") < 0) {
        m_runFlag = false;
        MainWindow::m_bSerialConnectSuccess  =false;
        return;
    }
#endif
    MainWindow::m_bSerialConnectSuccess  = true;

    m_FirstFlag = true;

    while (m_runFlag) {
#if 0       //此方法不行
        if (m_serial->m_SerialPort->waitForReadyRead(50)) {
            recvData();
        }
#endif

#if 1

        if(m_serial->getRevDataSize() > 0)
        {
            recvData();
        }

        msleep(10);
#endif

    }

    m_serial->closeSerP();
#ifdef Q_OS_LINUX
    SimulateKeyEvent::close_dev();
#endif
   MainWindow::m_bSerialConnectSuccess  = false;
}

void SerialThread::recvData()
{
    QList<UART_MISO_GET> m_List_temp = m_serial->recvData();

    for(int i = 0; i < m_List_temp.size();i++)
    {
        UART_MISO_GET temp = m_List_temp[i];

        if (temp.crc_err != 0)
        {
            QByteArray write;
            write.append(QString::number(temp.uart_miso.head,16));
            write.append(QString::number(temp.uart_miso.dataLen,16));
            write.append(QString::number(temp.uart_miso.address,16));
            write.append(QString::number(temp.uart_miso.run_state,16));
            write.append(QString::number(temp.uart_miso.data,16));
            write.append(QString::number(temp.uart_miso.crc_data,16));
            m_serial->writeData(write);

            return;
        }

        //qDebug() << "\n";

        //qDebug() << "temp.uart_miso.address_Ser = " << temp.uart_miso.address;

        //qDebug() << "temp.uart_miso.data_Ser" << temp.uart_miso.data;

        //qDebug() << "\n";

        //面板输入（第一块面板）
        if(temp.uart_miso.address == 0x02)
        {
            unsigned short key_1 = KeyValueTranslations(temp.uart_miso.data & 0x00ff);
            unsigned short key_2 = KeyValueTranslations(temp.uart_miso.data & 0xff00);
            unsigned short key1_judge = temp.uart_miso.data & 0x00ff;
            unsigned short key_3 = (temp.uart_miso.data & 0xff00) >> 8;

            qDebug() << "Key_3" << key_3;

            static bool curStatusIsPress_Key = false;



#ifdef Q_OS_LINUX
            //斜车
        #ifdef Debug_INCLINE
            ///< 单键值发送
            if (key_2 == 0)
            {
                ///< 特殊处理,需要组合shift一起使用
                ///     Q                       W                       E                           R                       T
                    if ((key1_judge == 0x57) || (key1_judge == 0x45) || (key1_judge == 0x52) || (key1_judge == 0xEA) || (key1_judge == 0x59) ||
                            //      Y                   U                       I                       O                           P
                            (key1_judge == 0x55) || (key1_judge == 0x49) || (key1_judge == 0x4F) || (key1_judge == 0x50) || (key1_judge == 0x41) ||
                            //      A                       S                       D                   F                       G
                            (key1_judge == 0x44) || (key1_judge == 0x46) || (key1_judge == 0x47) || (key1_judge == 0x48) || (key1_judge == 0x4A) ||
                            //      H                       J                       K                   L                           Z
                            (key1_judge == 0x4B) || (key1_judge == 0x4C) || (key1_judge == 0xA0) || (key1_judge == 0x5A) || (key1_judge == 0x42) ||
                            //      X                       C                       V                   B                               N
                            (key1_judge == 0x4E) || (key1_judge == 0x4D) || (key1_judge == 0xA1) || (key1_judge == 0xA2) || (key1_judge == 0xA3) ||
                            //      M                       <                       >                       !                           #
                            (key1_judge == 0xA4) || (key1_judge == 0xA6) || (key1_judge == 0xA7) || (key1_judge == 0xAC) || (key1_judge == 0xAE) ||
                            //      *                       +                         ^                     &                           |
                            (key1_judge == 0xB6) || (key1_judge == 0xC2)|| (key1_judge == 0x0F) || (key1_judge == 0x1F) || (key1_judge == 0x2F) ||
                            //      @                       ~                       $                   %                           *
                            (key1_judge == 0xEC) || (key1_judge == 0xEB) || (key1_judge == 0xE1) || (key1_judge == 0xE2) || (key1_judge == 0xE3) ||
                            //      ?                    {                           }                       (                       )
                            (key1_judge == 0xE4) || (key1_judge == 0x02) || (key1_judge == 0x03) || (key1_judge == 0x04) || (key1_judge == 0x05) ||
                            //      :
                            (key1_judge == 0x06))
                    { ///< 大写字母 + * T
                        qDebug() << "this is SHift+" << key1_judge;
                        SimulateKeyEvent::send_button_event(KEY_LEFTSHIFT, 1);
                        SimulateKeyEvent::send_button_event(key_1, 1);
                        SimulateKeyEvent::send_button_event(key_1, 0);
                        SimulateKeyEvent::send_button_event(KEY_LEFTSHIFT, 0);
                    }
                    //          POS                         PROG                OFF                     SYS
                    else if ((key1_judge == 0xAD) || (key1_judge == 0xAF) || (key1_judge == 0xB0) || (key1_judge == 0xB3) ||
                             //     ALM                     HELP
                             (key1_judge == 0xB4) || (key1_judge == 0xB5) || (key1_judge == 0xE9)) {

                        switch (key1_judge) {

                        case 0xAD:

                            emit sendData_ChangeFun("POS");

                            break;
                        case 0xAF:

                            emit sendData_ChangeFun("PROG");

                            break;

                        case 0xB0:

                            emit sendData_ChangeFun("OFF");

                            break;

                        case 0xB3:

                            emit sendData_ChangeFun("SYS");

                            break;

                        case 0xB4:

                            emit sendData_ChangeFun("ALM");

                            break;

                        case 0xB5:

                            emit sendData_ChangeFun("HELP");

                            break;
                        }
                    }
                else {
                        if((key1_judge < 0xC4 || key1_judge > 0xDB) && (key1_judge != 0xBE) && (key1_judge != 0xB9) &&
                                ///                    Right               Down              PageUp             PageDown
                                        (key1_judge != 0xBD) && (key1_judge != 0xBF) && (key1_judge != 0xB8) && (key1_judge != 0xBA) &&
                                ///                             Space                               BackSpace
                                        ((key1_judge != 0xE6) && (key1_judge != 0x5F)) && ((key1_judge != 0xB2) && (key1_judge != 0x53)) &&
                                ///              Delete                 Tab
                                        (key1_judge != 0xB7) && (key1_judge != 0x56))
                        {
                            qDebug() << "this is others";
                            SimulateKeyEvent::send_full_key_event(key_1);
                        }
                }
            ///< 组合键值发送
            }
            else {
                ///                F1                F24                 Up                   LEFT
                if((key1_judge < 0xC4 || key1_judge > 0xDB) &&  (key1_judge != 0xB9) &&(key1_judge != 0xBD) &&
                        ///                    Right               Down              PageUp             PageDown
                                 (key1_judge != 0xBF)&&(key1_judge != 0xBE)  && (key1_judge != 0xB8) && (key1_judge != 0xBA) &&
                        ///                             Space                               BackSpace
                                ((key1_judge != 0xE6) && (key1_judge != 0x5F)) && ((key1_judge != 0xB2) && (key1_judge != 0x53)) &&
                        ///              Delete                 Tab
                                (key1_judge != 0xB7) && (key1_judge != 0x56))
                {
                    qDebug() << "this is key1_judge No Special Key";
                    SimulateKeyEvent::send_button_event(key_2, 1);
                    SimulateKeyEvent::send_button_event(key_1, 1);
                    SimulateKeyEvent::send_button_event(key_1, 0);
                    SimulateKeyEvent::send_button_event(key_2, 0);
                }
            }
            /// 键盘按下
            if (key_3 == 1) {
//                if(!curStatusIsPress_Key)
//                {
                    qDebug() << "this is an xia";

                    curStatusIsPress_Key = true;
//                }

                ///                F1                   F24                     Up                   LEFT
//                if((key1_judge >= 0xC4 && key1_judge <= 0xDB) || key1_judge == 0xB9 || key1_judge == 0xBD ||
//                ///                    Right               Down              PageUp             PageDown
//                        key1_judge == 0xBF || key1_judge == 0xBE || key1_judge == 0xB8 || key1_judge == 0xBA ||
//                ///                             Space                                BackSpace                                Delete                 Tab
//                        (key1_judge == 0xE6 || key1_judge == 0x5F) || (key1_judge == 0xB2 || key1_judge == 0x53) || key1_judge == 0xB7 || key1_judge == 0x56)
//                {
                    //qDebug() << "this is Up an xia";



                    ///         F1                  F24
                    if(key1_judge >= 0xC4 && key1_judge <= 0xDB)
                    {
                        MainWindow::m_uKeyStatus_Fx[key1_judge - 0xC4] = 1;
                        SimulateKeyEvent::send_button_event(key_1, 1);
                    }
                    ///Up
                    if(key1_judge == 0xB9)
                    {
                        MainWindow::m_uKeyStatus_Dir[0] = 1;
                    }
                    ///LEFT
                    if(key1_judge == 0xBD)
                    {
                        MainWindow::m_uKeyStatus_Dir[1] = 1;
                    }
                    ///RIGHT
                    if(key1_judge == 0xBF)
                    {
                        MainWindow::m_uKeyStatus_Dir[2] = 1;
                    }
                    ///DOWN
                    if(key1_judge == 0xBE)
                    {
                        MainWindow::m_uKeyStatus_Dir[3] = 1;
                    }
                    ///PageUp
                    if(key1_judge == 0xB8)
                    {
                        MainWindow::m_uKeyStatus_Page[0] = 1;
                    }
                    ///PageDown
                    if(key1_judge == 0xBA)
                    {
                        MainWindow::m_uKeyStatus_Page[1] = 1;
                    }
                    ///Space
                    if(key1_judge == 0xE6)
                    {
                        qDebug() << "this is Space An Xia";
                        MainWindow::m_uKeyStatus_Space = 1;
                    }
                    ///BackSpace
                    if(key1_judge == 0xB2 || key1_judge == 0x53)
                    {
                        MainWindow::m_uKeyStatus_BackSpace = 1;
                    }
                    ///Delete
                    if(key1_judge == 0xB7)
                    {
                        MainWindow::m_uKeyStatus_Del = 1;
                    }
                    ///Tab
                    if(key1_judge == 0x56)
                    {
                        MainWindow::m_uKeyStatus_Tab = 1;
                    }

//                }
            }
            /// 键盘松开
            else if (key_3 == 2) {

//                if(curStatusIsPress_Key)
//                {
                    qDebug() << "this is an song kai";

                    curStatusIsPress_Key = false;
//                }

                ///         F1                  F24
                if(key1_judge >= 0xC4 && key1_judge <= 0xDB)
                {
                    MainWindow::m_uKeyStatus_Fx[key1_judge - 0xC4] = 0;
                    SimulateKeyEvent::send_button_event(key_1, 0);
                }

                if(key1_judge == 0xB9)
                {
                    MainWindow::m_uKeyStatus_Dir[0] = 0;
                }

                if(key1_judge == 0xBD)
                {
                    MainWindow::m_uKeyStatus_Dir[1] = 0;
                }

                if(key1_judge == 0xBF)
                {
                    MainWindow::m_uKeyStatus_Dir[2] = 0;
                }

                if(key1_judge == 0xBE)
                {
                    MainWindow::m_uKeyStatus_Dir[3] = 0;
                }

                if(key1_judge == 0xB8)
                {
                    MainWindow::m_uKeyStatus_Page[0] = 0;
                }

                if(key1_judge == 0xBA)
                {
                    MainWindow::m_uKeyStatus_Page[1] = 0;
                }

                if(key1_judge == 0xE6)
                {
                    qDebug() << "this is Space Song Kai";
                    MainWindow::m_uKeyStatus_Space = 0;
                }

                if(key1_judge == 0xB2 || key1_judge == 0x53)
                {
                    MainWindow::m_uKeyStatus_BackSpace = 0;
                }

                if(key1_judge == 0xB7)
                {
                    MainWindow::m_uKeyStatus_Del = 0;
                }

                if(key1_judge == 0x56)
                {
                    MainWindow::m_uKeyStatus_Tab = 0;
                }

            }

                //平车
            #else
                        ///< 单键值发送
                        if (key_2 == 0) {
                            ///< 特殊处理,需要组合shift一起使用
                            if ((key1_judge > 0x40 && key1_judge <0x5B) || (key1_judge == 0xC2) || (key1_judge == 0xB6) || (key1_judge == 0xE4) || (key1_judge == 0xAA)) { ///< 大写字母 + * T
                                qDebug() << "this is SHift+" << key1_judge;
                                SimulateKeyEvent::send_button_event(KEY_LEFTSHIFT, 1);
                                SimulateKeyEvent::send_button_event(key_1, 1);
                                SimulateKeyEvent::send_button_event(key_1, 0);
                                SimulateKeyEvent::send_button_event(KEY_LEFTSHIFT, 0);
                            }
                            else {
                                ///                F1                F24                 Up                   LEFT
                                if((key1_judge < 0xC4 || key1_judge > 0xDB) && (key1_judge != 0xB4) && (key1_judge != 0xB8) &&
                                        ///                    Right               Down              PageUp
                                                (key1_judge != 0xBA) && (key1_judge != 0xBE) && (key1_judge != 0xB5) &&
                                        ///             PageDown            Space                       BackSpace
                                                (key1_judge != 0xBF) && (key1_judge != 0xAB) && (key1_judge != 0xB2) &&
                                        ///              Delete                 Tab
                                                 (key1_judge != 0xB7) && (key1_judge != 0xA0))
                                {
                                    SimulateKeyEvent::send_full_key_event(key_1);
                                }
                            }
                        ///< 组合键值发送
                        }
                        else {
                            ///                F1                F24                 Up                   LEFT
                            if((key1_judge < 0xC4 || key1_judge > 0xDB) && (key1_judge != 0xB4) && (key1_judge != 0xB8) &&
                                    ///                    Right               Down              PageUp
                                            (key1_judge != 0xBA) && (key1_judge != 0xBE) && (key1_judge != 0xB5) &&
                                    ///             PageDown            Space                       BackSpace
                                            (key1_judge != 0xBF) && (key1_judge != 0xAB) && (key1_judge != 0xB2) &&
                                    ///              Delete                 Tab
                                             (key1_judge != 0xB7) && (key1_judge != 0xA0))
                            {
                                SimulateKeyEvent::send_button_event(key_2, 1);
                                SimulateKeyEvent::send_button_event(key_1, 1);
                                SimulateKeyEvent::send_button_event(key_1, 0);
                                SimulateKeyEvent::send_button_event(key_2, 0);
                            }
                        }

                        ///将需要长按的按键特殊处理
                        if(key_3 == 0x01)
                        {
                            ///                F1                   F24                     Up                   LEFT
                            if((key1_judge >= 0xC4 && key1_judge <= 0xDB) || key1_judge == 0xB4 || key1_judge == 0xB8 ||
                            ///                    Right               Down              PageUp             PageDown
                                    key1_judge == 0xBA || key1_judge == 0xBE || key1_judge == 0xB5 || key1_judge == 0xBF ||
                            ///             Space            BackSpace               Delete                 Tab
                                    key1_judge == 0xAB || key1_judge == 0xB2 || key1_judge == 0xB7 || key1_judge == 0xA0)
                            {
                                qDebug() << "this is Up an xia";



                                ///         F1                  F24
                                if(key1_judge >= 0xC4 && key1_judge <= 0xDB)
                                {
                                    MainWindow::m_uKeyStatus_Fx[key1_judge - 0xC4] = 1;
                                    SimulateKeyEvent::send_button_event(key_1, 1);
                                }

                                if(key1_judge == 0xB4)
                                {
                                    MainWindow::m_uKeyStatus_Dir[0] = 1;
                                }

                                if(key1_judge == 0xB8)
                                {
                                    MainWindow::m_uKeyStatus_Dir[1] = 1;
                                }

                                if(key1_judge == 0xBA)
                                {
                                    MainWindow::m_uKeyStatus_Dir[2] = 1;
                                }

                                if(key1_judge == 0xBE)
                                {
                                    MainWindow::m_uKeyStatus_Dir[3] = 1;
                                }

                                if(key1_judge == 0xB5)
                                {
                                    MainWindow::m_uKeyStatus_Page[0] = 1;
                                }

                                if(key1_judge == 0xBF)
                                {
                                    MainWindow::m_uKeyStatus_Page[1] = 1;
                                }

                                if(key1_judge == 0xAB)
                                {
                                    MainWindow::m_uKeyStatus_Space = 1;
                                }

                                if(key1_judge == 0xB2)
                                {
                                    MainWindow::m_uKeyStatus_BackSpace = 1;
                                }

                                if(key1_judge == 0xB7)
                                {
                                    MainWindow::m_uKeyStatus_Del = 1;
                                }

                                if(key1_judge == 0xA0)
                                {
                                    MainWindow::m_uKeyStatus_Tab = 1;
                                }

                            }
                        }
                        else if (key_3 == 0x02) {
                            ///                F1                   F24                     Up                   LEFT
                            if((key1_judge >= 0xC4 && key1_judge <= 0xDB) || key1_judge == 0xB4 || key1_judge == 0xB8 ||
                                    ///                    Right               Down              PageUp             PageDown
                                            key1_judge == 0xBA || key1_judge == 0xBE || key1_judge == 0xB5 || key1_judge == 0xBF ||
                                    ///             Space            BackSpace               Delete                 Tab
                                            key1_judge == 0xAB || key1_judge == 0xB2 || key1_judge == 0xB7 || key1_judge == 0xA0)
                            {
                                qDebug() << "this is Up song kai";




                                ///         F1                      F24
                                if((key1_judge >= 0xC4 && key1_judge <= 0xDB))
                                {
                                    MainWindow::m_uKeyStatus_Fx[key1_judge - 0xC4] = 0;
                                    SimulateKeyEvent::send_button_event(key_1, 0);
                                }

                                if(key1_judge == 0xB4)
                                {
                                    MainWindow::m_uKeyStatus_Dir[0] = 0;
                                }

                                if(key1_judge == 0xB8)
                                {
                                    MainWindow::m_uKeyStatus_Dir[1] = 0;
                                }

                                if(key1_judge == 0xBA)
                                {
                                    MainWindow::m_uKeyStatus_Dir[2] = 0;
                                }

                                if(key1_judge == 0xBE)
                                {
                                    MainWindow::m_uKeyStatus_Dir[3] = 0;
                                }

                                if(key1_judge == 0xB5)
                                {
                                    MainWindow::m_uKeyStatus_Page[0] = 0;
                                }

                                if(key1_judge == 0xBF)
                                {
                                    MainWindow::m_uKeyStatus_Page[1] = 0;
                                }

                                if(key1_judge == 0xAB)
                                {
                                    MainWindow::m_uKeyStatus_Space = 0;
                                }

                                if(key1_judge == 0xB2)
                                {
                                    MainWindow::m_uKeyStatus_BackSpace = 0;
                                }

                                if(key1_judge == 0xB7)
                                {
                                    MainWindow::m_uKeyStatus_Del = 0;
                                }

                                if(key1_judge == 0xA0)
                                {
                                    MainWindow::m_uKeyStatus_Tab = 0;
                                }

                            }
                        }

            #endif
#endif
        }
        //面板控制（第二块面板）
        else if (temp.uart_miso.address == 0x03) {
            UART_MISO m_buf;
            m_buf.address = temp.uart_miso.address;
            m_buf.crc_data = temp.uart_miso.crc_data;
            m_buf.data = temp.uart_miso.data;
           // qDebug() << "m_buf.data" << m_buf.data;
            m_buf.dataLen = temp.uart_miso.dataLen;
            m_buf.head = temp.uart_miso.head;
            m_buf.run_state = temp.uart_miso.run_state;
            //memcpy(&m_buf,&temp.uart_miso,sizeof(UART_MISO));
            emit sendData_03(m_buf);
            msleep(50);
        }
    }

}

void SerialThread::startThread()
{
    m_runFlag = true;
    this->start();
}

void SerialThread::exitThread()
{
    m_runFlag = false;
}

unsigned short SerialThread::KeyValueTranslations(uint16_t nKeyValue)
{
//    if(nKeyValue > 0x29 && nKeyValue < 0x5B)
//    {
//        return nKeyValue;
//    }
   // qDebug() << "nKeyValue_S = " << nKeyValue;
#ifdef Q_OS_LINUX

    //斜车
    #ifdef Debug_INCLINE

    switch (nKeyValue) {


            case 0x51:  return KEY_ESC;                 // ESC
            case 0x57:  return KEY_Q;                   // Q
            case 0x45:  return KEY_W;                   // W
            case 0x52:  return KEY_E;                   // E
            case 0xEA:  return KEY_R;                   // R
            case 0x59:  return KEY_T;                   // T
            case 0x55:  return KEY_Y;                   // Y
            case 0x49:  return KEY_U;                   // U
            case 0x4F:  return KEY_I;                   // I
            case 0x50:  return KEY_O;                   // O
            case 0x41:  return KEY_P;                   // P
            case 0x53:  return KEY_BACKSPACE;           // BACKSPACE
            case 0x44:  return KEY_A;                   // A
            case 0x46:  return KEY_S;                   // S
            case 0x47:  return KEY_D;                   // D
            case 0x48:  return KEY_F;                   // F
            case 0x4A:  return KEY_G;                   // G
            case 0x4B:  return KEY_H;                   // H
            case 0x4C:  return KEY_J;                   // J
            case 0xA0:  return KEY_K;                   // K
            case 0x5A:  return KEY_L;                   // L
            case 0x58:  return KEY_LEFTBRACE;           // [
            case 0x43:  return KEY_RIGHTBRACE;          // ]
            case 0x02:  return KEY_LEFTBRACE;           //{(SHIFT+[)
            case 0x03:  return KEY_RIGHTBRACE;          //}(SHIFT+])
            case 0x04:  return KEY_9;                   // ((SHIFT+9)
            case 0x05:  return KEY_0;                   // )(SHIFT+0)
            case 0x06:  return KEY_SEMICOLON;           // :(SHIFT+;)
            case 0x56:  return KEY_TAB;                 // TAB
            case 0x42:  return KEY_Z;                   // Z
            case 0x4E:  return KEY_X;                   // X
            case 0x4D:  return KEY_C;                   // C
            case 0xA1:  return KEY_V;                   // V
            case 0xA2:  return KEY_B;                   // B
            case 0xA3:  return KEY_N;                   // N
            case 0xA4:  return KEY_M;                   // M
            case 0xA5:  return KEY_SEMICOLON;           // ;
            case 0xA6:  return KEY_COMMA;               // <(SHIFT+,)
            case 0xA7:  return KEY_DOT;                 // >(SHIFT+.)
            case 0xA8:  return KEY_ENTER;               // ENTER
            case 0xA9:  return KEY_LEFTSHIFT;           // LEFTSHIFT
            case 0xAA:  return KEY_LEFTCTRL;            // LEFTCTRL
            case 0xAB:  return KEY_LEFTALT;             // LEFTATL
            case 0xAC:  return KEY_1;                   // !(SHIFT+1)
            case 0xAD:  return 0xAD;                    // POS
            case 0xAE:  return KEY_3;                   // #(SHIFT+3)
            case 0xAF:  return 0xAF;                    // PROG
            case 0xB0:  return 0xB0;                    // OFF
            case 0x37:  return KEY_7;                   // 7
            case 0x38:  return KEY_8;                   // 8
            case 0x39:  return KEY_9;                   // 9
            case 0xB1:  return KEY_SLASH;               // /
            case 0xB2:  return KEY_BACKSPACE;           // BACK
            case 0xB3:  return 0xB3;                    // SYS
            case 0xB4:  return 0xB4;                    // ALM
            case 0xB5:  return 0xB5;                    // HELP
            case 0x34:  return KEY_4;                   // 4
            case 0x35:  return KEY_5;                   // 5
            case 0x36:  return KEY_6;                   // 6
            case 0xB6:  return KEY_8;                   // *(SHIFT+8)
            case 0xB7:  return KEY_DELETE;              // DEL
            case 0xB8:  return KEY_PAGEUP;              // PaUp
            case 0xB9:  return KEY_UP;                  // ↑
            case 0xBA:  return KEY_PAGEDOWN;            // PaDn
            case 0x31:  return KEY_1;                   // 1
            case 0x32:  return KEY_2;                   // 2
            case 0x33:  return KEY_3;                   // 3
            case 0xBB:  return KEY_MINUS;               // -
            case 0xBC:  return KEY_INSERT;              // INSERT
            case 0xBD:  return KEY_LEFT;                // ←
            case 0xBE:  return KEY_DOWN;                // ↓
            case 0xBF:  return KEY_RIGHT;               // →
            case 0xC0:  return KEY_EQUAL;               // =
            case 0x30:  return KEY_0;                   // 0
            case 0xC1:  return KEY_DOT;                 // .
            case 0xC2:  return KEY_EQUAL;               // +(SHIFT+=)
            case 0xC3:  return KEY_ENTER;               // INPUT(ENTER)

            case 0xEB:  return KEY_GRAVE;               // ~(SHIFT+`)
            case 0xEC:  return KEY_2;                   // @(SHIFT+2)

            case 0xE1:  return KEY_4;                   // $(SHIFT+4)
            case 0xE2:  return KEY_5;                   // %(SHIFT+5)
            case 0xE3:  return KEY_8;                   // *(SHIFT+8)
            case 0xE4:  return KEY_SLASH;               // ?(SHIFT+/)
            case 0xE5:  return KEY_COMMA;               // ,
            case 0xE6:  return KEY_SPACE;               // SPACE
            case 0xE7:  return KEY_LEFTSHIFT;           // SHIFT

            case 0x0F:  return KEY_6;                   // ^(SHIFT+6)
            case 0x1F:  return KEY_7;                   // &(SHIFT+7)
            case 0x2F:  return KEY_BACKSLASH;           // |(SHIFT+\)
            case 0x3F:  return KEY_BACKSLASH;           // (\)
            case 0x9F:  return KEY_DOT;                 // .
            case 0x5F:  return 0x5F;                    // 0x5F
            case 0x6F:  return KEY_LEFTSHIFT;           // SHIFT

            case 0xCA:  return KEY_F7;                  // F7
            case 0xC9:  return KEY_F6;                  // F6
            case 0xC8:  return KEY_F5;                  // F5
            case 0xC7:  return KEY_F4;                  // F4
            case 0xC6:  return KEY_F3;                  // F3
            case 0xC5:  return KEY_F2;                  // F2
            case 0xC4:  return KEY_F1;                  // F1
            case 0xCB:  return KEY_F8;                  // F8
            case 0xCC:  return KEY_F9;                  // F9
            case 0xCD:  return KEY_F10;                 // F10
            case 0xCE:  return KEY_F11;                 // F11
            case 0xCF:  return KEY_F12;                 // F12
            case 0xD0:  return KEY_F13;                 // F13
            case 0xD1:  return KEY_F14;                 // F14
            case 0xD2:  return KEY_F15;                 // F15
            case 0xD3:  return KEY_F16;                 // F16
            case 0xD4:  return KEY_F17;                 // F17
            case 0xD5:  return KEY_F18;                 // F18
            case 0xD6:  return KEY_F19;                 // F19
            case 0xD7:  return KEY_F20;                 // F20
            case 0xD8:  return KEY_F21;                 // F21
            case 0xD9:  return KEY_F22;                 // F22
            case 0xDA:  return KEY_F23;                 // F23
            case 0xDB:  return KEY_F24;                 // F24
            case 0xDC:  return 0xDC;                    // F25
            case 0xDD:  return 0xDD;                    // F26
            case 0xDE:  return 0xDE;                    // F27
            case 0xDF:  return 0xDF;                    // F28
            //default: return nKeyValue;
            }
    //平车
    #else
        switch (nKeyValue)
           {
               case 0xA0:return KEY_TAB;                                  //QT::Key_Tab          Tab
               case 0xA1:return KEY_SEMICOLON;                            //QT::Key_Semicolon    ;
               case 0xA2:return KEY_BACKSPACE;                            //QT::Key_Backspace    回退
               case 0xA3:return KEY_LEFTSHIFT;                            //QT::Key_Shift        Shift
               case 0xA4:return KEY_LEFTCTRL;                             //QT::Key_Control      Ctrl
               case 0xA5:return KEY_LEFTALT;                              //QT::Key_Alt          Alt
               case 0xA6:return KEY_BACKSLASH;                            //QT::Key_Backslash    "\"
               case 0xA7:return KEY_LEFTBRACE;                            //QT::Key_BracketLeft  [
               case 0xA8:return KEY_RIGHTBRACE;                           //QT::Key_BracketRight ]
               case 0xA9:return KEY_COMMA;                                //QT::Key_Comma        ,
               case 0xAA:return KEY_DOT;  //KEY_LEFTSHIFT+KEY_DOT                              //QT::Key_Minus        -
               case 0xAB:return KEY_SPACE;                                //QT::Key_Space        空格
               case 0xAC:return KEY_RIGHTSHIFT;                           //QT::Key_Shift        Shift
               case 0xAD:return 0xFF;                                     //QT::                 ALARM     ?
               case 0xAE:return KEY_ENTER;                                //QT::Key_Return       INPUT
               case 0xAF:return 0xFF;                                     //QT::                 CHANEL    ?
               case 0xB0:return 0xFF;                                     //QT::                 HELP      ?
               case 0xB1:return KEY_SLASH;                                //QT::Key_Slash        /
               case 0xB2:return KEY_BACKSPACE;                            //QT::Key_Backspace    回退
               case 0xB3:return 0xFF;                                     //QT::                 MEMU      ?
               case 0xB4:return KEY_UP;                                   //QT::Key_Up           ↑
               case 0xB5:return KEY_PAGEUP;                               //QT::Key_PageUp       PAGE UP
               case 0xB6:return KEY_8;//KEY_LEFTSHIFT+KEY_8;              //QT::Key_Asterisk     *
               case 0xB7:return KEY_DELETE;                               //QT::Key_Delete       DEL
               case 0xB8:return KEY_LEFT;                                 //QT::Key_Left         ←
               case 0xB9:return 0xFF;                                     //QT::                 CYC       ?
               case 0xBA:return KEY_RIGHT;                                //QT::Key_Right        →
               case 0xBB:return KEY_MINUS;                                //QT::Key_Minus        -
               case 0xBC:return KEY_INSERT;                               //QT::0x01000006       INSERT
               case 0xBD:return KEY_END;                                  //QT::Key_End          END
               case 0xBE:return KEY_DOWN;                                 //QT::Key_Down          ↓
               case 0xBF:return KEY_PAGEDOWN;                             //QT::Key_PageDown     PAGE DOWN
               case 0xC0:return KEY_EQUAL;                                //QT::Key_EQUAL        =
               case 0xC1:return KEY_DOT;                                  //QT::Key_Period	     .
               case 0xC2:return KEY_MINUS;//(KEY_LEFTSHIFT+KEY_EQUAL);    //QT::Key_Plus	       +
               case 0xC3:return KEY_ENTER;                                //QT::Key_Return	     INPUT
               case 0xC4:return KEY_F1;                                   //QT::Key_F1	         F1
               case 0xC5:return KEY_F2;                                   //QT::Key_F2	         F2
               case 0xC6:return KEY_F3;                                   //QT::Key_F3	         F3
               case 0xC7:return KEY_F4;                                   //QT::Key_F4	         F4
               case 0xC8:return KEY_F5;                                   //QT::Key_F5	         F5
               case 0xC9:return KEY_F6;                                   //QT::Key_F6	         F6
               case 0xCA:return KEY_F7;                                   //QT::Key_F7	         F7
               case 0xCB:return KEY_F8;                                   //QT::Key_F8	         F8
               case 0xCC:return KEY_F9;                                   //QT::Key_F9	         F9
               case 0xCD:return KEY_F10;                                  //QT::Key_F10	     F10
               case 0xCE:return KEY_F11;                                  //QT::Key_F11	     F11
               case 0xCF:return KEY_F12;                                  //QT::Key_F12	     F12
               case 0xD0:return KEY_F13;                                  //QT::Key_F13	     F13
               case 0xD1:return KEY_F14;                                  //QT::Key_F14	     F14
               case 0xD2:return KEY_F15;                                  //QT::Key_F15	     F15
               case 0xD3:return KEY_F16;                                  //QT::Key_F16	     F16
               case 0xD4:return KEY_F17;                                  //QT::Key_F17	     F17
               case 0xD5:return KEY_F18;                                  //QT::Key_F18	     F18
               case 0xD6:return KEY_F19;                                  //QT::Key_F19	     F19
               case 0xD7:return KEY_F20;                                  //QT::Key_F20	     F20
               case 0xD8:return KEY_F21;                                  //QT::Key_F21	     F21
               case 0xD9:return KEY_F22;                                  //QT::Key_F22	     F22
               case 0xDA:return KEY_F23;                                  //QT::Key_F23	     F23
               case 0xDB:return KEY_F24;                                  //QT::Key_F24	     F24
               case 0xDC:return 0xf25;                                    //QT::Key_F25	     F25
               case 0xDD:return 0xf26;                                    //QT::Key_F26	     F26
               case 0xDE:return 0xf27;                                    //QT::Key_F27	     F27
               case 0xDF:return 0xf28;                                    //QT::Key_F28	     F28
               case 0x30:return KEY_0;                                    //QT::Key_0           0
               case 0x31:return KEY_1;                                    //QT::Key_1           1
               case 0x32:return KEY_2;                                    //QT::Key_2           2
               case 0x33:return KEY_3;                                    //QT::Key_3           3
               case 0x34:return KEY_4;                                    //QT::Key_4           4
               case 0x35:return KEY_5;                                    //QT::Key_5           5
               case 0x36:return KEY_6;                                    //QT::Key_6           6
               case 0x37:return KEY_7;                                    //QT::Key_7           7
               case 0x38:return KEY_8;                                    //QT::Key_8           8
               case 0x39:return KEY_9;                                    //QT::Key_9           9
               case 0x41:return KEY_A;
               case 0x42:return KEY_B;
               case 0x43:return KEY_C;
               case 0x44:return KEY_D;
               case 0x45:return KEY_E;
               case 0x46:return KEY_F;
               case 0x47:return KEY_G;
               case 0x48:return KEY_H;
               case 0x49:return KEY_I;
               case 0x4A:return KEY_J;
               case 0x4B:return KEY_K;
               case 0x4C:return KEY_L;
               case 0x4D:return KEY_M;
               case 0x4E:return KEY_N;
               case 0x4F:return KEY_O;
               case 0x50:return KEY_P;
               case 0x51:return KEY_Q;
               case 0x52:return KEY_R;
               case 0x53:return KEY_S;
               //case 0x54:return KEY_T;
               case 0xE4:return KEY_T;
               case 0x55:return KEY_U;
               case 0x56:return KEY_V;
               case 0x57:return KEY_W;
               case 0x58:return KEY_X;
               case 0x59:return KEY_Y;
               case 0x5A:return KEY_Z;
               //default: return nKeyValue;
           }

    #endif
 #endif
    return 0;
}
