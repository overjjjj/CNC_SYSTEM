#include "grindingdownloadtask.h"
#include "grindingparameterpreviewrules.h"

#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLineEdit>
#include <QMessageBox>
#include <QTextStream>
#include <QUrl>

namespace
{
QString GrindingDownloadMarkdownCell(QString value)
{
    value.replace(QStringLiteral("|"), QStringLiteral("\\|"));
    value.replace(QStringLiteral("\r\n"), QStringLiteral("<br>"));
    value.replace(QStringLiteral("\n"), QStringLiteral("<br>"));
    return value;
}

QString GrindingDownloadPathOrMissing(const QString &path)
{
    return path.isEmpty() ? QStringLiteral("未生成") : path;
}
}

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

bool BuildGrindingDownloadReviewTable(const QList<QLineEdit*> &lineEdits,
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
                     .arg(GrindingDownloadMarkdownCell(parameterNames.at(i)))
                     .arg(GrindingDownloadMarkdownCell(pVariables.at(i)))
                     .arg(GrindingDownloadMarkdownCell(controlName))
                     .arg(GrindingDownloadMarkdownCell(units.at(i)))
                     .arg(GrindingDownloadMarkdownCell(ranges.at(i)))
                     .arg(enumIndexes.contains(i) ? QStringLiteral("是") : QStringLiteral("否"))
                     .arg(GrindingDownloadMarkdownCell(confirmationNotes.at(i)));
    }

    *reviewTable = lines.join(QStringLiteral("\n"));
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

namespace
{
void AppendGrindingDownloadCheckItems(QStringList *lines, const QString &title, const QStringList &items)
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

bool ValidateGrindingConfiguredRange(const QString &rangeText, double value, QString *error)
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

QStringList ParseGrindingEnumOptionValues(const QString &confirmationText)
{
    const QString marker = QStringLiteral("枚举=");
    const int markerIndex = confirmationText.indexOf(marker);
    if(markerIndex < 0)
    {
        return QStringList();
    }

    const QString optionsText = confirmationText.mid(markerIndex + marker.length()).trimmed();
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

    return values;
}

bool ValidateGrindingConfiguredEnumValue(const QString &confirmationText, const QString &value, QStringList *allowedValues)
{
    const QStringList values = ParseGrindingEnumOptionValues(confirmationText);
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
}

bool BuildGrindingDownloadPrecheckReport(const GrindingDownloadPrecheckResult &result,
                                         const QString &modeName,
                                         const QString &downloadModeName,
                                         QString *report,
                                         QString *error)
{
    if(report == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：下载前检查报告输出对象为空");
        }
        return false;
    }
    report->clear();

    QStringList lines;
    lines << QStringLiteral("# %1 下载前检查报告").arg(modeName);
    lines << QString();
    lines << QStringLiteral("- 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("- 下载模式：%1").arg(downloadModeName);
    lines << QStringLiteral("- 检查结论：%1").arg(result.summary());
    lines << QStringLiteral("- 注意：本报告只用于上机前本地检查，当前不会下发 CQ8、PLC 或实机。");

    AppendGrindingDownloadCheckItems(&lines, QStringLiteral("失败项"), result.failedItems);
    AppendGrindingDownloadCheckItems(&lines, QStringLiteral("警告项"), result.warningItems);
    AppendGrindingDownloadCheckItems(&lines, QStringLiteral("通过项"), result.passedItems);

    *report = lines.join(QStringLiteral("\n"));
    return true;
}

GrindingDownloadPrecheckResult BuildGrindingDownloadPrecheckResult(const QList<QLineEdit*> &lineEdits,
                                                                   const QStringList &pVariables,
                                                                   const QStringList &parameterNames,
                                                                   const QStringList &units,
                                                                   const QStringList &ranges,
                                                                   const QStringList &confirmationNotes,
                                                                   const QSet<int> &enumIndexes,
                                                                   const QSet<int> &nonNegativeIndexes,
                                                                   const QString &downloadSafetyText,
                                                                   bool realDownloadBlocked)
{
    GrindingDownloadPrecheckResult result;
    result.passedItems << downloadSafetyText;
    if(realDownloadBlocked)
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

    QList<GrindingDownloadParameterItem> items;
    QString itemError;
    if(!BuildGrindingDownloadParameterItems(lineEdits,
                                            pVariables,
                                            parameterNames,
                                            units,
                                            ranges,
                                            confirmationNotes,
                                            enumIndexes,
                                            nonNegativeIndexes,
                                            &items,
                                            &itemError))
    {
        result.failedItems << itemError;
    }

    const int count = items.length();
    int emptyValueCount = 0;
    int pendingRangeCount = 0;
    int pendingEnumCount = 0;

    for(int i = 0; i < count; ++i)
    {
        const GrindingDownloadParameterItem &item = items.at(i);
        const QString value = item.value;
        if(item.wasEmptyInput)
        {
            ++emptyValueCount;
        }

        if(item.range.contains(QStringLiteral("待现场确认")))
        {
            ++pendingRangeCount;
        }

        if(item.isEnum)
        {
            if(item.confirmationNote.contains(QStringLiteral("待确认")))
            {
                ++pendingEnumCount;
            }
            if(!item.confirmationNote.isEmpty())
            {
                QStringList allowedEnumValues;
                if(!ValidateGrindingConfiguredEnumValue(item.confirmationNote, value, &allowedEnumValues))
                {
                    result.failedItems << QStringLiteral("枚举参数非法：%1 对应第 %2 个输入框，当前值 %3，不在允许值 %4 内")
                        .arg(item.pVariable)
                        .arg(item.index + 1)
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
                .arg(item.pVariable)
                .arg(item.index + 1)
                .arg(value);
            continue;
        }

        if(item.requiresNonNegative && numericValue < 0.0)
        {
            result.failedItems << QStringLiteral("参数超出基础范围：%1 对应第 %2 个输入框，不允许为负数：%3")
                .arg(item.pVariable)
                .arg(item.index + 1)
                .arg(value);
        }

        if(!item.range.isEmpty())
        {
            QString rangeError;
            if(!ValidateGrindingConfiguredRange(item.range, numericValue, &rangeError))
            {
                result.failedItems << QStringLiteral("参数超出配置范围：%1 对应第 %2 个输入框，当前值 %3，范围 %4，%5")
                    .arg(item.pVariable)
                    .arg(item.index + 1)
                    .arg(value)
                    .arg(item.range)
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

bool BuildGrindingDownloadSummaryIndex(const QString &modeName,
                                       int parameterCount,
                                       const QString &downloadModeName,
                                       const QString &precheckSummary,
                                       const QString &configMessage,
                                       const QString &latestPreviewPath,
                                       const QString &historyPreviewPath,
                                       const QString &precheckReportPath,
                                       const QString &precheckHistoryReportPath,
                                       const QString &reviewTablePath,
                                       const QString &specTablePath,
                                       const QString &specHistoryTablePath,
                                       const QString &simulationLogPath,
                                       const QString &simulationHistoryLogPath,
                                       QString *summary,
                                       QString *error)
{
    if(summary == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("修磨参数内部错误：汇总索引输出对象为空");
        }
        return false;
    }
    summary->clear();

    QStringList lines;
    lines << QStringLiteral("# %1 参数下载汇总索引").arg(modeName);
    lines << QString();
    lines << QStringLiteral("- 生成时间：%1").arg(QDateTime::currentDateTime().toString(Qt::ISODate));
    lines << QStringLiteral("- 下载模式：%1").arg(downloadModeName);
    lines << QStringLiteral("- 参数数量：%1").arg(parameterCount);
    lines << QStringLiteral("- 检查结论：%1").arg(precheckSummary);
    lines << QStringLiteral("- 配置状态：%1").arg(configMessage);
    lines << QStringLiteral("- 当前结论：仅完成本地预览、检查、规格核对和仿真日志生成；未下发控制器。");
    lines << QString();
    lines << QStringLiteral("## 输出文件");
    lines << QString();
    lines << QStringLiteral("| 类型 | 文件 |");
    lines << QStringLiteral("|---|---|");
    lines << QStringLiteral("| 最近预览文件 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(latestPreviewPath)));
    lines << QStringLiteral("| 历史预览文件 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(historyPreviewPath)));
    lines << QStringLiteral("| 下载前检查报告 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(precheckReportPath)));
    lines << QStringLiteral("| 下载前检查历史报告 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(precheckHistoryReportPath)));
    lines << QStringLiteral("| 参数核对表 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(reviewTablePath)));
    lines << QStringLiteral("| 参数规格表 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(specTablePath)));
    lines << QStringLiteral("| 参数规格历史表 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(specHistoryTablePath)));
    lines << QStringLiteral("| 仿真下载日志 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(simulationLogPath)));
    lines << QStringLiteral("| 仿真下载历史日志 | %1 |").arg(GrindingDownloadMarkdownCell(GrindingDownloadPathOrMissing(simulationHistoryLogPath)));
    lines << QString();
    lines << QStringLiteral("## 安全边界");
    lines << QString();
    lines << QStringLiteral("- 不调用 CQ8 通讯写入。");
    lines << QStringLiteral("- 不写 PLC。");
    lines << QStringLiteral("- 不触发 IO 输出。");
    lines << QStringLiteral("- 不控制主轴、伺服或任何实机运动。");
    lines << QStringLiteral("- 上机前需人工核对参数文件、检查报告、规格表和仿真日志。");

    *summary = lines.join(QStringLiteral("\n"));
    return true;
}

QString BuildGrindingDownloadSuccessMessage(const QString &modeName,
                                            int parameterCount,
                                            const QString &precheckSummary,
                                            const QString &precheckReportPath,
                                            const QString &latestPreviewPath,
                                            const QString &historyPreviewPath,
                                            const QString &reviewTablePath,
                                            const QString &specTablePath,
                                            const QString &simulationLogPath,
                                            const QString &summaryIndexPath,
                                            const QString &configMessage)
{
    return QStringLiteral("%1 参数下载预览已生成。\n参数数量：%2 项\n上机前检查：%3\n检查报告：%4\n最近预览文件：%5\n历史留存文件：%6\n参数核对表：%7\n参数规格表：%8\n仿真下载日志：%9\n汇总索引：%10\n%11\n\n完整内容请查看预览文件。\n注意：本阶段只生成预览，未下发控制器。")
        .arg(modeName)
        .arg(parameterCount)
        .arg(precheckSummary)
        .arg(GrindingDownloadPathOrMissing(precheckReportPath))
        .arg(GrindingDownloadPathOrMissing(latestPreviewPath))
        .arg(GrindingDownloadPathOrMissing(historyPreviewPath))
        .arg(GrindingDownloadPathOrMissing(reviewTablePath))
        .arg(GrindingDownloadPathOrMissing(specTablePath))
        .arg(GrindingDownloadPathOrMissing(simulationLogPath))
        .arg(GrindingDownloadPathOrMissing(summaryIndexPath))
        .arg(configMessage);
}

QString BuildGrindingDownloadPromptMessage(const QString &precheckSummary,
                                           const QString &precheckReportPath,
                                           const QString &latestPreviewPath,
                                           const QString &historyPreviewPath,
                                           const QString &reviewTablePath,
                                           const QString &specTablePath,
                                           const QString &simulationLogPath,
                                           const QString &summaryIndexPath,
                                           const QString &configMessage)
{
    return QStringLiteral("参数下载预览已生成，未下发控制器。上机前检查：%1；检查报告：%2；最近文件：%3；历史文件：%4；核对表：%5；规格表：%6；仿真日志：%7；汇总索引：%8；%9")
        .arg(precheckSummary,
             GrindingDownloadPathOrMissing(precheckReportPath),
             GrindingDownloadPathOrMissing(latestPreviewPath),
             GrindingDownloadPathOrMissing(historyPreviewPath),
             GrindingDownloadPathOrMissing(reviewTablePath),
             GrindingDownloadPathOrMissing(specTablePath),
             GrindingDownloadPathOrMissing(simulationLogPath),
             GrindingDownloadPathOrMissing(summaryIndexPath),
             configMessage);
}

QString BuildGrindingDownloadPrecheckFailureMessage(const QString &precheckSummary,
                                                    const QString &precheckReportPath)
{
    return QStringLiteral("下载前检查不通过，已停止生成参数下载预览。\n检查结论：%1\n检查报告：%2")
        .arg(precheckSummary, GrindingDownloadPathOrMissing(precheckReportPath));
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

bool SaveGrindingDownloadReviewTable(const QString &reviewTable,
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

bool SaveGrindingDownloadPrecheckReport(const QString &report,
                                        const QString &latestFileName,
                                        const QString &historyPrefix,
                                        QString *latestFilePath,
                                        QString *historyFilePath,
                                        QString *error)
{
    return SaveGrindingDownloadMarkdownHistory(report,
                                               QStringLiteral("previews"),
                                               latestFileName,
                                               historyPrefix,
                                               QStringLiteral("下载前检查报告目录创建失败：./process/previews"),
                                               QStringLiteral("下载前检查报告写入失败"),
                                               QStringLiteral("下载前检查历史报告写入失败"),
                                               latestFilePath,
                                              historyFilePath,
                                              error);
}

bool BuildAndSaveGrindingDownloadPrecheckReport(const GrindingDownloadPrecheckResult &result,
                                                const QString &modeName,
                                                const QString &downloadModeName,
                                                const QString &latestFileName,
                                                const QString &historyPrefix,
                                                QString *latestFilePath,
                                                QString *historyFilePath,
                                                QString *error)
{
    QString report;
    if(!BuildGrindingDownloadPrecheckReport(result,
                                            modeName,
                                            downloadModeName,
                                            &report,
                                            error))
    {
        return false;
    }

    return SaveGrindingDownloadPrecheckReport(report,
                                              latestFileName,
                                              historyPrefix,
                                              latestFilePath,
                                              historyFilePath,
                                              error);
}

bool SaveGrindingDownloadParameterSpecTable(const QString &specTable,
                                            const QString &latestFileName,
                                            const QString &historyPrefix,
                                            QString *latestFilePath,
                                            QString *historyFilePath,
                                            QString *error)
{
    return SaveGrindingDownloadMarkdownHistory(specTable,
                                               QStringLiteral("previews"),
                                               latestFileName,
                                               historyPrefix,
                                               QStringLiteral("参数规格表目录创建失败：./process/previews"),
                                               QStringLiteral("参数规格表写入失败"),
                                               QStringLiteral("参数规格历史表写入失败"),
                                               latestFilePath,
                                              historyFilePath,
                                              error);
}

bool BuildAndSaveGrindingDownloadParameterSpecTable(const QList<GrindingDownloadParameterItem> &items,
                                                    const QString &modeName,
                                                    const QString &latestFileName,
                                                    const QString &historyPrefix,
                                                    QString *latestFilePath,
                                                    QString *historyFilePath,
                                                    QString *error)
{
    QString specTable;
    QString rawError;
    if(!BuildGrindingDownloadParameterSpecTable(items, modeName, &specTable, &rawError))
    {
        if(error)
        {
            *error = QStringLiteral("参数规格表生成失败：%1").arg(rawError);
        }
        return false;
    }

    if(SaveGrindingDownloadParameterSpecTable(specTable,
                                              latestFileName,
                                              historyPrefix,
                                              latestFilePath,
                                              historyFilePath,
                                              &rawError))
    {
        return true;
    }

    if(error)
    {
        *error = QStringLiteral("参数规格表导出失败：%1").arg(rawError);
    }
    return false;
}

bool SaveGrindingDownloadSimulationLog(const QString &log,
                                       const QString &latestFileName,
                                       const QString &historyPrefix,
                                       QString *latestFilePath,
                                       QString *historyFilePath,
                                       QString *error)
{
    return SaveGrindingDownloadMarkdownHistory(log,
                                               QStringLiteral("download_logs"),
                                               latestFileName,
                                               historyPrefix,
                                               QStringLiteral("仿真下载日志目录创建失败：./process/download_logs"),
                                               QStringLiteral("仿真下载日志写入失败"),
                                               QStringLiteral("仿真下载历史日志写入失败"),
                                               latestFilePath,
                                              historyFilePath,
                                              error);
}

bool BuildAndSaveGrindingDownloadSimulationLog(const QList<GrindingDownloadParameterItem> &items,
                                               const QString &modeName,
                                               const QString &downloadModeName,
                                               const QString &precheckSummary,
                                               const QString &latestFileName,
                                               const QString &historyPrefix,
                                               QString *latestFilePath,
                                               QString *historyFilePath,
                                               QString *error)
{
    QString rawError;
    QList<GrindingDownloadResultItem> results;
    if(!BuildGrindingDownloadSimulationResults(items, &results, &rawError))
    {
        if(error)
        {
            *error = QStringLiteral("仿真下载结果生成失败：%1").arg(rawError);
        }
        return false;
    }

    QString log;
    if(!BuildGrindingDownloadSimulationLog(results,
                                           modeName,
                                           downloadModeName,
                                           precheckSummary,
                                           &log,
                                           &rawError))
    {
        if(error)
        {
            *error = QStringLiteral("仿真下载日志生成失败：%1").arg(rawError);
        }
        return false;
    }

    if(SaveGrindingDownloadSimulationLog(log,
                                         latestFileName,
                                         historyPrefix,
                                         latestFilePath,
                                         historyFilePath,
                                         &rawError))
    {
        return true;
    }

    if(error)
    {
        *error = QStringLiteral("仿真下载日志生成失败：%1").arg(rawError);
    }
    return false;
}

bool SaveGrindingDownloadSummaryIndex(const QString &summaryIndex,
                                      const QString &latestFileName,
                                      const QString &historyPrefix,
                                      QString *latestFilePath,
                                      QString *historyFilePath,
                                      QString *error)
{
    return SaveGrindingDownloadMarkdownHistory(summaryIndex,
                                               QStringLiteral("previews"),
                                               latestFileName,
                                               historyPrefix,
                                               QStringLiteral("参数下载汇总索引目录创建失败：./process/previews"),
                                               QStringLiteral("参数下载汇总索引写入失败"),
                                               QStringLiteral("参数下载历史汇总索引写入失败"),
                                               latestFilePath,
                                               historyFilePath,
                                               error);
}

bool BuildAndSaveGrindingDownloadSummaryIndex(const QString &modeName,
                                              int parameterCount,
                                              const QString &downloadModeName,
                                              const QString &precheckSummary,
                                              const QString &configMessage,
                                              const QString &latestPreviewPath,
                                              const QString &historyPreviewPath,
                                              const QString &precheckReportPath,
                                              const QString &precheckHistoryReportPath,
                                              const QString &reviewTablePath,
                                              const QString &specTablePath,
                                              const QString &specHistoryTablePath,
                                              const QString &simulationLogPath,
                                              const QString &simulationHistoryLogPath,
                                              const QString &latestFileName,
                                              const QString &historyPrefix,
                                              QString *latestFilePath,
                                              QString *historyFilePath,
                                              QString *error)
{
    QString rawError;
    QString summaryIndex;
    if(!BuildGrindingDownloadSummaryIndex(modeName,
                                          parameterCount,
                                          downloadModeName,
                                          precheckSummary,
                                          configMessage,
                                          latestPreviewPath,
                                          historyPreviewPath,
                                          precheckReportPath,
                                          precheckHistoryReportPath,
                                          reviewTablePath,
                                          specTablePath,
                                          specHistoryTablePath,
                                          simulationLogPath,
                                          simulationHistoryLogPath,
                                          &summaryIndex,
                                          &rawError))
    {
        if(error)
        {
            *error = QStringLiteral("参数下载汇总索引生成失败：%1").arg(rawError);
        }
        return false;
    }

    if(SaveGrindingDownloadSummaryIndex(summaryIndex,
                                        latestFileName,
                                        historyPrefix,
                                        latestFilePath,
                                        historyFilePath,
                                        &rawError))
    {
        return true;
    }

    if(error)
    {
        *error = QStringLiteral("参数下载汇总索引导出失败：%1").arg(rawError);
    }
    return false;
}

bool OpenGrindingDownloadPreviewDirectoryWithConfirm(QWidget *parent,
                                                     const QString &previewFilePath,
                                                     QString *error)
{
    const QString previewDir = QFileInfo(previewFilePath).absolutePath();
    if(QMessageBox::question(parent,
                             QStringLiteral("参数下载预览"),
                             QStringLiteral("是否打开预览文件所在目录？\n%1").arg(previewDir))
        != QMessageBox::Yes)
    {
        return true;
    }

    if(QDesktopServices::openUrl(QUrl::fromLocalFile(previewDir)))
    {
        return true;
    }

    if(error)
    {
        *error = QStringLiteral("预览目录打开失败：%1").arg(previewDir);
    }
    return false;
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
