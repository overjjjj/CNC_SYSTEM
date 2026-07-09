#include "grindingdownloadtask.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLineEdit>
#include <QTextStream>

namespace
{
QString GrindingDownloadMarkdownCell(QString value)
{
    value.replace(QStringLiteral("|"), QStringLiteral("\\|"));
    value.replace(QStringLiteral("\r\n"), QStringLiteral("<br>"));
    value.replace(QStringLiteral("\n"), QStringLiteral("<br>"));
    return value;
}
}

bool BuildGrindingDownloadParameterItems(const QList<QLineEdit*> &lineEdits,
                                         const QStringList &pVariables,
                                         const QStringList &parameterNames,
                                         const QStringList &units,
                                         const QStringList &ranges,
                                         const QStringList &confirmationNotes,
                                         const QSet<int> &enumIndexes,
                                         const QSet<int> &nonNegativeIndexes,
                                         QList<GrindingDownloadParameterItem> *items,
                                         QString *error)
{
    if(items == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：参数任务对象为空");
        }
        return false;
    }
    items->clear();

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

        GrindingDownloadParameterItem item;
        item.index = i;
        item.pVariable = pVariables.at(i);
        item.parameterName = parameterNames.at(i);
        item.value = lineEdits.at(i)->text().trimmed();
        item.wasEmptyInput = item.value.isEmpty();
        if(item.value.isEmpty())
        {
            item.value = QStringLiteral("0");
        }
        item.unit = units.at(i);
        item.range = ranges.at(i);
        item.confirmationNote = confirmationNotes.at(i);
        item.isEnum = enumIndexes.contains(i);
        item.requiresNonNegative = nonNegativeIndexes.contains(i);
        items->append(item);
    }

    return true;
}

bool BuildGrindingDownloadPreviewText(const QList<GrindingDownloadParameterItem> &items,
                                      const QString &modeName,
                                      QString *preview,
                                      QString *error)
{
    if(preview == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：预览输出对象为空");
        }
        return false;
    }
    preview->clear();

    QStringList lines;
    lines << QStringLiteral("# %1 参数下载预览").arg(modeName);
    lines << QStringLiteral("# 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("# 说明：本文件只用于预览，未下发控制器。");
    lines << QStringLiteral("# 格式按 CQ8 待核对方向生成：P变量 = 值。");
    lines << QStringLiteral("# 基础校验：直径、长度、转速、进给、修整量等普通量不允许为负数；坐标类暂允许负数。");
    lines << QString();

    for(int i = 0; i < items.length(); ++i)
    {
        const GrindingDownloadParameterItem &item = items.at(i);
        const QString value = item.value;

        QString suffix;
        if(item.isEnum)
        {
            suffix = QStringLiteral("    ; %1；单位=%2；范围=%3；确认=%4")
                         .arg(item.parameterName, item.unit, item.range, item.confirmationNote);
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
                        .arg(item.pVariable)
                        .arg(item.index + 1)
                        .arg(value);
                }
                return false;
            }

            if(item.requiresNonNegative && numericValue < 0.0)
            {
                if(error != nullptr)
                {
                    *error = QStringLiteral("参数超出基础范围：%1 对应第 %2 个输入框，不允许为负数：%3")
                        .arg(item.pVariable)
                        .arg(item.index + 1)
                        .arg(value);
                }
                return false;
            }
        }

        if(suffix.isEmpty())
        {
            suffix = QStringLiteral("    ; %1；单位=%2；范围=%3；确认=%4")
                         .arg(item.parameterName, item.unit, item.range, item.confirmationNote);
        }

        lines << QStringLiteral("%1 = %2%3").arg(item.pVariable, value, suffix);
    }

    *preview = lines.join(QStringLiteral("\n"));
    return true;
}

bool BuildGrindingDownloadParameterSpecTable(const QList<GrindingDownloadParameterItem> &items,
                                             const QString &modeName,
                                             QString *specTable,
                                             QString *error)
{
    if(specTable == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：规格表输出对象为空");
        }
        return false;
    }
    specTable->clear();

    QStringList lines;
    lines << QStringLiteral("# %1 参数规格表").arg(modeName);
    lines << QString();
    lines << QStringLiteral("- 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("- 参数数量：%1").arg(items.length());
    lines << QStringLiteral("- 说明：本表用于上机前参数核对和双方确认，不触发 CQ8、PLC 或实机动作。");
    lines << QString();
    lines << QStringLiteral("| 序号 | P 变量 | 参数名 | 当前值 | 单位 | 范围 | 是否枚举 | 是否非负 | 空值按 0 | 确认备注 |");
    lines << QStringLiteral("|---:|---|---|---|---|---|---|---|---|---|");

    for(int i = 0; i < items.length(); ++i)
    {
        const GrindingDownloadParameterItem &item = items.at(i);
        lines << QStringLiteral("| %1 | %2 | %3 | %4 | %5 | %6 | %7 | %8 | %9 | %10 |")
                     .arg(item.index + 1)
                     .arg(GrindingDownloadMarkdownCell(item.pVariable))
                     .arg(GrindingDownloadMarkdownCell(item.parameterName))
                     .arg(GrindingDownloadMarkdownCell(item.value))
                     .arg(GrindingDownloadMarkdownCell(item.unit))
                     .arg(GrindingDownloadMarkdownCell(item.range))
                     .arg(item.isEnum ? QStringLiteral("是") : QStringLiteral("否"))
                     .arg(item.requiresNonNegative ? QStringLiteral("是") : QStringLiteral("否"))
                     .arg(item.wasEmptyInput ? QStringLiteral("是") : QStringLiteral("否"))
                     .arg(GrindingDownloadMarkdownCell(item.confirmationNote));
    }

    *specTable = lines.join(QStringLiteral("\n"));
    return true;
}

bool BuildGrindingDownloadSimulationResults(const QList<GrindingDownloadParameterItem> &items,
                                            QList<GrindingDownloadResultItem> *results,
                                            QString *error)
{
    if(results == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：仿真结果输出对象为空");
        }
        return false;
    }
    results->clear();

    for(int i = 0; i < items.length(); ++i)
    {
        const GrindingDownloadParameterItem &item = items.at(i);

        GrindingDownloadResultItem result;
        result.index = item.index;
        result.pVariable = item.pVariable;
        result.parameterName = item.parameterName;
        result.value = item.value;
        result.unit = item.unit;
        result.range = item.range;
        result.confirmationNote = item.confirmationNote;
        result.isEnum = item.isEnum;
        result.status = QStringLiteral("SIM_OK");
        result.message = QStringLiteral("本地仿真通过，未下发控制器");
        result.elapsedMs = 0;
        results->append(result);
    }

    return true;
}

bool BuildGrindingDownloadSimulationLog(const QList<GrindingDownloadResultItem> &results,
                                        const QString &modeName,
                                        const QString &downloadModeName,
                                        const QString &precheckSummary,
                                        QString *log,
                                        QString *error)
{
    if(log == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：仿真日志输出对象为空");
        }
        return false;
    }
    log->clear();

    QStringList lines;
    lines << QStringLiteral("# %1 仿真下载日志").arg(modeName);
    lines << QString();
    lines << QStringLiteral("- 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("- 当前下载模式：%1").arg(downloadModeName);
    lines << QStringLiteral("- 仿真执行结果：SIM_OK");
    lines << QStringLiteral("- 检查结论：%1").arg(precheckSummary);
    lines << QStringLiteral("- 注意：本日志为本地仿真记录，不向 CQ8、PLC 或实机发送数据。");
    lines << QString();
    lines << QStringLiteral("| 序号 | P 变量 | 参数名 | 仿真值 | 单位 | 范围 | 是否枚举 | 确认备注 | 仿真结果 | 耗时(ms) | 结果说明 |");
    lines << QStringLiteral("|---:|---|---|---|---|---|---|---|---|---:|---|");

    for(int i = 0; i < results.length(); ++i)
    {
        const GrindingDownloadResultItem &result = results.at(i);

        lines << QStringLiteral("| %1 | %2 | %3 | %4 | %5 | %6 | %7 | %8 | %9 | %10 | %11 |")
                     .arg(result.index + 1)
                     .arg(GrindingDownloadMarkdownCell(result.pVariable))
                     .arg(GrindingDownloadMarkdownCell(result.parameterName))
                     .arg(GrindingDownloadMarkdownCell(result.value))
                     .arg(GrindingDownloadMarkdownCell(result.unit))
                     .arg(GrindingDownloadMarkdownCell(result.range))
                     .arg(result.isEnum ? QStringLiteral("是") : QStringLiteral("否"))
                     .arg(GrindingDownloadMarkdownCell(result.confirmationNote))
                     .arg(GrindingDownloadMarkdownCell(result.status))
                     .arg(result.elapsedMs)
                     .arg(GrindingDownloadMarkdownCell(result.message));
    }

    *log = lines.join(QStringLiteral("\n"));
    return true;
}

bool SaveGrindingDownloadPreviewText(const QString &preview,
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
            *error = QStringLiteral("参数下载预览目录创建失败：./process/previews");
        }
        return false;
    }

    const QString path = dir.filePath(QStringLiteral("previews/%1").arg(latestFileName));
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

    const QString historyPath = dir.filePath(QStringLiteral("previews/%1_%2.txt")
                                             .arg(historyPrefix,
                                                  QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"))));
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

    if(latestFilePath != nullptr)
    {
        *latestFilePath = QFileInfo(path).absoluteFilePath();
    }
    if(historyFilePath != nullptr)
    {
        *historyFilePath = QFileInfo(historyPath).absoluteFilePath();
    }
    return true;
}

bool SaveGrindingDownloadMarkdownHistory(const QString &content,
                                         const QString &subDirName,
                                         const QString &latestFileName,
                                         const QString &historyPrefix,
                                         const QString &directoryError,
                                         const QString &latestFileError,
                                         const QString &historyFileError,
                                         QString *latestFilePath,
                                         QString *historyFilePath,
                                         QString *error)
{
    QDir dir(QStringLiteral("./process"));
    if(!dir.mkpath(subDirName))
    {
        if(error != nullptr)
        {
            *error = directoryError;
        }
        return false;
    }

    const QString latestPath = dir.filePath(QStringLiteral("%1/%2").arg(subDirName, latestFileName));
    QFile latestFile(latestPath);
    if(!latestFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("%1：%2").arg(latestFileError, latestFile.errorString());
        }
        return false;
    }

    QTextStream latestStream(&latestFile);
    latestStream.setCodec("UTF-8");
    latestStream << content << "\n";
    latestFile.close();

    if(latestFile.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("%1：%2").arg(latestFileError, latestFile.errorString());
        }
        return false;
    }

    const QString stamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"));
    const QString historyPath = dir.filePath(QStringLiteral("%1/%2_%3.md").arg(subDirName, historyPrefix, stamp));
    QFile historyFile(historyPath);
    if(!historyFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("%1：%2").arg(historyFileError, historyFile.errorString());
        }
        return false;
    }

    QTextStream historyStream(&historyFile);
    historyStream.setCodec("UTF-8");
    historyStream << content << "\n";
    historyFile.close();

    if(historyFile.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("%1：%2").arg(historyFileError, historyFile.errorString());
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
