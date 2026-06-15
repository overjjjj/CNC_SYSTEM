#include "tcpcontroller.h"
#include <QEventLoop>
#include <QCoreApplication>
#include <QApplication>
#include <QMutex>

TcpController::TcpController(QObject *parent)
{
    Q_UNUSED(parent)
    init();

    m_thread = new QThread;
    m_work = new TcpClientWorker;

    connect(m_thread, &QThread::finished, m_thread, &QThread::deleteLater);
    connect(this, &TcpController::connectServerSignal, m_work, &TcpClientWorker::connectServerSlot);
    connect(this, &TcpController::disconnectServerSignal, m_work, &TcpClientWorker::disconnectServerSlot);
//    connect(this, &TcpController::sendDataSignal, m_work, &TcpClientWorker::sendDataSlot);
    connect(this, &TcpController::sendDataSignal, m_work, &TcpClientWorker::sendData);
    connect(m_work, &TcpClientWorker::sendDataOverSignal, this, &TcpController::isFinish);
    connect(m_work, &TcpClientWorker::recvDataSignal, this, &TcpController::recvDataSlot);

    m_work->moveToThread(m_thread);
    m_thread->start();
}

void TcpController::init()
{
    m_keyMap.insert(Ctrl_A, QString("0x40B6000100004A00").toUtf8());
    m_keyMap.insert(Ctrl_B, QString("0xC0C40002000000FF").toUtf8());
    m_keyMap.insert(Ctrl_C, QString("0xC0C40003000000FF").toUtf8());
    m_keyMap.insert(Ctrl_D, QString("0x40B6000400004A00").toUtf8());
    m_keyMap.insert(Ctrl_E, QString("0x40B6000500004A00").toUtf8());
    m_keyMap.insert(Ctrl_F, QString("0xC0C40006000000FF").toUtf8());
    m_keyMap.insert(Ctrl_G, QString("0xC0C40007000000FF").toUtf8());
    m_keyMap.insert(Ctrl_K, QString("0x40B6000B00004A00").toUtf8());
    m_keyMap.insert(Ctrl_L, QString("0x40B6000C00004A00").toUtf8());
    m_keyMap.insert(Ctrl_O, QString("0x40B6000F00004A00").toUtf8());
    m_keyMap.insert(Ctrl_P, QString("0xC0C40010000000FF").toUtf8());
    m_keyMap.insert(Ctrl_Q, QString("0x40B6001100004A00").toUtf8());
    m_keyMap.insert(Ctrl_R, QString("0x40B6001200004A00").toUtf8());
    m_keyMap.insert(Ctrl_S, QString("0x40B6001300004A00").toUtf8());
    m_keyMap.insert(Ctrl_T, QString("0x40B6001400004A00").toUtf8());
    m_keyMap.insert(Ctrl_U, QString("0x40B6001500004A00").toUtf8());
    m_keyMap.insert(Ctrl_V, QString("0xC0C40016000000FF").toUtf8());
    m_keyMap.insert(Ctrl_W, QString("0x40B6001700004A00").toUtf8());
    m_keyMap.insert(Ctrl_Z, QString("0x40B6001A00004A00").toUtf8());
}

bool TcpController::connectServer(const QString &addr, int port)
{
    ///< 使用QEventLoop等待子线程返回执行结果，不阻塞主界面
    QEventLoop loop;
    connect(m_work, &TcpClientWorker::sendConnectOverSignal, &loop, &QEventLoop::quit);
    emit connectServerSignal(addr, port);
    loop.exec();

    bool res = m_work->isConnected();
    return res;
//    return m_work->connectServerSlot(addr, port);
}

void TcpController::disconnectServer()
{
    emit disconnectServerSignal();
}

QString TcpController::sendData(const QByteArray &data, QString &window, int type, int id)
{
    return sendDataSignal(data, window, type, id);
}

void TcpController::recvDataSlot(const QString &msg)
{
    emit recvDataSignal(msg);
}

QString TcpController::sendOlineCmd(const QByteArray &data)
{
//    return sendData(data,TcpClientWorker::OnlineCmd);
}

QString TcpController::sendShortcutKeyCmd(int key)
{
//    if (!m_keyMap.contains(key))
//        return NULL;
//    return sendData(m_keyMap.value(key), TcpClientWorker::ShortKeyCmd);
}

bool TcpController::isConnected()
{
    return m_work->isConnected();
}

bool TcpController::isFinish()
{
    m_bFinish = true;
    return m_bFinish;
}

