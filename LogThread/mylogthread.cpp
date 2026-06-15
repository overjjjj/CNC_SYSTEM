#include "mylogthread.h"

MyLogThread::MyLogThread(QObject *parent) : QThread(parent)
{

}

void MyLogThread::startThread()
{
    threadStart = true;

    m_queLogInfo.clear();

    this->start();
}

void MyLogThread::stopThread()
{
    threadStart = false;
}

void MyLogThread::writeLogInfo(Info_Level infoLevel, QString str_Info,QString strPerson)
{
    m_WritMutex.lock();

    PL_Log_Info m_LogBuf;

    m_LogBuf.dateTime = QDateTime::currentDateTime();

    m_LogBuf.infoType = infoLevel;

    m_LogBuf.str_info = str_Info;

    m_LogBuf.strPerson = strPerson;

    m_queLogInfo.enqueue(m_LogBuf);

    m_WritMutex.unlock();

}

void MyLogThread::run()
{

    while (threadStart)
    {

        QDateTime dateTime = QDateTime::currentDateTime();

//       QString dateBuf =  dateTime.toString("yyyy-MM");

//        //qDebug() << "this is dateTime = " << dateBuf;

        QString strpath_Month = QCoreApplication::applicationDirPath() + "/Log";

//        //qDebug() << "strpath_Month = " << strpath_Month;

//        QDir dir(strpath_Month);

//        if(dir.exists())
//        {
//            //qDebug() << "Folder is exit ";
//        }
//        else
//        {
//            //qDebug() << "Folder isnot exit ";

//            dir.mkpath(strpath_Month);
//        }

        QString strpath_Day = strpath_Month + "/" + dateTime.toString("yyyy-MM-dd") + ".txt";

        QFile file(strpath_Day);

        if(!m_queLogInfo.isEmpty())
        {
            m_WritMutex.lock();

            //qDebug() << "this is write log";

            if(file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
            {
                QTextStream out(&file);

                QString str_out;

                while(!m_queLogInfo.isEmpty())
                {
                    PL_Log_Info m_logInfoBuf = m_queLogInfo.dequeue();

                    switch (m_logInfoBuf.infoType)
                    {

                    case Operate_Level:

                        str_out = m_logInfoBuf.dateTime.toString("yyyy-MM-dd hh:mm:ss ") + QString("--操作人员:") + m_logInfoBuf.strPerson + QString("--操作: ") + m_logInfoBuf.str_info;

                        break;

                    case Warn_Level:

                        str_out = m_logInfoBuf.dateTime.toString("yyyy-MM-dd hh:mm:ss ") + QString("--操作人员:") + m_logInfoBuf.strPerson + QString("--报警: ") + m_logInfoBuf.str_info;

                        break;
                    }

                    out << str_out <<"\n";
                }

                file.close();
            }

            m_WritMutex.unlock();
        }


        /******************************删除30天之前的文件***********************/

        QDate m_CurDate = QDate::currentDate();

        QDate m_OldDate;

        QDir dirBuf(strpath_Month);

        dirBuf.setSorting(QDir::Name);

        QString stroldBuf;

        QStringList allfiles = dirBuf.entryList(QDir::Dirs|QDir::Files|QDir::NoDotAndDotDot);

        for (QString strDateold : allfiles)
        {
            stroldBuf = strDateold;

            m_OldDate = QDate::fromString(stroldBuf.remove(".txt"),"yyyy-MM-dd");

            if(m_CurDate > m_OldDate)
            {
                if(m_OldDate.daysTo(m_CurDate) > DateRemoveMax)
                {
                    QFile::remove(strpath_Month+QString("/")+strDateold);
                }
            }

        }

        msleep(500);
    }

}
