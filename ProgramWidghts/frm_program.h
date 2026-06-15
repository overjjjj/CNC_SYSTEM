#ifndef FRM_PROGRAM_H
#define FRM_PROGRAM_H

#include <QWidget>
#include "MainWidghts/frm_main.h"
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
#include <QTreeView>
#include <QFileSystemModel>
#include "myqfilesystemmodel.h"
#include <QListView>


namespace Ui {
class Frm_Program;
}

class Frm_Program : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Program(QWidget *parent = nullptr);
    ~Frm_Program();
    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    bool setFocus = true;

    QString strCurrenFileName;
    void OpenCode();  //展开节点

    void OpenFile(QString strOpenPath); //打开文件

    void NewFile();   //新建文件
    bool m_bFirstNewFile = true;
    QString m_strFirstNewFileName;
    bool CreateNewFile(QString strNewFileName);   //创建文件

    QString  m_strCopyFirstName;    //复制原文件名
    QString  m_strCopyFlieName;    //复制文件路径
    void CopyNewFile(); //复制文件，只复制文件路径，文件操作在粘贴中进行

    void StickupFile(); //粘贴文件

    QString  m_strReviseFileName;    //修改文件名
    void SaveFile(); //保存文件

    void NewDeleteFile(); //删除文件
    void removeItem(QTreeWidgetItem *item);  //删除节点及子节点

    QString  ReturnCurrentPath();   //返回当前文件路径

    void ImportOrExportFile(); // 导入导出文件

    void LoadFile(); // 加载文件

    bool m_nFileOpen = false;   //文件打开

    void FileTreeRefresh(QString strRootPath); //文件树刷新

    bool m_bRefreshFocus = true;  // 是否刷新焦点

    void FocusMoveToDesignateRow(int nRow);  // 焦点移动至指定行号

    QString strCurrentFolderPath = "";   //当前文件夹路径

    bool SearchMatchingStrings(QString strSearch,int &nCount);        // 搜寻匹配字符串

    bool m_bFirstOpenFrm = true;    //第一次打开界面标志

    void AddCheckbox();    // 添加复选框


signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendGcodePreprocesSignal();
   void SendPromptInfo(QString strInfo); //发送提示信息
   void SendPlcPath(QString strPath); //发送PLC下载文件地址

   void SendGcodeJumpSegmentsSignal(int nLine);  //发送G代码跳段信号

   void SendFilePath(QString path); // 发送文件路径


public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();



private:
    Ui::Frm_Program *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件

    bool eventFilter(QObject *watched, QEvent *event);

};

#endif // FRM_PROGRAM_H
