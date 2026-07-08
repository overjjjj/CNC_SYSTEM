#include "grindingparameterpreviewrules.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>

namespace GrindingParameterPreviewRuleSet
{

static QStringList repeatedValue(int count, const QString &value)
{
    QStringList values;
    for(int i = 0; i < count; ++i)
    {
        values << value;
    }
    return values;
}

QString reviewConfigFilePath()
{
    return QFileInfo(QDir(QStringLiteral("./process")).filePath(QStringLiteral("grinding_parameter_limits.json"))).absoluteFilePath();
}

QString reviewConfigStatusMessage()
{
    const QString path = reviewConfigFilePath();
    QFile file(path);
    if(!file.exists())
    {
        return QStringLiteral("参数配置文件不存在，将使用软件内置默认单位/范围/确认备注：%1").arg(path);
    }

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return QStringLiteral("参数配置文件无法读取，将使用软件内置默认值：%1；原因：%2").arg(path, file.errorString());
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if(parseError.error != QJsonParseError::NoError)
    {
        return QStringLiteral("参数配置文件 JSON 格式错误，将使用软件内置默认值：%1；位置：%2；原因：%3")
            .arg(path)
            .arg(parseError.offset)
            .arg(parseError.errorString());
    }

    if(!document.isObject())
    {
        return QStringLiteral("参数配置文件格式错误，将使用软件内置默认值：%1；原因：根节点必须是 JSON 对象").arg(path);
    }

    return QString();
}

static QJsonObject loadReviewConfigSection(const QString &sectionName)
{
    QFile file(reviewConfigFilePath());
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return QJsonObject();
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if(parseError.error != QJsonParseError::NoError || !document.isObject())
    {
        return QJsonObject();
    }

    return document.object().value(sectionName).toObject();
}

static void applyConfiguredReviewFields(GrindingParameterPreviewRules *rules, const QString &sectionName)
{
    if(rules == nullptr)
    {
        return;
    }

    const QJsonObject section = loadReviewConfigSection(sectionName);
    if(section.isEmpty())
    {
        return;
    }

    for(int i = 0; i < rules->pVariables.length(); ++i)
    {
        const QJsonObject field = section.value(rules->pVariables.at(i)).toObject();
        if(field.isEmpty())
        {
            continue;
        }

        const QString unit = field.value(QStringLiteral("unit")).toString();
        if(!unit.isEmpty() && i < rules->units.length())
        {
            rules->units[i] = unit;
        }

        const QString range = field.value(QStringLiteral("range")).toString();
        if(!range.isEmpty() && i < rules->ranges.length())
        {
            rules->ranges[i] = range;
        }

        const QString confirmation = field.value(QStringLiteral("confirmation")).toString();
        if(!confirmation.isEmpty() && i < rules->confirmationNotes.length())
        {
            rules->confirmationNotes[i] = confirmation;
        }

        const QString enumOptions = field.value(QStringLiteral("enumOptions")).toString();
        if(!enumOptions.isEmpty() && i < rules->confirmationNotes.length())
        {
            if(rules->confirmationNotes.at(i).isEmpty())
            {
                rules->confirmationNotes[i] = QStringLiteral("枚举=%1").arg(enumOptions);
            }
            else
            {
                rules->confirmationNotes[i] = QStringLiteral("%1；枚举=%2").arg(rules->confirmationNotes.at(i), enumOptions);
            }
        }
    }
}

static void fillReviewFields(GrindingParameterPreviewRules *rules, const QStringList &units, const QString &sectionName)
{
    if(rules == nullptr)
    {
        return;
    }

    rules->units = units;
    rules->ranges = repeatedValue(rules->pVariables.length(), QStringLiteral("待现场确认"));
    rules->confirmationNotes = repeatedValue(rules->pVariables.length(), QStringLiteral("待现场确认"));

    for(int enumIndex : rules->enumIndexes)
    {
        if(enumIndex >= 0 && enumIndex < rules->units.length())
        {
            rules->units[enumIndex] = QStringLiteral("枚举");
        }
        if(enumIndex >= 0 && enumIndex < rules->confirmationNotes.length())
        {
            rules->confirmationNotes[enumIndex] = QStringLiteral("枚举编码待确认");
        }
    }

    applyConfiguredReviewFields(rules, sectionName);
}

GrindingParameterPreviewRules automaticRules()
{
    GrindingParameterPreviewRules rules;
    rules.pVariables << "P2001" << "P2002" << "P2003" << "P2004" << "P2005" << "P1001" << "P1002" << "P212" << "P215" << "P216"
                     << "P217" << "P218" << "P219" << "P220" << "P221" << "P222" << "P240" << "P241" << "P100" << "P201"
                     << "P202" << "P203" << "P204" << "P205" << "P206" << "P207" << "P208" << "P209" << "P210" << "P211"
                     << "P213" << "P214";

    rules.parameterNames << "修磨器旋转中心Z位置" << "修磨器旋转中心X位置" << "修磨器砂轮Z向直径" << "修磨器砂轮X向总厚度" << "碗状砂轮碗边小平面宽度"
                         << "刀具当前直径" << "刀具当前长度" << "刀具当前刃长" << "刀具最小允许直径" << "刀具最小允许长度"
                         << "刀具最小允许刃长" << "砂轮单次磨损补偿量" << "砂轮累计磨损量" << "砂轮转向" << "软着陆安全间隙"
                         << "启动稳定延时" << "初始位置Z" << "初始位置X" << "修磨方式" << "主轴转向"
                         << "循环模式" << "修磨模式" << "修磨器转速" << "主轴转速" << "粗修磨速度"
                         << "精修磨速度" << "外径总修磨量" << "底部总修磨量" << "粗修每次修磨量" << "精修单次修磨量"
                         << "安全位置Z" << "修磨最大单次允许量";

    rules.enumIndexes = {13, 18, 19, 20, 21};
    rules.nonNegativeIndexes = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15,
                                22, 23, 24, 25, 26, 27, 28, 29, 31};

    fillReviewFields(&rules, QStringList()
                     << "mm" << "mm" << "mm" << "mm" << "mm"
                     << "mm" << "mm" << "mm" << "mm" << "mm"
                     << "mm" << "mm" << "mm" << "枚举" << "mm"
                     << "s" << "mm" << "mm" << "枚举" << "枚举"
                     << "枚举" << "枚举" << "r/min" << "r/min" << "mm/min"
                     << "mm/min" << "mm" << "mm" << "mm" << "mm"
                     << "mm" << "mm",
                     QStringLiteral("automatic"));
    return rules;
}

GrindingParameterPreviewRules manualRules()
{
    GrindingParameterPreviewRules rules;
    rules.pVariables << "P2001" << "P2002" << "P2003" << "P2004" << "P2005" << "P100" << "P101" << "P102" << "P103" << "P104"
                     << "P105" << "P106" << "P107" << "P108" << "P109" << "P110" << "P111" << "P112" << "P113" << "P114"
                     << "P115" << "P116" << "P117" << "P118" << "P119" << "P120" << "P121" << "P122" << "P123" << "P124"
                     << "P125" << "P126" << "P127" << "P128" << "P129" << "P130";

    rules.parameterNames << "修磨最大单次允许量" << "修磨器旋转中心X位置" << "修磨器砂轮Z向直径" << "修磨器砂轮X向总厚度" << "碗状砂轮碗边小平面宽度"
                         << "修磨方式" << "刀具当前直径" << "刀具当前长度" << "刀具当前刃长" << "刀具最小允许直径"
                         << "刀具最小允许长度" << "刀具最小允许刃长" << "砂轮单次磨损补偿量" << "砂轮累计磨损量" << "砂轮转向"
                         << "软着陆安全间隙" << "启动稳定延时" << "初始位置Z" << "初始位置X" << "主轴转向"
                         << "循环模式" << "修磨器转速" << "主轴转速" << "粗修磨速度" << "精修磨速度"
                         << "安全位置Z" << "修磨最大单次允许量" << "起点机械坐标X" << "起点机械坐标Z" << "起点机械补偿X"
                         << "起点机械补偿Z" << "终点机械坐标X" << "终点机械坐标Z" << "终点机械补偿X" << "终点机械补偿Z"
                         << "修磨模式";

    rules.enumIndexes = {5, 14, 19, 20, 35};
    rules.nonNegativeIndexes = {0, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16,
                                21, 22, 23, 24, 25, 26};

    fillReviewFields(&rules, QStringList()
                     << "mm" << "mm" << "mm" << "mm" << "mm"
                     << "枚举" << "mm" << "mm" << "mm" << "mm"
                     << "mm" << "mm" << "mm" << "mm" << "枚举"
                     << "mm" << "s" << "mm" << "mm" << "枚举"
                     << "枚举" << "r/min" << "r/min" << "mm/min" << "mm/min"
                     << "mm" << "mm" << "mm" << "mm" << "mm"
                     << "mm" << "mm" << "mm" << "mm" << "mm"
                     << "枚举",
                     QStringLiteral("manual"));
    return rules;
}

}


