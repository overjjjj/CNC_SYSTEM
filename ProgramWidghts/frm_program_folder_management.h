#ifndef FRM_PROGRAM_FOLDER_MANAGEMENT_H
#define FRM_PROGRAM_FOLDER_MANAGEMENT_H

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

namespace Ui {
class Frm_Program_Folder_Management;
}

class Frm_Program_Folder_Management : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Program_Folder_Management(QWidget *parent = nullptr);
    ~Frm_Program_Folder_Management();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    void NewCreateFolder();   //新建文件夹
    void NewDeleteFolder();   //删除文件夹

    void OpenCode();  //展开节点

    QString  ReturnCurrentPath();   //返回当前文件路径

    void FileTreeRefresh(QString strRootPath); //文件树刷新

    bool m_bRefreshFocus = true;  // 是否刷新焦点

    void FocusMoveToDesignateRow(int nRow);  // 焦点移动至指定行号

    QString strCurrentFolderPath = "";   //当前文件夹路径


signals:
 void SendPromptInfo(QString strInfo); //发送提示信息

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

private:
    Ui::Frm_Program_Folder_Management *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_PROGRAM_FOLDER_MANAGEMENT_H
