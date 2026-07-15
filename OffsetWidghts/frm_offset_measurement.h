#ifndef FRM_OFFSET_MEASUREMENT_H
#define FRM_OFFSET_MEASUREMENT_H

#include <QWidget>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QPainter>
#include <QPalette>
#include <QFont>
#include <QKeyEvent>
#include <QJsonObject>
#include <QLineEdit>
#include <QLabel>
#include "mainwindow.h"

namespace Ui {
class Frm_Offset_Measurement;
}

class Frm_Offset_Measurement : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Offset_Measurement(QWidget *parent = nullptr);
    ~Frm_Offset_Measurement();

    QTimer* timer;
    QSettings* m_sysParameter;   //系统配置文件
    void SetPageBackground();  //设置页面背景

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
    bool ReadMeasurementToJson(QJsonObject *measurement,
                               QString *processName = nullptr,
                               QString *error = nullptr) const;
    void SaveCurrentProcessAs();
    void LoadProcessFromFile();
    void RestoreDefaultProcess();
    void UpdateMeasurementDeviation();
    void ConfirmMeasurementCompensation();
    QString CurrentMeasurementMode() const;
    void ApplyMeasurementMode(const QString &mode);
    void SetLineEditText(QLineEdit *lineEdit, const QJsonObject &object, const QString &key);
    bool PutLineEditDouble(QJsonObject *object,
                           const QString &key,
                           QLineEdit *lineEdit,
                           bool requireNonNegative,
                           QString *error);
    bool PutLineEditInt(QJsonObject *object,
                        const QString &key,
                        QLineEdit *lineEdit,
                        int defaultValue,
                        int minValue,
                        QString *error);
    bool ShowDownloadPreview();
    bool BuildDownloadPreview(const QJsonObject &measurement,
                              const QString &processName,
                              QString *preview,
                              QString *error) const;
    bool SaveDownloadPreview(const QString &preview,
                             QString *filePath,
                             QString *historyFilePath,
                             QString *error) const;

private:
    Ui::Frm_Offset_Measurement *ui;
    QLabel *m_processInfoLabel = nullptr;
    QString m_processSourceText;
};

#endif // FRM_OFFSET_MEASUREMENT_H
