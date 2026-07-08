#ifndef FRM_OFFSET_GRIND_AND_POLISH_H
#define FRM_OFFSET_GRIND_AND_POLISH_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QKeyEvent>
#include <QJsonObject>
#include <QLabel>
#include "mainwindow.h"

namespace Ui {
class Frm_Offset_Grind_And_Polish;
}

class Frm_Offset_Grind_And_Polish : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Offset_Grind_And_Polish(QWidget *parent = nullptr);
    ~Frm_Offset_Grind_And_Polish();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景
    void AddControlList();    //添加控件列表

    QList<QLabel*> lab_AutoGrindAndPolish; //自动修磨lab列表
    QList<QLabel*> lab_ManualGrindAndPolish; //手动修lab磨列表
    QList<QLineEdit*> lineEdit_AutoGrindAndPolish; //自动修磨lineEdit列表
    QList<QLineEdit*> lineEdit_ManualGrindAndPolish; //手动修磨lineEdit列表

    int m_nModelGrindAndPolish = -1; //修磨模式 默认 -1 自动 0 手动 1

signals:
    void SendData(QByteArray strSendData,QString strComWidght,int type = 0,int id = 0);
    void SendPromptInfo(QString strInfo); //发送提示信息


public slots:
   void SelectButtonSlot(QString btnName);
   void StateRefresh();
   void TimeStart();
   void TimeStop();

private:
    void LoadCurrentProcessToUi();
    void UpdateProcessInfo(const QString &processName, const QString &sourceText);
    bool SaveUiToCurrentProcess(QString *error = nullptr);
    void SaveCurrentProcessAs();
    void LoadProcessFromFile();
    void RestoreDefaultProcess();
    void OpenParameterConfigDirectory();
    bool ShowDownloadPreview(const QList<QLineEdit*> &lineEdits,
                             const QStringList &pVariables,
                             const QStringList &parameterNames,
                             const QStringList &units,
                             const QStringList &ranges,
                             const QStringList &confirmationNotes,
                             const QSet<int> &enumIndexes,
                             const QSet<int> &nonNegativeIndexes,
                             const QString &modeName);
    bool BuildDownloadPreview(const QList<QLineEdit*> &lineEdits,
                              const QStringList &pVariables,
                              const QStringList &parameterNames,
                              const QStringList &units,
                              const QStringList &ranges,
                              const QStringList &confirmationNotes,
                              const QSet<int> &enumIndexes,
                              const QSet<int> &nonNegativeIndexes,
                              const QString &modeName,
                              QString *preview,
                              QString *error) const;
    bool SaveDownloadPreview(const QString &preview, QString *filePath, QString *historyFilePath, QString *error) const;
    void SetLineEditText(QLineEdit *lineEdit, const QJsonObject &object, const QString &key);
    bool PutLineEditDouble(QJsonObject *object, const QString &key, QLineEdit *lineEdit, QString *error);

    Ui::Frm_Offset_Grind_And_Polish *ui;
    QLabel *m_processInfoLabel = nullptr;
    QString m_processSourceText;
};

#endif // FRM_OFFSET_GRIND_AND_POLISH_H


