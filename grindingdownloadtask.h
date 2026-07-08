#ifndef GRINDINGDOWNLOADTASK_H
#define GRINDINGDOWNLOADTASK_H

#include <QList>
#include <QSet>
#include <QString>
#include <QStringList>

class QLineEdit;

struct GrindingDownloadParameterItem
{
    int index = 0;
    QString pVariable;
    QString parameterName;
    QString value;
    QString unit;
    QString range;
    QString confirmationNote;
    bool isEnum = false;
    bool requiresNonNegative = false;
};

bool BuildGrindingDownloadParameterItems(const QList<QLineEdit*> &lineEdits,
                                         const QStringList &pVariables,
                                         const QStringList &parameterNames,
                                         const QStringList &units,
                                         const QStringList &ranges,
                                         const QStringList &confirmationNotes,
                                         const QSet<int> &enumIndexes,
                                         const QSet<int> &nonNegativeIndexes,
                                         QList<GrindingDownloadParameterItem> *items,
                                         QString *error);

#endif // GRINDINGDOWNLOADTASK_H
