#ifndef FRM_PROGRAM_IMPORT_OR_EXPORT_H
#define FRM_PROGRAM_IMPORT_OR_EXPORT_H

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
#include <QTreeView>
#include <QFileSystemModel>
#include <QFileInfoList>
#include "myqfilesystemmodel.h"

namespace Ui {
class Frm_Program_Import_Or_Export;
}

class Frm_Program_Import_Or_Export : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Program_Import_Or_Export(QWidget *parent = nullptr);
    ~Frm_Program_Import_Or_Export();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景

    QString  m_strCopyFlieName;    //复制文件路径

    void StickupFile(); //粘贴文件

    QString  ReturnCurrentPath();   //返回当前文件路径

    QString m_strImportPath;
    void ImportFile(); // 导入文件

    QString m_strExportPath;
    void ExportFile(); // 导出文件

    void ToggleFocus();   //切换焦点

    void TurnOnTransfer();  //开启传输

    void OpenCode(); //展开节点

    QString strDestinationPath = "";


    void ProgramSearch();  //程序查找

    QString strDiskNameLeft;  //左侧盘名
    QString strDiskNameRight;  //右侧盘名

    /*********************************************************************/
      /*功能：拷贝文件夹
        qCopyDirectory -- 拷贝目录
        fromDir : 源目录
        toDir   : 目标目录
        bCoverIfFileExists : ture:同名时覆盖  false:同名时返回false,终止拷贝
        返回: ture拷贝成功 false:拷贝未完成*/
    /***********************************************************************/
    bool qCopyDirectory(const QDir& fromDir, const QDir& toDir, bool bCoverIfFileExists);   //

    void FileTreeRefresh(int nView,QString strRootPath); //文件树刷新

    bool m_bRefreshFocus = true;  // 是否刷新焦点

    void FocusMoveToDesignateRow(int nRow);  // 焦点移动至指定行号

    QString strCurrentFolderPath = "";   //当前文件夹路径

    void ChooseCopyPath();  // 选择复制路径
    QModelIndex  m_indexCopyPath;  //复制路径索引
    QString strLeftCopyPath = "";  //左侧复制路径
    QString strLeftCopySidePath = "";  //左侧复制根目录


    void CancelChooseCopyPath();  // 取消选择复制路径

signals:
   void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
   void SendPromptInfo(QString strInfo); //发送提示信息
   void SendPlcPath(QString strPath); //发送PLC下载文件地址

public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();
private:
    Ui::Frm_Program_Import_Or_Export *ui;
    void keyPressEvent(QKeyEvent *event); //键盘按下事件
};

#endif // FRM_PROGRAM_IMPORT_OR_EXPORT_H
