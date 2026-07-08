#include "grindingdownloadtask.h"

#include <QLineEdit>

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
