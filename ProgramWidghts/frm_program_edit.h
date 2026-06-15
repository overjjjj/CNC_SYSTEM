#ifndef FRM_PROGRAM_EDIT_H
#define FRM_PROGRAM_EDIT_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QStandardItem>
#include <QKeyEvent>
#include <QTreeWidgetItem>
#include <QTextCodec>
#include "mainwindow.h"
#include <QInputDialog>
#include <QFileDialog>
#include <QEvent>

namespace Ui {
class Frm_Program_Edit;
}

class Frm_Program_Edit : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Program_Edit(QWidget *parent = nullptr);
    ~Frm_Program_Edit();

    QTimer* timer;
    QSettings* m_sysParameter; // 系统配置文件
    void SetPageBackground(); // 设置页面背景

    void JumpSegments(); // 跳段

    QString m_strFileName = "";
    void parseTextFileLinesMap(QString path);  //读取文件
    void LoadFile();    // 加载文件
    void TextSearch();  //文本搜寻
    void TextReplace(); //文本取代
    void SaveFile(); //保存文件
    int  m_nCurrentLineNum = -1;
    bool m_bFileOpen = false;

    QStringList m_listCurentFile;      //当前文件列表
    int  m_nCurrentLineNumStart = 0;  //当前起始行号
    int  m_nCurrentLineNumEnd = 0;    //当前结束行号
    int  m_nLastLineNumEnd = 0;    //前一次结束行号

    void ReplicaDeletionTriggered(int nlineNum, int nColumn);  //副本删除触发

    void SaveChangeToReplica(int nlineNum, QString strText); //保存修改至副本

    void EnterTriggerReplicaAdd(int nlineNum); //回车触发副本新增

    void MergeCopiesFiles(QString filePath, QStringList* listCopiesFiles);   // 合并副本文件

    QStringList m_listLineNum; // 行号
    QStringList m_listMode;    // 模式
    QStringList m_listText;    // 文本

    bool m_bFileLock = true;  //文件锁


signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendGcodePreprocesSignal();
   void SendPromptInfo(QString strInfo); // 发送提示信息
   void SendPlcPath(QString strPath); // 发送PLC下载文件地址
   void SendGcodeJumpSegmentsSignal(int nLine);  //发送G代码跳段信号
public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
   void RecvFilePath(QString path); // 接收文件名

private:
    Ui::Frm_Program_Edit *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
    bool eventFilter(QObject *watched, QEvent *event);
};

#endif // FRM_PROGRAM_EDIT_H
