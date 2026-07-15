#ifndef GRINDINGDOWNLOADTASK_H
#define GRINDINGDOWNLOADTASK_H

#include <QList>
#include <QSet>
#include <QString>
#include <QStringList>

class QLineEdit;
class QWidget;

enum GrindingDownloadMode
{
    GrindingDownloadModePreview,
    GrindingDownloadModeSimulation,
    GrindingDownloadModeReal
};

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

struct GrindingDownloadPrecheckResult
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

GrindingDownloadMode CurrentGrindingDownloadMode();

QString GrindingDownloadModeName(GrindingDownloadMode mode);

bool GrindingDownloadModeAllowsControllerWrite(GrindingDownloadMode mode);

QString GrindingDownloadModeSafetyText(GrindingDownloadMode mode);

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

bool BuildGrindingDownloadReviewTable(const QList<QLineEdit*> &lineEdits,
                                      const QStringList &pVariables,
                                      const QStringList &parameterNames,
                                      const QStringList &units,
                                      const QStringList &ranges,
                                      const QStringList &confirmationNotes,
                                      const QSet<int> &enumIndexes,
                                      const QString &modeName,
                                      QString *reviewTable,
                                      QString *error);

bool BuildGrindingDownloadParameterSpecTable(const QList<GrindingDownloadParameterItem> &items,
                                             const QString &modeName,
                                             QString *specTable,
                                             QString *error);

bool BuildAndSaveGrindingDownloadParameterSpecTable(const QList<GrindingDownloadParameterItem> &items,
                                                    const QString &modeName,
                                                    const QString &latestFileName,
                                                    const QString &historyPrefix,
                                                    QString *latestFilePath,
                                                    QString *historyFilePath,
                                                    QString *error);

bool BuildGrindingDownloadPrecheckReport(const GrindingDownloadPrecheckResult &result,
                                         const QString &modeName,
                                         const QString &downloadModeName,
                                         QString *report,
                                         QString *error);

bool BuildAndSaveGrindingDownloadPrecheckReport(const GrindingDownloadPrecheckResult &result,
                                                const QString &modeName,
                                                const QString &downloadModeName,
                                                const QString &latestFileName,
                                                const QString &historyPrefix,
                                                QString *latestFilePath,
                                                QString *historyFilePath,
                                                QString *error);

GrindingDownloadPrecheckResult BuildGrindingDownloadPrecheckResult(const QList<QLineEdit*> &lineEdits,
                                                                   const QStringList &pVariables,
                                                                   const QStringList &parameterNames,
                                                                   const QStringList &units,
                                                                   const QStringList &ranges,
                                                                   const QStringList &confirmationNotes,
                                                                   const QSet<int> &enumIndexes,
                                                                   const QSet<int> &nonNegativeIndexes,
                                                                   const QString &downloadSafetyText,
                                                                   bool realDownloadBlocked);

bool BuildGrindingDownloadSimulationResults(const QList<GrindingDownloadParameterItem> &items,
                                            QList<GrindingDownloadResultItem> *results,
                                            QString *error);

bool BuildGrindingDownloadSimulationLog(const QList<GrindingDownloadResultItem> &results,
                                        const QString &modeName,
                                        const QString &downloadModeName,
                                        const QString &precheckSummary,
                                        QString *log,
                                        QString *error);

bool BuildAndSaveGrindingDownloadSimulationLog(const QList<GrindingDownloadParameterItem> &items,
                                               const QString &modeName,
                                               const QString &downloadModeName,
                                               const QString &precheckSummary,
                                               const QString &latestFileName,
                                               const QString &historyPrefix,
                                               QString *latestFilePath,
                                               QString *historyFilePath,
                                               QString *error);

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
                                       QString *error);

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
                                              QString *error);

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
                                            const QString &configMessage);

QString BuildGrindingDownloadPromptMessage(const QString &precheckSummary,
                                           const QString &precheckReportPath,
                                           const QString &latestPreviewPath,
                                           const QString &historyPreviewPath,
                                           const QString &reviewTablePath,
                                           const QString &specTablePath,
                                           const QString &simulationLogPath,
                                           const QString &summaryIndexPath,
                                           const QString &configMessage);

QString BuildGrindingDownloadPrecheckFailureMessage(const QString &precheckSummary,
                                                    const QString &precheckReportPath);

bool SaveGrindingDownloadPreviewText(const QString &preview,
                                     const QString &latestFileName,
                                     const QString &historyPrefix,
                                     QString *latestFilePath,
                                     QString *historyFilePath,
                                     QString *error);

bool SaveGrindingDownloadReviewTable(const QString &reviewTable,
                                     const QString &fileName,
                                     QString *filePath,
                                     QString *error);

bool SaveGrindingDownloadPrecheckReport(const QString &report,
                                        const QString &latestFileName,
                                        const QString &historyPrefix,
                                        QString *latestFilePath,
                                        QString *historyFilePath,
                                        QString *error);

bool SaveGrindingDownloadParameterSpecTable(const QString &specTable,
                                            const QString &latestFileName,
                                            const QString &historyPrefix,
                                            QString *latestFilePath,
                                            QString *historyFilePath,
                                            QString *error);

bool SaveGrindingDownloadSimulationLog(const QString &log,
                                       const QString &latestFileName,
                                       const QString &historyPrefix,
                                       QString *latestFilePath,
                                       QString *historyFilePath,
                                       QString *error);

bool SaveGrindingDownloadSummaryIndex(const QString &summaryIndex,
                                      const QString &latestFileName,
                                      const QString &historyPrefix,
                                      QString *latestFilePath,
                                      QString *historyFilePath,
                                      QString *error);

bool OpenGrindingDownloadPreviewDirectoryWithConfirm(QWidget *parent,
                                                     const QString &previewFilePath,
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
