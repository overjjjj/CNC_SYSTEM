#include "myserialport.h"
#include <QDebug>

MySerialPort::MySerialPort(QObject *parent)
    : QObject{parent}
{
    m_SerialPort = new QSerialPort();

   // connect(m_SerialPort,SIGNAL(readyRead()),this,SLOT(reviceData()));

    m_RevFlag_SP = false;

   // m_RevDataArray.resize(255);
    //m_RevDataArray_Buf.resize(255);
   // m_RevData_Pend.resize(255);

}

void MySerialPort::setRevFlag(bool revFlag)
{
    m_RevFlag_SP = revFlag;
}

int MySerialPort::OpenSerP(QString str_Name, QSerialPort::BaudRate baudRate , QSerialPort::DataBits dataBits )
{

    m_SerialPort->setPortName(str_Name);
    m_SerialPort->setBaudRate(baudRate);
    m_SerialPort->setDataBits(dataBits);
    m_SerialPort->setParity(QSerialPort::NoParity);
    m_SerialPort->setStopBits(QSerialPort::OneStop);
    m_SerialPort->setFlowControl(QSerialPort::NoFlowControl);

    if(!m_SerialPort->open(QIODevice::ReadWrite))
    {
        //打开串口时清除接收Buf
        m_RevDataArray_Buf.clear();
        m_RevDataArray.clear();
        m_RevData_Pend.clear();
        m_Head_Data_Legth = 0;

        return OpenSP_Err;
    }
    else
    {
        return OpenSP_Success;
    }
}

void MySerialPort::writeData(QByteArray sendData)
{
    //下发数据
    m_SerialPort->write(sendData);
    //等待下发完成
    m_SerialPort->waitForBytesWritten(10);
}

QByteArray MySerialPort::getArray()
{
    return m_RevDataArray;
}

void MySerialPort::closeSerP()
{

    if(m_SerialPort != NULL)
    {
        m_SerialPort->close();
    }

}

int MySerialPort::getRevDataSize()
{
    m_SerialPort->waitForReadyRead(20);
    return (m_SerialPort->bytesAvailable());
}

void MySerialPort::reviceData()
{
    //检查当前buf中是否有可读数据

//    m_RevDataArray.clear();

//    UART_MISO_GET m_revData;
//   // m_SerialPort->waitForReadyRead(10);
//    if(m_SerialPort->bytesAvailable() > 0)
//    {
//        m_RevDataArray_Buf = m_SerialPort->readAll();

//        //读取到数据判断数据字节大小
//        if(m_RevDataArray.size() > 8)
//        {
//            m_revData = AnalysisRevDataToStuct(m_RevDataArray);

//            if(!(judgeRecData(m_revData)))
//            {
//                m_revData.crc_err = sErr01;
//            }
//        }

////        qDebug() << "m_revData"<< m_revData.uart_miso.data;

////        qDebug() << "this is revData_emit";

//        emit sendRevData(m_revData);

//        m_RevDataArray.clear();
//    }
}

QList<UART_MISO_GET> MySerialPort::recvData()
{

    QList<UART_MISO_GET> m_List_UART;
    m_List_UART.clear();

    //m_SerialPort->waitForReadyRead(20);

    if (m_SerialPort->bytesAvailable() > 0) {
        //qDebug() << "this is waitForReadyRead > 0";
        //读取串口缓存区中的数据
        m_RevDataArray_Buf = m_SerialPort->readAll();

        QString str_Debug;

        //保存当前的数据
        for (int i = 0; i < m_RevDataArray_Buf.size(); ++i) {
            uint8_t buf1 = (uint8_t)m_RevDataArray_Buf[i];
            str_Debug = QString("this is Buf1_%1 = ").arg(i);
            qDebug() << str_Debug << buf1;
            m_RevDataArray.append(m_RevDataArray_Buf[i]);
        }


        //清掉读取的buf
        m_RevDataArray_Buf.clear();



       // qDebug() << "m_RevDataArray.size() =" << m_RevDataArray.size()/9;



        for (; a_i < m_RevDataArray.size(); ++a_i) {

            qDebug() << "this is a_i = " << a_i;

            //当前有保存帧头，但是数据不完整的情况
            if(m_Head_Data_Legth > 0)
            {
                qDebug() << "this is Head Is No Full 2 m_Head_Data_Length =" << m_Head_Data_Legth;

                m_RevData_Pend.append(m_RevDataArray.mid(a_i,9 - m_Head_Data_Legth));
                m_RevDataArray = m_RevDataArray.remove(0,9 - m_Head_Data_Legth);
                a_i = -1;
                m_Head_Data_Legth = 0;

                qDebug() << "m_RevData_Pend1.size() = "<< m_RevData_Pend.size();

                //接收到完整帧数据添加进待处理数据列表
                m_List_RevData_Pend.append(m_RevData_Pend);

                qDebug() << "this is Head Is No Full  m_RevData_Pend going Clear";

                m_RevData_Pend.clear();

                qDebug() << "this is Head Is No Full m_RevData_Pend gone Clear";
            }

            else if(m_Head_Data_Legth == 0)
            {
                uint8_t ch_head_1 = (uint8_t)m_RevDataArray[a_i];
                uint8_t ch_head_2 = (uint8_t)m_RevDataArray[a_i+1];

//                uint8_t buf1 = (uint8_t)m_RevDataArray_Buf[i];



                str_Debug = QString("this is Head1_%1 = ").arg(a_i);
                qDebug() << str_Debug << ch_head_1;
                str_Debug = QString("this is Head2_%1 = ").arg(a_i);
                qDebug() << str_Debug << ch_head_2;

                //寻找帧头0xA55A
                if((ch_head_1 == 0x5A) && (ch_head_2 == 0xA5))
                {
                    //qDebug() << "i=" << i;

                    if((a_i+9) < m_RevDataArray.length()+1)
                    {
                        qDebug() << "this is Head Is Full";

                        m_RevData_Pend = m_RevDataArray.mid(a_i,9);
                        m_RevDataArray = m_RevDataArray.remove(a_i,9);
                        a_i = -1;
                        //接收到完整帧数据添加进待处理数据列表
                        m_List_RevData_Pend.append(m_RevData_Pend);

                       // qDebug() << "this is Head Is Full  m_RevData_Pend going Clear";
                        m_RevData_Pend.clear();
                        qDebug() << "m_RevDataArray.size() = "<< m_RevDataArray.size();
                        //qDebug() << "this is Head Is Full m_RevData_Pend gone Clear";
                    }
                    else {
                        qDebug() << "this is Head Is No Full";
                        m_Head_Data_Legth = m_RevDataArray.length() - a_i;
                        m_RevData_Pend = m_RevDataArray.mid(a_i,m_RevDataArray.length() - a_i);
                        m_RevDataArray = m_RevDataArray.remove(a_i,m_RevDataArray.length() - a_i);

                        qDebug() << "m_RevData_Pend.size() = "<< m_RevData_Pend.size();
                        a_i = -1;
                    }

                }
                else
                {
                    m_RevDataArray = m_RevDataArray.remove(a_i,1);
                    a_i--;
                }
            }

        }

        //将待处理的数据全部处理完成，并清空列表
        qDebug() << "m_List_RevData_Pend.size() =" << m_List_RevData_Pend.size();

        for(int a =0; a < m_List_RevData_Pend.size();a++)
        {
            UART_MISO_GET m_revData;
            memset(&m_revData, 0, sizeof (m_revData));


            m_RevData_Pend = m_List_RevData_Pend[a];

            qDebug() << "m_RevData_Pend3.size() = " << m_RevData_Pend.size();

            if(m_RevData_Pend.size() == 9)
            {

                m_revData = AnalysisRevDataToStuct(m_RevData_Pend);

                if(!(judgeRecData(m_revData)))
                {
                    qDebug() << "this is Judge Error";
                    m_revData.crc_err = sErr01;
                }
                m_List_UART.append(m_revData);
            }

        }
    }

    qDebug() << "this is m_List_RevData_Pend going clear" ;

    m_List_RevData_Pend.clear();

    qDebug() << "this is m_List_RevData_Pend gone clea";

    return m_List_UART;
}

UART_MISO_GET MySerialPort::AnalysisRevDataToStuct(QByteArray revData)
{
    UART_MISO_GET m_Uart_Ms;

    uint16_t Buf = 0;
    uint16_t Buf2 = 0;

    Buf = revData.at(0);
    Buf = Buf & 0x00FF;
    Buf2 = revData.at(1);
    Buf2 = (Buf2 << 8) & 0xFF00;
    Buf |= Buf2;

    m_Uart_Ms.uart_miso.head = Buf;

    m_Uart_Ms.uart_miso.dataLen = revData.at(2);

    m_Uart_Ms.uart_miso.address = revData.at(3);

    m_Uart_Ms.uart_miso.run_state = revData.at(4);

    Buf = 0;

    Buf2 = 0;

    Buf = revData.at(5);
    Buf = Buf & 0x00FF;
    Buf2 = revData.at(6);
    Buf2 = (Buf2 << 8) & 0xFF00;
    Buf |= Buf2;

    m_Uart_Ms.uart_miso.data = Buf;

    Buf = 0;

    Buf2 = 0;

    Buf = revData.at(7);
    Buf = Buf & 0x00FF;
    Buf2 = revData.at(8);
    Buf2 = (Buf2 << 8) & 0xFF00;
    Buf |= Buf2;

    m_Uart_Ms.uart_miso.crc_data = Buf;

    m_Uart_Ms.crc_err = 0;

    return m_Uart_Ms;
}

bool MySerialPort::judgeRecData(UART_MISO_GET revData)
{
    bool headflag = false;

    bool crcflag = false;

    if(revData.uart_miso.head == 0xA55A)
    {
        headflag = true;
    }
    else {
        headflag = false;
    }

    //将接受到的数据计算进行比对判断

    uint16_t crc_data = revData.uart_miso.crc_data;

    revData.uart_miso.crc_data = 0x0000;

    UART_MISO revData_JY = revData.uart_miso;

    uint16_t crc_data_cau = MODBUS_CRC16_v3((uint8_t*)&revData_JY,7);

    if(crc_data == crc_data_cau)
    {
        crcflag = true;
    }
    else
    {
        crcflag = false;
    }

    revData.uart_miso.crc_data = crc_data;

    return (headflag & crcflag);
}

uint16_t MySerialPort::MODBUS_CRC16_v3(const unsigned char *buf, unsigned int len)
{
    static const uint16_t table[256] =
    {
        0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
        0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
        0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
        0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
        0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
        0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
        0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
        0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
        0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
        0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
        0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
        0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
        0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
        0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
        0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
        0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
        0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
        0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
        0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
        0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
        0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
        0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
        0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
        0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
        0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
        0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
        0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
        0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
        0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
        0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
        0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
        0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
    };

    uint8_t B_xor = 0;

    uint16_t crc = 0xFFFF;

    while(len--)
    {
        B_xor = (*buf++) ^ crc;
        crc >>= 8;
        crc ^= table[B_xor];
    }
    crc = ((crc & 0x00ff) << 8) | ((crc & 0xff00) >> 8);
    return crc;
}


