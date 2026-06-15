#include "frm_program_folder_management.h"
#include "ui_frm_program_folder_management.h"

Frm_Program_Folder_Management::Frm_Program_Folder_Management(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Program_Folder_Management)
{
    ui->setupUi(this);

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
//    QString str_path = QCoreApplication::applicationDirPath();
    SetPageBackground();
    FileTreeRefresh("./GCode");
}

Frm_Program_Folder_Management::~Frm_Program_Folder_Management()
{
    delete ui;
}

void Frm_Program_Folder_Management::SelectButtonSlot(QString btnName)
{
    btnName = btnName.trimmed();

    if(btnName == "新建")
    {
        NewCreateFolder();
    }

    if(btnName == "删除")
    {
        QMessageBox::StandardButton box;
        box = QMessageBox::question(this, "提示", "确实要删除吗?", QMessageBox::Yes|QMessageBox::No);
        if(box==QMessageBox::No)
           return;
        else
            NewDeleteFolder();
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "程序";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Program_Folder_Management::StateRefresh()
{

    if(m_bRefreshFocus)   // 移动至当前加载文件处，仅在当前文件夹下查找 未找到移动至第一行
    {
        FocusMoveToDesignateRow(1);
        m_bRefreshFocus = false;
    }
}

void Frm_Program_Folder_Management::TimeStart()
{
    timer->start(200);
    qDebug()<<"Program_Folder_Management 触发线程开始";
    emit SendPromptInfo("");
}
void Frm_Program_Folder_Management::TimeStop()
{
    timer->stop();
    qDebug()<<"Program_Folder_Management 触发线程停止";
    emit SendPromptInfo("");
}

void Frm_Program_Folder_Management::FocusMoveToDesignateRow(int nRow)  // 焦点移动至首行
{
    ui->treeView->setFocus();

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

void Frm_Program_Folder_Management::SetPageBackground()  //设置页面背景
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

    ui->treeView->setStyleSheet(mediumFontStyle);

    this->setStyleSheet(subPageStyle);
    ui->lab_Current_Folder_Path->setStyleSheet(titleBarStyle);
}

void Frm_Program_Folder_Management::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        QString strPath = ReturnCurrentPath();
        QFileInfo fileinfo(strPath);
        if(fileinfo.isDir())  //判断当前选中项是否为文件夹，是 在当前路径添加节点，否 在父节点添加节点
        {
            OpenCode();
        }
    }
    return QWidget::keyPressEvent(event);
}

void Frm_Program_Folder_Management::FileTreeRefresh(QString strRootPath)
{
    QTreeView *treeView = ui->treeView;
    MyQFileSystemModel *fileSystemModel = new MyQFileSystemModel();
    fileSystemModel->setRootPath(strRootPath);

    fileSystemModel->setFilter(QDir::Dirs|QDir::NoDot);

    fileSystemModel->setNameFilterDisables(false);

    treeView->setModel(fileSystemModel);
    QString path = strRootPath;
    treeView->setRootIndex(fileSystemModel->index(path));
    // 设置列宽以显示完整的文件名
    treeView->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

void Frm_Program_Folder_Management::OpenCode()//打开代码或展开文件夹
{

    QModelIndex currentIndex = ui->treeView->currentIndex();
    QString temp = ui->treeView->model()->index(currentIndex.row(),0,currentIndex.parent()).data().toString();
    if(temp == "..")
    {
        QString strPath = ReturnCurrentPath();
        QString temp = strPath.remove("/..");   //去除根目录标志

        if(temp.lastIndexOf("/") > -1)
        {
            QString currentPath = temp.left(temp.lastIndexOf("/") + 1);

//            qDebug()<<"currentPath = " << currentPath;

            if(currentPath.indexOf("/GCode/") > -1)
            {
                QStringList temp_1 = currentPath.split("/GCode/");
                if(temp_1.last() != "")
                {
                    ui->lab_Current_Folder_Path->setText("当前文件夹路径:GCode/" + temp_1.last());
                }
                else
                {
                    ui->lab_Current_Folder_Path->setText("当前文件夹路径:GCode");
                }
                QString tempww = currentPath.remove(currentPath.indexOf("/"));

//                qDebug()<<"tempww = " << tempww;
                FileTreeRefresh(tempww);
                m_bRefreshFocus = true;
                return ;
            }
        }
    }
    else
    {
        QString strPath = ReturnCurrentPath();
        if(strPath.indexOf("/GCode/") > -1)
        {
            QStringList temp = strPath.split("/GCode/");
            if(temp.last() != "")
            {
                ui->lab_Current_Folder_Path->setText("当前文件夹路径:GCode/" + temp.last());
            }
            else
            {
                ui->lab_Current_Folder_Path->setText("当前文件夹路径:GCode");
            }
        }
        FileTreeRefresh(strPath);
        m_bRefreshFocus = true;
    }
}

QString Frm_Program_Folder_Management::ReturnCurrentPath()   //返回当前文件路径
{
    QStringList absPath;
    QModelIndex currentIndex = ui->treeView->currentIndex();
    QModelIndex tmpItem = currentIndex;
    while(tmpItem.isValid()) {
        absPath << ui->treeView->model()->itemData(tmpItem).values()[0].toString();
        tmpItem = tmpItem.parent();
    }
    QString strPath;
    for(int i = absPath.size() - 1; i >= 0 ; --i)
    {
        if(i == absPath.size() - 1 && absPath.at(i).indexOf("D") > -1)
        {
            strPath += "D:";
        }
        else if(absPath.at(i).indexOf("/") < 0)
        {
            strPath += absPath.at(i);
        }

        if(i != 0 ) {
            strPath += u8"/";
        }
    }

    qDebug()<< "strPath = " << strPath;
    return strPath;
}

void Frm_Program_Folder_Management::NewCreateFolder()   //新建文件夹
{
    bool bRet = false;
    QString currentPath = ReturnCurrentPath();
    if(currentPath.indexOf("..") > -1)   // 去除根目录标志
    {
        currentPath.remove("/..");
    }
    QString text = QInputDialog::getText(this, "新建文件","文件名", QLineEdit::Normal, "", &bRet);
    text = text.trimmed();
    if (bRet && !text.isEmpty())
    {
        QDir dir(currentPath+"/" + text);
        if(dir.exists())
        {
          emit SendPromptInfo("该路径下存在同名文件夹，无法创建");
          return ;
        }
        else
        {
           bool ok = dir.mkdir(currentPath+"/" + text);//只创建一级子目录，即必须保证上级目录存在
           if(ok)
           {
                emit SendPromptInfo("创建成功");
           }
           else
           {
               emit SendPromptInfo("创建失败");
           }
           return ;
        }
    }
}
void Frm_Program_Folder_Management::NewDeleteFolder()   //删除文件夹
{
    QString currentPath = ReturnCurrentPath();
    //获取文件或文件夹的索引并删除

    QStringList ListTemp = currentPath.split("/");
    if(ListTemp.last() == ".." || ListTemp.last() == ".")
    {
        emit SendPromptInfo("不能删除当前文件夹本身");
        return ;
    }


    QTreeView *treeView = ui->treeView;
    QFileSystemModel *fileSystemModel = new QFileSystemModel();
    fileSystemModel->setRootPath("./GCode");

    fileSystemModel->setFilter(QDir::Dirs);

    fileSystemModel->remove(fileSystemModel->index(currentPath));

    fileSystemModel->setNameFilterDisables(false);

    treeView->setModel(fileSystemModel);
    QString path = "./GCode";
    treeView->setRootIndex(fileSystemModel->index(path));
    // 设置列宽以显示完整的文件名
    treeView->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
}
