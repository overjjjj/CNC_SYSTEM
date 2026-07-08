#include "frm_offset_grind_manual.h"
#include "ui_frm_offset_grind_manual.h"
#include "grindingdownloadtask.h"
#include "grindingparameterpreviewrules.h"
#include "grindingprocessstore.h"

#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QInputDialog>
#include <QMessageBox>
#include <QSet>
#include <QTextStream>
#include <QUrl>

namespace
{
QString MarkdownCell(QString value)
{
    value.replace(QStringLiteral("|"), QStringLiteral("\\|"));
    value.replace(QStringLiteral("\r"), QStringLiteral(" "));
    value.replace(QStringLiteral("\n"), QStringLiteral(" "));
    return value;
}

bool BuildDownloadReviewTable(const QList<QLineEdit*> &lineEdits,
                              const QStringList &pVariables,
                              const QStringList &parameterNames,
                              const QStringList &units,
                              const QStringList &ranges,
                              const QStringList &confirmationNotes,
                              const QSet<int> &enumIndexes,
                              const QString &modeName,
                              QString *reviewTable,
                              QString *error)
{
    if(reviewTable == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数核对表内部错误：输出对象为空");
        }
        return false;
    }
    reviewTable->clear();

    if(lineEdits.length() != pVariables.length()
        || parameterNames.length() != pVariables.length()
        || units.length() != pVariables.length()
        || ranges.length() != pVariables.length()
        || confirmationNotes.length() != pVariables.length())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数核对表内部错误：规则字段数量不一致");
        }
        return false;
    }

    QStringList lines;
    lines << QStringLiteral("# %1 参数核对表").arg(modeName);
    lines << QString();
    lines << QStringLiteral("- 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("- 用途：本表由当前软件预览规则自动生成，用于现场核对 P 变量、单位、范围和枚举编码。");
    lines << QStringLiteral("- 注意：本表只用于本地核对，不代表真实控制器下载已启用。");
    lines << QString();
    lines << QStringLiteral("| 序号 | 参数名 | P 变量 | 来源控件 | 单位 | 范围 | 是否枚举 | 确认备注 |");
    lines << QStringLiteral("|---:|---|---|---|---|---|---|---|");

    for(int i = 0; i < pVariables.length(); ++i)
    {
        QString controlName = QStringLiteral("第%1项输入框").arg(i + 1);
        if(lineEdits.at(i) != nullptr && !lineEdits.at(i)->objectName().isEmpty())
        {
            controlName = lineEdits.at(i)->objectName();
        }

        lines << QStringLiteral("| %1 | %2 | %3 | %4 | %5 | %6 | %7 | %8 |")
                     .arg(i + 1)
                     .arg(MarkdownCell(parameterNames.at(i)))
                     .arg(MarkdownCell(pVariables.at(i)))
                     .arg(MarkdownCell(controlName))
                     .arg(MarkdownCell(units.at(i)))
                     .arg(MarkdownCell(ranges.at(i)))
                     .arg(enumIndexes.contains(i) ? QStringLiteral("是") : QStringLiteral("否"))
                     .arg(MarkdownCell(confirmationNotes.at(i)));
    }

    *reviewTable = lines.join(QStringLiteral("\n"));
    return true;
}

bool SaveDownloadReviewTable(const QString &reviewTable,
                             const QString &fileName,
                             QString *filePath,
                             QString *error)
{
    QDir dir(QStringLiteral("./process"));
    if(!dir.mkpath(QStringLiteral("previews")))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数核对表目录创建失败：./process/previews");
        }
        return false;
    }

    const QString path = dir.filePath(fileName);
    QFile file(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数核对表写入失败：%1").arg(file.errorString());
        }
        return false;
    }

    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    stream << reviewTable << "\n";
    file.close();

    if(file.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数核对表写入失败：%1").arg(file.errorString());
        }
        return false;
    }

    if(filePath != nullptr)
    {
        *filePath = QFileInfo(path).absoluteFilePath();
    }
    return true;
}
enum GrindingDownloadMode
{
    GrindingDownloadModePreview,
    GrindingDownloadModeSimulation,
    GrindingDownloadModeReal
};

GrindingDownloadMode CurrentGrindingDownloadMode()
{
    return GrindingDownloadModePreview;
}

QString GrindingDownloadModeName(GrindingDownloadMode mode)
{
    switch(mode)
    {
    case GrindingDownloadModePreview:
        return QStringLiteral("预览模式");
    case GrindingDownloadModeSimulation:
        return QStringLiteral("仿真模式");
    case GrindingDownloadModeReal:
        return QStringLiteral("真实下载模式");
    }
    return QStringLiteral("未知模式");
}

bool GrindingDownloadModeAllowsControllerWrite(GrindingDownloadMode mode)
{
    Q_UNUSED(mode);
    return false;
}

QString GrindingDownloadModeSafetyText(GrindingDownloadMode mode)
{
    if(mode == GrindingDownloadModePreview)
    {
        return QStringLiteral("当前下载模式为预览模式，不会向 CQ8、PLC 或实机发送数据");
    }
    if(mode == GrindingDownloadModeSimulation)
    {
        return QStringLiteral("当前下载模式为仿真模式，只生成仿真记录，不会向 CQ8、PLC 或实机发送数据");
    }
    return QStringLiteral("真实下载模式尚未启用，当前不会向 CQ8、PLC 或实机发送数据");
}
struct DownloadPrecheckResult
{
    QStringList passedItems;
    QStringList warningItems;
    QStringList failedItems;

    bool hasFailure() const
    {
        return !failedItems.isEmpty();
    }

    QString summary() const
    {
        if(hasFailure())
        {
            return QStringLiteral("不通过：%1 项失败，%2 项警告").arg(failedItems.length()).arg(warningItems.length());
        }
        if(!warningItems.isEmpty())
        {
            return QStringLiteral("有警告：0 项失败，%1 项警告").arg(warningItems.length());
        }
        return QStringLiteral("通过：0 项失败，0 项警告");
    }
};

void AppendCheckItems(QStringList *lines, const QString &title, const QStringList &items)
{
    if(lines == nullptr)
    {
        return;
    }

    *lines << QString();
    *lines << QStringLiteral("## %1（%2 项）").arg(title).arg(items.length());
    if(items.isEmpty())
    {
        *lines << QStringLiteral("- 无");
        return;
    }

    for(const QString &item : items)
    {
        *lines << QStringLiteral("- %1").arg(item);
    }
}

bool ValidateConfiguredRange(const QString &rangeText, double value, QString *error)
{
    const QString range = rangeText.trimmed();
    if(range.isEmpty() || range.contains(QStringLiteral("待现场确认")))
    {
        return true;
    }

    bool ok = false;
    if(range.contains(QStringLiteral("~")))
    {
        const QStringList parts = range.split(QStringLiteral("~"));
        if(parts.length() == 2)
        {
            const double minValue = parts.at(0).trimmed().toDouble(&ok);
            if(ok)
            {
                bool maxOk = false;
                const double maxValue = parts.at(1).trimmed().toDouble(&maxOk);
                if(maxOk)
                {
                    if(value < minValue || value > maxValue)
                    {
                        if(error != nullptr)
                        {
                            *error = QStringLiteral("应在 %1~%2 范围内").arg(minValue).arg(maxValue);
                        }
                        return false;
                    }
                    return true;
                }
            }
        }
    }

    if(range.startsWith(QStringLiteral(">=")))
    {
        const double limit = range.mid(2).trimmed().toDouble(&ok);
        if(ok)
        {
            if(value < limit)
            {
                if(error != nullptr)
                {
                    *error = QStringLiteral("应大于等于 %1").arg(limit);
                }
                return false;
            }
            return true;
        }
    }

    if(range.startsWith(QStringLiteral("<=")))
    {
        const double limit = range.mid(2).trimmed().toDouble(&ok);
        if(ok)
        {
            if(value > limit)
            {
                if(error != nullptr)
                {
                    *error = QStringLiteral("应小于等于 %1").arg(limit);
                }
                return false;
            }
            return true;
        }
    }

    if(range.startsWith(QStringLiteral(">")))
    {
        const double limit = range.mid(1).trimmed().toDouble(&ok);
        if(ok)
        {
            if(value <= limit)
            {
                if(error != nullptr)
                {
                    *error = QStringLiteral("应大于 %1").arg(limit);
                }
                return false;
            }
            return true;
        }
    }

    if(range.startsWith(QStringLiteral("<")))
    {
        const double limit = range.mid(1).trimmed().toDouble(&ok);
        if(ok)
        {
            if(value >= limit)
            {
                if(error != nullptr)
                {
                    *error = QStringLiteral("应小于 %1").arg(limit);
                }
                return false;
            }
            return true;
        }
    }

    return true;
}
QStringList ParseEnumOptionValues(const QString &confirmationText)
{
    const QString marker = QStringLiteral("枚举=");
    const int markerIndex = confirmationText.indexOf(marker);
    if(markerIndex < 0)
    {
        return QStringList();
    }

    QString optionsText = confirmationText.mid(markerIndex + marker.length()).trimmed();
    const int noteSeparatorIndex = optionsText.indexOf(QStringLiteral("；"), 0);
    QStringList values;
    const QStringList options = optionsText.split(QStringLiteral("；"), QString::SkipEmptyParts);
    for(const QString &option : options)
    {
        const QStringList parts = option.split(QStringLiteral("="));
        if(parts.isEmpty())
        {
            continue;
        }
        const QString code = parts.first().trimmed();
        if(!code.isEmpty() && !values.contains(code))
        {
            values << code;
        }
    }

    Q_UNUSED(noteSeparatorIndex);
    return values;
}

bool ValidateConfiguredEnumValue(const QString &confirmationText, const QString &value, QStringList *allowedValues)
{
    const QStringList values = ParseEnumOptionValues(confirmationText);
    if(allowedValues != nullptr)
    {
        *allowedValues = values;
    }
    if(values.isEmpty())
    {
        return true;
    }
    return values.contains(value.trimmed());
}
DownloadPrecheckResult BuildDownloadPrecheckResult(const QList<QLineEdit*> &lineEdits,
                                                   const QStringList &pVariables,
                                                   const QStringList &parameterNames,
                                                   const QStringList &units,
                                                   const QStringList &ranges,
                                                   const QStringList &confirmationNotes,
                                                   const QSet<int> &enumIndexes,
                                                   const QSet<int> &nonNegativeIndexes)
{
    DownloadPrecheckResult result;
    const GrindingDownloadMode downloadMode = CurrentGrindingDownloadMode();
    result.passedItems << GrindingDownloadModeSafetyText(downloadMode);
    if(downloadMode == GrindingDownloadModeReal && !GrindingDownloadModeAllowsControllerWrite(downloadMode))
    {
        result.failedItems << QStringLiteral("真实下载模式尚未启用，禁止向控制器下发参数");
    }

    const QString configStatus = GrindingParameterPreviewRuleSet::reviewConfigStatusMessage();
    if(configStatus.isEmpty())
    {
        result.passedItems << QStringLiteral("参数配置文件存在且 JSON 格式正常");
    }
    else
    {
        result.warningItems << configStatus;
    }

    if(lineEdits.length() == pVariables.length())
    {
        result.passedItems << QStringLiteral("输入框数量与 P 变量数量一致：%1 项").arg(pVariables.length());
    }
    else
    {
        result.failedItems << QStringLiteral("输入框数量 %1 与 P 变量数量 %2 不一致").arg(lineEdits.length()).arg(pVariables.length());
    }

    if(parameterNames.length() == pVariables.length())
    {
        result.passedItems << QStringLiteral("参数名称数量与 P 变量数量一致");
    }
    else
    {
        result.failedItems << QStringLiteral("参数名称数量 %1 与 P 变量数量 %2 不一致").arg(parameterNames.length()).arg(pVariables.length());
    }

    if(units.length() == pVariables.length() && ranges.length() == pVariables.length() && confirmationNotes.length() == pVariables.length())
    {
        result.passedItems << QStringLiteral("单位、范围、确认备注数量与 P 变量数量一致");
    }
    else
    {
        result.failedItems << QStringLiteral("单位/范围/确认备注数量与 P 变量数量不一致");
    }

    const int count = qMin(lineEdits.length(), pVariables.length());
    int emptyValueCount = 0;
    int pendingRangeCount = 0;
    int pendingEnumCount = 0;

    for(int i = 0; i < count; ++i)
    {
        if(lineEdits.at(i) == nullptr)
        {
            result.failedItems << QStringLiteral("第 %1 项输入框为空指针").arg(i + 1);
            continue;
        }

        QString value = lineEdits.at(i)->text().trimmed();
        if(value.isEmpty())
        {
            value = QStringLiteral("0");
            ++emptyValueCount;
        }

        if(i < ranges.length() && ranges.at(i).contains(QStringLiteral("待现场确认")))
        {
            ++pendingRangeCount;
        }

        if(enumIndexes.contains(i))
        {
            if(i < confirmationNotes.length() && confirmationNotes.at(i).contains(QStringLiteral("待确认")))
            {
                ++pendingEnumCount;
            }
            if(i < confirmationNotes.length())
            {
                QStringList allowedEnumValues;
                if(!ValidateConfiguredEnumValue(confirmationNotes.at(i), value, &allowedEnumValues))
                {
                    result.failedItems << QStringLiteral("枚举参数非法：%1 对应第 %2 个输入框，当前值 %3，不在允许值 %4 内")
                        .arg(pVariables.at(i))
                        .arg(i + 1)
                        .arg(value)
                        .arg(allowedEnumValues.join(QStringLiteral("/")));
                }
            }
            continue;
        }

        bool ok = false;
        const double numericValue = value.toDouble(&ok);
        if(!ok)
        {
            result.failedItems << QStringLiteral("参数无效：%1 对应第 %2 个输入框，当前值不是数字：%3")
                .arg(pVariables.at(i))
                .arg(i + 1)
                .arg(value);
            continue;
        }

        if(nonNegativeIndexes.contains(i) && numericValue < 0.0)
        {
            result.failedItems << QStringLiteral("参数超出基础范围：%1 对应第 %2 个输入框，不允许为负数：%3")
                .arg(pVariables.at(i))
                .arg(i + 1)
                .arg(value);
        }

        if(i < ranges.length())
        {
            QString rangeError;
            if(!ValidateConfiguredRange(ranges.at(i), numericValue, &rangeError))
            {
                result.failedItems << QStringLiteral("参数超出配置范围：%1 对应第 %2 个输入框，当前值 %3，范围 %4，%5")
                    .arg(pVariables.at(i))
                    .arg(i + 1)
                    .arg(value)
                    .arg(ranges.at(i))
                    .arg(rangeError);
            }
        }
    }

    if(emptyValueCount > 0)
    {
        result.warningItems << QStringLiteral("有 %1 个空输入值将按 0 参与预览").arg(emptyValueCount);
    }
    if(pendingRangeCount > 0)
    {
        result.warningItems << QStringLiteral("有 %1 个参数范围仍为待现场确认").arg(pendingRangeCount);
    }
    if(pendingEnumCount > 0)
    {
        result.warningItems << QStringLiteral("有 %1 个枚举参数编码仍为待确认").arg(pendingEnumCount);
    }

    if(result.failedItems.isEmpty())
    {
        result.passedItems << QStringLiteral("基础数值检查通过：未发现非枚举数值非法或非负字段为负数");
    }

    return result;
}

QString BuildDownloadPrecheckReport(const DownloadPrecheckResult &result, const QString &modeName)
{
    QStringList lines;
    lines << QStringLiteral("# %1 下载前检查报告").arg(modeName);
    lines << QString();
    lines << QStringLiteral("- 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("- 下载模式：%1").arg(GrindingDownloadModeName(CurrentGrindingDownloadMode()));
    lines << QStringLiteral("- 检查结论：%1").arg(result.summary());
    lines << QStringLiteral("- 注意：本报告只用于上机前本地检查，当前不会下发 CQ8、PLC 或实机。");

    AppendCheckItems(&lines, QStringLiteral("失败项"), result.failedItems);
    AppendCheckItems(&lines, QStringLiteral("警告项"), result.warningItems);
    AppendCheckItems(&lines, QStringLiteral("通过项"), result.passedItems);

    return lines.join(QStringLiteral("\n"));
}

QString BuildSimulationDownloadLog(const QList<QLineEdit*> &lineEdits,
                                   const QStringList &pVariables,
                                   const QStringList &parameterNames,
                                   const QStringList &units,
                                   const QStringList &ranges,
                                   const QStringList &confirmationNotes,
                                   const QSet<int> &enumIndexes,
                                   const QString &modeName,
                                   const DownloadPrecheckResult &precheckResult)
{
    QStringList lines;
    lines << QStringLiteral("# %1 仿真下载日志").arg(modeName);
    lines << QString();
    lines << QStringLiteral("- 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("- 当前下载模式：%1").arg(GrindingDownloadModeName(CurrentGrindingDownloadMode()));
    lines << QStringLiteral("- 仿真执行结果：SIM_OK");
    lines << QStringLiteral("- 检查结论：%1").arg(precheckResult.summary());
    lines << QStringLiteral("- 注意：本日志为本地仿真记录，不向 CQ8、PLC 或实机发送数据。");
    lines << QString();
    lines << QStringLiteral("| 序号 | P 变量 | 参数名 | 仿真值 | 单位 | 范围 | 是否枚举 | 确认备注 | 仿真结果 |");
    lines << QStringLiteral("|---:|---|---|---|---|---|---|---|---|");

    const int count = qMin(lineEdits.length(), pVariables.length());
    for(int i = 0; i < count; ++i)
    {
        QString value = QStringLiteral("0");
        if(lineEdits.at(i) != nullptr)
        {
            value = lineEdits.at(i)->text().trimmed();
            if(value.isEmpty())
            {
                value = QStringLiteral("0");
            }
        }

        lines << QStringLiteral("| %1 | %2 | %3 | %4 | %5 | %6 | %7 | %8 | SIM_OK |")
                     .arg(i + 1)
                     .arg(MarkdownCell(pVariables.value(i)))
                     .arg(MarkdownCell(parameterNames.value(i)))
                     .arg(MarkdownCell(value))
                     .arg(MarkdownCell(units.value(i)))
                     .arg(MarkdownCell(ranges.value(i)))
                     .arg(enumIndexes.contains(i) ? QStringLiteral("是") : QStringLiteral("否"))
                     .arg(MarkdownCell(confirmationNotes.value(i)));
    }

    return lines.join(QStringLiteral("\n"));
}

bool SaveSimulationDownloadLog(const QString &log,
                               const QString &latestFileName,
                               const QString &historyPrefix,
                               QString *latestFilePath,
                               QString *historyFilePath,
                               QString *error)
{
    QDir dir(QStringLiteral("./process"));
    if(!dir.mkpath(QStringLiteral("download_logs")))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("仿真下载日志目录创建失败：./process/download_logs");
        }
        return false;
    }

    const QString latestPath = dir.filePath(QStringLiteral("download_logs/%1").arg(latestFileName));
    QFile latestFile(latestPath);
    if(!latestFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("仿真下载日志写入失败：%1").arg(latestFile.errorString());
        }
        return false;
    }

    QTextStream latestStream(&latestFile);
    latestStream.setCodec("UTF-8");
    latestStream << log << "\n";
    latestFile.close();

    if(latestFile.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("仿真下载日志写入失败：%1").arg(latestFile.errorString());
        }
        return false;
    }

    const QString stamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"));
    const QString historyPath = dir.filePath(QStringLiteral("download_logs/%1_%2.md").arg(historyPrefix, stamp));
    QFile historyFile(historyPath);
    if(!historyFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("仿真下载历史日志写入失败：%1").arg(historyFile.errorString());
        }
        return false;
    }

    QTextStream historyStream(&historyFile);
    historyStream.setCodec("UTF-8");
    historyStream << log << "\n";
    historyFile.close();

    if(historyFile.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("仿真下载历史日志写入失败：%1").arg(historyFile.errorString());
        }
        return false;
    }

    if(latestFilePath != nullptr)
    {
        *latestFilePath = QFileInfo(latestPath).absoluteFilePath();
    }
    if(historyFilePath != nullptr)
    {
        *historyFilePath = QFileInfo(historyPath).absoluteFilePath();
    }
    return true;
}
bool SaveDownloadPrecheckReport(const QString &report,
                                const QString &latestFileName,
                                const QString &historyPrefix,
                                QString *latestFilePath,
                                QString *historyFilePath,
                                QString *error)
{
    QDir dir(QStringLiteral("./process"));
    if(!dir.mkpath(QStringLiteral("previews")))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("下载前检查报告目录创建失败：./process/previews");
        }
        return false;
    }

    const QString latestPath = dir.filePath(QStringLiteral("previews/%1").arg(latestFileName));
    QFile latestFile(latestPath);
    if(!latestFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("下载前检查报告写入失败：%1").arg(latestFile.errorString());
        }
        return false;
    }

    QTextStream latestStream(&latestFile);
    latestStream.setCodec("UTF-8");
    latestStream << report << "\n";
    latestFile.close();

    if(latestFile.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("下载前检查报告写入失败：%1").arg(latestFile.errorString());
        }
        return false;
    }

    const QString stamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"));
    const QString historyPath = dir.filePath(QStringLiteral("previews/%1_%2.md").arg(historyPrefix, stamp));
    QFile historyFile(historyPath);
    if(!historyFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("下载前检查历史报告写入失败：%1").arg(historyFile.errorString());
        }
        return false;
    }

    QTextStream historyStream(&historyFile);
    historyStream.setCodec("UTF-8");
    historyStream << report << "\n";
    historyFile.close();

    if(historyFile.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("下载前检查历史报告写入失败：%1").arg(historyFile.errorString());
        }
        return false;
    }

    if(latestFilePath != nullptr)
    {
        *latestFilePath = QFileInfo(latestPath).absoluteFilePath();
    }
    if(historyFilePath != nullptr)
    {
        *historyFilePath = QFileInfo(historyPath).absoluteFilePath();
    }
    return true;
}
}
Frm_Offset_Grind_Manual::Frm_Offset_Grind_Manual(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_Offset_Grind_Manual)
{
    ui->setupUi(this);
    m_sysParameter =new QSettings("./system/Parameter.ini",QSettings::IniFormat);

    AddControlList();
    SetPageBackground();

    timer = new QTimer;
    connect(timer,&QTimer::timeout,this,[=](){StateRefresh();});
}

Frm_Offset_Grind_Manual::~Frm_Offset_Grind_Manual()
{
    delete ui;
}

void Frm_Offset_Grind_Manual::SelectButtonSlot(QString btnName)
{
    const QString normalizedBtnName = btnName.trimmed().remove(" ");
    if(normalizedBtnName == QStringLiteral("保存"))
    {
        QString error;
        if(!SaveUiToCurrentProcess(&error))
        {
            emit SendPromptInfo(QStringLiteral("工艺参数保存失败：%1").arg(error));
            return;
        }

        emit SendPromptInfo(QStringLiteral("工艺参数保存成功"));
        return;
    }
    if(normalizedBtnName == QStringLiteral("另存"))
    {
        SaveCurrentProcessAs();
        return;
    }
    if(normalizedBtnName == QStringLiteral("加载"))
    {
        LoadProcessFromFile();
        return;
    }
    if(normalizedBtnName == QStringLiteral("默认"))
    {
        RestoreDefaultProcess();
        return;
    }
    if(normalizedBtnName == QStringLiteral("参数配置") || normalizedBtnName == QStringLiteral("配置文件"))
    {
        OpenParameterConfigDirectory();
        return;
    }
    if(btnName == "手动修磨")
    {
        for (int i = 0; i < lab_ManualGrindAndPolish.size(); i ++)
        {
            lab_ManualGrindAndPolish.at(i)->setEnabled(true);
        }
        for (int i = 0; i < lineEdit_ManualGrindAndPolish.size(); i ++)
        {
            lineEdit_ManualGrindAndPolish.at(i)->setEnabled(true);
        }
        if (!lineEdit_ManualGrindAndPolish.isEmpty())
        {
            lineEdit_ManualGrindAndPolish.at(0)->setFocus();
        }
        m_nModelGrindAndPolish = 1;
    }
    if(btnName == "参数下载")
    {
        if(m_nModelGrindAndPolish == -1)
        {
            emit SendPromptInfo("请先选择修磨方式");
            return;
        }
        if(m_nModelGrindAndPolish == 1)
        {
            const GrindingParameterPreviewRules rules = GrindingParameterPreviewRuleSet::manualRules();
            ShowDownloadPreview(lineEdit_ManualGrindAndPolish,
                                rules.pVariables,
                                rules.parameterNames,
                                rules.units,
                                rules.ranges,
                                rules.confirmationNotes,
                                rules.enumIndexes,
                                rules.nonNegativeIndexes,
                                QStringLiteral("手动修磨"));
            return;
        }
    }
    if(btnName == "返回")
    {
        MainWindow::m_nWidghtIndexLast = MainWindow::m_nWidghtIndexNow;
        MainWindow::m_strWidghtNameNow = "刀偏";
        MainWindow::m_nWidghtIndexNow = 0;
    }
}

void Frm_Offset_Grind_Manual::StateRefresh()
{

}

void Frm_Offset_Grind_Manual::TimeStart()
{
    LoadCurrentProcessToUi();
    timer->start(200);
    qDebug()<<"Offset_Grind_Manual 触发线程开始";
    emit SendPromptInfo("");
}

void Frm_Offset_Grind_Manual::TimeStop()
{
    timer->stop();

    QString error;
    if(!SaveUiToCurrentProcess(&error))
    {
        emit SendPromptInfo(QStringLiteral("工艺参数自动保存失败：%1").arg(error));
    }
    else
    {
        emit SendPromptInfo("");
    }

    qDebug()<<"Offset_Grind_Manual ?????????";
}


void Frm_Offset_Grind_Manual::SetLineEditText(QLineEdit *lineEdit, const QJsonObject &object, const QString &key)
{
    if(lineEdit == nullptr)
    {
        return;
    }

    const QJsonValue value = object.value(key);
    if(value.isDouble())
    {
        lineEdit->setText(QString::number(value.toDouble(), 'f', MainWindow::m_nCurrentPrecision));
        return;
    }

    if(value.isString())
    {
        lineEdit->setText(value.toString());
        return;
    }

    lineEdit->clear();
}

bool Frm_Offset_Grind_Manual::PutLineEditDouble(QJsonObject *object,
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

void Frm_Offset_Grind_Manual::LoadCurrentProcessToUi()
{
    GrindingProcessData data;
    QString error;
    if(!GrindingProcessStore::loadOrCreateCurrent(&data, &error))
    {
        emit SendPromptInfo(QStringLiteral("工艺参数加载失败：%1").arg(error));
        return;
    }

    for(int i = 0; i < lineEdit_ManualGrindAndPolish.size(); ++i)
    {
        SetLineEditText(lineEdit_ManualGrindAndPolish.at(i),
                        data.manualGrinding,
                        QStringLiteral("field%1").arg(i + 1, 2, 10, QLatin1Char('0')));
    }
}

bool Frm_Offset_Grind_Manual::SaveUiToCurrentProcess(QString *error)
{
    GrindingProcessData data;
    if(!GrindingProcessStore::loadOrCreateCurrent(&data, error))
    {
        return false;
    }

    for(int i = 0; i < lineEdit_ManualGrindAndPolish.size(); ++i)
    {
        if(!PutLineEditDouble(&data.manualGrinding,
                              QStringLiteral("field%1").arg(i + 1, 2, 10, QLatin1Char('0')),
                              lineEdit_ManualGrindAndPolish.at(i),
                              error))
        {
            return false;
        }
    }

    data.process.insert(QStringLiteral("name"), QStringLiteral("Manual Grinding Current"));
    return GrindingProcessStore::saveCurrent(data, error);
}

void Frm_Offset_Grind_Manual::SaveCurrentProcessAs()
{
    QString error;
    if(!SaveUiToCurrentProcess(&error))
    {
        emit SendPromptInfo(QStringLiteral("工艺保存失败：%1").arg(error));
        return;
    }

    bool ok = false;
    const QString name = QInputDialog::getText(this,
                                               QStringLiteral("另存工艺"),
                                               QStringLiteral("请输入工艺名称"),
                                               QLineEdit::Normal,
                                               QString(),
                                               &ok);
    if(!ok || name.trimmed().isEmpty())
    {
        return;
    }

    if(!GrindingProcessStore::saveCurrentAs(name, &error))
    {
        emit SendPromptInfo(QStringLiteral("工艺另存失败：%1").arg(error));
        return;
    }

    emit SendPromptInfo(QStringLiteral("工艺另存成功：%1").arg(GrindingProcessStore::normalizeFileName(name)));
}

void Frm_Offset_Grind_Manual::LoadProcessFromFile()
{
    QString error;
    QStringList files;
    if(!GrindingProcessStore::listProcessFiles(&files, GrindingProcessStore::partsDir(), &error))
    {
        emit SendPromptInfo(QStringLiteral("工艺加载失败：%1").arg(error));
        return;
    }
    if(files.isEmpty())
    {
        emit SendPromptInfo(QStringLiteral("没有可加载的工艺文件"));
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
        emit SendPromptInfo(QStringLiteral("工艺加载失败：%1").arg(error));
        return;
    }

    LoadCurrentProcessToUi();
    emit SendPromptInfo(QStringLiteral("工艺加载成功：%1").arg(fileName));
}

void Frm_Offset_Grind_Manual::RestoreDefaultProcess()
{
    if(QMessageBox::question(this,
                             QStringLiteral("恢复默认"),
                             QStringLiteral("是否恢复默认工艺参数？"))
        != QMessageBox::Yes)
    {
        return;
    }

    QString error;
    if(!GrindingProcessStore::restoreCurrentFromDefault(&error))
    {
        emit SendPromptInfo(QStringLiteral("默认工艺恢复失败：%1").arg(error));
        return;
    }

    LoadCurrentProcessToUi();
    emit SendPromptInfo(QStringLiteral("默认工艺恢复成功"));
}

void Frm_Offset_Grind_Manual::OpenParameterConfigDirectory()
{
    QDir dir(QStringLiteral("./process"));
    if(!dir.exists() && !dir.mkpath(QStringLiteral(".")))
    {
        const QString message = QStringLiteral("参数配置目录创建失败：./process");
        emit SendPromptInfo(message);
        QMessageBox::warning(this, QStringLiteral("参数配置"), message);
        return;
    }

    const QString configPath = QFileInfo(dir.filePath(QStringLiteral("grinding_parameter_limits.json"))).absoluteFilePath();
    const QString dirPath = QFileInfo(configPath).absolutePath();
    if(!QDesktopServices::openUrl(QUrl::fromLocalFile(dirPath)))
    {
        const QString message = QStringLiteral("参数配置目录打开失败：%1").arg(dirPath);
        emit SendPromptInfo(message);
        QMessageBox::warning(this, QStringLiteral("参数配置"), message);
        return;
    }

    const QString configStatus = GrindingParameterPreviewRuleSet::reviewConfigStatusMessage();
    if(!configStatus.isEmpty())
    {
        const QString message = QStringLiteral("%1\n\n参数配置目录已打开：%2").arg(configStatus, dirPath);
        emit SendPromptInfo(configStatus);
        QMessageBox::warning(this, QStringLiteral("参数配置"), message);
        return;
    }

    emit SendPromptInfo(QStringLiteral("参数配置目录已打开：%1；配置文件：%2；JSON 格式正常").arg(dirPath, configPath));
}
bool Frm_Offset_Grind_Manual::ShowDownloadPreview(const QList<QLineEdit*> &lineEdits,
                                                  const QStringList &pVariables,
                                                  const QStringList &parameterNames,
                                                  const QStringList &units,
                                                  const QStringList &ranges,
                                                  const QStringList &confirmationNotes,
                                                  const QSet<int> &enumIndexes,
                                                  const QSet<int> &nonNegativeIndexes,
                                                  const QString &modeName)
{
    QString preview;
    QString error;
    if(!SaveUiToCurrentProcess(&error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("参数下载预览"), error);
        return false;
    }

    const DownloadPrecheckResult precheckResult = BuildDownloadPrecheckResult(lineEdits, pVariables, parameterNames, units, ranges, confirmationNotes, enumIndexes, nonNegativeIndexes);
    const QString precheckReport = BuildDownloadPrecheckReport(precheckResult, modeName);
    QString precheckReportPath;
    QString precheckHistoryReportPath;
    QString precheckError;
    if(!SaveDownloadPrecheckReport(precheckReport,
                                   QStringLiteral("latest_manual_grinding_download_check.md"),
                                   QStringLiteral("manual_grinding_download_check"),
                                   &precheckReportPath,
                                   &precheckHistoryReportPath,
                                   &precheckError))
    {
        emit SendPromptInfo(QStringLiteral("下载前检查报告生成失败：%1").arg(precheckError));
    }

    if(precheckResult.hasFailure())
    {
        const QString message = QStringLiteral("下载前检查不通过，已停止生成参数下载预览。\n检查结论：%1\n检查报告：%2")
            .arg(precheckResult.summary(), precheckReportPath.isEmpty() ? QStringLiteral("未生成") : precheckReportPath);
        emit SendPromptInfo(message);
        QMessageBox::warning(this, QStringLiteral("参数下载预览"), message);
        return false;
    }

    if(!BuildDownloadPreview(lineEdits, pVariables, parameterNames, units, ranges, confirmationNotes, enumIndexes, nonNegativeIndexes, modeName, &preview, &error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("参数下载预览"), error);
        return false;
    }

    QString filePath;
    QString historyFilePath;
    if(!SaveDownloadPreview(preview, &filePath, &historyFilePath, &error))
    {
        emit SendPromptInfo(error);
        QMessageBox::warning(this, QStringLiteral("参数下载预览"), error);
        return false;
    }

    QString reviewTable;
    QString reviewTablePath;
    QString reviewError;
    if(BuildDownloadReviewTable(lineEdits, pVariables, parameterNames, units, ranges, confirmationNotes, enumIndexes, modeName, &reviewTable, &reviewError))
    {
        if(!SaveDownloadReviewTable(reviewTable, QStringLiteral("previews/latest_manual_grinding_parameter_review_table.md"), &reviewTablePath, &reviewError))
        {
            emit SendPromptInfo(QStringLiteral("参数核对表导出失败：%1").arg(reviewError));
        }
    }
    else
    {
        emit SendPromptInfo(QStringLiteral("参数核对表生成失败：%1").arg(reviewError));
    }
    QString simulationLogPath;
    QString simulationHistoryLogPath;
    QString simulationError;
    const QString simulationLog = BuildSimulationDownloadLog(lineEdits,
                                                             pVariables,
                                                             parameterNames,
                                                             units,
                                                             ranges,
                                                             confirmationNotes,
                                                             enumIndexes,
                                                             modeName,
                                                             precheckResult);
    if(!SaveSimulationDownloadLog(simulationLog,
                                  QStringLiteral("latest_manual_grinding_download_simulation.md"),
                                  QStringLiteral("manual_grinding_download_simulation"),
                                  &simulationLogPath,
                                  &simulationHistoryLogPath,
                                  &simulationError))
    {
        emit SendPromptInfo(QStringLiteral("仿真下载日志生成失败：%1").arg(simulationError));
    }

    const QString reviewTablePathForMessage = reviewTablePath.isEmpty() ? QStringLiteral("未生成") : reviewTablePath;
    const QString simulationLogPathForMessage = simulationLogPath.isEmpty() ? QStringLiteral("未生成") : simulationLogPath;
    const QString configStatus = GrindingParameterPreviewRuleSet::reviewConfigStatusMessage();
    const QString configMessage = configStatus.isEmpty()
        ? QStringLiteral("参数配置文件：JSON 格式正常")
        : configStatus;

    QMessageBox::information(this,
                             QStringLiteral("参数下载预览"),
                             QStringLiteral("%1 参数下载预览已生成。\n参数数量：%2 项\n上机前检查：%3\n检查报告：%4\n最近预览文件：%5\n历史留存文件：%6\n参数核对表：%7\n仿真下载日志：%8\n%9\n\n完整内容请查看预览文件。\n注意：本阶段只生成预览，未下发控制器。")
                                 .arg(modeName)
                                 .arg(pVariables.length())
                                 .arg(precheckResult.summary())
                                 .arg(precheckReportPath.isEmpty() ? QStringLiteral("未生成") : precheckReportPath)
                                 .arg(filePath)
                                 .arg(historyFilePath)
                                 .arg(reviewTablePathForMessage)
                                 .arg(simulationLogPathForMessage)
                                 .arg(configMessage));
    emit SendPromptInfo(QStringLiteral("参数下载预览已生成，未下发控制器。上机前检查：%1；检查报告：%2；最近文件：%3；历史文件：%4；核对表：%5；仿真日志：%6；%7")
                            .arg(precheckResult.summary(),
                                 precheckReportPath.isEmpty() ? QStringLiteral("未生成") : precheckReportPath,
                                 filePath,
                                 historyFilePath,
                                 reviewTablePathForMessage,
                                 simulationLogPathForMessage,
                                 configMessage));

    const QString previewDir = QFileInfo(filePath).absolutePath();
    if(QMessageBox::question(this,
                             QStringLiteral("参数下载预览"),
                             QStringLiteral("是否打开预览文件所在目录？\n%1").arg(previewDir))
        == QMessageBox::Yes)
    {
        if(!QDesktopServices::openUrl(QUrl::fromLocalFile(previewDir)))
        {
            emit SendPromptInfo(QStringLiteral("预览目录打开失败：%1").arg(previewDir));
        }
    }

    return true;
}


bool Frm_Offset_Grind_Manual::BuildDownloadPreview(const QList<QLineEdit*> &lineEdits,
                                                   const QStringList &pVariables,
                                                   const QStringList &parameterNames,
                                                   const QStringList &units,
                                                   const QStringList &ranges,
                                                   const QStringList &confirmationNotes,
                                                   const QSet<int> &enumIndexes,
                                                   const QSet<int> &nonNegativeIndexes,
                                                   const QString &modeName,
                                                   QString *preview,
                                                   QString *error) const
{
    if(preview == nullptr)
    {
        return false;
    }
    preview->clear();

    if(lineEdits.length() != pVariables.length())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：输入框数量 %1 与 P 变量数量 %2 不一致")
                .arg(lineEdits.length())
                .arg(pVariables.length());
        }
        return false;
    }
    if(parameterNames.length() != pVariables.length())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：参数名称数量 %1 与 P 变量数量 %2 不一致")
                .arg(parameterNames.length())
                .arg(pVariables.length());
        }
        return false;
    }
    if(units.length() != pVariables.length()
        || ranges.length() != pVariables.length()
        || confirmationNotes.length() != pVariables.length())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：核对字段数量与 P 变量数量不一致");
        }
        return false;
    }

    QStringList lines;
    lines << QStringLiteral("# %1 参数下载预览").arg(modeName);
    lines << QStringLiteral("# 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("# 说明：本文件只用于预览，未下发控制器。");
    lines << QStringLiteral("# 格式按 CQ8 待核对方向生成：P变量 = 值。");
    lines << QStringLiteral("# 基础校验：直径、长度、转速、进给、修整量等普通量不允许为负数；坐标类暂允许负数。");
    lines << QString();

    for(int i = 0; i < lineEdits.length(); ++i)
    {
        if(lineEdits.at(i) == nullptr)
        {
            if(error != nullptr)
            {
                *error = QStringLiteral("修磨参数内部错误：第 %1 个输入框为空").arg(i + 1);
            }
            return false;
        }

        QString value = lineEdits.at(i)->text().trimmed();
        if(value.isEmpty())
        {
            value = QStringLiteral("0");
        }

        QString suffix;
        if(enumIndexes.contains(i))
        {
            suffix = QStringLiteral("    ; %1；单位=%2；范围=%3；确认=%4")
                         .arg(parameterNames.at(i), units.at(i), ranges.at(i), confirmationNotes.at(i));
        }
        else
        {
            bool ok = false;
            const double numericValue = value.toDouble(&ok);
            if(!ok)
            {
                if(error != nullptr)
                {
                    *error = QStringLiteral("参数无效：%1 对应第 %2 个输入框，当前值不是数字：%3")
                        .arg(pVariables.at(i))
                        .arg(i + 1)
                        .arg(value);
                }
                return false;
            }

            if(nonNegativeIndexes.contains(i) && numericValue < 0.0)
            {
                if(error != nullptr)
                {
                    *error = QStringLiteral("参数超出基础范围：%1 对应第 %2 个输入框，不允许为负数：%3")
                        .arg(pVariables.at(i))
                        .arg(i + 1)
                        .arg(value);
                }
                return false;
            }
        }

        if(suffix.isEmpty())
        {
            suffix = QStringLiteral("    ; %1；单位=%2；范围=%3；确认=%4")
                         .arg(parameterNames.at(i), units.at(i), ranges.at(i), confirmationNotes.at(i));
        }

        lines << QStringLiteral("%1 = %2%3").arg(pVariables.at(i), value, suffix);
    }

    *preview = lines.join(QStringLiteral("\n"));
    return true;
}

bool Frm_Offset_Grind_Manual::SaveDownloadPreview(const QString &preview,
                                                  QString *filePath,
                                                  QString *historyFilePath,
                                                  QString *error) const
{
    QDir dir(QStringLiteral("./process"));
    if(!dir.mkpath(QStringLiteral("previews")))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数下载预览目录创建失败：./process/previews");
        }
        return false;
    }

    const QString path = dir.filePath(QStringLiteral("previews/latest_manual_grinding_parameter_download_preview.txt"));
    QFile file(path);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数下载预览文件写入失败：%1").arg(file.errorString());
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
            *error = QStringLiteral("参数下载预览文件写入失败：%1").arg(file.errorString());
        }
        return false;
    }

    const QString historyPath = dir.filePath(QStringLiteral("previews/manual_grinding_parameter_download_preview_%1.txt")
                                             .arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"))));
    QFile historyFile(historyPath);
    if(!historyFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("参数下载历史预览文件写入失败：%1").arg(historyFile.errorString());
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
            *error = QStringLiteral("参数下载历史预览文件写入失败：%1").arg(historyFile.errorString());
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

void Frm_Offset_Grind_Manual::AddControlList()
{

    lab_ManualGrindAndPolish << ui->label_34 << ui->label_35 << ui->label_36 << ui->label_37 << ui->label_38 << ui->label_39 << ui->label_40 << ui->label_41 << ui->label_42
                             << ui->label_43 << ui->label_44 << ui->label_45 << ui->label_46 << ui->label_47 << ui->label_48 << ui->label_49 << ui->label_50 << ui->label_51
                             << ui->label_52 << ui->label_53 << ui->label_54 << ui->label_55 << ui->label_56 << ui->label_57 << ui->label_58 << ui->label_59 << ui->label_60
                             << ui->label_61 << ui->label_62 << ui->label_63 << ui->label_64 << ui->label_65 << ui->label_66 << ui->label_67 << ui->label_68 << ui->label_69;

    lineEdit_ManualGrindAndPolish << ui->lineEdit_34 << ui->lineEdit_35 << ui->lineEdit_36 << ui->lineEdit_37 << ui->lineEdit_38 << ui->lineEdit_39 << ui->lineEdit_40
                                  << ui->lineEdit_41 << ui->lineEdit_42 << ui->lineEdit_43 << ui->lineEdit_44 << ui->lineEdit_45 << ui->lineEdit_46 << ui->lineEdit_47
                                  << ui->lineEdit_48 << ui->lineEdit_49 << ui->lineEdit_50 << ui->lineEdit_51 << ui->lineEdit_52 << ui->lineEdit_53 << ui->lineEdit_54
                                  << ui->lineEdit_55 << ui->lineEdit_56 << ui->lineEdit_57 << ui->lineEdit_58 << ui->lineEdit_59 << ui->lineEdit_60 << ui->lineEdit_61
                                  << ui->lineEdit_62 << ui->lineEdit_63 << ui->lineEdit_64 << ui->lineEdit_65 << ui->lineEdit_66 << ui->lineEdit_67 << ui->lineEdit_68
                                  << ui->lineEdit_69;
}

void Frm_Offset_Grind_Manual::SetPageBackground()  //设置页面背景
{
    m_sysParameter->beginGroup("system");
    QString subPageGroundColor = m_sysParameter->value("subPageGroundColor").toString();
    QString titleBarGroundColor = m_sysParameter->value("titleBarGroundColor").toString();
    QString fontColor = m_sysParameter->value("fontColor").toString();
    QString fontName = m_sysParameter->value("fontName").toString();
    QString fontLargeColor = m_sysParameter->value("fontLargeColor").toString();
    int fontMinor = m_sysParameter->value("fontMinor").toInt();
    int fontMedium = m_sysParameter->value("fontMedium").toInt();
    int fontLarge = m_sysParameter->value("fontLarge").toInt();
    QString spliteColor = m_sysParameter->value("spliteColor").toString();
    m_sysParameter->endGroup();

    //设置背景
    QString subPageStyle = QString("background-color: %1;").arg(subPageGroundColor);
    QString spliteStyle =  QString("background-color: %1;").arg(spliteColor);
    QString titleBarStyle = QString("color: %1; font-family: %2; font-size: %3pt; background-color:%4;")\
                                    .arg(fontColor).arg(fontName).arg(fontMedium).arg(titleBarGroundColor);

    QString largeFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                    .arg(fontLargeColor).arg(fontName).arg(fontLarge);

    QString mediumFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;text-align: center;")\
                                    .arg(fontLargeColor).arg(fontName).arg(fontMedium);

    QString minorFontStyle = QString("color: %1; font-family: %2; font-size: %3pt;")\
                                    .arg(fontLargeColor).arg(fontName).arg(fontMinor);

    this->setStyleSheet(subPageStyle);


    for (int i = 0; i < lab_ManualGrindAndPolish.size(); i ++)
    {
        lab_ManualGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lab_ManualGrindAndPolish.at(i)->setEnabled(false);
    }

    for (int i = 0; i < lineEdit_ManualGrindAndPolish.size(); i ++)
    {
        lineEdit_ManualGrindAndPolish.at(i)->setStyleSheet(minorFontStyle);
        lineEdit_ManualGrindAndPolish.at(i)->setAlignment(Qt::AlignCenter);
        lineEdit_ManualGrindAndPolish.at(i)->setEnabled(false);
    }

    ui->groupBox_3->setStyleSheet(minorFontStyle);
    ui->groupBox_4->setStyleSheet(minorFontStyle);
    ui->groupBox_5->setStyleSheet(minorFontStyle);
    ui->groupBox_6->setStyleSheet(minorFontStyle);
    ui->groupBox_7->setStyleSheet(minorFontStyle);
    ui->groupBox_8->setStyleSheet(minorFontStyle);
    ui->groupBox_9->setStyleSheet(minorFontStyle);


}














