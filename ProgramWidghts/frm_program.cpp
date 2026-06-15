#include "frm_program.h"
#include "ui_frm_program.h"

Frm_Program::Frm_Program(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Program)
{
    ui->setupUi(this);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
//    QString str_path = QCoreApplication::applicationDirPath();
    SetPageBackground();
    FileTreeRefresh("./GCode");

    this->installEventFilter(this);
}

Frm_Program::~Frm_Program()
{
    delete ui;
}
void Frm_Program::SelectButtonSlot(QString btnName)
{
    btnName = btnName.trimmed();
    if(btnName == "打开")
    {
        QString strPath = ReturnCurrentPath();
        OpenFile(strPath);
    }
    if(btnName == "新建")
    {
        NewFile();
    }
    if(btnName == "复制")
    {
        CopyNewFile();
    }
    if(btnName == "粘贴")
    {
        StickupFile();
    }
    if(btnName == "加载")
    {
        if(MainWindow::m_nPLC_State == 4)
        {
            emit SendPromptInfo("程序运行中下不能加载");
            return;
        }

        MainWindow::m_Pitch_LoadFlag = false;
        LoadFile();
    }
    if(btnName == "螺补加载")
    {
        MainWindow::m_Pitch_LoadFlag = true;
        LoadFile();
    }
    if(btnName == "删除")
    {
        QMessageBox::StandardButton box;
        box = QMessageBox::question(this, "提示", "确实要删除吗?", QMessageBox::Yes|QMessageBox::No);
        if(box==QMessageBox::No)
           return;
        else
            NewDeleteFile();
    }
    if(btnName == "导入导出")
    {
        ImportOrExportFile();
    }
    if(btnName == "文件夹管理")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "文件夹管理";
        MainWindow::m_nWidghtIndexNow = 3;
    }
}

void Frm_Program::StateRefresh()
{
    if(m_bRefreshFocus)   // 移动至当前加载文件处，仅在当前文件夹下查找 未找到移动至第一行
    {
        qDebug()<< "m_bRefreshFocus = " << m_bRefreshFocus;
        int count = 0;
//        bool bFindFile = false;
//        bFindFile = SearchMatchingStrings("..",count);
//        if(bFindFile)
        {
            qDebug()<< "count = " << count;
            FocusMoveToDesignateRow(count+1);
        }

//        bool bFindFile = false;
//        int count = 0;

//        QStringList listTemp;
//        if(MainWindow::m_strLoadFileName.indexOf("GCode/") > -1)
//        {
//            listTemp = MainWindow::m_strLoadFileName.split("/");
//        }

//        if(listTemp.last() != NULL)
//        {
//            bFindFile = SearchMatchingStrings(listTemp.last(),count);
//        }
//        else
//        {
//            bFindFile = SearchMatchingStrings("..",count);
//        }

//        if(bFindFile)
//        {
//            if(m_bFirstOpenFrm)
//            {
//                m_bFirstOpenFrm = false;
//                FocusMoveToDesignateRow(count);
//            }
//            else
//            {
//                FocusMoveToDesignateRow(count+1);
//            }
//        }
//        else
//        {
//            int nCount = 0;
//            bFindFile = SearchMatchingStrings("..",nCount);
//            if(bFindFile)
//            {
//                FocusMoveToDesignateRow(nCount);
//            }
//        }
        m_bRefreshFocus = false;

    }
}

void Frm_Program::TimeStart()
{
    timer->start(200);
    qDebug()<<"program 触发线程开始";
//    FileTreeRefresh("./GCode");

//    if(!MainWindow::m_bEnterMDI_Mode)
    {
        if(MainWindow::m_strLoadFileName.indexOf("GCode") > -1)
        {
            QStringList temp = MainWindow::m_strLoadFileName.split("GCode");
            ui->lab_Load_Folder_Path->setText("加载文件路径:GCode" + temp.last());
        }
    }
//    else
//    {
//        if(MainWindow::m_strLastAutoFilePath.indexOf("GCode") > -1)
//        {
//            QStringList temp = MainWindow::m_strLastAutoFilePath.split("GCode");
//            ui->lab_Load_Folder_Path->setText("加载文件路径:GCode" + temp.last());
//        }
//    }

//    ui->lab_Current_Folder_Path->setText("当前文件夹路径:GCode" );
//    m_bRefreshFocus = true;
    emit SendPromptInfo("");
}

void Frm_Program::TimeStop()
{
    timer->stop();
    qDebug()<<"program 触发线程停止";
    emit SendPromptInfo("");
//    m_bRefreshFocus = true;
}

void Frm_Program::FocusMoveToDesignateRow(int nRow)  // 焦点移动至首行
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

void Frm_Program::SetPageBackground()  //设置页面背景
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
    ui->lab_Load_Folder_Path->setStyleSheet(titleBarStyle);
    ui->lab_Current_Folder_Path->setStyleSheet(titleBarStyle);
}

void Frm_Program::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    if(event->key() == Qt::Key_Return)
    {
        QString strPath = ReturnCurrentPath();
        QFileInfo fileinfo(strPath);
        if(fileinfo.isDir())  //判断当前选中项是否为文件夹，是 在当前路径添加节点，否 在父节点添加节点
        {
            OpenCode();
        }
        else if(fileinfo.isFile())
        {
            QString strPath = ReturnCurrentPath();
            OpenFile(strPath);
        }
    }
    return QWidget::keyPressEvent(event);
}

bool Frm_Program::eventFilter(QObject *watched, QEvent *event)
{
    return QWidget::eventFilter(watched,event);
}

bool Frm_Program::SearchMatchingStrings(QString strSearch,int &nCount)        // 搜寻匹配字符串
{
    QModelIndex index = ui->treeView->model()->index(0, 0);
    while (index.isValid())
    {
        nCount += 1;
        index = ui->treeView->indexBelow(index);
        QString temp = ui->treeView->model()->index(index.row(),0,index.parent()).data().toString();
        if(strSearch != NULL && strSearch == temp)
        {
            return true;
        }
    }
    return false;
}

void Frm_Program::FileTreeRefresh(QString strRootPath)
{
    QTreeView *treeView = ui->treeView;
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
//    treeView->header()->setSectionResizeMode(QHeaderView::ResizeToContents);

   treeView->setColumnWidth(0, 400);
   treeView->setColumnWidth(1, 400);
   treeView->setColumnWidth(2, 400);
   treeView->setColumnWidth(3, 400);

}

void Frm_Program::AddCheckbox()    // 添加复选框
{
    QModelIndex index = ui->treeView->model()->index(0, 0);
    while (index.isValid())
    {
        index = ui->treeView->indexBelow(index);
    }
    return ;
}

void Frm_Program::OpenCode()//展开文件夹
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
void Frm_Program::OpenFile(QString strOpenPath) //打开文件
{
    QFileInfo fileinfo(strOpenPath);
    if(fileinfo.isDir())  //判断当前选中项是否为文件夹,是 在当前路径添加节点,否 在父节点添加节点
    {
        emit SendPromptInfo("不能通过【打开按钮】打开文件夹");
    }
    else
    {
        SendFilePath(strOpenPath);
        qDebug() << "打开文件路径 = " << strOpenPath;
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "程序编辑";
        MainWindow::m_nWidghtIndexNow = 1;
    }
}

void Frm_Program::NewFile() //新建文件    光标处于当前路径则新建至当前路径，不区分文件或文件夹
{
    bool bRet = false;

    //单文本输入框
    QString text = QInputDialog::getText(this, "新建文件","文件名", QLineEdit::Normal, "", &bRet);
    text = text.trimmed();

    if(text == "GCode")
    {
        emit SendPromptInfo("输入文件名不能为GCode");
        return ;
    }
    if (bRet && !text.isEmpty())
    {
        if(text.indexOf(".NC") > -1)
        {
           ;
        }
        else
        {
            text += ".NC";
        }
        QString strCreatePath;
        QString strPath = ReturnCurrentPath();

        QStringList listTemp = strPath.split("/");

        for (int i = 0; i < listTemp.length() - 1; i++)
        {
            if(i == 0)
            {
                strCreatePath += listTemp[i];
            }
            else
            {
                strCreatePath +=  "/" + listTemp[i];
            }

        }
        strCreatePath += "/" + text;

//        if(strPath.indexOf("..") > -1)   // 去除根目录标志    功能更改已屏蔽
//        {
//            strPath.remove("/..");
//        }
//        QFileInfo fileinfo(strPath);
//        if(fileinfo.isDir())  //判断当前选中项是否为文件夹，是 在当前路径添加节点，否 在父节点添加节点
//        {
//            strCreatePath = strPath + "/" + text;
//        }
//        else
//        {
//            QStringList listTemp = strPath.split("/");
//            for (int i = 0; i < listTemp.length() - 1; i++)
//            {
//                if(strCreatePath == NULL)
//                {
//                    strCreatePath += listTemp[i];
//                }
//                else
//                {
//                    strCreatePath +=  "/" + listTemp[i];
//                }
//            }
//            strCreatePath += "/" + text;
//        }

        bool bSuccess = CreateNewFile(strCreatePath);
        if(bSuccess)
        {
            OpenFile(strCreatePath);
        }
    }
    else
    {
        emit SendPromptInfo("输入文件名不能为空");
        return ;
    }
}

bool Frm_Program::CreateNewFile(QString strNewFileName)   //创建文件
{
    QFileInfo fileinfo(strNewFileName);
    if(fileinfo.isFile())
    {
        emit SendPromptInfo("该路径下文件已存在,无法创建该文件");
        return false;
    }

    QFile file(strNewFileName);

    if(file.open(QIODevice::ReadWrite|QIODevice::Text))
    {
        file.close();
        qDebug()<< " 文件创建成功 " ;
        return true;
    }
    else
    {
        qDebug()<< " 文件创建失败 " ;
        return false;
    }
}

void Frm_Program::CopyNewFile() //复制文件,只复制文件路径,文件操作在粘贴中进行
{
    m_strCopyFlieName = ReturnCurrentPath();

    QDir dir(m_strCopyFlieName);
    if(dir.exists())
    {
        emit SendPromptInfo("无法复制文件夹");
        m_strCopyFlieName = "";
        return ;
    }
}

void Frm_Program::StickupFile() //粘贴文件
{
    qDebug()<< " m_strCopyFlieName "  << m_strCopyFlieName;
    if(m_strCopyFlieName == nullptr)
    {
        emit SendPromptInfo("未复制文件");
        return;
    }

    QString CurrentPath = ReturnCurrentPath();

    QString strTargetPath = "";    //目标文件父文件夹

    QStringList strTemp = m_strCopyFlieName.split("/");   //获取待复制文件名  list最后一位即为文件名

    QFileInfo fileinfo_1(CurrentPath);
    if(fileinfo_1.isDir())  //判断当前选中项是否为文件夹,是 在当前路径添加节点,否 在父节点添加节点
    {
        strTargetPath = CurrentPath + "/" + strTemp.last();
    }
    else
    {
        QStringList listTemp = CurrentPath.split("/");
        for (int i = 0; i < listTemp.length() - 1; i++)
        {
            if(strTargetPath == NULL)
            {
                strTargetPath += listTemp[i];
            }
            else
            {
                strTargetPath +=  "/" + listTemp[i];
            }
        }
        strTargetPath += "/" + strTemp.last();
    }

    QFileInfo fileinfo_2(strTargetPath);
    if(fileinfo_2.isFile())
    {
        emit SendPromptInfo("该路径下此文件已存在,无法粘贴该文件");
        return;
    }

    if(!QFile::copy(m_strCopyFlieName,strTargetPath))
    {
        emit SendPromptInfo("粘贴文件失败");
    }
    else
    {
        emit SendPromptInfo("粘贴文件成功");
//        FileTreeRefresh();
        m_strCopyFlieName = "";   //粘贴成功清除文件名
    }
    return;
}

QString Frm_Program::ReturnCurrentPath()   //返回当前文件路径
{
    QStringList absPath;
    QModelIndex currentIndex = ui->treeView->currentIndex();
    QModelIndex tmpItem = currentIndex;
    while(tmpItem.isValid()) {
        absPath << ui->treeView->model()->itemData(tmpItem).values()[0].toString();
        tmpItem = tmpItem.parent();
    }
    QString strPath;
    for(int i = absPath.size() - 1; i >= 0 ; --i) {
        if(i == absPath.size() - 1 && absPath.at(i).indexOf("D") > -1)
        {
            strPath += "D:";
        }
        else  if(absPath.at(i).indexOf("/") < 0)
        {
            strPath += absPath.at(i);
        }

        if(i != 0) {
            strPath += u8"/";
        }
    }

    qDebug()<< "strPath = " << strPath;
    return strPath;
}

void Frm_Program::NewDeleteFile() //删除文件
{
    QString strPath = ReturnCurrentPath();
    QFileInfo fileinfo(strPath);
    if (fileinfo.isFile())//如果是文件
    {
        if(strPath == MainWindow::m_strLoadFileName)
        {
            emit SendPromptInfo("文件已加载，不能删除");
            return ;
        }
        QFile::remove(strPath);
    }
    else
    {
        emit SendPromptInfo("不能通过【删除按钮】删除文件夹，删除文件夹需在文件管理界面进行");
    }
}


void Frm_Program::ImportOrExportFile()
{
    MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
    MainWindow::m_strWidghtNameNow = "文件传输";
    MainWindow::m_nWidghtIndexNow = 2;
}

void Frm_Program::LoadFile()
{
    if(MainWindow::PMAC_IsConnect && MainWindow::m_nPLC_State != 0)
    {
        emit SendPromptInfo("请复位后再加载G代码");
        return ;
    }
    QString strPath = ReturnCurrentPath();
    QFileInfo FileInfo(strPath);
    if(FileInfo.isDir())
    {
        emit SendPromptInfo("不能加载文件夹");
        return ;
    }
    if (FileInfo.isFile())//如果是文件
    {
        MainWindow::m_strLoadFileName = strPath;
        QStringList temp = strPath.split("/");
        if(temp.last() != "MDI.NC")
        {
            m_sysParameter->beginGroup("frm_main");
            m_sysParameter->setValue("loadFileName",MainWindow::m_strLoadFileName);
            m_sysParameter->endGroup();
        }
        emit SendGcodePreprocesSignal();
        return ;
    }
}


