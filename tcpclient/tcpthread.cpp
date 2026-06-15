#include "tcpthread.h"
#include <QEventLoop>
#include "mainwindow.h"

TcpThread::TcpThread(QString addr, int port, QObject *parent)
    :QThread (parent)
{
    m_queue.clear();
    connect(this, &TcpThread::finished, this, &TcpThread::deleteLater);

    m_addr = addr;
    m_port = port;
}

TcpThread::~TcpThread()
{
    m_runFlag = false;
    wait();
    deleteLater();
}

void TcpThread::run()
{
    m_work = new TcpClientWorker;

    int i = 0;
    while (i < 4) {
        if(m_work->connectServerSlot(m_addr, m_port)) {
            MainWindow::PMAC_IsConnect = true;
            break;
        } else {
            i++;
        }
    }
    
    if (i == 4) {
        MainWindow::PMAC_IsConnect = false;

    }

    emit sendConnectOverSignal();
    
    QString msg;
    while (m_runFlag) {
        if (m_queue.size() != 0) {
            Data info = m_queue.dequeue();
            msg = m_work->sendData(info.data, info.window, info.type, info.id);
            emit sendDataSignal(msg);
        } else {
            msleep(5);
        }
    }
}

void TcpThread::startThread()
{
    m_runFlag = true;
    start();
}

void TcpThread::exitThread()
{
    m_runFlag = false;
}

bool TcpThread::connectServer(const QString &addr, int port)
{
    return m_work->connectServerSlot(addr, port);
}

void TcpThread::disconnectServer()
{
    m_work->disconnectServerSlot();
}

void TcpThread::sendData(const QByteArray data, QString window, int type, int id)
{
    Data info;
    info.data = data;
    info.window = window;
    info.type = type;
    info.id = id;
    m_queue.enqueue(info);
}
