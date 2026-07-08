#ifndef GRINDINGPROCESSSTORE_H
#define GRINDINGPROCESSSTORE_H

#include <QJsonObject>
#include <QString>
#include <QStringList>

struct GrindingProcessData
{
    QJsonObject process;
    QJsonObject workpiece;
    QJsonObject wheel;
    QJsonObject dresser;
    QJsonObject grinding;
    QJsonObject position;
    QJsonObject measurement;
    QJsonObject manualGrinding;
};

class GrindingProcessStore
{
public:
    static QString rootDir();
    static QString templatesDir();
    static QString partsDir();
    static QString currentDir();
    static QString normalizeFileName(const QString &name);
    static QString processFilePath(const QString &name, const QString &dirPath = currentDir());
    static QString currentProcessFilePath();

    static GrindingProcessData defaultData();
    static QJsonObject toJson(const GrindingProcessData &data);
    static GrindingProcessData fromJson(const QJsonObject &object);
    static bool validate(const GrindingProcessData &data, QStringList *errors = nullptr);

    static bool ensureDirectories(QString *error = nullptr);
    static bool save(const QString &filePath, const GrindingProcessData &data, QString *error = nullptr);
    static bool load(const QString &filePath, GrindingProcessData *data, QString *error = nullptr);
    static bool listProcessFiles(QStringList *fileNames,
                                 const QString &dirPath = partsDir(),
                                 QString *error = nullptr);
    static bool saveCurrent(const GrindingProcessData &data, QString *error = nullptr);
    static bool loadOrCreateCurrent(GrindingProcessData *data, QString *error = nullptr);
    static bool saveCurrentAs(const QString &name, QString *error = nullptr);
    static bool loadCurrentFrom(const QString &name,
                                const QString &dirPath = partsDir(),
                                QString *error = nullptr);
    static bool restoreCurrentFromDefault(QString *error = nullptr);
    static bool saveDefaultTemplate(QString *error = nullptr);
};

#endif // GRINDINGPROCESSSTORE_H
