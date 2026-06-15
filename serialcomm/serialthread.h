/*****************************************************************************                                                                            *
*  @file     serialthread.h                                                  *
*  @brief    串口收发处理线程                                                   *
*  Details.                                                                  *
*                                                                            *
*  @author   Sunhanxue                                                       *
*  @email    ***                                                             *
*  @version  1.0.0.1                                                         *
*  @date     2023/10/16                                                      *
*  @license  GNU General Public License (GPL)                                *
*                                                                            *
*----------------------------------------------------------------------------*
*  Remark         : Description                                              *
*----------------------------------------------------------------------------*
*  Change History :                                                          *
*  <Date>     | <Version> | <Author>       | <Description>                   *
*----------------------------------------------------------------------------*
*  2023/10/16 | 1.0.0.1   | Sunhanxue      | Create file                     *
*----------------------------------------------------------------------------*
*                                                                            *
*****************************************************************************/

#ifndef SERIALTHREAD_H
#define SERIALTHREAD_H

#include <QThread>
#include "myserialport.h"

class MySerialPort;
class SerialThread : public QThread
{
    Q_OBJECT
public:
    SerialThread(QObject *parent = nullptr);
    ~SerialThread();

    /**
     * @brief 开启线程
     */
    void startThread();
    /**
     * @brief 退出线程
     */
    void exitThread();

protected:
    void run() override;

private:
    /**
     * @brief 处理串口接收到的数据
     */
    void recvData();
    /**
     * @brief 将串口键值转换为linux键值
     * @param [in] 串口键值
     * @return linux键值 参见linux/input-event-codes.h
     */
    unsigned short KeyValueTranslations(uint16_t nKeyValue);


    /*
     *
     */



public:
    bool m_runFlag;    //线程运行标志位
    MySerialPort *m_serial;

    bool m_FirstFlag;   //


signals:

    void sendData_03(UART_MISO data);

    void sendData_ChangeFun(QString str);
};
#endif // SERIALTHREAD_H
