/*****************************************************************************                                                                            *
*  @file     tcpclientworker.h                                               *
*  @brief    tcpsocket通信，半双工通信收发数据                                   *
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

#ifndef TCPCLIENTWORKER_H
#define TCPCLIENTWORKER_H

#include <QTcpSocket>

#define SEND_COMMAND_MAX_BYTE  1350
#define ONLINE_COMMAND_MAX_BYTE 250

#define PMAC_SEND_ONLINE_CMD  0x40BF00000000
#define PMAC_SEND_PLC_DOWNLOAD_CMD 0x40C600000000

class TcpClientWorker : public QTcpSocket
{
    Q_OBJECT
public:
    /**
     * @brief 通信模式，tcp为半双工通信，某一时刻只允许数据在一个方向传输
     */
    enum CommMode {
        SendData,    ///< 发送消息模式
        ReadData     ///< 接收消息模式
    };
    Q_ENUM(CommMode)

    enum CmdType {
        OnlineCmd = 0,     ///< 在线指令
        ShortKeyCmd,       ///< 快捷键指令
        DownloadGCode,      ///< G代码下载指令
        DirectCmd         ///< 直接下发，不拼接其它字符串
    };
    Q_ENUM(CmdType)

    /**
     * @brief tcp发送消息状态结果
     */
    enum Result {
        Succeed,                   ///< 消息发送成功
        CmdLengthError = 1000,     ///< 指令长度大于最大值    1000
        ConversionError,           ///< 快捷指令QString转LongLong失败 1001
        DisconnectError,           ///< 与服务器连接断开  1002
        WriteError,                ///< 发送消息失败 1003
        ReadError,                 ///< 读取消息失败 1004
        Unknown,                   ///< 未知状态 1005
        HandleOk                   ///< 消息预处理成功 1006
    };
    Q_ENUM(Result)

    explicit TcpClientWorker(QObject *parent = nullptr);

public slots:
    /**
     * @brief 与服务器建立连接
     * @param addr [in] 服务器IP地址
     * @param port [in] 服务器端口
     */
    bool connectServerSlot(const QString &addr, int port);
    /**
     * @brief 断开与服务器的连接
     */
    void disconnectServerSlot();
    /**
     * @brief 接收服务器返回数据
     */
    void receiveDataSlot();
    /**
     * @brief 向服务器发送数据
     * @param data [in] 发送的数据
     * @return 消息发送结果_服务器返回的数据(或为空)
     */
    QString sendDataSlot(const QByteArray &data, QString window, int type, int id);
    /**
     * @brief 向服务器发送数据
     * @param data
     * @param type
     * @param id
     * @return
     */
    QString sendData(const QByteArray &data, QString window, int type, int id);
    /**
     * @brief 快捷命令下发
     * @param data
     * @return
     */
    int sendShortcutData(const QByteArray &data, QByteArray &packet);
    /**
     * @brief 旋转缓冲区命令下发
     * @param data
     * @return
     */
    int sendRotationBufferData(const QByteArray &data, QByteArray &packet);
    /**
     * @brief sendFixedBufferData
     * @param data
     * @return
     */
    int sendFixedBufferData(const QByteArray &data, QByteArray &packet);
    int sendDirectCmdData(const QByteArray &data, QByteArray &packet);
    /**
     * @brief 返回服务器接收指令后返回的数据
     */
    QString getReturnValue();
    /**
     * @brief 返回与服务器连接状态  true 正常连接| false 断开连接
     */
    bool isConnected();

signals:
    void sendConnectOverSignal();
    void sendDataOverSignal();
    void recvDataSignal(const QString &msg);

private:
    QString m_retValue;      ///< 保存服务器返回数据
    bool m_isConnect;        ///< 保存与服务器连接结果
};

#endif // TCPCLIENTWORKER_H
