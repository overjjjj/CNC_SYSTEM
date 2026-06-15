#ifndef MYSERIALPORT_H
#define MYSERIALPORT_H

#include <QObject>
#include <QSerialPort>
#include <QIODevice>
#include <QThread>
#include "MyHmiKeyInfo.h"
//#include "myglobalvaldef.h"


enum MySerPErr
{
    OpenSP_Success = 0,
    OpenSP_Err,
};


class MySerialPort : public QObject
{
    Q_OBJECT
public:
    explicit MySerialPort(QObject *parent = nullptr);


public:

    void setRevFlag(bool revFlag);

    //打开串口
    int OpenSerP(QString str_Name,QSerialPort::BaudRate baudRate ,QSerialPort::DataBits dataBits);
    void writeData(QByteArray sendData);
    QByteArray getArray();
    void closeSerP();

    int getRevDataSize();

    QList<UART_MISO_GET> recvData();

private slots:

    void reviceData();


public:


    UART_MISO_GET AnalysisRevDataToStuct(QByteArray revData);

    bool    judgeRecData(UART_MISO_GET revData);

    uint16_t MODBUS_CRC16_v3(const unsigned char * buf, unsigned int len);

public:


    QSerialPort *m_SerialPort;

    bool         m_RevFlag_SP;

    QByteArray m_RevDataArray = "";

    QByteArray m_RevDataArray_Buf = "";

    QByteArray m_RevData_Pend = "";  //待处理的帧数据

    QList<QByteArray> m_List_RevData_Pend;

    bool       m_HeadIsExit = false;    //当前存在帧头，但是数据不完整

    int        m_Head_Data_Legth = false;   //当前存在帧头的数据读取的大小

    int a_i = 0;

signals:

    void sendRevData(UART_MISO_GET revData);

};

#endif // MYSERIALPORT_H
