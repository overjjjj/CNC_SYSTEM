/*****************************************************************************                                                                            *
*  @file     tcpclientworkercontroller.h                                     *
*  @brief    启动tcpsocket通信线程并处理子线程执行结果                            *
*  Details.                                                                  *
*                                                                            *
*  @author   Sunhanxue                                                       *
*  @email    ***@qq.com                                                      *
*  @version  1.0.0.1                                                         *
*  @date     2023/08/02                                                      *
*  @license  GNU General Public License (GPL)                                *
*                                                                            *
*----------------------------------------------------------------------------*
*  Remark         : Description                                              *
*----------------------------------------------------------------------------*
*  Change History :                                                          *
*  <Date>     | <Version> | <Author>       | <Description>                   *
*----------------------------------------------------------------------------*
*  2023/08/02 | 1.0.0.1   | Sunhanxue      | Create file                     *
*----------------------------------------------------------------------------*
*                                                                            *
*****************************************************************************/

#ifndef TCPCONTROLLER_H
#define TCPCONTROLLER_H

#include <QObject>
#include <QThread>
#include <QMap>
#include <QEventLoop>
#include "tcpclient/tcpclientworker.h"


class TcpController : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief 定义快捷键对应枚举类型
     */
    enum ShortcutKey {
        Ctrl_A, Ctrl_B, Ctrl_C, Ctrl_D, Ctrl_E, Ctrl_F, Ctrl_G,
        Ctrl_K, Ctrl_L, Ctrl_O, Ctrl_P, Ctrl_Q, Ctrl_R, Ctrl_S,
        Ctrl_T, Ctrl_U, Ctrl_V, Ctrl_W, Ctrl_Z
    };
    Q_ENUM(ShortcutKey)

//    static TcpController &instance() {
//        static TcpController controller;
//        return controller;
//    }

    void init();
    /**
     * @brief 与服务器建立连接
     * @param addr [in] 服务器IP地址
     * @param port [in] 服务器端口
     * @return 与服务器是否成功建立连接
     *         true 成功| false 失败
     */
    bool connectServer(const QString &addr, int port);
    void disconnectServer();
    /**
     * @brief 向服务器发送不同类型指令，并返回数据
     * @param data [in] 指令
     * @param type [in] 指令类型，详细定义参见TcpClientWorker::CmdType
     * @return 服务器接收指令的返回值
     */
    QString sendData(const QByteArray &data, QString &window, int type, int id);
    /**
     * @brief 发送在线指令，并获取返回数据
     * @param cmd [in] 在线指令
     * @return 服务器接收指令的返回值
     */
    QString sendOlineCmd(const QByteArray &cmd);
    /**
     * @brief 发送快捷键指令，并获取返回数据
     * @param key [in] 快捷键指令对应枚举值ShortcutKey
     * @return 服务器接收指令的返回值
     */
    QString sendShortcutKeyCmd(int key);
    bool isConnected();
public slots:
    bool isFinish();
    void recvDataSlot(const QString &msg);

public:
    TcpController(QObject *parent = nullptr);
    TcpController(const TcpController&) = delete ;
    TcpController& operator=(const TcpController&) = delete ;

signals:
    void connectServerSignal(const QString &addr, int port);
    void disconnectServerSignal();
    QString sendDataSignal(const QByteArray &data, QString window, int type, int id);
    void recvDataSignal(const QString &msg);

private:
    QMap<int, QByteArray> m_keyMap;    ///< 存储快捷键对应的指令
    QThread *m_thread;
    TcpClientWorker *m_work;
    bool m_bPMAC_InCommunication = false;
    bool m_bFinish = false;
};

#endif // TCPCONTROLLER_H
