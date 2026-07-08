#ifndef GRINDINGPARAMETERPREVIEWRULES_H
#define GRINDINGPARAMETERPREVIEWRULES_H

#include <QSet>
#include <QStringList>

struct GrindingParameterPreviewRules
{
    QStringList pVariables;
    QStringList parameterNames;
    QStringList units;
    QStringList ranges;
    QStringList confirmationNotes;
    QSet<int> enumIndexes;
    QSet<int> nonNegativeIndexes;
};

namespace GrindingParameterPreviewRuleSet
{
QString reviewConfigFilePath();
QString reviewConfigStatusMessage();
GrindingParameterPreviewRules automaticRules();
GrindingParameterPreviewRules manualRules();
}

#endif // GRINDINGPARAMETERPREVIEWRULES_H

