#include "myqfilesystemmodel.h"
#include "mainwindow.h"


MyQFileSystemModel::MyQFileSystemModel()
{

}

//qint64 MyQFileSystemModel::size(const QModelIndex &index)const
//{
////    Q_D(const QFileSystemModel);
////    QFileSystemModel * qqq = new QFileSystemModel;
////     qDebug()<< "size_1";

////    if (!index.isValid())
////        return 0;
////    return qqq->size(index);

//    if (!index.isValid())
//        return 0;

//    qint64 size = 0;
//     qDebug()<< "size_1";

//    QFileInfo info = MyQFileSystemModel::fileInfo(index);
//    if(info.isFile())
//    {
//        if(info.fileName().indexOf(".") > -1)
//        {
//            QStringList temp = info.fileName().split(".");

//            QFileInfo fileinfo(info.path() + "/" + temp[0] + ".HMF");

//            if(fileinfo.isFile())
//            {
//                size = info.size() + fileinfo.size();
//                return size;
//            }
//        }
//        qDebug()<< "size_2";
//        size = info.size();
//    }
//    return size;
//}

Qt::ItemFlags MyQFileSystemModel::flags(const QModelIndex &index) const
{
    if (index.column()==0)   //如果是第一列的结点，则使其有显示checkbox的能力
    {
        return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable;
    }

    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}


QVariant MyQFileSystemModel::headerData(int section, Qt::Orientation orientation, int role) const
{
//     qDebug()<<"kjojh";
    switch (role) {
    case Qt::DecorationRole:
        if (section == 0) {
            // ### TODO oh man this is ugly and doesn't even work all the way!
            // it is still 2 pixels off
            QImage pixmap(16, 1, QImage::Format_Mono);
            pixmap.fill(0);
            pixmap.setAlphaChannel(pixmap.createAlphaMask());
            return pixmap;
        }
        break;
    case Qt::TextAlignmentRole:
        return Qt::AlignLeft;
    }

    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return QAbstractItemModel::headerData(section, orientation, role);

    QString returnValue;
    switch (section) {
    case 0: returnValue = tr("名称");
            break;
    case 1: returnValue = tr("文件大小");
            break;
    case 2: returnValue =
#ifdef Q_OS_MAC
                   tr("Kind", "Match OS X Finder");
#else
                   tr("文件类型", "All other platforms");
#endif
           break;
    // Windows   - Type
    // OS X      - Kind
    // Konqueror - File Type
    // Nautilus  - Type
    case 3: returnValue = tr("修改时间");
            break;
    default: return QVariant();
    }
    return returnValue;
}

void MyQFileSystemModel::FlushData()
{

}


QVariant MyQFileSystemModel::data(const QModelIndex &index, int role) const
{
    if (index.isValid())
    {
        if( role == Qt::DecorationRole )//DecorationRole
        {
            QFileInfo info = MyQFileSystemModel::fileInfo(index);
            QStringList ListTemp = MainWindow::m_strLoadFileName.split("/");
            QString temp;
            for(int i = 0; i < ListTemp.length() - 1; i++)
            {
                if(i > 0)
                {
                    #ifdef Q_OS_LINUX
                       temp += "/" + ListTemp[i];
                    #endif
                       if(i == 1)
                       {
                           temp = "D:/" + ListTemp[i];
                       }
                       else
                       {
                           temp += "/" + ListTemp[i];
                       }

                }

            }
            if(info.isFile())
            {

                if(info.path() + "/" + info.fileName() == MainWindow::m_strLoadFileName)
                {
//                     qDebug()<<"MainWindow::m_strLoadFileName = " << MainWindow::m_strLoadFileName;
//                    m_bFileLoading = true;
//                        qDebug()<<"info.fileName() = " << info.fileName();
                    if(index.column() == 0)
                    {       //测试Name部分加载自定义icon
                        return QPixmap(":/images/1920/File_MainProgram.jpg");
                    }
                    else //Size、Type、Date部分不加载自定义icon
                    {
                    }
                }
                else
                {

                    if(index.column() == 0)
                    {       //测试Name部分加载自定义icon
                        return QPixmap(":/images/1920/File.jpg");
                    }
                    else  //Size、Type、Date部分不加载自定义icon
                    {
                        ;
                    }
                }


//                if(info.suffix() == "txt")
//                {
//                    // qDebug()<<"info.row()"              <<index.row();
//                    // qDebug()<<"info.column()"           <<index.column();
//                    // qDebug()<<"info.internalId()"       <<index.internalId();
//                    // qDebug()<<"info.fileName()"         <<info.fileName();
//                    // qDebug()<<"fileName"                <<MyQFileSystemModel::fileName(index);
//                    // qDebug()<<"size"                    <<MyQFileSystemModel::size(index);
//                    // qDebug()<<"type"                    <<MyQFileSystemModel::type(index);
//                    // qDebug()<<"lastModified"            <<MyQFileSystemModel::lastModified(index);
//                    // qDebug()<<"index"                   <<index;
//                    if(index.column() == 0) {       //测试Name部分加载自定义icon
//                        return QPixmap(":/23.png");
//                    }
//                    else if(index.column() == 1){
//                        return QPixmap(":/23.png");//测试Size部分加载自定义icon
//                    }
//                    else{                          //Type、Date部分不加载自定义icon
//                    }
//                }
            }
            if(info.isDir())
            {

//                qDebug()<<"info.fileName() = " << info.fileName();
//                qDebug()<<"m_bFileLoading = " << m_bFileLoading;
//                                                     qDebug()<<"temp = " << temp;
                if(info.path() + "/" + info.fileName() == temp)
                {
//                   qDebug()<<"info.fileName() = " << temp[temp.length() - 2];
                    if(index.column() == 0)
                    {       //测试Name部分加载自定义icon

                        return QPixmap(":/images/1920/Folder_MainProgram.jpg");
                    }
                    else //Size、Type、Date部分不加载自定义icon
                    {
                    }
                }
                else
                {
                    if(index.column() == 0)
                    {       //测试Name部分加载自定义icon
                        return QPixmap(":/images/1920/Folder.jpg");
                    }
                    else  //Size、Type、Date部分不加载自定义icon
                    {
                        ;
                    }
                }
            }
        }

        if(role == Qt::CheckStateRole)
        {
            if(index.column() == 0)
            {
                return checkedIndexes.contains(index) ? Qt::Checked : Qt::Unchecked;
            }
            else
            {
                ;
            }

        }

        if(role == Qt::SizeHintRole)
        {
            qint64 size = 0;

            QString  sizeString = "";

            QFileInfo info = MyQFileSystemModel::fileInfo(index);

            if(info.isFile())
            {

                if(info.fileName().indexOf(".") > -1)
                {
                    QStringList temp = info.fileName().split(".");

                    QFileInfo fileinfo(info.path() + "/" + temp[0] + ".HMF");
//                    qDebug()<< "info.path() " << info.path() + "/" + temp[0] + ".HMF";

                    if(fileinfo.isFile())
                    {
                        size = info.size() + fileinfo.size();


                        if(index.column() == 1)//测试Size部分修改编写
                        {
                            sizeString = QString("%1 B").arg(size);
                           return sizeString;
                        }
                        else //Name、Type、Date部分不修改编写
                        {
                        }

                    }
                }

                size = info.size();
                sizeString = QString("%1 B").arg(size);

                if(index.column() == 1)//测试Size部分修改编写
                {
//                    qDebug()<< "sizeString = " << sizeString;
                   return size;
                }
                else //Name、Type、Date部分不修改编写
                {
                }
            }
        }
    }
    return QFileSystemModel::data(index, role);
}


bool MyQFileSystemModel::setData( const QModelIndex &index, const QVariant &value, int role /*= Qt::EditRole*/ )
{
    qDebug()<< "index.column() = " << index.column();
    qDebug()<< "index.column() = " << index.row();
    if (role == Qt::CheckStateRole && index.column() == 0)
    {
        if (value == Qt::Unchecked)
        {
            checkedIndexes.remove(index);
            emit dataChanged(index, index);
        }
        else if (value == Qt::Checked)
        {
            checkedIndexes.insert(index);

            emit dataChanged(index, index);
        }
    }

    return QFileSystemModel::setData(index, value, role);
}

//qint64 MyQFileSystemModel::size(const QModelIndex &index) const
//{
//    if (!index.isValid())
//        return 0;

//    qint64 size = 0;
//     qDebug()<< "size_1";

//    QFileInfo info = MyQFileSystemModel::fileInfo(index);
//    if(info.isFile())
//    {
//        if(info.fileName().indexOf(".") > -1)
//        {
//            QStringList temp = info.fileName().split(".");

//            QFileInfo fileinfo(info.path() + "/" + temp[0] + ".HMF");

//            if(fileinfo.isFile())
//            {
//                size = info.size() + fileinfo.size();
//                return size;
//            }
//        }
//        qDebug()<< "size_2";
//        size = info.size();
//    }
//    return size;
//}

