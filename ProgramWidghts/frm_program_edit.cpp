#include "frm_program_edit.h"
#include "ui_frm_program_edit.h"

Frm_Program_Edit::Frm_Program_Edit(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Program_Edit)
{
    ui->setupUi(this);

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_sysParameter->setIniCodec(QTextCodec::codecForName("UTF-8"));

    SetPageBackground();

    ui->tEd_CodeText->installEventFilter(this);
}

Frm_Program_Edit::~Frm_Program_Edit()
{
    delete ui;
}


void Frm_Program_Edit::SelectButtonSlot(QString btnName)
{
    if(btnName == "加载")
    {
        if(MainWindow::m_nPLC_State == 4)
        {
            emit SendPromptInfo("程序运行中下不能加载");
            return;
        }
        LoadFile();
    }
    if(btnName == "跳段")
    {
//        JumpSegments();
    }
    if(btnName == "搜寻")
    {
        TextSearch();
    }
    if(btnName == "返回")
    {
        SaveFile();
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "程序";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Program_Edit::StateRefresh()
{
    if(m_bFileOpen)
    {
        QTextCursor cursor = ui->tEd_CodeText->textCursor();
        int lineNumber = cursor.blockNumber() + 1 + m_nCurrentLineNumStart; // 行号从0开始，所以需要加1

        if(lineNumber != m_nCurrentLineNum)
        {
            m_nCurrentLineNum = lineNumber;
            ui->lab_LineNum->setText(QString("当前行号: %1").arg(lineNumber));
        }
        else
        {
            QTextDocument* textDocument = ui->tEd_CodeText->document();

            QTextBlock textBlock = textDocument->findBlockByLineNumber(lineNumber-1); // nlineNum-1就是指定的第几行

            QString readString = textBlock.text(); //这里的readString就是指定行文本

            if(readString.indexOf("\n") > -1)
            {
                readString = readString.replace(QString("\n"), QString(""));
            }
            if(readString.indexOf("\r") > -1)
            {
                readString = readString.replace(QString("\r"), QString(""));
            }

            if(m_bFileLock &&  m_listCurentFile.length() > -1 && ( lineNumber - 1 == 0 || lineNumber - 1 < m_listCurentFile.length()))
            {
                if(readString != m_listCurentFile[lineNumber-1])
                {
                    qDebug()<< "lineNumber-1 = " << lineNumber-1;
                    qDebug()<< "readString = " << readString;
                    SaveChangeToReplica(lineNumber-1,readString);
                }
            }
        }
    }
}

void Frm_Program_Edit::TimeStart()
{
    timer->start(20);
    qDebug()<<"program_Edit触发线程开始";
    parseTextFileLinesMap(m_strFileName);
    if(MainWindow::m_nPLC_State == 4)
    {
        ui->tEd_CodeText->setEnabled(false);
    }
    else
    {
        ui->tEd_CodeText->setEnabled(true);
    }
    emit SendPromptInfo("");
}
void Frm_Program_Edit::TimeStop()
{
    timer->stop();
    qDebug()<<"program_Edit触发线程停止";
    SaveFile();
    m_bFileOpen = false;
    emit SendPromptInfo("");
}

void Frm_Program_Edit::SetPageBackground()  //设置页面背景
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

    this->setStyleSheet(subPageStyle);
    ui->tEd_CodeText->setStyleSheet(subPageStyle);
    ui->tEd_CodeText->setStyleSheet(mediumFontStyle);
    ui->tEd_CodeText->setCursorWidth(10);   //设置光标大小
    ui->lab_FilePath->setStyleSheet(titleBarStyle);
    ui->lab_LineNum->setStyleSheet(titleBarStyle);

//    ui->tEd_CodeText->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // 隐藏垂直滚动条
}

void Frm_Program_Edit::keyPressEvent(QKeyEvent *event) //键盘按下事件
{
    return QWidget::keyPressEvent(event);
}

bool Frm_Program_Edit::eventFilter(QObject *watched, QEvent *event)
{
    if(watched->objectName() == ui->tEd_CodeText->objectName())
    {
        if(event->type() == QEvent::KeyPress)
        {
            QKeyEvent *event_Key = static_cast<QKeyEvent*> (event);
            if(event_Key->key() == Qt::Key_A || event_Key->key() == Qt::Key_B ||
                    event_Key->key() == Qt::Key_C || event_Key->key() == Qt::Key_D ||
                    event_Key->key() == Qt::Key_E || event_Key->key() == Qt::Key_F ||
                    event_Key->key() == Qt::Key_G ||
                    event_Key->key() == Qt::Key_H || event_Key->key() == Qt::Key_I ||
                    event_Key->key() == Qt::Key_J || event_Key->key() == Qt::Key_K ||
                    event_Key->key() == Qt::Key_L || event_Key->key() == Qt::Key_M ||
                    event_Key->key() == Qt::Key_N ||
                    event_Key->key() == Qt::Key_O || event_Key->key() == Qt::Key_P ||
                    event_Key->key() == Qt::Key_Q ||
                    event_Key->key() == Qt::Key_R || event_Key->key() == Qt::Key_S ||
                    event_Key->key() == Qt::Key_T ||
                    event_Key->key() == Qt::Key_U || event_Key->key() == Qt::Key_V ||
                    event_Key->key() == Qt::Key_W ||
                    event_Key->key() == Qt::Key_X || event_Key->key() == Qt::Key_Y ||
                    event_Key->key() == Qt::Key_Z)
            {
                QTextCursor m_textCursor = ui->tEd_CodeText->textCursor();
                int row = m_textCursor.blockNumber();
                QTextDocument *m_TextDocum = ui->tEd_CodeText->document();
                QString str = m_TextDocum->findBlockByNumber(row).text();
                if(m_textCursor.columnNumber() > 0)
                {
                    QChar ch = str.at(m_textCursor.columnNumber() - 1);
                    if(ch != ' ')
                    {
                        ui->tEd_CodeText->insertPlainText(" ");
                    }
//                    qDebug() << "this is m_textCursor selectedText2 = "<<ui->tEd_CodeText->toPlainText();
                }
            }
            qDebug() << "this is event_key = "<< event_Key->key();

            if(event_Key->key()==Qt::Key_Down)
            {
                qDebug() << "触发向下";
                QTextCursor cursor = ui->tEd_CodeText->textCursor();
                int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 行号从0开始，所以需要加1

                qDebug() << "m_nCurrentLineNumEnd " << m_nCurrentLineNumEnd - 1;
                qDebug() << "lineNumber " << lineNumber;

                if((lineNumber < m_listCurentFile.length() - 1) && (lineNumber == m_nCurrentLineNumEnd - 1))
                {
                    qDebug() << "向下添加";
                    m_nCurrentLineNumStart += 1;
                    m_nCurrentLineNumEnd += 1;

                    ui->tEd_CodeText->clear();

                    for (int i = m_nCurrentLineNumStart; i < m_nCurrentLineNumEnd; i++)
                    {
                        ui->tEd_CodeText->append(m_listCurentFile[i]);
                    }
                }
            }
            if(event_Key->key()==Qt::Key_Up)
            {
                qDebug() << "触发向上";
                QTextCursor cursor = ui->tEd_CodeText->textCursor();
                int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 行号从0开始，所以需要加1

                qDebug() << "m_nCurrentLineNumStart " << m_nCurrentLineNumStart;
                qDebug() << "lineNumber " << lineNumber;
                if(lineNumber > 0 && lineNumber == m_nCurrentLineNumStart)
                {
                    qDebug() << "向上添加";
                    m_nCurrentLineNumStart -= 1;
                    m_nCurrentLineNumEnd -= 1;

                    ui->tEd_CodeText->clear();

                    for (int i = m_nCurrentLineNumStart; i < m_nCurrentLineNumEnd; i++)
                    {
                        ui->tEd_CodeText->append(m_listCurentFile[i]);
                    }
                    ui->tEd_CodeText->moveCursor(QTextCursor::Start);

                }
            }
            if(event_Key->key()==Qt::Key_PageDown)
            {
                qDebug() << "触发向下翻页";
                QTextCursor cursor = ui->tEd_CodeText->textCursor();
                int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 行号从0开始，所以需要加1

                qDebug() << "m_nCurrentLineNumEnd " << m_nCurrentLineNumEnd - 1;
                qDebug() << "lineNumber " << lineNumber;
                if(lineNumber + 20 < m_listCurentFile.length() && lineNumber > m_nCurrentLineNumEnd - 21)
                {
                    qDebug() << "向下添加";
                    m_nCurrentLineNumStart += 21;
                    m_nCurrentLineNumEnd += 21;

                    ui->tEd_CodeText->clear();

                    for (int i = m_nCurrentLineNumStart; i < m_nCurrentLineNumEnd; i++)
                    {
                        ui->tEd_CodeText->append(m_listCurentFile[i]);
                    }
                }
            }
            if(event_Key->key()==Qt::Key_PageUp)
            {
                qDebug() << "触发向上";
                QTextCursor cursor = ui->tEd_CodeText->textCursor();
                int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 需要加上起始行号

                qDebug() << "m_nCurrentLineNumStart " << m_nCurrentLineNumStart;
                qDebug() << "lineNumber " << lineNumber;
                if(lineNumber > 20 && lineNumber < m_nCurrentLineNumStart + 20)
                {
                    qDebug() << "向上添加";
                    m_nCurrentLineNumStart -= 21;
                    m_nCurrentLineNumEnd -= 21;

                    ui->tEd_CodeText->clear();

                    for (int i = m_nCurrentLineNumStart; i < m_nCurrentLineNumEnd; i++)
                    {
                        ui->tEd_CodeText->append(m_listCurentFile[i]);
                    }
                    ui->tEd_CodeText->moveCursor(QTextCursor::Start);

                }
            }
            if(event_Key->key()==Qt::Key_Backspace)
            {
                QTextCursor cursor = ui->tEd_CodeText->textCursor();
                int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 需要加上起始行号
                qDebug() << "删除 lineNumber " << lineNumber;

                int column = cursor.columnNumber();
                qDebug() << "删除 column " << column;

                ReplicaDeletionTriggered(lineNumber,column);
            }
            if(event_Key->key()==Qt::Key_Delete)
            {
//                QTextCursor cursor = ui->tEd_CodeText->textCursor();
//                int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 需要加上起始行号
//                qDebug() << "删除 lineNumber " << lineNumber;

//                int column = cursor.columnNumber();
//                qDebug() << "删除 column " << column;

//                ReplicaDeletionTriggered(lineNumber,column);
            }
            if(event_Key->key()==Qt::Key_Return)
            {
                QTextCursor cursor = ui->tEd_CodeText->textCursor();
                int lineNumber = cursor.blockNumber() + m_nCurrentLineNumStart; // 需要加上起始行号
                qDebug() << "回车 lineNumber " << lineNumber;

                int column = cursor.columnNumber();
                qDebug() << "回车 column " << column;

                QTextDocument* textDocument = ui->tEd_CodeText->document();

                QTextBlock textBlock = textDocument->findBlockByLineNumber(lineNumber); // nlineNum就是指定的第几行

                QString readString = textBlock.text(); //这里的readString就是指定行文本

                if(readString.indexOf("\n") > -1)
                {
                    readString = readString.replace(QString("\n"), QString(""));
                }
                if(readString.indexOf("\r") > -1)
                {
                    readString = readString.replace(QString("\r"), QString(""));
                }

                if(lineNumber < m_listCurentFile.length())
                {
                    if(readString.left(column) != m_listCurentFile[lineNumber])
                    {
                        qDebug()<< "readString = " << readString;
                        qDebug()<< "m_listCurentFile = " << m_listCurentFile[lineNumber];
                        SaveChangeToReplica(lineNumber,readString.left(column));
                    }
                }
                EnterTriggerReplicaAdd(lineNumber);
            }
        }
    }
    return QWidget::eventFilter(watched,event);
}

void Frm_Program_Edit::RecvFilePath(QString path) // 接收文件名
{
    m_strFileName = path;
    qDebug()<<"m_strFileName" << m_strFileName;
}
void Frm_Program_Edit::parseTextFileLinesMap(QString path)//读取文件
{
    QFile file;
    file.setFileName(path);

    if(file.open(QIODevice::ReadOnly))
    {
        m_listCurentFile.clear();
        QTextStream ioStream(&file);

        ioStream.setCodec(QTextCodec::codecForName("utf-8"));
        ui->tEd_CodeText->setText("");
        QString temp;
        QStringList ListTemp;
        while(!ioStream.atEnd())
        {
            temp = ioStream.readLine();
            if(temp.indexOf("\n") > -1)
            {
                temp = temp.replace(QString("\n"), QString(""));
            }
            if(temp.indexOf("\r") > -1)
            {
                temp = temp.replace(QString("\r"), QString(""));
            }
            m_listCurentFile.append(temp);
        }
        if(m_listCurentFile.length() == 0)
        {
            m_listCurentFile.append(" ");
        }
        file.close();
    }
    MergeCopiesFiles(m_strFileName,&m_listCurentFile);

    if(m_listCurentFile.length() > 0)
    {
        m_nCurrentLineNumStart = 0;
        m_nCurrentLineNumEnd = m_listCurentFile.length() > 1000 ?  1000 : m_listCurentFile.length();

        for (int i = 0; i < m_nCurrentLineNumEnd; i++)
        {
            ui->tEd_CodeText->append(m_listCurentFile[i]);
        }
    }

    ui->tEd_CodeText->setFocus();
    ui->tEd_CodeText->moveCursor(QTextCursor::Start);

    QStringList strDisPlay = path.split("/");
    ui->lab_FilePath->setText("文件名称: " + strDisPlay.last());
    m_bFileOpen = true;
}

void Frm_Program_Edit::MergeCopiesFiles(QString filePath,QStringList* listCopiesFiles)   // 合并副本文件
{
    QFile file;
    QStringList listSavePath = filePath.split(".");
    file.setFileName(listSavePath[0] + ".HMF");

    m_listLineNum.clear();
    m_listMode.clear();
    m_listText.clear();

    QFileInfo fileinfo(listSavePath[0] + ".HMF");
    if(fileinfo.isFile())
    {
        if(file.open(QIODevice::ReadOnly))
        {
            QTextStream ioStream(&file);
            ioStream.setCodec(QTextCodec::codecForName("utf-8"));
            QString temp;
            QStringList ListTemp;
            while(!ioStream.atEnd())
            {
                temp = ioStream.readLine();
                if(temp.indexOf("\n") > -1)
                {
                    temp = temp.replace(QString("\n"), QString(""));
                }
                if(temp.indexOf("\r") > -1)
                {
                    temp = temp.replace(QString("\r"), QString(""));
                }
                if(temp.indexOf("./_") > -1)
                {
                    ListTemp.append(temp);
                }
            }
            file.close();


            for (int i = 0; i < ListTemp.length(); i++)
            {
                if(ListTemp[i].indexOf("./_") > -1)
                {
                    QStringList ListTemp_1 =  ListTemp[i].split("./_");

                    if(ListTemp_1.length() == 3)
                    {
                        m_listLineNum.append(ListTemp_1[0]);
                        m_listMode.append(ListTemp_1[1]);
                        m_listText.append(ListTemp_1[2]);
                    }
                    else
                    {
                        qDebug()<<"文件副本异常edit ListTemp_1 " << ListTemp_1;
                        emit SendPromptInfo("文件副本异常");
                    }
                }
            }
        }
        if(m_listLineNum.length() > 0)
        {
            for (int i = 0; i < m_listLineNum.length(); i++)
            {
                if(m_listText[i].indexOf("\n") > -1)
                {
                    m_listText[i] = m_listText[i].replace(QString("\n"), QString(""));
                }
                if(m_listText[i].indexOf("\r") > -1)
                {
                    m_listText[i] = m_listText[i].replace(QString("\r"), QString(""));
                }
                if(m_listMode[i] == "1")
                {
                    qDebug()<<"m_listLineNum[i].toInt() = " <<m_listLineNum[i].toInt();
                    listCopiesFiles->removeAt(m_listLineNum[i].toInt());
                }
                else if(m_listMode[i] == "2")
                {
                    listCopiesFiles->replace(m_listLineNum[i].toInt(),m_listText[i]);
                }
                else if(m_listMode[i] == "3")
                {
                    listCopiesFiles->insert(m_listLineNum[i].toInt(),m_listText[i]);
                }
            }
        }
    }
}

void Frm_Program_Edit::LoadFile()
{
    if(MainWindow::PMAC_IsConnect && MainWindow::m_nPLC_State != 0)
    {
        emit SendPromptInfo("请复位后再加载G代码");
        return ;
    }

    QStringList temp = m_strFileName.split("/");
    if(MainWindow::m_bEnterMDI_Mode && temp.last() != "MDI.NC")
    {
        emit SendPromptInfo("MDI模式不能加载非MDI程序,请切换自动模式再加载当前程序");
        return ;
    }
    MainWindow::m_strLoadFileName = m_strFileName;
    if(temp.last() != "MDI.NC")
    {
        m_sysParameter->beginGroup("frm_main");
        m_sysParameter->setValue("loadFileName",MainWindow::m_strLoadFileName);
        m_sysParameter->endGroup();
    }
    SaveFile();
    emit SendGcodePreprocesSignal();
    return ;

}

void Frm_Program_Edit::JumpSegments() //跳段
{
//    if(MainWindow::PMAC_IsConnect && MainWindow::m_nPLC_State != 0)
//    {
//        emit SendPromptInfo("请复位后再跳段G代码");
//        return ;
//    }

//    MainWindow::m_strLoadFileName = m_strFileName;
//    QStringList temp = m_strFileName.split("/");
//    if(temp.last() != "MDI.NC")
//    {
//        m_sysParameter->beginGroup("frm_main");
//        m_sysParameter->setValue("loadFileName",MainWindow::m_strLoadFileName);
//        m_sysParameter->endGroup();
//    }
//    QTextCursor tc = ui->tEd_CodeText->textCursor(); //当前光标
//    int rowNum = tc.blockNumber() + 1;//获取光标所在行的行号
//    MainWindow::m_CurTDRow = rowNum;
//    emit SendGcodeJumpSegmentsSignal(rowNum);
//    MainWindow::m_bJumpSegmentsOpen = true;
//    return ;
}

void Frm_Program_Edit::TextSearch()  //程序查找
{
    QTextDocument *doc = ui->tEd_CodeText->document();//获取文档

    bool bRet = false;
    QString strFindCode_N = QInputDialog::getText(this, "程序查找", "查找内容", QLineEdit::Normal, "", &bRet);
    if(strFindCode_N != nullptr)
    {
        QTextCursor insertcursor(doc) ;//
        insertcursor = doc->find(strFindCode_N,insertcursor);
        if(!insertcursor.isNull())
        {
            //!在查找到文件前插入数据
            qDebug()<<"insertcursor " ;
            insertcursor.movePosition(QTextCursor::StartOfLine,QTextCursor::KeepAnchor,0);//移动到找到文本的行开始
            ui->tEd_CodeText->setTextCursor(insertcursor);
        }
        insertcursor = doc->find(strFindCode_N,insertcursor);
    }
}

void Frm_Program_Edit::SaveFile() //保存文件
{
//    QFile file;
//    file.setFileName(m_strFileName);
//    QString temp = ui->tEd_CodeText->toPlainText();

//    if(file.open(QIODevice::WriteOnly))
//    {
//        QTextStream outStream(&file);
//        outStream.setCodec(QTextCodec::codecForName("utf-8"));
//        for (int i = 0; i < m_listCurentFile.length(); i++)
//        {
//            outStream << m_listCurentFile[i];
//        }
//        file.close();
//    }
}

void Frm_Program_Edit::TextReplace() //文本取代
{

}

void Frm_Program_Edit::ReplicaDeletionTriggered(int nlineNum, int nColumn)  //副本删除触发
{
    m_bFileLock = false;
    QTextDocument* textDocument = ui->tEd_CodeText->document();

    QTextBlock textBlock = textDocument->findBlockByLineNumber(nlineNum); // nlineNum就是指定的第几行

    QString readString = textBlock.text(); //这里的readString就是指定行文本

    qDebug()<<"readString = " << readString;

    QString strTemp;

    if(nColumn != 0)
    {
//        SaveChangeToReplica(nlineNum, strTemp.left(strTemp.size()-1));
        qDebug() << "不触发删除整行";
    }
    else if(nlineNum != 0)
    {
        m_listCurentFile.removeAt(nlineNum);
        m_nCurrentLineNumEnd -= 1;

        bool bHave = false;
        int nSameNum = -1;
        int nLastSameNum = -1;

        for (int i = 0; i < m_listLineNum.length(); i++)
        {
            if(m_listLineNum[i].toInt() == nlineNum)
            {
                if(!bHave)
                {
                    nSameNum = i;
                }
                bHave = true;
                nLastSameNum = i;
            }
        }

        if(bHave)
        {
            if(m_listMode[nSameNum] == "3")
            {
                if(nLastSameNum < m_listLineNum.length())
                {
                    //将第一个相同的当前删除行号之后的行号减一
                    for (int i = nLastSameNum; i < m_listLineNum.length(); i++)
                    {
                        m_listLineNum[i] = QString("%1").arg(m_listLineNum[i].toInt()-1);
                    }
                    m_listLineNum.removeAt(nSameNum);
                    m_listMode.removeAt(nSameNum);
                    m_listText.removeAt(nSameNum);
                }
                else
                {
                    m_listLineNum.removeAt(nSameNum);
                    m_listMode.removeAt(nSameNum);
                    m_listText.removeAt(nSameNum);
                }
            }
            else if(m_listMode[nSameNum] == "2")
            {
                m_listMode.replace(nSameNum,"1");
                m_listText.replace(nSameNum," ");

                for (int i = nSameNum; i < m_listLineNum.length(); i++)
                {
                    m_listLineNum[i] = QString("%1").arg(m_listLineNum[i].toInt()-1);
                }
            }
            else
            {
                if(nLastSameNum < m_listLineNum.length())
                {
                    //将最后一个相同的当前删除行号之后的行号减一
                    for (int i = nLastSameNum + 1; i < m_listLineNum.length(); i++)
                    {
                        m_listLineNum[i] = QString("%1").arg(m_listLineNum[i].toInt()-1);
                    }
                    m_listLineNum.insert(nSameNum,QString("%1").arg(nlineNum));
                    m_listMode.insert(nSameNum,"1");
                    m_listText.insert(nSameNum," ");
                }
                else
                {
                    m_listLineNum.insert(nSameNum,QString("%1").arg(nlineNum));
                    m_listMode.insert(nSameNum,"1");
                    m_listText.insert(nSameNum,"");
//                    m_listLineNum.append(QString("%1").arg(nlineNum));
//                    m_listMode.append("1");
//                    m_listText.append("");
                }
            }
        }
        else
        {
            int nInsert = 0;
            if(m_listLineNum.length() < 2)
            {
                if(m_listLineNum.length() < 1)
                {
                    m_listLineNum.append(QString("%1").arg(nlineNum));
                    m_listMode.append("1");
                    m_listText.append("");
                }
                else
                {
                    if(nlineNum < m_listLineNum.last().toInt() || nlineNum == m_listLineNum.last().toInt())
                    {
                        m_listLineNum.insert(nInsert,QString("%1").arg(nlineNum));
                        m_listMode.insert(nInsert,"1");
                        m_listText.insert(nInsert,"");
                    }
                    else
                    {
                        m_listLineNum.append(QString("%1").arg(nlineNum));
                        m_listMode.append("1");
                        m_listText.append("");
                    }
                }
            }
            else
            {
                if(nlineNum < m_listLineNum.last().toInt() && nlineNum > m_listLineNum.first().toInt())
                {
                    for (int i = 0; i < m_listLineNum.length()-1; i++)
                    {
                        if(nlineNum > m_listLineNum[i].toInt() && nlineNum < m_listLineNum[i+1].toInt())
                        {
                            nInsert = i + 1;
                            qDebug()<<"nInsert = " << nInsert;
                            break;
                        }
                    }
                    if(nInsert != 0)
                    {
                        //将插入行号之后的行号减一
                        for (int i = nInsert; i < m_listLineNum.length(); i++)
                        {
                            m_listLineNum[i] = QString("%1").arg(m_listLineNum[i].toInt()-1);
                        }
                        m_listLineNum.insert(nInsert,QString("%1").arg(nlineNum));
                        m_listMode.insert(nInsert,"1");
                        m_listText.insert(nInsert," ");
                    }
                }
                else if(nlineNum > m_listLineNum.last().toInt())
                {
                    m_listLineNum.append(QString("%1").arg(nlineNum));
                    m_listMode.append("1");
                    m_listText.append(" ");
                }
                else
                {
                    for (int i = nInsert; i < m_listLineNum.length(); i++)
                    {
                        m_listLineNum[i] = QString("%1").arg(m_listLineNum[i].toInt()-1);
                    }

                    m_listLineNum.insert(nInsert,QString("%1").arg(nlineNum));
                    m_listMode.insert(nInsert,"1");
                    m_listText.insert(nInsert," ");
                }
            }
        }

        QFile file;
        QStringList listSavePath = m_strFileName.split(".");
        file.setFileName(listSavePath[0] + ".HMF");

        if(file.open(QIODevice::WriteOnly | QIODevice::Truncate)) //清空原文本
        {
//            qDebug()<<"删除触发文本清空";
            file.close();
        }
        if(file.open(QIODevice::Text | QIODevice::Append))
        {
            QTextStream outStream(&file);
            outStream.setCodec(QTextCodec::codecForName("utf-8"));

            for (int i = 0; i < m_listLineNum.length(); i++)
            {
                if(m_listText[i].indexOf("\n") > -1)
                {
                    m_listText[i] = m_listText[i].replace(QString("\n"), QString(""));
                }
                if(m_listText[i].indexOf("\r") > -1)
                {
                    m_listText[i] = m_listText[i].replace(QString("\r"), QString(""));
                }
//                 qDebug()<<"m_listText = " << m_listText[i];
                QString temp = m_listLineNum[i] + "./_" + m_listMode[i] + "./_" + m_listText[i];
                outStream << temp << endl;
            }
            file.close();
        }
    }
    m_bFileLock = true;
}


void Frm_Program_Edit::SaveChangeToReplica(int nlineNum, QString strText)//保存修改至副本
{
    m_bFileLock = false;
    m_listCurentFile.replace(nlineNum,strText);

    bool bHave = false;
    int nSameNum = -1;

    for (int i = 0; i < m_listLineNum.length(); i++)
    {
        if(m_listLineNum[i].toInt() == nlineNum)
        {
            bHave = true;
            nSameNum = i;
//            break;
        }
    }

    if(bHave)
    {
        if(m_listMode[nSameNum] == "1")
        {
            m_listLineNum.insert(nSameNum + 1,QString("%1").arg(nlineNum));
            m_listMode.insert(nSameNum + 1,"2");
            m_listText.insert(nSameNum + 1,strText);
        }
        else
        {
            m_listText.replace(nSameNum,strText);
        }
    }
    else
    {
        int nChange = 0;
        if(m_listLineNum.length() < 2)
        {
            if(m_listLineNum.length() < 1)
            {
                m_listLineNum.append(QString("%1").arg(nlineNum));
                m_listMode.append("2");
                m_listText.append(strText);
            }
            else
            {
                if(nlineNum < m_listLineNum.last().toInt())
                {
                    m_listLineNum.insert(nChange,QString("%1").arg(nlineNum));
                    m_listMode.insert(nChange,"2");
                    m_listText.insert(nChange,strText);
                }
                else
                {
                    m_listLineNum.append(QString("%1").arg(nlineNum));
                    m_listMode.append("2");
                    m_listText.append(strText);
                }
            }
        }
        else
        {
            if(nlineNum > m_listLineNum.last().toInt())
            {
                m_listLineNum.append(QString("%1").arg(nlineNum));
                m_listMode.append("2");
                m_listText.append(strText);
            }
            else if(nlineNum < m_listLineNum.last().toInt() && nlineNum > m_listLineNum.first().toInt())
            {
                for (int i = 0; i < m_listLineNum.length() - 1; i++)
                {
                    if(nlineNum > m_listLineNum[i].toInt() && nlineNum < m_listLineNum[i+1].toInt())
                    {
                        nChange = i + 1;
                    }
                }
                m_listLineNum.insert(nChange,QString("%1").arg(nlineNum));
                m_listMode.insert(nChange,"2");
                m_listText.insert(nChange,strText);
            }
            else
            {
                m_listLineNum.insert(nChange,QString("%1").arg(nlineNum));
                m_listMode.insert(nChange,"2");
                m_listText.insert(nChange,strText);
            }
        }
    }

    QFile file;
    QStringList listSavePath = m_strFileName.split(".");
    file.setFileName(listSavePath[0] + ".HMF");

    if(file.open(QIODevice::WriteOnly | QIODevice::Truncate))   //清空原文本
    {
        qDebug()<<"修改触发文本清空";
        file.close();
    }
    if(file.open(QIODevice::Text | QIODevice::Append))
    {
        QTextStream outStream(&file);
        outStream.setCodec(QTextCodec::codecForName("utf-8"));

        for (int i = 0; i < m_listLineNum.length(); i++)
        {
            if(m_listText[i].indexOf("\n") > -1)
            {
                m_listText[i] = m_listText[i].replace(QString("\n"), QString(""));
            }
            if(m_listText[i].indexOf("\r") > -1)
            {
                m_listText[i] = m_listText[i].replace(QString("\r"), QString(""));
            }
//                 qDebug()<<"m_listText = " << m_listText[i];
            QString temp = m_listLineNum[i] + "./_" + m_listMode[i] + "./_" + m_listText[i];
            outStream << temp << endl;
        }
        file.close();
    }
    m_bFileLock = true;
}

void Frm_Program_Edit::EnterTriggerReplicaAdd(int nlineNum) //回车触发副本新增
{
    m_bFileLock = false;
    m_listCurentFile.insert(nlineNum + 1,"");
    m_nCurrentLineNumEnd += 1;

//    qDebug()<<"m_listCurentFile = " << m_listCurentFile;

//    ui->tEd_CodeText->clear();

//    for (int i = m_nCurrentLineNumStart; i < m_nCurrentLineNumEnd; i++)
//    {
//        ui->tEd_CodeText->append(m_listCurentFile[i]);
//    }

    bool bHave = false;
    int nSameNum = -1;

    for (int i = 0; i < m_listLineNum.length(); i++)
    {
        if(m_listLineNum[i].toInt() == nlineNum)
        {
            bHave = true;
            nSameNum = i;
        }
    }

    if(bHave)
    {
        if(nSameNum < m_listLineNum.length() -1)
        {
            m_listLineNum.insert(nSameNum + 1,QString("%1").arg(nlineNum + 1));
            m_listMode.insert(nSameNum + 1,"3");
            m_listText.insert(nSameNum + 1,"");
        }
        else
        {
            m_listLineNum.append(QString("%1").arg(nlineNum + 1));
            m_listMode.append("3");
            m_listText.append("");
        }
    }
    else
    {
         int nInsert = 0;
        if(m_listLineNum.length() < 2)
        {
            if(m_listLineNum.length() < 1)
            {
                m_listLineNum.append(QString("%1").arg(nlineNum + 1));
                m_listMode.append("3");
                m_listText.append("");
            }
            else
            {
                if(nlineNum < m_listLineNum.last().toInt())
                {
                    m_listLineNum.insert(nInsert,QString("%1").arg(nlineNum + 1));
                    m_listMode.insert(nInsert,"3");
                    m_listText.insert(nInsert,"");
                }
                else
                {
                    m_listLineNum.append(QString("%1").arg(nlineNum + 1));
                    m_listMode.append("3");
                    m_listText.append("");
                }
            }
        }
        else
        {
            if(nlineNum > m_listLineNum.last().toInt())
            {
                m_listLineNum.append(QString("%1").arg(nlineNum));
                m_listMode.append("3");
                m_listText.append("");
            }
            else if(nlineNum < m_listLineNum.last().toInt() && nlineNum > m_listLineNum.first().toInt())
            {
                for (int i = 0; i < m_listLineNum.length()-1; i++)
                {
                    if(nlineNum > m_listLineNum[i].toInt() && nlineNum < m_listLineNum[i+1].toInt())
                    {
                        nInsert = i + 1;
                        qDebug()<<"nInsert = " << nInsert;
                        break;
                    }
                }

                //将插入行号之后的行号加一
                for (int i = nInsert; i < m_listLineNum.length(); i++)
                {
                    m_listLineNum[i] = QString("%1").arg(m_listLineNum[i].toInt()+1);
                }

                m_listLineNum.insert(nInsert,QString("%1").arg(nlineNum + 1));
                m_listMode.insert(nInsert,"3");
                m_listText.insert(nInsert," ");
            }
            else
            {
                //将插入行号之后的行号加一
                for (int i = nInsert; i < m_listLineNum.length(); i++)
                {
                    m_listLineNum[i] = QString("%1").arg(m_listLineNum[i].toInt()+1);
                }

                m_listLineNum.insert(nInsert,QString("%1").arg(nlineNum + 1));
                m_listMode.insert(nInsert,"3");
                m_listText.insert(nInsert," ");
            }
        }
    }

    QFile file;
    QStringList listSavePath = m_strFileName.split(".");
    file.setFileName(listSavePath[0] + ".HMF");

    if(file.open(QIODevice::WriteOnly | QIODevice::Truncate)) //清空原文本
    {
        qDebug()<<"回车触发文本清空";
        file.close();
    }
    if(file.open(QIODevice::Text | QIODevice::Append))
    {
        QTextStream outStream(&file);
        outStream.setCodec(QTextCodec::codecForName("utf-8"));

        for (int i = 0; i < m_listLineNum.length(); i++)
        {
            if(m_listText[i].indexOf("\n") > -1)
            {
                m_listText[i] = m_listText[i].replace(QString("\n"), QString(""));
            }
            if(m_listText[i].indexOf("\r") > -1)
            {
                m_listText[i] = m_listText[i].replace(QString("\r"), QString(""));
            }
                 qDebug()<<"m_listText = " << m_listText[i];
            QString temp = m_listLineNum[i] + "./_" + m_listMode[i] + "./_" + m_listText[i];
            outStream << temp << endl;
        }
        file.close();
    }
    m_bFileLock = true;
}
