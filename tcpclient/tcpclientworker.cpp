#include "tcpclientworker.h"
#include <QThread>

TcpClientWorker::TcpClientWorker(QObject *parent)
    :QTcpSocket(parent)
{
    m_retValue = nullptr;
    m_isConnect = false;
}

bool TcpClientWorker::connectServerSlot(const QString &addr, int port)
{
    if (state() == QAbstractSocket::ConnectedState) {
        m_isConnect = true;
        emit sendConnectOverSignal();
        return true;
    }

    connectToHost(addr, port);
    if (waitForConnected(100))
        m_isConnect = true;
    else
        m_isConnect = false;

    emit sendConnectOverSignal();

    return m_isConnect;
}

void TcpClientWorker::disconnectServerSlot()
{
    this->disconnectFromHost();
    if (this->state() == QAbstractSocket::UnconnectedState || this->waitForDisconnected())
        m_isConnect = false;
}

QString TcpClientWorker::sendDataSlot(const QByteArray &data, QString window, int type, int id)
{
    m_retValue = "";
    QByteArray packet = "";
    int packet_size = 0;
    Result ret = Result::Unknown;

    if (type == CmdType::OnlineCmd) {
        ///< 在线指令格式：数据头head + 指令长度(2字节)length + 指令cmd
        QByteArray cmd = data.toHex();
        QByteArray length = "";

        ///< 获取指令长度，并判断length是否需要补0
        length = QByteArray::number(cmd.size() / 2, 16);
        if (length.size() > 4) {
            ret = Result::CmdLengthError;
            goto end;
        }

        if (length.size() == 1)
            length = QByteArray("000") + length;
        else if (length.size() == 2)
            length =  QByteArray("00") + length;
        else if (length.size() == 3)
            length =  QByteArray("0") + length;

        ///< 拼接发送字段并进行补空格
        packet = QString::number(PMAC_SEND_ONLINE_CMD,16).toLatin1()
                 + QByteArray(" ") + length + QByteArray(" ") + cmd;

    } else if (type == CmdType::ShortKeyCmd) {
        bool ok = false;
        qulonglong tmp = data.toULongLong(&ok, 16);

        if (!ok) {
            ret = Result::ConversionError;
            goto end;
        }

        packet = QString::number(tmp, 16).toLatin1();
    } else if (type == CmdType::DownloadGCode) {
        ///< 在线指令格式：数据头head + 指令长度(2字节)length + 指令cmd
        QByteArray cmd = data.toHex();
        QByteArray length = "";

        ///< 获取指令长度，并判断length是否需要补0
        length = QByteArray::number(cmd.size() / 2, 16);
        if (length.size() > 4) {
            ret = Result::CmdLengthError;
            goto end;
        }

        if (length.size() == 1)
            length = QByteArray("000") + length;
        else if (length.size() == 2)
            length =  QByteArray("00") + length;
        else if (length.size() == 3)
            length =  QByteArray("0") + length;

        ///< 拼接发送字段并进行补空格
        packet = QString::number(PMAC_SEND_PLC_DOWNLOAD_CMD,16).toLatin1()
                 + QByteArray(" ") + length + QByteArray(" ") + cmd;
    }

    else if (type == 4) {
            packet = data.toHex();
        }

    packet_size = packet.size() / 2;
    if (type == CmdType::OnlineCmd)
    {
        if (packet_size > ONLINE_COMMAND_MAX_BYTE)
        {
            qDebug()<<"在线指令长度超限"<< packet_size;

            ret = Result::CmdLengthError;
            goto end;
        }
    }
    else
    {
        if (packet_size > SEND_COMMAND_MAX_BYTE)
        {
            qDebug()<<"指令长度超限"<< packet_size;

            ret = Result::CmdLengthError;
            goto end;
        }
    }

//    if ((packet.length() / 2) > SEND_COMMAND_MAX_BYTE)
//    {
//        qDebug()<<"长度超限"<< packet.size() / 2;
//    }
//    if ((packet.size() / 2) > SEND_COMMAND_MAX_BYTE) {
//        ret = Result::CmdLengthError;
//        goto end;
//    }

    if (this->state() == QAbstractSocket::UnconnectedState) {
        ret = Result::DisconnectError;
        goto end;
    }

    if ((this->write(QByteArray::fromHex(packet)) == -1) || (!this->waitForBytesWritten(100))) {
        ret = Result::WriteError;
        goto end;
    }

    if (!this->waitForReadyRead(100)) {
        ret = Result::ReadError;
        goto end;
    }
    ret = Result::Succeed;

end:
    if (ret == Result::Succeed)
    {
        m_retValue = QString("%1_%2").arg(ret).arg(QString(this->readAll()));
    }
    else
        m_retValue = QString("%1_").arg(ret);
    //emit sendDataOverSignal();
//    if (m_retValue.size() < 20)
//        qDebug()<<"************************************"<<m_retValue;
    emit recvDataSignal(m_retValue);
    return m_retValue;
}



void TcpClientWorker::receiveDataSlot()
{
    QByteArray data = this->readAll();
}

QString TcpClientWorker::getReturnValue()
{
    return m_retValue;
}

bool TcpClientWorker::isConnected()
{
    return m_isConnect;
}


QString TcpClientWorker::sendData(const QByteArray &data, QString window, int type, int id)
{
    m_retValue = "";
    QByteArray packet = "";
    int packet_size = 0;
    int ret = Result::Unknown;

//    int i = 0;
//    QString value = "";

    if (type == CmdType::ShortKeyCmd)
        ret = sendShortcutData(data, packet);
    else if (type == CmdType::OnlineCmd)
        ret = sendRotationBufferData(data, packet);
    else if (type == CmdType::DownloadGCode)
        ret = sendFixedBufferData(data, packet);
    else if (type == CmdType::DirectCmd)
        ret = sendDirectCmdData(data, packet);

    if (ret != Result::HandleOk)
        return QString("%1./_%2./_%3./_%4").arg(ret).arg(" ").arg(window).arg(id);

    packet_size = packet.size() / 2;
    if (type == CmdType::OnlineCmd)
    {
        if (packet_size > ONLINE_COMMAND_MAX_BYTE)
        {
            qDebug()<<"在线指令长度超限"<< packet_size;

            ret = Result::CmdLengthError;
            goto end2;
        }
    }
    else
    {
        if (packet_size > SEND_COMMAND_MAX_BYTE)
        {
            qDebug()<<"指令长度超限"<< packet_size;

            ret = Result::CmdLengthError;
            goto end2;
        }
    }

//    if ((packet.length() / 2) > SEND_COMMAND_MAX_BYTE)
//        qDebug()<<"长度超限"<< packet.size() / 2;

//    if ((packet.size() / 2) > SEND_COMMAND_MAX_BYTE) {
//        ret = Result::CmdLengthError;
//        goto end2;
//    }

    if (state() == QAbstractSocket::UnconnectedState) {
        ret = Result::DisconnectError;
        goto end2;
    }

    if (type == CmdType::DirectCmd) {
        if ((write(packet) == -1) || (!waitForBytesWritten(100))) {
            ret = Result::WriteError;
            goto end2;
        }
    } else {
        if ((write(QByteArray::fromHex(packet)) == -1) || (!waitForBytesWritten(100))) {
            ret = Result::WriteError;
            goto end2;
        }
    }

#if 1
    if (!waitForReadyRead(100)) {
        ret = Result::ReadError;
        goto end2;
    }
#else
    while (waitForReadyRead(100)) {
        value += QString(readAll());
        ++ i;
    }

    if (i == 0) {
        ret = Result::ReadError;
        goto end2;
    }

#endif

    ret = Result::Succeed;
    m_isConnect = true;

end2:
    if (ret == Result::DisconnectError || ret == Result::WriteError || ret == Result::ReadError)
    {
        m_isConnect = false;
        abort();
    }
    if (ret == Result::Succeed) {
        QString value = QString(readAll());
        m_retValue = QString("%1./_%2./_%3./_%4").arg(ret).arg(value).arg(window).arg(id);
    } else {
        m_retValue = QString("%1./_%2./_%3./_%4").arg(ret).arg(" ").arg(window).arg(id);
    }
    if (id != 666)
        qDebug()<<"-------------cmd+return--"<<data<<m_retValue;
    emit recvDataSignal(m_retValue);
    return m_retValue;
}

int TcpClientWorker::sendShortcutData(const QByteArray &data, QByteArray &packet)
{
    bool ok = false;
    qulonglong tmp = data.toULongLong(&ok, 16);

    if (!ok)
        return Result::ConversionError;

    packet = QString::number(tmp, 16).toLatin1();

    return Result::HandleOk;
}

int TcpClientWorker::sendRotationBufferData(const QByteArray &data, QByteArray &packet)
{
    ///< 在线指令格式：数据头head + 指令长度(2字节)length + 指令cmd
    QByteArray cmd = data.toHex();
    QByteArray length = "";

    ///< 获取指令长度，并判断length是否需要补0
    length = QByteArray::number(cmd.size() / 2, 16);
    if (length.size() > 4)
        return Result::CmdLengthError;

    if (length.size() == 1)
        length = QByteArray("000") + length;
    else if (length.size() == 2)
        length =  QByteArray("00") + length;
    else if (length.size() == 3)
        length =  QByteArray("0") + length;

    ///< 拼接发送字段并进行补空格
    packet = QString::number(PMAC_SEND_ONLINE_CMD,16).toLatin1() +
             QByteArray(" ") + length + QByteArray(" ") + cmd;

    return Result::HandleOk;
}

int TcpClientWorker::sendFixedBufferData(const QByteArray &data, QByteArray &packet)
{
    ///< 在线指令格式：数据头head + 指令长度(2字节)length + 指令cmd
    QByteArray cmd = data.toHex();
    QByteArray length = "";

    ///< 获取指令长度，并判断length是否需要补0
    length = QByteArray::number(cmd.size() / 2, 16);
    if (length.size() > 4)
        return Result::CmdLengthError;

    if (length.size() == 1)
        length = QByteArray("000") + length;
    else if (length.size() == 2)
        length =  QByteArray("00") + length;
    else if (length.size() == 3)
        length =  QByteArray("0") + length;

    ///< 拼接发送字段并进行补空格
    packet = QString::number(PMAC_SEND_PLC_DOWNLOAD_CMD,16).toLatin1() +
             QByteArray(" ") + length + QByteArray(" ") + cmd;

    return Result::HandleOk;
}

int TcpClientWorker::sendDirectCmdData(const QByteArray &data, QByteArray &packet)
{
    packet = data;
    return Result::HandleOk;
}
