#include "frm_offset_measurement.h"
#include "ui_frm_offset_measurement.h"
#include "grindingprocessstore.h"

#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QInputDialog>
#include <QMessageBox>
#include <QSaveFile>
#include <QTextStream>
#include <QUrl>

namespace {

QString measurementModeLabel(const QString &mode)
{
    const QString normalized = mode.trimmed().toLower();
    if(normalized == QStringLiteral("length"))
    {
        return QStringLiteral("测量工件长度");
    }
    if(normalized == QStringLiteral("position"))
    {
        return QStringLiteral("测量工件位置");
    }
    return QStringLiteral("测量工件直径");
}

QString jsonNumberText(const QJsonObject &object, const QString &key, bool integer)
{
    const QJsonValue value = object.value(key);
    if(integer)
    {
        return QString::number(value.toInt());
    }

    if(value.isDouble())
    {
        return QString::number(value.toDouble(), 'f', MainWindow::m_nCurrentPrecision);
    }

    if(value.isString())
    {
        return value.toString();
    }

    return QStringLiteral("0");
}

}

Frm_Offset_Measurement::Frm_Offset_Measurement(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Measurement)
{
    ui->setupUi(this);
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);
    m_processInfoLabel = new QLabel(this);
    m_processInfoLabel->setWordWrap(true);
    m_processInfoLabel->setStyleSheet(QStringLiteral("color: rgb(255, 255, 0); padding-left: 6px;"));
    ui->verticalLayout_5->insertWidget(0, m_processInfoLabel);
    m_processSourceText = QStringLiteral("????");
    UpdateProcessInfo(QString(), m_processSourceText);
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    connect(ui->lineEdit_theoreticalValue, &QLineEdit::textChanged,
            this, [this](){ UpdateMeasurementDeviation(); });
    connect(ui->lineEdit_measuredValue, &QLineEdit::textChanged,
            this, [this](){ UpdateMeasurementDeviation(); });
    connect(ui->pushButton_confirmCompensation, &QPushButton::clicked,
            this, &Frm_Offset_Measurement::ConfirmMeasurementCompensation);
    SetPageBackground();
}

Frm_Offset_Measurement::~Frm_Offset_Measurement()
{
    delete ui;
}

void Frm_Offset_Measurement::UpdateProcessInfo(const QString &processName, const QString &sourceText)
{
    if(m_processInfoLabel == nullptr)
    {
        return;
    }

    const QString finalName = processName.trimmed().isEmpty()
            ? QStringLiteral("?????")
            : processName.trimmed();
    const QString finalSource = sourceText.trimmed().isEmpty()
            ? QStringLiteral("????")
            : sourceText.trimmed();
    m_processInfoLabel->setText(QStringLiteral("?????%1?%2?").arg(finalName, finalSource));
}

void Frm_Offset_Measurement::SelectButtonSlot(QString btnName)
{
    const QString normalizedBtnName = btnName.trimmed().remove(" ");
    if(normalizedBtnName == QStringLiteral("保存"))
    {
        QString error;
        if(!SaveUiToCurrentProcess(&error))
        {
            emit SendPromptInfo(QStringLiteral("测量工艺参数保存失败：%1").arg(error));
            return;
        }

        emit SendPromptInfo(QStringLiteral("测量工艺参数保存成功"));
        return;
    }
    if(normalizedBtnName == QStringLiteral("另存") || normalizedBtnName == QStringLiteral("另存为"))
    {
        SaveCurrentProcessAs();
        return;
    }
    if(normalizedBtnName == QStringLiteral("加载") || normalizedBtnName == QStringLiteral("载入"))
    {
        LoadProcessFromFile();
        return;
    }
    if(normalizedBtnName == QStringLiteral("默认"))
    {
        RestoreDefaultProcess();
        return;
    }
    if(normalizedBtnName == QStringLiteral("参数下载"))
    {
        ShowDownloadPreview();
        return;
    }
    if(normalizedBtnName == QStringLiteral("返回"))
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀补";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Offset_Measurement::StateRefresh()
{

}

void Frm_Offset_Measurement::TimeStart()
{
    m_processSourceText = QStringLiteral("????");
    LoadCurrentProcessToUi();
    timer->start(200);
    qDebug()<<"Offset_Measurement ??????";
    emit SendPromptInfo("");
}

void Frm_Offset_Measurement::TimeStop()
{
    timer->stop();

    QString error;
    if(!SaveUiToCurrentProcess(&error))
    {
        emit SendPromptInfo(QStringLiteral("测量工艺参数自动保存失败：%1").arg(error));
    }
    else
    {
        emit SendPromptInfo("");
    }

    qDebug()<<"Offset_Measurement ?????????";
}

QString Frm_Offset_Measurement::CurrentMeasurementMode() const
{
    if(ui->radioButton->isChecked())
    {
        return QStringLiteral("length");
    }
    if(ui->radioButton_3->isChecked())
    {
        return QStringLiteral("position");
    }
    return QStringLiteral("diameter");
}

void Frm_Offset_Measurement::ApplyMeasurementMode(const QString &mode)
{
    const QString normalized = mode.trimmed().toLower();
    if(normalized == QStringLiteral("length"))
    {
        ui->radioButton->setChecked(true);
        return;
    }
    if(normalized == QStringLiteral("position"))
    {
        ui->radioButton_3->setChecked(true);
        return;
    }

    ui->radioButton_2->setChecked(true);
}

void Frm_Offset_Measurement::SetLineEditText(QLineEdit *lineEdit, const QJsonObject &object, const QString &key)
{
    if(lineEdit == nullptr)
    {
        return;
    }

    const QJsonValue value = object.value(key);
    if(value.isDouble())
    {
        if(key == QStringLiteral("count"))
        {
            lineEdit->setText(QString::number(value.toInt()));
        }
        else
        {
            lineEdit->setText(QString::number(value.toDouble(), 'f', MainWindow::m_nCurrentPrecision));
        }
        return;
    }

    if(value.isString())
    {
        lineEdit->setText(value.toString());
        return;
    }

    lineEdit->clear();
}

bool Frm_Offset_Measurement::PutLineEditDouble(QJsonObject *object,
                                               const QString &key,
                                               QLineEdit *lineEdit,
                                               bool requireNonNegative,
                                               QString *error)
{
    if(object == nullptr || lineEdit == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("空控件：%1").arg(key);
        }
        return false;
    }

    const QString text = lineEdit->text().trimmed();
    if(text.isEmpty())
    {
        object->insert(key, 0.0);
        return true;
    }

    bool ok = false;
    const double value = text.toDouble(&ok);
    if(!ok)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("字段数字无效：%1 = %2").arg(key, text);
        }
        return false;
    }

    if(requireNonNegative && value < 0.0)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("字段不允许为负数：%1 = %2").arg(key, text);
        }
        return false;
    }

    object->insert(key, value);
    return true;
}

bool Frm_Offset_Measurement::PutLineEditInt(QJsonObject *object,
                                            const QString &key,
                                            QLineEdit *lineEdit,
                                            int defaultValue,
                                            int minValue,
                                            QString *error)
{
    if(object == nullptr || lineEdit == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("空控件：%1").arg(key);
        }
        return false;
    }

    const QString text = lineEdit->text().trimmed();
    if(text.isEmpty())
    {
        object->insert(key, defaultValue);
        return true;
    }

    bool ok = false;
    const int value = text.toInt(&ok);
    if(!ok)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("字段整数无效：%1 = %2").arg(key, text);
        }
        return false;
    }

    if(value < minValue)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("字段取值过小：%1 = %2，最小值为 %3").arg(key).arg(value).arg(minValue);
        }
        return false;
    }

    object->insert(key, value);
    return true;
}

bool Frm_Offset_Measurement::ReadMeasurementToJson(QJsonObject *measurement,
                                                   QString *processName,
                                                   QString *error) const
{
    if(measurement == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数对象为空");
        }
        return false;
    }

    QJsonObject result = *measurement;
    result.insert(QStringLiteral("mode"), CurrentMeasurementMode());

    if(processName != nullptr)
    {
        *processName = ui->lineEdit->text().trimmed();
    }

    Frm_Offset_Measurement *self = const_cast<Frm_Offset_Measurement*>(this);
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeDiameter"), ui->lineEdit_2, true, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeLength"), ui->lineEdit_3, true, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("ballDiameter"), ui->lineEdit_4, true, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeCompX"), ui->lineEdit_5, false, error)) return false;
    if(!self->PutLineEditInt(&result, QStringLiteral("count"), ui->lineEdit_6, 1, 1, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeSpeed"), ui->lineEdit_7, true, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("moveSpeed"), ui->lineEdit_8, true, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("overtravel"), ui->lineEdit_9, true, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("safeZ"), ui->lineEdit_10, true, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("ballCenterX"), ui->lineEdit_11, false, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("ballCenterZ"), ui->lineEdit_12, false, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startX"), ui->lineEdit_13, false, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startZ"), ui->lineEdit_14, false, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startB1"), ui->lineEdit_15, false, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startB2"), ui->lineEdit_16, false, error)) return false;

    *measurement = result;
    return true;
}

void Frm_Offset_Measurement::LoadCurrentProcessToUi()
{
    GrindingProcessData data;
    QString error;
    if(!GrindingProcessStore::loadOrCreateCurrent(&data, &error))
    {
        emit SendPromptInfo(QStringLiteral("???????????%1").arg(error));
        return;
    }

    ui->lineEdit->setText(data.process.value(QStringLiteral("name")).toString());
    ApplyMeasurementMode(data.measurement.value(QStringLiteral("mode")).toString());
    SetLineEditText(ui->lineEdit_2, data.measurement, QStringLiteral("probeDiameter"));
    SetLineEditText(ui->lineEdit_3, data.measurement, QStringLiteral("probeLength"));
    SetLineEditText(ui->lineEdit_4, data.measurement, QStringLiteral("ballDiameter"));
    SetLineEditText(ui->lineEdit_5, data.measurement, QStringLiteral("probeCompX"));
    SetLineEditText(ui->lineEdit_6, data.measurement, QStringLiteral("count"));
    SetLineEditText(ui->lineEdit_7, data.measurement, QStringLiteral("probeSpeed"));
    SetLineEditText(ui->lineEdit_8, data.measurement, QStringLiteral("moveSpeed"));
    SetLineEditText(ui->lineEdit_9, data.measurement, QStringLiteral("overtravel"));
    SetLineEditText(ui->lineEdit_10, data.measurement, QStringLiteral("safeZ"));
    SetLineEditText(ui->lineEdit_11, data.measurement, QStringLiteral("ballCenterX"));
    SetLineEditText(ui->lineEdit_12, data.measurement, QStringLiteral("ballCenterZ"));
    SetLineEditText(ui->lineEdit_13, data.measurement, QStringLiteral("startX"));
    SetLineEditText(ui->lineEdit_14, data.measurement, QStringLiteral("startZ"));
    SetLineEditText(ui->lineEdit_15, data.measurement, QStringLiteral("startB1"));
    SetLineEditText(ui->lineEdit_16, data.measurement, QStringLiteral("startB2"));

    const QJsonObject measurementResult = data.measurement.value(QStringLiteral("result")).toObject();
    SetLineEditText(ui->lineEdit_theoreticalValue, measurementResult, QStringLiteral("theoreticalValue"));
    SetLineEditText(ui->lineEdit_measuredValue, measurementResult, QStringLiteral("measuredValue"));
    SetLineEditText(ui->lineEdit_compensationValue, measurementResult, QStringLiteral("confirmedCompensation"));
    UpdateMeasurementDeviation();

    UpdateProcessInfo(data.process.value(QStringLiteral("name")).toString(), m_processSourceText);
}

void Frm_Offset_Measurement::UpdateMeasurementDeviation()
{
    bool theoreticalOk = false;
    bool measuredOk = false;
    const double theoreticalValue = ui->lineEdit_theoreticalValue->text().trimmed().toDouble(&theoreticalOk);
    const double measuredValue = ui->lineEdit_measuredValue->text().trimmed().toDouble(&measuredOk);
    if(!theoreticalOk || !measuredOk)
    {
        ui->lineEdit_deviationValue->clear();
        return;
    }

    ui->lineEdit_deviationValue->setText(
        QString::number(measuredValue - theoreticalValue, 'f', MainWindow::m_nCurrentPrecision));
}

void Frm_Offset_Measurement::ConfirmMeasurementCompensation()
{
    bool theoreticalOk = false;
    bool measuredOk = false;
    bool compensationOk = false;
    const QString theoreticalText = ui->lineEdit_theoreticalValue->text().trimmed();
    const QString measuredText = ui->lineEdit_measuredValue->text().trimmed();
    const QString compensationText = ui->lineEdit_compensationValue->text().trimmed();
    const double theoreticalValue = theoreticalText.toDouble(&theoreticalOk);
    const double measuredValue = measuredText.toDouble(&measuredOk);
    const double compensationValue = compensationText.toDouble(&compensationOk);
    if(!theoreticalOk || !measuredOk || !compensationOk)
    {
        const QString error = QStringLiteral("理论值、实测值和人工补偿值必须填写有效数字");
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("测量补偿记录"), error);
        return;
    }

    const double deviationValue = measuredValue - theoreticalValue;
    const QString confirmation = QStringLiteral(
        "请确认本地测量补偿记录：\n"
        "理论值：%1\n实测值：%2\n偏差（实测-理论）：%3\n人工补偿值：%4\n\n"
        "该操作只写入当前本地工艺任务，不下发 CQ8、PLC 或实机。")
        .arg(QString::number(theoreticalValue, 'f', MainWindow::m_nCurrentPrecision),
             QString::number(measuredValue, 'f', MainWindow::m_nCurrentPrecision),
             QString::number(deviationValue, 'f', MainWindow::m_nCurrentPrecision),
             QString::number(compensationValue, 'f', MainWindow::m_nCurrentPrecision));
    if(QMessageBox::question(this, QStringLiteral("确认测量补偿记录"), confirmation)
        != QMessageBox::Yes)
    {
        return;
    }

    GrindingProcessData data;
    QString error;
    if(!GrindingProcessStore::loadOrCreateCurrent(&data, &error))
    {
        emit SendPromptInfo(QStringLiteral("测量补偿记录失败：%1").arg(error));
        return;
    }

    QJsonObject result;
    result.insert(QStringLiteral("theoreticalValue"), theoreticalValue);
    result.insert(QStringLiteral("measuredValue"), measuredValue);
    result.insert(QStringLiteral("deviation"), deviationValue);
    result.insert(QStringLiteral("confirmedCompensation"), compensationValue);
    result.insert(QStringLiteral("confirmed"), true);
    result.insert(QStringLiteral("confirmedAt"), QDateTime::currentDateTime().toString(Qt::ISODateWithMs));
    result.insert(QStringLiteral("source"), QStringLiteral("manual"));
    data.measurement.insert(QStringLiteral("result"), result);

    if(!GrindingProcessStore::saveCurrent(data, &error))
    {
        emit SendPromptInfo(QStringLiteral("测量补偿记录失败：%1").arg(error));
        return;
    }

    UpdateMeasurementDeviation();
    emit SendPromptInfo(QStringLiteral("测量补偿已记录到当前本地工艺任务，未下发控制器"));
    QMessageBox::information(this,
                             QStringLiteral("测量补偿记录"),
                             QStringLiteral("测量结果和人工补偿值已记录到当前本地工艺任务。\n未下发 CQ8、PLC 或实机。"));
}

bool Frm_Offset_Measurement::SaveUiToCurrentProcess(QString *error)
{
    GrindingProcessData data;
    if(!GrindingProcessStore::loadOrCreateCurrent(&data, error))
    {
        return false;
    }

    QString processName;
    if(!ReadMeasurementToJson(&data.measurement, &processName, error))
    {
        return false;
    }

    if(processName.trimmed().isEmpty())
    {
        processName = data.process.value(QStringLiteral("name")).toString().trimmed();
    }
    if(processName.trimmed().isEmpty())
    {
        processName = QStringLiteral("Measurement Current");
    }

    data.process.insert(QStringLiteral("name"), processName);
    return GrindingProcessStore::saveCurrent(data, error);
}

void Frm_Offset_Measurement::SaveCurrentProcessAs()
{
    QString error;
    if(!SaveUiToCurrentProcess(&error))
    {
        emit SendPromptInfo(QStringLiteral("?????????%1").arg(error));
        return;
    }

    bool ok = false;
    const QString defaultName = ui->lineEdit->text().trimmed();
    const QString name = QInputDialog::getText(this,
                                               QStringLiteral("????"),
                                               QStringLiteral("???????"),
                                               QLineEdit::Normal,
                                               defaultName,
                                               &ok);
    if(!ok || name.trimmed().isEmpty())
    {
        return;
    }

    if(!GrindingProcessStore::saveCurrentAs(name, &error))
    {
        emit SendPromptInfo(QStringLiteral("?????????%1").arg(error));
        return;
    }

    const QString normalizedFileName = GrindingProcessStore::normalizeFileName(name);
    ui->lineEdit->setText(QFileInfo(normalizedFileName).completeBaseName());
    m_processSourceText = QStringLiteral("???");
    UpdateProcessInfo(ui->lineEdit->text(), m_processSourceText);
    emit SendPromptInfo(QStringLiteral("?????????%1").arg(normalizedFileName));
}

void Frm_Offset_Measurement::LoadProcessFromFile()
{
    QString error;
    QStringList files;
    if(!GrindingProcessStore::listProcessFiles(&files, GrindingProcessStore::partsDir(), &error))
    {
        emit SendPromptInfo(QStringLiteral("?????????%1").arg(error));
        return;
    }
    if(files.isEmpty())
    {
        emit SendPromptInfo(QStringLiteral("????????????"));
        return;
    }

    bool ok = false;
    const QString fileName = QInputDialog::getItem(this,
                                                   QStringLiteral("????"),
                                                   QStringLiteral("???????"),
                                                   files,
                                                   0,
                                                   false,
                                                   &ok);
    if(!ok || fileName.trimmed().isEmpty())
    {
        return;
    }

    if(!GrindingProcessStore::loadCurrentFrom(fileName, GrindingProcessStore::partsDir(), &error))
    {
        emit SendPromptInfo(QStringLiteral("?????????%1").arg(error));
        return;
    }

    m_processSourceText = QStringLiteral("???????");
    LoadCurrentProcessToUi();
    emit SendPromptInfo(QStringLiteral("?????????%1").arg(fileName));
}

void Frm_Offset_Measurement::RestoreDefaultProcess()
{
    if(QMessageBox::question(this,
                             QStringLiteral("????"),
                             QStringLiteral("?????????????"))
        != QMessageBox::Yes)
    {
        return;
    }

    QString error;
    if(!GrindingProcessStore::restoreCurrentFromDefault(&error))
    {
        emit SendPromptInfo(QStringLiteral("???????????%1").arg(error));
        return;
    }

    m_processSourceText = QStringLiteral("????");
    LoadCurrentProcessToUi();
    emit SendPromptInfo(QStringLiteral("??????????"));
}

bool Frm_Offset_Measurement::ShowDownloadPreview()
{
    QJsonObject measurement;
    QString processName;
    QString error;
    if(!SaveUiToCurrentProcess(&error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("测量参数预览"), error);
        return false;
    }

    if(!ReadMeasurementToJson(&measurement, &processName, &error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("测量参数预览"), error);
        return false;
    }

    QString preview;
    if(!BuildDownloadPreview(measurement, processName, &preview, &error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("测量参数预览"), error);
        return false;
    }

    QString filePath;
    QString historyFilePath;
    if(!SaveDownloadPreview(preview, &filePath, &historyFilePath, &error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("测量参数预览"), error);
        return false;
    }

    QMessageBox::information(this,
                             QStringLiteral("测量参数预览"),
                             QStringLiteral("测量参数预览已生成。\n最近预览文件：%1\n历史预览文件：%2\n\n注意：当前仅生成测量配置复核文本，控制器 P 变量映射待确认，未下发控制器。")
                                 .arg(filePath, historyFilePath));
    emit SendPromptInfo(QStringLiteral("测量参数预览已生成，未下发控制器。最近文件：%1；历史文件：%2")
                            .arg(filePath, historyFilePath));

    const QString previewDir = QFileInfo(filePath).absolutePath();
    if(QMessageBox::question(this,
                             QStringLiteral("测量参数预览"),
                             QStringLiteral("是否打开预览文件所在目录？\n%1").arg(previewDir))
        == QMessageBox::Yes)
    {
        if(!QDesktopServices::openUrl(QUrl::fromLocalFile(previewDir)))
        {
            emit SendPromptInfo(QStringLiteral("测量参数预览目录打开失败：%1").arg(previewDir));
        }
    }

    return true;
}


bool Frm_Offset_Measurement::BuildDownloadPreview(const QJsonObject &measurement,
                                                  const QString &processName,
                                                  QString *preview,
                                                  QString *error) const
{
    if(preview == nullptr)
    {
        return false;
    }
    preview->clear();

    const QString mode = measurement.value(QStringLiteral("mode")).toString().trimmed();
    if(mode.isEmpty())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量方式为空，请先选择测量方式");
        }
        return false;
    }

    QStringList lines;
    lines << QStringLiteral("# 测量参数下载预览");
    lines << QStringLiteral("# 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    if(!processName.trimmed().isEmpty())
    {
        lines << QStringLiteral("# 工艺名称：%1").arg(processName.trimmed());
    }
    lines << QStringLiteral("# 说明：当前阶段仅导出测量配置复核文本，控制器 P 变量映射待确认，未下发控制器。");
    lines << QString();
    lines << QStringLiteral("measurement.mode = %1    ; 测量方式（%2）").arg(mode, measurementModeLabel(mode));
    lines << QStringLiteral("measurement.probeDiameter = %1    ; 探针直径").arg(jsonNumberText(measurement, QStringLiteral("probeDiameter"), false));
    lines << QStringLiteral("measurement.probeLength = %1    ; 探针长度").arg(jsonNumberText(measurement, QStringLiteral("probeLength"), false));
    lines << QStringLiteral("measurement.ballDiameter = %1    ; 球直径").arg(jsonNumberText(measurement, QStringLiteral("ballDiameter"), false));
    lines << QStringLiteral("measurement.probeCompX = %1    ; 测头偏摆补偿X").arg(jsonNumberText(measurement, QStringLiteral("probeCompX"), false));
    lines << QStringLiteral("measurement.count = %1    ; 探测次数，整数 >= 1").arg(jsonNumberText(measurement, QStringLiteral("count"), true));
    lines << QStringLiteral("measurement.probeSpeed = %1    ; 探测速度").arg(jsonNumberText(measurement, QStringLiteral("probeSpeed"), false));
    lines << QStringLiteral("measurement.moveSpeed = %1    ; 移动速度").arg(jsonNumberText(measurement, QStringLiteral("moveSpeed"), false));
    lines << QStringLiteral("measurement.overtravel = %1    ; 越程距离").arg(jsonNumberText(measurement, QStringLiteral("overtravel"), false));
    lines << QStringLiteral("measurement.safeZ = %1    ; 安全距离Z").arg(jsonNumberText(measurement, QStringLiteral("safeZ"), false));
    lines << QStringLiteral("measurement.ballCenterX = %1    ; 球心位置X").arg(jsonNumberText(measurement, QStringLiteral("ballCenterX"), false));
    lines << QStringLiteral("measurement.ballCenterZ = %1    ; 球心位置Z").arg(jsonNumberText(measurement, QStringLiteral("ballCenterZ"), false));
    lines << QStringLiteral("measurement.startX = %1    ; 起始位置X").arg(jsonNumberText(measurement, QStringLiteral("startX"), false));
    lines << QStringLiteral("measurement.startZ = %1    ; 起始位置Z").arg(jsonNumberText(measurement, QStringLiteral("startZ"), false));
    lines << QStringLiteral("measurement.startB1 = %1    ; 起始位置B1").arg(jsonNumberText(measurement, QStringLiteral("startB1"), false));
    lines << QStringLiteral("measurement.startB2 = %1    ; 起始位置B2").arg(jsonNumberText(measurement, QStringLiteral("startB2"), false));

    *preview = lines.join(QStringLiteral("\n"));
    return true;
}

bool Frm_Offset_Measurement::SaveDownloadPreview(const QString &preview,
                                                 QString *filePath,
                                                 QString *historyFilePath,
                                                 QString *error) const
{
    QDir dir(QStringLiteral("./process"));
    if(!dir.mkpath(QStringLiteral("previews")))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数预览目录创建失败：./process/previews");
        }
        return false;
    }

    const QString historyPath = dir.filePath(QStringLiteral("previews/measurement_parameter_download_preview_%1.txt").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"))));
    QSaveFile historyFile(historyPath);
    if(!historyFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数历史预览文件写入失败：%1").arg(historyFile.errorString());
        }
        return false;
    }

    QTextStream historyStream(&historyFile);
    historyStream.setCodec("UTF-8");
    historyStream << preview << "\n";
    historyStream.flush();

    if(!historyFile.commit())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数历史预览文件写入失败：%1").arg(historyFile.errorString());
        }
        return false;
    }

    const QString path = dir.filePath(QStringLiteral("previews/latest_measurement_parameter_download_preview.txt"));
    QSaveFile file(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数预览文件写入失败：%1").arg(file.errorString());
        }
        return false;
    }

    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    stream << preview << "\n";
    stream.flush();

    if(!file.commit())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数预览文件写入失败：%1").arg(file.errorString());
        }
        return false;
    }

    if(filePath != nullptr)
    {
        *filePath = QFileInfo(path).absoluteFilePath();
    }
    if(historyFilePath != nullptr)
    {
        *historyFilePath = QFileInfo(historyPath).absoluteFilePath();
    }
    return true;
}

void Frm_Offset_Measurement::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    int fontLarge = m_sysParameter->value("fontLarge").toInt();
    QString spliteColor = m_sysParameter->value("spliteColor").toString();
    m_sysParameter->endGroup();

    QString subPageStyle = QString("background-color: %1;").arg(subPageGroundColor);
    QString spliteStyle =  QString("background-color: %1;").arg(spliteColor);
    QString titleBarStyle = QString("color: %1; font-family: %2; font-size: %3pt; background-color:%4;")
                                    .arg(fontColor).arg(fontName).arg(fontMedium).arg(titleBarGroundColor);

    QString largeFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")
                                    .arg(fontLargeColor).arg(fontName).arg(fontLarge);

    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;text-align: center;")
                                    .arg(fontLargeColor).arg(fontName).arg(fontMedium);

    Q_UNUSED(spliteStyle)
    Q_UNUSED(titleBarStyle)
    Q_UNUSED(largeFontStyle)
    Q_UNUSED(mediumFontStyle)

    this->setStyleSheet(subPageStyle);

    QString picture = "background-image: url(./images/1920/%1.png);"
                      "background-repeat: no-repeat;"
                      "background-position: center;";

    ui->label_17->setStyleSheet(picture.arg("offset_grind_boll"));
}
