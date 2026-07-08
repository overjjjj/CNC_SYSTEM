#include "frm_offset_measurement.h"
#include "ui_frm_offset_measurement.h"
#include "grindingprocessstore.h"

#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QInputDialog>
#include <QMessageBox>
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
    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
    SetPageBackground();
}

Frm_Offset_Measurement::~Frm_Offset_Measurement()
{
    delete ui;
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
    LoadCurrentProcessToUi();
    timer->start(200);
    qDebug()<<"Offset_Measurement 触发线程开始";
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

    QJsonObject result;
    result.insert(QStringLiteral("mode"), CurrentMeasurementMode());

    if(processName != nullptr)
    {
        *processName = ui->lineEdit->text().trimmed();
    }

    Frm_Offset_Measurement *self = const_cast<Frm_Offset_Measurement*>(this);
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeDiameter"), ui->lineEdit_2, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeLength"), ui->lineEdit_3, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("ballDiameter"), ui->lineEdit_4, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeCompX"), ui->lineEdit_5, error)) return false;
    if(!self->PutLineEditInt(&result, QStringLiteral("count"), ui->lineEdit_6, 1, 1, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("probeSpeed"), ui->lineEdit_7, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("moveSpeed"), ui->lineEdit_8, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("overtravel"), ui->lineEdit_9, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("safeZ"), ui->lineEdit_10, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("ballCenterX"), ui->lineEdit_11, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("ballCenterZ"), ui->lineEdit_12, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startX"), ui->lineEdit_13, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startZ"), ui->lineEdit_14, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startB1"), ui->lineEdit_15, error)) return false;
    if(!self->PutLineEditDouble(&result, QStringLiteral("startB2"), ui->lineEdit_16, error)) return false;

    *measurement = result;
    return true;
}

void Frm_Offset_Measurement::LoadCurrentProcessToUi()
{
    GrindingProcessData data;
    QString error;
    if(!GrindingProcessStore::loadOrCreateCurrent(&data, &error))
    {
        emit SendPromptInfo(QStringLiteral("测量工艺参数加载失败：%1").arg(error));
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
        emit SendPromptInfo(QStringLiteral("测量工艺保存失败：%1").arg(error));
        return;
    }

    bool ok = false;
    const QString defaultName = ui->lineEdit->text().trimmed();
    const QString name = QInputDialog::getText(this,
                                               QStringLiteral("另存工艺"),
                                               QStringLiteral("请输入工艺名称"),
                                               QLineEdit::Normal,
                                               defaultName,
                                               &ok);
    if(!ok || name.trimmed().isEmpty())
    {
        return;
    }

    if(!GrindingProcessStore::saveCurrentAs(name, &error))
    {
        emit SendPromptInfo(QStringLiteral("测量工艺另存失败：%1").arg(error));
        return;
    }

    ui->lineEdit->setText(QFileInfo(GrindingProcessStore::normalizeFileName(name)).completeBaseName());
    emit SendPromptInfo(QStringLiteral("测量工艺另存成功：%1").arg(GrindingProcessStore::normalizeFileName(name)));
}

void Frm_Offset_Measurement::LoadProcessFromFile()
{
    QString error;
    QStringList files;
    if(!GrindingProcessStore::listProcessFiles(&files, GrindingProcessStore::partsDir(), &error))
    {
        emit SendPromptInfo(QStringLiteral("测量工艺加载失败：%1").arg(error));
        return;
    }
    if(files.isEmpty())
    {
        emit SendPromptInfo(QStringLiteral("没有可加载的测量工艺文件"));
        return;
    }

    bool ok = false;
    const QString fileName = QInputDialog::getItem(this,
                                                   QStringLiteral("加载工艺"),
                                                   QStringLiteral("请选择工艺文件"),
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
        emit SendPromptInfo(QStringLiteral("测量工艺加载失败：%1").arg(error));
        return;
    }

    LoadCurrentProcessToUi();
    emit SendPromptInfo(QStringLiteral("测量工艺加载成功：%1").arg(fileName));
}

void Frm_Offset_Measurement::RestoreDefaultProcess()
{
    if(QMessageBox::question(this,
                             QStringLiteral("恢复默认"),
                             QStringLiteral("是否恢复默认测量工艺参数？"))
        != QMessageBox::Yes)
    {
        return;
    }

    QString error;
    if(!GrindingProcessStore::restoreCurrentFromDefault(&error))
    {
        emit SendPromptInfo(QStringLiteral("默认测量工艺恢复失败：%1").arg(error));
        return;
    }

    LoadCurrentProcessToUi();
    emit SendPromptInfo(QStringLiteral("默认测量工艺恢复成功"));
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
    if(!SaveDownloadPreview(preview, &filePath, &error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("测量参数预览"), error);
        return false;
    }

    QMessageBox::information(this,
                             QStringLiteral("测量参数预览"),
                             QStringLiteral("测量参数预览已生成。\n预览文件：%1\n\n注意：当前仅生成测量配置复核文本，控制器 P 变量映射待确认，未下发控制器。")
                                 .arg(filePath));
    emit SendPromptInfo(QStringLiteral("测量参数预览已生成，未下发控制器：%1").arg(filePath));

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

    const QString path = dir.filePath(QStringLiteral("previews/latest_measurement_parameter_download_preview.txt"));
    QFile file(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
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
    file.close();

    if(file.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数预览文件写入失败：%1").arg(file.errorString());
        }
        return false;
    }

    const QString historyPath = dir.filePath(QStringLiteral("previews/measurement_parameter_download_preview_%1.txt").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"))));
    QFile historyFile(historyPath);
    if(!historyFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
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
    historyFile.close();

    if(historyFile.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("测量参数历史预览文件写入失败：%1").arg(historyFile.errorString());
        }
        return false;
    }

    if(filePath != nullptr)
    {
        *filePath = QFileInfo(path).absoluteFilePath();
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
