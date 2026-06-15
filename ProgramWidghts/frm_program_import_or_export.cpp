#include "frm_program_import_or_export.h"
#include "ui_frm_program_import_or_export.h"
#include <QtWidgets/QMessageBox>

Frm_Program_Import_Or_Export::Frm_Program_Import_Or_Export(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Program_Import_Or_Export)
{

    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysParameter->setIniCodec(QTextCodec::codecForName("UTF-8"));
    SetPageBackground();

    this->installEventFilter(this);
}

Frm_Program_Import_Or_Export::~Frm_Program_Import_Or_Export()
{
    delete ui;
}
void Frm_Program_Import_Or_Export::SelectButtonSlot(QString btnName)
{
    btnName = btnName.trimmed();
    if(btnName == "导入")
    {
        ImportFile();
    }
    if(btnName == "导出")
    {
        ExportFile();
    }

    if(btnName == "切换焦点")
    {
        ToggleFocus();  //切换焦点
    }

    if(btnName == "选择")
    {
        ChooseCopyPath();  //选择复制路径
    }

    if(btnName == "取消选择")
    {
        CancelChooseCopyPath();  //选择复制路径
    }

    if(btnName == "开启传输")
    {
        TurnOnTransfer();  //开启传输
    }

    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "程序";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Program_Import_Or_Export::StateRefresh()
{
    if(m_bRefreshFocus)   // 移动至当前加载文件处，仅在当前文件夹下查找 未找到移动至第一行
    {
        FocusMoveToDesignateRow(1);
        m_bRefreshFocus = false;
    }
}

void Frm_Program_Import_Or_Export::TimeStart()
{
    timer->start(200);
    qDebug()<<"Frm_Program_Import_Or_Export 触发线程开始";

    emit SendPromptInfo("");
}
void Frm_Program_Import_Or_Export::TimeStop()
{
    timer->stop();
    qDebug()<<"Frm_Program_Import_Or_Export 触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Program_Import_Or_Export::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        OpenCode();
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Program_Import_Or_Export::ChooseCopyPath()  // 选择目标路径
{
    if(!ui->treeView_1->hasFocus())
    {
        emit SendPromptInfo("只能选择左侧窗口中文件或文件夹");
        return;
    }
    if(strLeftCopyPath != "")
    {
        emit SendPromptInfo("不能选择多个复制路径");
        return;
    }

    emit SendPromptInfo(" ");

    m_indexCopyPath = ui->treeView_1->currentIndex();
    QString  strCopyFileName = ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent()).data().toString();
    strLeftCopyPath = strLeftCopySidePath + "/" + strCopyFileName;

    if(strLeftCopyPath.indexOf("..") > -1 || strCopyFileName == ".")   // 不能选择根目录
    {
        strLeftCopyPath = "";

        emit SendPromptInfo("不能选择根目录");
        return ;
    }
    if(strCopyFileName.count('.') > 1)
    {
        strLeftCopyPath = "";

        emit SendPromptInfo("导入文件名不能存在两个字符-点('.')");
        return ;
    }

    qDebug()<<"strLeftCopySidePath " <<strLeftCopySidePath;
    qDebug()<<"strCopyFileName " <<strCopyFileName;
    QModelIndex tmpItem = ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent());
    ui->treeView_1->model()->setData(tmpItem,Qt::Checked,Qt::CheckStateRole);
}

void Frm_Program_Import_Or_Export::CancelChooseCopyPath()  // 取消选择复制路径
{
    if(!ui->treeView_1->hasFocus())
    {
        emit SendPromptInfo("取消选择只能在左侧窗口中操作");
        return;
    }
    if(strLeftCopyPath == "")
    {
        emit SendPromptInfo("未选择复制路径，不能取消选择");
        return;
    }

    emit SendPromptInfo(" ");
    strLeftCopyPath = "";
    if(ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent()).isValid() == NULL)
    {
        emit SendPromptInfo("左侧目录识别错误，请重新点击导入或导出识别");
        return;
    }
    QModelIndex tmpItem = ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent());
    ui->treeView_1->model()->setData(tmpItem,Qt::Unchecked,Qt::CheckStateRole);
}

void Frm_Program_Import_Or_Export::OpenCode() //展开节点
{

    if(ui->treeView_1->hasFocus())
    {
        QModelIndex currentIndex = ui->treeView_1->currentIndex();
        QString temp = ui->treeView_1->model()->index(currentIndex.row(),0,currentIndex.parent()).data().toString();
        if(temp == "..")
        {
            QString strPath = ReturnCurrentPath();
            QString temp = strPath.remove("/..");   //去除根目录标志


            if(temp.lastIndexOf("/") > -1)
            {
                QString currentPath = temp.left(temp.lastIndexOf("/") + 1);

                if(currentPath.indexOf("/GCode/") > -1)
                {
                    QStringList temp_1 = currentPath.split("/GCode/");
                    QString tempww = currentPath.remove(currentPath.indexOf("/"));
                    strLeftCopySidePath = tempww;
                    FileTreeRefresh(1,tempww);
                    m_bRefreshFocus = true;
                    return ;
                }
            }
        }
        else
        {
            QString strPath = ReturnCurrentPath();
            strLeftCopySidePath = strPath;
            FileTreeRefresh(1,strPath);
            m_bRefreshFocus = true;
        }
    }

    if(ui->treeView_2->hasFocus())
    {
        QModelIndex currentIndex = ui->treeView_2->currentIndex();
        QString temp = ui->treeView_2->model()->index(currentIndex.row(),0,currentIndex.parent()).data().toString();
        if(temp == "..")
        {
            QString strPath = ReturnCurrentPath();
            QString temp = strPath.remove("/..");   //去除根目录标志

            if(temp.lastIndexOf("/") > -1)
            {
                QString currentPath = temp.left(temp.lastIndexOf("/") + 1);

                if(currentPath.indexOf("/GCode/") > -1)
                {
                    QStringList temp_1 = currentPath.split("/GCode/");
                    QString tempww = currentPath.remove(currentPath.indexOf("/"));

                    FileTreeRefresh(2,tempww);
                    m_bRefreshFocus = true;
                    return ;
                }
            }
        }
        else
        {
            QString strPath = ReturnCurrentPath();
            FileTreeRefresh(2,strPath);
            m_bRefreshFocus = true;
        }
    }



//    if(ui->treeView_1->hasFocus())
//    {
//        QModelIndex currentIndex = ui->treeView_1->currentIndex();

//        QString temp = ui->treeView_1->model()->index(currentIndex.row(),0,currentIndex.parent()).data().toString();

//        if(temp != "..")
//        {
//            auto index = ui->treeView_1->model()->index(currentIndex.row(),0,currentIndex.parent());

//            if(!ui->treeView_1->isExpanded(index) && ui->treeView_1->model()->index(currentIndex.row(),0,currentIndex.parent()).isValid())
//            {
//                ui->treeView_1->expand(index);
//            }
//            else
//            {
//                ui->treeView_1->collapse(index);
//            }
//        }
//    }
//    if(ui->treeView_2->hasFocus())
//    {
//        QModelIndex currentIndex = ui->treeView_2->currentIndex();

//        QString temp = ui->treeView_2->model()->index(currentIndex.row(),0,currentIndex.parent()).data().toString();

//        if(temp != "..")
//        {
//            auto index = ui->treeView_2->model()->index(currentIndex.row(),0,currentIndex.parent());

//            if(!ui->treeView_2->isExpanded(index) && ui->treeView_2->model()->index(currentIndex.row(),0,currentIndex.parent()).isValid())
//            {
//                ui->treeView_2->expand(index);
//            }
//            else
//            {
//                ui->treeView_2->collapse(index);
//            }
//        }
//    }
}

void Frm_Program_Import_Or_Export::FileTreeRefresh(int nView,QString strRootPath)
{
    QTreeView *treeView;

    if(nView == 1)
    {
        treeView = ui->treeView_1;
    }
    else if(nView == 2)
    {
        treeView = ui->treeView_2;
    }
    else
    {
        emit SendPromptInfo("传参有误");
        return;
    }
    MyQFileSystemModel *fileSystemModel = new MyQFileSystemModel();
    fileSystemModel->setRootPath(strRootPath);

//    //获取文件或文件夹的索引并删除
    QStringList nameFilter_1;

    nameFilter_1 << "*.NC" /*<< "*.txt" << "*.CNC" << "*.pmc"*/;

    fileSystemModel->setFilter(QDir::AllDirs | QDir::Files |QDir::NoDot);

    fileSystemModel->setNameFilters(nameFilter_1);

    fileSystemModel->setNameFilterDisables(false);
//    fileSystemModel->FlushData();
    treeView->setModel(fileSystemModel);
    QString path = strRootPath;
    treeView->setRootIndex(fileSystemModel->index(path));
    // 设置列宽以显示完整的文件名
    treeView->header()->setSectionResizeMode(QHeaderView::ResizeToContents);

//       treeView->setColumnWidth(0, 400);
//       treeView->setColumnWidth(1, 400);
//       treeView->setColumnWidth(2, 400);
//       treeView->setColumnWidth(3, 400);


}

void Frm_Program_Import_Or_Export::SetPageBackground()  //设置页面背景
{
    //读取配置文件
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    int fontLarge = m_sysParameter->value("fontLarge").toInt();
    m_sysParameter->endGroup();

    //设置背景
    QString subPageStyle = QString("background-color: %1;").arg(subPageGroundColor);
    QString titleBarStyle = QString("color: %1; font-family: %2; font-size: %3pt; background-color:%4;")\
                                    .arg(fontColor).arg(fontName).arg(fontMedium).arg(titleBarGroundColor);
    QString largeFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                     .arg(fontLargeColor).arg(fontName).arg(fontLarge);
    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                      .arg(fontLargeColor).arg(fontName).arg(fontMedium);

    ui->treeView_1->setStyleSheet(mediumFontStyle);
    ui->treeView_2->setStyleSheet(mediumFontStyle);
    ui->lab_1->setStyleSheet(titleBarStyle);
    ui->lab_2->setStyleSheet(titleBarStyle);
    this->setStyleSheet(subPageStyle);
}

void Frm_Program_Import_Or_Export::FocusMoveToDesignateRow(int nRow)  // 焦点移动至指定行号
{
    QWidget *receiver = QApplication::focusWidget();

    for (int i = 0; i < nRow; i++)
    {
        QKeyEvent keyPress(QEvent::KeyPress,Qt::Key_Down,Qt::NoModifier);
        QKeyEvent keyRelease(QEvent::KeyRelease, Qt::Key_Down, Qt::NoModifier);
        QApplication::sendEvent(receiver,&keyPress);
        QApplication::sendEvent(receiver,&keyRelease);
    }
    QKeyEvent keyPress1(QEvent::KeyPress,Qt::Key_Up,Qt::NoModifier);
    QKeyEvent keyRelease1(QEvent::KeyRelease, Qt::Key_Up, Qt::NoModifier);
    QApplication::sendEvent(receiver,&keyPress1);
    QApplication::sendEvent(receiver,&keyRelease1);

}

void Frm_Program_Import_Or_Export::ImportFile()
{
    QTreeView *treeView_1 = ui->treeView_1;
    MyQFileSystemModel *fileSystemModel_1 = new MyQFileSystemModel();
    fileSystemModel_1->setRootPath("./GCode");

    QStringList nameFilter_1;

    nameFilter_1 << "*.NC" /*<< "*.txt" << "*.CNC" << "*.pmc"*/;

    fileSystemModel_1->setFilter(QDir::AllDirs | QDir::Files |QDir::NoDot);

    fileSystemModel_1->setNameFilterDisables(false);

    fileSystemModel_1->setNameFilters(nameFilter_1);

    treeView_1->setModel(fileSystemModel_1);
    QString path_1 = "/media/udisk0";
    strLeftCopySidePath = path_1;
    treeView_1->setRootIndex(fileSystemModel_1->index(path_1));
    // 设置列宽以显示完整的文件名
    treeView_1->header()->setSectionResizeMode(QHeaderView::ResizeToContents);

    strDiskNameLeft = "U盘";

    QTreeView *treeView_2 = ui->treeView_2;
    MyQFileSystemModel *fileSystemModel_2 = new MyQFileSystemModel();
    fileSystemModel_2->setRootPath("./GCode");

    QStringList nameFilter_2;

    nameFilter_2 << "*.NC" /*<< "*.txt" << "*.CNC" << "*.pmc"*/;

    fileSystemModel_2->setFilter(QDir::AllDirs | QDir::Files |QDir::NoDot);


    fileSystemModel_2->setNameFilters(nameFilter_2);

    fileSystemModel_2->setNameFilterDisables(false);

    treeView_2->setModel(fileSystemModel_2);
    QString path_2 = "./GCode";
    treeView_2->setRootIndex(fileSystemModel_2->index(path_2));
    // 设置列宽以显示完整的文件名
    treeView_2->header()->setSectionResizeMode(QHeaderView::ResizeToContents);



    m_bRefreshFocus = true;
    strDiskNameRight = "系统盘GCode";

    ui->treeView_1->setFocus();

    QString strLabText_1 = "当前焦点窗口: 左侧 U盘";
    ui->lab_1->setText(strLabText_1);
}
void Frm_Program_Import_Or_Export::ExportFile()
{
    QTreeView *treeView_1 = ui->treeView_1;
    MyQFileSystemModel *fileSystemModel_1 = new MyQFileSystemModel();
    fileSystemModel_1->setRootPath("./GCode");

    QStringList nameFilter_1;

    nameFilter_1 << "*.NC" /*<< "*.txt" << "*.CNC" << "*.pmc"*/;

    fileSystemModel_1->setFilter(QDir::AllDirs | QDir::Files |QDir::NoDot);


    fileSystemModel_1->setNameFilters(nameFilter_1);

    fileSystemModel_1->setNameFilterDisables(false);

    treeView_1->setModel(fileSystemModel_1);
    QString path_1 = "./GCode";
    strLeftCopySidePath = path_1;
    treeView_1->setRootIndex(fileSystemModel_1->index(path_1));
    // 设置列宽以显示完整的文件名
    treeView_1->header()->setSectionResizeMode(QHeaderView::ResizeToContents);

    strDiskNameLeft = "系统盘GCode";

    QTreeView *treeView_2 = ui->treeView_2;
    MyQFileSystemModel *fileSystemModel_2 = new MyQFileSystemModel();
    fileSystemModel_2->setRootPath("./GCode");

    QStringList nameFilter_2;

    nameFilter_2 << "*.NC" /*<< "*.txt" << "*.CNC" << "*.pmc"*/;

    fileSystemModel_2->setFilter(QDir::AllDirs | QDir::Files |QDir::NoDot);


    fileSystemModel_2->setNameFilters(nameFilter_2);

    fileSystemModel_2->setNameFilterDisables(false);

    treeView_2->setModel(fileSystemModel_2);
    QString path_2 = "/media/udisk0";
    treeView_2->setRootIndex(fileSystemModel_2->index(path_2));
    // 设置列宽以显示完整的文件名
    treeView_2->header()->setSectionResizeMode(QHeaderView::ResizeToContents);

    strDiskNameRight = "U盘";
    m_bRefreshFocus = true;

    ui->treeView_1->setFocus();

    QString strLabText_1 = "当前焦点窗口: 右侧 系统盘GCode";
    ui->lab_1->setText(strLabText_1);
}

void Frm_Program_Import_Or_Export::ToggleFocus()
{
//    QModelIndex currentIndex = ui->treeView_1->currentIndex();
//    QModelIndex tmpItem = ui->treeView_1->model()->index(currentIndex.row(),0,currentIndex.parent());
//    ui->treeView_1->model()->setData(tmpItem,Qt::Checked,Qt::CheckStateRole);

    if(ui->treeView_1->hasFocus())
    {
        QString strLabText_1 = "当前焦点窗口: 右侧 " + strDiskNameRight;
        ui->lab_1->setText(strLabText_1);

//        strDestinationPath = "";
//        QString strLabText_2 = "当前目标路径: " +  strDestinationPath;
//        ui->lab_2->setText(strLabText_2);

        ui->treeView_1->clearSelection();


        ui->treeView_2->setFocus();
        m_bRefreshFocus = true;

    }
    else if(ui->treeView_2->hasFocus())
    {
        QString strLabText_1 = "当前焦点窗口: 左侧 " + strDiskNameLeft;;
        ui->lab_1->setText(strLabText_1);
        ui->treeView_2->clearSelection();
        ui->treeView_1->setFocus();
        m_bRefreshFocus = true;
    }
}

void Frm_Program_Import_Or_Export::TurnOnTransfer()
{
    if(strLeftCopyPath == "")
    {
        emit SendPromptInfo("未选择复制路径为空,无法传输文件");
        return ;
    }

    QString CurrentPath;

    if(ui->treeView_2->hasFocus())
    {
        CurrentPath = ReturnCurrentPath();
        QStringList tempPath = CurrentPath.split("/");
        if(tempPath.last() == "..")
        {
            CurrentPath.remove("/..");
        }
    }
    else
    {
        emit SendPromptInfo("焦点不在右侧目标窗口，无法确认目标传至路径,无法传输文件");
        return ;
    }

    QStringList strTemp = strLeftCopyPath.split("/");   //获取复制文件名  list最后一位即为文件名

    QFileInfo fileinfo_1(CurrentPath);
    if(fileinfo_1.isDir())  //判断当前选中项是否为文件夹,是 在当前路径添加节点,否 在父节点添加节点
    {
        QFileInfo fileinfo_2(strLeftCopyPath);
        if(fileinfo_2.isDir())  //判断当前选中项是否为文件夹,是 在当前路径添加节点,否 在父节点添加节点
        {
            QString strTargetPath = CurrentPath + "/" + strTemp.last();
            bool bCoverIfFileExists = true;
            qDebug()<<"strLeftCopyPath "<<strLeftCopyPath;
            qDebug()<<"strTargetPath "<< strTargetPath;

            QDir dir(strTargetPath);

            if (!dir.exists())
            {
                if(dir.mkdir(strTargetPath))
                {

                }
                else
                {
                    qDebug()<<"创建文件夹失败 "<< strTargetPath;
                    return;
                }
            }

            bool bOk = qCopyDirectory(strLeftCopyPath,strTargetPath,bCoverIfFileExists);

            if(!bOk)
            {
                emit SendPromptInfo("传输文件夹失败");
            }
            else
            {
                emit SendPromptInfo("传输文件夹成功");
                strLeftCopyPath = "";
                QModelIndex tmpItem = ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent());
                ui->treeView_1->model()->setData(tmpItem,Qt::Unchecked,Qt::CheckStateRole);
            }
        }
        else
        {


            if(!QFile::copy(strLeftCopyPath,CurrentPath + "/"  + strTemp.last()))
            {
                emit SendPromptInfo("传输文件失败");
            }
            else
            {
                emit SendPromptInfo("传输文件成功");
                strLeftCopyPath = "";
                QModelIndex tmpItem = ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent());
                ui->treeView_1->model()->setData(tmpItem,Qt::Unchecked,Qt::CheckStateRole);
            }
        }
    }
    else
    {
        QFileInfo fileinfo_3(strLeftCopyPath);
        qDebug()<<"strLeftCopyPath "<<strLeftCopyPath;
        if(fileinfo_3.isDir())  //判断当前选中项是否为文件夹,是 在当前路径添加节点,否 在父节点添加节点
        {
            QString strTargetPath = "";

            //取出当前文件的上一级文件夹名
            QString temp = CurrentPath.left(/*CurrentPath.length() - */CurrentPath.lastIndexOf("/"));

            strTargetPath = temp + "/" + strTemp.last();

            qDebug()<< "temp = " << temp;

            qDebug()<< "strTargetPath = " << strTargetPath;

            QDir dir(strTargetPath);

            if (!dir.exists())
            {
                if(dir.mkdir(strTargetPath))
                {

                }
                else
                {
                    emit SendPromptInfo("创建复制文件夹路径失败，请联系-系统工程师");
                    return;
                }
            }

            bool bCoverIfFileExists = true;

            bool bOk = qCopyDirectory(strLeftCopyPath,strTargetPath,bCoverIfFileExists);

            if(!bOk)
            {
                emit SendPromptInfo("传输文件夹失败");
            }
            else
            {
                emit SendPromptInfo("传输文件夹成功");
                strLeftCopyPath = "";
                QModelIndex tmpItem = ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent());
                ui->treeView_1->model()->setData(tmpItem,Qt::Unchecked,Qt::CheckStateRole);
            }

        }
        else
        {
            QString strTargetPath = "";    //拷贝文件父文件夹
            //取出当前文件的上一级文件夹名
            QString temp = CurrentPath.left(/*CurrentPath.length() - */CurrentPath.lastIndexOf("/"));

            strTargetPath = temp + "/" + strTemp.last();


            qDebug()<<"strLeftCopyPath "<<strLeftCopyPath;
            qDebug()<<"strTargetPath3 "<< strTargetPath;


            if(!QFile::copy(CurrentPath,strTargetPath))
            {
                emit SendPromptInfo("传输文件失败");
            }
            else
            {
                emit SendPromptInfo("传输文件成功");
                strLeftCopyPath = "";
                QModelIndex tmpItem = ui->treeView_1->model()->index(m_indexCopyPath.row(),0,m_indexCopyPath.parent());
                ui->treeView_1->model()->setData(tmpItem,Qt::Unchecked,Qt::CheckStateRole);
            }
        }
    }
}

bool Frm_Program_Import_Or_Export::qCopyDirectory(const QDir& fromDir, const QDir& toDir, bool bCoverIfFileExists)
{
    QDir formDir_ = fromDir;
    QDir toDir_ = toDir;

    if(!toDir_.exists())
    {
        if(!toDir_.mkdir(toDir.absolutePath()))
            return false;
    }

    QFileInfoList fileInfoList = formDir_.entryInfoList();
    foreach(QFileInfo fileInfo, fileInfoList)
    {
        if(fileInfo.fileName() == "." || fileInfo.fileName() == ".." || fileInfo.fileName().count('.') > 1)
            continue;

        //拷贝子目录
        if(fileInfo.isDir())
        {
            //递归调用拷贝
            if(!qCopyDirectory(fileInfo.filePath(), toDir_.filePath(fileInfo.fileName()),true))
                return false;
        }
        //拷贝子文件
        else
        {
            if(bCoverIfFileExists && toDir_.exists(fileInfo.fileName()))
            {
                toDir_.remove(fileInfo.fileName());
            }
            if(!QFile::copy(fileInfo.filePath(), toDir_.filePath(fileInfo.fileName())))
            {
                return false;
            }
        }
    }
    return true;
}

QString Frm_Program_Import_Or_Export::ReturnCurrentPath()   //返回当前文件路径
{
    QString strPath;
    if(ui->treeView_1->hasFocus())
    {
        QStringList absPath;
        QModelIndex currentIndex = ui->treeView_1->currentIndex();
        QModelIndex tmpItem = currentIndex;
        while(tmpItem.isValid()) {
            absPath << ui->treeView_1->model()->itemData(tmpItem).values()[0].toString();
            tmpItem = tmpItem.parent();
        }
        for(int i = absPath.size() - 1; i >= 0 ; --i) {
            if(i == absPath.size() - 1 && absPath.at(i).indexOf("D") > -1)
            {
                strPath += "D:";
            }
            else if(absPath.at(i).indexOf("/") < 0)
            {
                strPath += absPath.at(i);
            }

            if(i != 0) {
                strPath += u8"/";
            }
        }
    }
    else if(ui->treeView_2->hasFocus())
    {
        QStringList absPath;
        QModelIndex currentIndex = ui->treeView_2->currentIndex();
        QModelIndex tmpItem = currentIndex;
        while(tmpItem.isValid()) {
            absPath << ui->treeView_2->model()->itemData(tmpItem).values()[0].toString();
            tmpItem = tmpItem.parent();
        }

        for(int i = absPath.size() - 1; i >= 0 ; --i) {
            if(i == absPath.size() - 1 && absPath.at(i).indexOf("D") > -1)
            {
                strPath += "D:";
            }
            else
            {
                strPath += absPath.at(i);
            }

            if(i != 0 && absPath.at(i).indexOf("/") < 0) {
                strPath += u8"/";
            }
        }

    }
    qDebug()<< "strPath = " << strPath;
    return strPath;
}

void Frm_Program_Import_Or_Export::ProgramSearch()  //程序查找
{

}
