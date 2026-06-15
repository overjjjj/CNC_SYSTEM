#ifndef MYOPERATIONLOG_H
#define MYOPERATIONLOG_H

#include <QMainWindow>
#include <QFile>
#include <QMessageBox>
#include <QtDebug>
#include <QDateTime>


class MyOperationLog : public QObject
{
    Q_OBJECT
public:
    explicit MyOperationLog(QObject *parent = nullptr);

    QString m_strCurrentLogDate = "2025-8-6";  //当前记录日期



signals:

public slots:
    void WriteButtonActionLog(QString strButtonAction , int m_nMode); //  编写按钮操作日志
    void WriteParameterModificationLog(QString strParameterName,QString strLastParameter,QString strCurrentParameter); //  编写参数修改日志
};

#endif // MYOPERATIONLOG_H
