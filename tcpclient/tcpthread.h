#ifndef TCPTHREAD_H
#define TCPTHREAD_H

#include <QThread>
#include <QQueue>
#include "tcpclientworker.h"

typedef struct {
    QByteArray data;
    QString window;
    int type;
    int id;
}Data;

class TcpThread : public QThread
{
    Q_OBJECT
public:
    TcpThread(QString addr, int port, QObject *parent = nullptr);
    ~TcpThread();

    void startThread();
    void exitThread();

    bool connectServer(const QString &addr, int port);
    void disconnectServer();
    /**
     * @brief 向下位机发送消息
     * @param data [in] 下发的数据
     * @param window [in] 窗口名称
     * @param type [in] 下发数据类型
     * @param id [in] 窗口id
     */
    void sendData(const QByteArray data, QString window, int type, int id);

protected:
    void run();

signals:
    void connectServerSignal(const QString &addr, int port);
    void sendDataSignal(QString data);
    void sendConnectOverSignal();

private:
    QQueue<Data> m_queue;
    bool m_runFlag = false;

    TcpClientWorker *m_work;
    
    QString m_addr;
    int m_port;
};

#endif // TCPTHREAD_H
