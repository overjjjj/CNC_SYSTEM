#include "myoperationlog.h"

MyOperationLog::MyOperationLog(QObject *parent) : QObject(parent)
{

    QDateTime time1 = QDateTime::fromString("2025-07-26 16:40:02", "yyyy-MM-dd hh:mm:ss");

    m_strCurrentLogDate = QDateTime::currentDateTime().toString("yyyy-MM-dd");

    qDebug()<< "m_strCurrentLogDate " << m_strCurrentLogDate;
}



void MyOperationLog::WriteButtonActionLog(QString strButtonAction, int m_nMode) //  编写按钮操作日志
{
    QFile file(m_strCurrentLogDate);
    if (!file.exists())
    {
        file.open(QIODevice::ReadWrite | QIODevice::Text);
        file.close();
    }

    if(file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
    {
        QTextStream out(&file);

        QString time = QDateTime::currentDateTime().toString("hh:mm:ss");

        QString strWrite;
        if(m_nMode == 0)
        {
            strWrite = QString("[%1] %2 按钮松开").arg(time).arg(strButtonAction);
        }
        else if(m_nMode == 1)
        {
            strWrite = QString("[%1] %2 按钮按下").arg(time).arg(strButtonAction);
        }

        out << strWrite <<"\n";

        file.close();
    }


}
void MyOperationLog::WriteParameterModificationLog(QString strParameterName,QString strLastParameter,QString strCurrentParameter) //  编写参数修改日志
{
    QFile file(m_strCurrentLogDate);
    if (!file.exists())
    {
        file.open(QIODevice::ReadWrite | QIODevice::Text);
        file.close();
    }

    if(file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
    {
        QTextStream out(&file);

        QString time = QDateTime::currentDateTime().toString("hh:mm:ss");

        QString strWrite;

        strWrite = QString("[%1] 参数 %2 由 %3 改为 %4 ").arg(time).arg(strParameterName).arg(strLastParameter).arg(strCurrentParameter);


        out << strWrite <<"\n";

        file.close();
    }
}
