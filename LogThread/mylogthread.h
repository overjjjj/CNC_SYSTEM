#ifndef MYLOGTHREAD_H
#define MYLOGTHREAD_H

#include <QObject>
#include <QThread>
#include <QQueue>
#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QDate>
#include <QIODevice>
#include <QCoreApplication>
#include <QMutex>
#include <QMutexLocker>

#define DateRemoveMax   30

typedef struct Log_Info
{

    int             infoType;

    QDateTime       dateTime;

    QString         strPerson;

    QString         str_info;

}PL_Log_Info;

enum Info_Level
{
    Operate_Level,
    Warn_Level
};

//enum Person_Level
//{

//};

class MyLogThread : public QThread
{
    Q_OBJECT

public:

    explicit MyLogThread(QObject *parent = nullptr);


    void startThread();

    void stopThread();

    void writeLogInfo(Info_Level infoLevel, QString str_Info, QString strPerson);


protected slots:

    virtual void run();

private:




signals:


private:

    QQueue<PL_Log_Info> m_queLogInfo;

    bool threadStart = false;

    QMutex m_WritMutex;

};

#endif // MYLOGTHREAD_H
