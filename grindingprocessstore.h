#ifndef GRINDINGPROCESSSTORE_H
#define GRINDINGPROCESSSTORE_H

#include <QJsonObject>
#include <QString>

struct GrindingProcessData
{
    QJsonObject process;
    QJsonObject workpiece;
    QJsonObject wheel;
    QJsonObject dresser;
    QJsonObject grinding;
    QJsonObject position;
    QJsonObject measurement;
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

    static GrindingProcessData defaultData();
    static QJsonObject toJson(const GrindingProcessData &data);
    static GrindingProcessData fromJson(const QJsonObject &object);

    static bool ensureDirectories(QString *error = nullptr);
    static bool save(const QString &filePath, const GrindingProcessData &data, QString *error = nullptr);
    static bool load(const QString &filePath, GrindingProcessData *data, QString *error = nullptr);
    static bool saveDefaultTemplate(QString *error = nullptr);
};

#endif // GRINDINGPROCESSSTORE_H
