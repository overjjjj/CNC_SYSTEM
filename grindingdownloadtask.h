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
    bool wasEmptyInput = false;
};

struct GrindingDownloadResultItem
{
    int index = 0;
    QString pVariable;
    QString parameterName;
    QString value;
    QString unit;
    QString range;
    QString confirmationNote;
    bool isEnum = false;
    QString status;
    QString message;
    int elapsedMs = 0;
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

bool BuildGrindingDownloadPreviewText(const QList<GrindingDownloadParameterItem> &items,
                                      const QString &modeName,
                                      QString *preview,
                                      QString *error);

bool BuildGrindingDownloadParameterSpecTable(const QList<GrindingDownloadParameterItem> &items,
                                             const QString &modeName,
                                             QString *specTable,
                                             QString *error);

bool BuildGrindingDownloadSimulationResults(const QList<GrindingDownloadParameterItem> &items,
                                            QList<GrindingDownloadResultItem> *results,
                                            QString *error);

bool BuildGrindingDownloadSimulationLog(const QList<GrindingDownloadResultItem> &results,
                                        const QString &modeName,
                                        const QString &downloadModeName,
                                        const QString &precheckSummary,
                                        QString *log,
                                        QString *error);

bool SaveGrindingDownloadPreviewText(const QString &preview,
                                     const QString &latestFileName,
                                     const QString &historyPrefix,
                                     QString *latestFilePath,
                                     QString *historyFilePath,
                                     QString *error);

bool SaveGrindingDownloadMarkdownHistory(const QString &content,
                                         const QString &subDirName,
                                         const QString &latestFileName,
                                         const QString &historyPrefix,
                                         const QString &directoryError,
                                         const QString &latestFileError,
                                         const QString &historyFileError,
                                         QString *latestFilePath,
                                         QString *historyFilePath,
                                         QString *error);

#endif // GRINDINGDOWNLOADTASK_H
