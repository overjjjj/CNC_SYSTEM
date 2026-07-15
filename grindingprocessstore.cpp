#include "grindingprocessstore.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QSaveFile>
#include <QStringList>

namespace {

QJsonObject mergedObject(const QJsonObject &defaults, const QJsonValue &value)
{
    QJsonObject merged = defaults;
    if(!value.isObject())
    {
        return merged;
    }

    const QJsonObject incoming = value.toObject();
    for(auto it = incoming.constBegin(); it != incoming.constEnd(); ++it)
    {
        merged.insert(it.key(), it.value());
    }

    return merged;
}

void addNonNegativeCheck(const QJsonObject &object,
                         const QString &sectionName,
                         const QString &fieldName,
                         QStringList *errors)
{
    if(errors == nullptr)
    {
        return;
    }

    const QJsonValue value = object.value(fieldName);
    if(!value.isDouble())
    {
        errors->append(QStringLiteral("%1.%2 must be numeric").arg(sectionName, fieldName));
        return;
    }

    if(value.toDouble() < 0.0)
    {
        errors->append(QStringLiteral("%1.%2 must be greater than or equal to 0").arg(sectionName, fieldName));
    }
}

}

QString GrindingProcessStore::rootDir()
{
    return QStringLiteral("./process");
}

QString GrindingProcessStore::templatesDir()
{
    return rootDir() + QStringLiteral("/templates");
}

QString GrindingProcessStore::partsDir()
{
    return rootDir() + QStringLiteral("/parts");
}

QString GrindingProcessStore::currentDir()
{
    return rootDir() + QStringLiteral("/current");
}

QString GrindingProcessStore::normalizeFileName(const QString &name)
{
    QString fileName = name.trimmed();
    if(fileName.isEmpty())
    {
        fileName = QStringLiteral("untitled_process");
    }

    const QString invalidChars = QStringLiteral("\\/:*?\"<>|");
    for(const QChar &ch : invalidChars)
    {
        fileName.replace(ch, QLatin1Char('_'));
    }

    if(!fileName.endsWith(QStringLiteral(".json"), Qt::CaseInsensitive))
    {
        fileName.append(QStringLiteral(".json"));
    }

    return fileName;
}

QString GrindingProcessStore::processFilePath(const QString &name, const QString &dirPath)
{
    QDir dir(dirPath);
    return dir.filePath(normalizeFileName(name));
}

QString GrindingProcessStore::currentProcessFilePath()
{
    return processFilePath(QStringLiteral("current_grinding_process"), currentDir());
}

GrindingProcessData GrindingProcessStore::defaultData()
{
    GrindingProcessData data;
    const QString now = QDateTime::currentDateTime().toString(Qt::ISODate);

    data.process = {
        {QStringLiteral("id"), QStringLiteral("")},
        {QStringLiteral("name"), QStringLiteral("")},
        {QStringLiteral("version"), QStringLiteral("1.0")},
        {QStringLiteral("programPath"), QStringLiteral("")},
        {QStringLiteral("partNo"), QStringLiteral("")},
        {QStringLiteral("operator"), QStringLiteral("")},
        {QStringLiteral("updatedAt"), now}
    };

    data.workpiece = {
        {QStringLiteral("outerDiameter"), 0.0},
        {QStringLiteral("innerDiameter"), 0.0},
        {QStringLiteral("length"), 0.0},
        {QStringLiteral("stockAllowance"), 0.0},
        {QStringLiteral("material"), QStringLiteral("")},
        {QStringLiteral("hardness"), QStringLiteral("")},
        {QStringLiteral("clampMode"), QStringLiteral("chuck")}
    };

    data.wheel = {
        {QStringLiteral("currentDiameter"), 0.0},
        {QStringLiteral("currentLength"), 0.0},
        {QStringLiteral("currentEdgeLength"), 0.0},
        {QStringLiteral("minDiameter"), 0.0},
        {QStringLiteral("minLength"), 0.0},
        {QStringLiteral("minEdgeLength"), 0.0},
        {QStringLiteral("wearCompPerDress"), 0.0},
        {QStringLiteral("totalWear"), 0.0},
        {QStringLiteral("rotationDirection"), QStringLiteral("forward")},
        {QStringLiteral("lineSpeed"), 0.0},
        {QStringLiteral("spindleSpeed"), 0.0}
    };

    data.dresser = {
        {QStringLiteral("centerX"), 0.0},
        {QStringLiteral("centerZ"), 0.0},
        {QStringLiteral("wheelDiameterZ"), 0.0},
        {QStringLiteral("wheelThicknessX"), 0.0},
        {QStringLiteral("bowlFlatWidth"), 0.0},
        {QStringLiteral("mode"), QStringLiteral("endFace")},
        {QStringLiteral("method"), QStringLiteral("automatic")},
        {QStringLiteral("cycleMode"), QStringLiteral("single")},
        {QStringLiteral("spindleSpeed"), 0.0},
        {QStringLiteral("roughFeed"), 0.0},
        {QStringLiteral("finishFeed"), 0.0},
        {QStringLiteral("outerTotalAmount"), 0.0},
        {QStringLiteral("bottomTotalAmount"), 0.0},
        {QStringLiteral("roughStepAmount"), 0.0},
        {QStringLiteral("finishStepAmount"), 0.0},
        {QStringLiteral("maxStepAmount"), 0.0}
    };

    data.grinding = {
        {QStringLiteral("cycleType"), QStringLiteral("internal")},
        {QStringLiteral("roughAllowance"), 0.0},
        {QStringLiteral("finishAllowance"), 0.0},
        {QStringLiteral("sparkOutTime"), 0.0},
        {QStringLiteral("roughFeed"), 0.0},
        {QStringLiteral("finishFeed"), 0.0},
        {QStringLiteral("plungeDepth"), 0.0},
        {QStringLiteral("passCount"), 0},
        {QStringLiteral("retractDistance"), 0.0},
        {QStringLiteral("dwellTime"), 0.0},
        {QStringLiteral("coolantMode"), QStringLiteral("workpiece")}
    };

    data.position = {
        {QStringLiteral("initialX"), 0.0},
        {QStringLiteral("initialZ"), 0.0},
        {QStringLiteral("safeX"), 0.0},
        {QStringLiteral("safeZ"), 0.0},
        {QStringLiteral("softLandingGap"), 0.0},
        {QStringLiteral("startX"), 0.0},
        {QStringLiteral("startZ"), 0.0},
        {QStringLiteral("startCompX"), 0.0},
        {QStringLiteral("startCompZ"), 0.0},
        {QStringLiteral("endX"), 0.0},
        {QStringLiteral("endZ"), 0.0},
        {QStringLiteral("endCompX"), 0.0},
        {QStringLiteral("endCompZ"), 0.0},
        {QStringLiteral("b1Angle"), 0.0},
        {QStringLiteral("b2Angle"), 0.0},
        {QStringLiteral("cAngle"), 0.0}
    };

    data.measurement = {
        {QStringLiteral("mode"), QStringLiteral("diameter")},
        {QStringLiteral("probeDiameter"), 0.0},
        {QStringLiteral("probeLength"), 0.0},
        {QStringLiteral("ballDiameter"), 0.0},
        {QStringLiteral("probeCompX"), 0.0},
        {QStringLiteral("count"), 1},
        {QStringLiteral("probeSpeed"), 0.0},
        {QStringLiteral("moveSpeed"), 0.0},
        {QStringLiteral("overtravel"), 0.0},
        {QStringLiteral("safeZ"), 0.0},
        {QStringLiteral("ballCenterX"), 0.0},
        {QStringLiteral("ballCenterZ"), 0.0},
        {QStringLiteral("startX"), 0.0},
        {QStringLiteral("startZ"), 0.0},
        {QStringLiteral("startB1"), 0.0},
        {QStringLiteral("startB2"), 0.0},
        {QStringLiteral("result"), QJsonObject()}
    };

    for(int i = 1; i <= 36; ++i)
    {
        data.manualGrinding.insert(QStringLiteral("field%1").arg(i, 2, 10, QLatin1Char('0')), 0.0);
    }

    return data;
}

QJsonObject GrindingProcessStore::toJson(const GrindingProcessData &data)
{
    return {
        {QStringLiteral("schemaVersion"), 1},
        {QStringLiteral("process"), data.process},
        {QStringLiteral("workpiece"), data.workpiece},
        {QStringLiteral("wheel"), data.wheel},
        {QStringLiteral("dresser"), data.dresser},
        {QStringLiteral("grinding"), data.grinding},
        {QStringLiteral("position"), data.position},
        {QStringLiteral("measurement"), data.measurement},
        {QStringLiteral("manualGrinding"), data.manualGrinding}
    };
}

GrindingProcessData GrindingProcessStore::fromJson(const QJsonObject &object)
{
    GrindingProcessData data = defaultData();

    data.process = mergedObject(data.process, object.value(QStringLiteral("process")));
    data.workpiece = mergedObject(data.workpiece, object.value(QStringLiteral("workpiece")));
    data.wheel = mergedObject(data.wheel, object.value(QStringLiteral("wheel")));
    data.dresser = mergedObject(data.dresser, object.value(QStringLiteral("dresser")));
    data.grinding = mergedObject(data.grinding, object.value(QStringLiteral("grinding")));
    data.position = mergedObject(data.position, object.value(QStringLiteral("position")));
    data.measurement = mergedObject(data.measurement, object.value(QStringLiteral("measurement")));
    data.manualGrinding = mergedObject(data.manualGrinding, object.value(QStringLiteral("manualGrinding")));

    return data;
}

bool GrindingProcessStore::validate(const GrindingProcessData &data, QStringList *errors)
{
    QStringList localErrors;
    QStringList *targetErrors = errors != nullptr ? errors : &localErrors;
    targetErrors->clear();

    const QString version = data.process.value(QStringLiteral("version")).toString();
    if(version.trimmed().isEmpty())
    {
        targetErrors->append(QStringLiteral("process.version is required"));
    }

    const QString cycleType = data.grinding.value(QStringLiteral("cycleType")).toString();
    if(cycleType.trimmed().isEmpty())
    {
        targetErrors->append(QStringLiteral("grinding.cycleType is required"));
    }

    addNonNegativeCheck(data.workpiece, QStringLiteral("workpiece"), QStringLiteral("outerDiameter"), targetErrors);
    addNonNegativeCheck(data.workpiece, QStringLiteral("workpiece"), QStringLiteral("innerDiameter"), targetErrors);
    addNonNegativeCheck(data.workpiece, QStringLiteral("workpiece"), QStringLiteral("length"), targetErrors);
    addNonNegativeCheck(data.workpiece, QStringLiteral("workpiece"), QStringLiteral("stockAllowance"), targetErrors);

    addNonNegativeCheck(data.wheel, QStringLiteral("wheel"), QStringLiteral("currentDiameter"), targetErrors);
    addNonNegativeCheck(data.wheel, QStringLiteral("wheel"), QStringLiteral("minDiameter"), targetErrors);
    addNonNegativeCheck(data.wheel, QStringLiteral("wheel"), QStringLiteral("lineSpeed"), targetErrors);
    addNonNegativeCheck(data.wheel, QStringLiteral("wheel"), QStringLiteral("spindleSpeed"), targetErrors);

    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("roughAllowance"), targetErrors);
    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("finishAllowance"), targetErrors);
    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("sparkOutTime"), targetErrors);
    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("roughFeed"), targetErrors);
    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("finishFeed"), targetErrors);
    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("plungeDepth"), targetErrors);
    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("retractDistance"), targetErrors);
    addNonNegativeCheck(data.grinding, QStringLiteral("grinding"), QStringLiteral("dwellTime"), targetErrors);

    const QJsonValue passCount = data.grinding.value(QStringLiteral("passCount"));
    if(!passCount.isDouble() || passCount.toInt() < 0)
    {
        targetErrors->append(QStringLiteral("grinding.passCount must be an integer greater than or equal to 0"));
    }

    const QJsonValue measurementCount = data.measurement.value(QStringLiteral("count"));
    if(!measurementCount.isDouble() || measurementCount.toInt() < 1)
    {
        targetErrors->append(QStringLiteral("measurement.count must be an integer greater than or equal to 1"));
    }

    return targetErrors->isEmpty();
}

bool GrindingProcessStore::ensureDirectories(QString *error)
{
    QDir dir;
    const QStringList dirs = {rootDir(), templatesDir(), partsDir(), currentDir()};
    for(const QString &path : dirs)
    {
        if(!dir.mkpath(path))
        {
            if(error != nullptr)
            {
                *error = QStringLiteral("Failed to create directory: %1").arg(path);
            }
            return false;
        }
    }
    return true;
}

bool GrindingProcessStore::save(const QString &filePath, const GrindingProcessData &data, QString *error)
{
    if(!ensureDirectories(error))
    {
        return false;
    }

    QStringList validationErrors;
    if(!validate(data, &validationErrors))
    {
        if(error != nullptr)
        {
            *error = validationErrors.join(QStringLiteral("; "));
        }
        return false;
    }

    QFileInfo fileInfo(filePath);
    QDir dir;
    if(!dir.mkpath(fileInfo.absolutePath()))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Failed to create directory: %1").arg(fileInfo.absolutePath());
        }
        return false;
    }

    const QJsonDocument doc(toJson(data));
    const QByteArray payload = doc.toJson(QJsonDocument::Indented);

    QSaveFile saveFile(filePath);
    if(saveFile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        saveFile.write(payload);
        if(saveFile.commit())
        {
            return true;
        }
    }

    const QString atomicSaveError = saveFile.errorString();
    QFile file(filePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Atomic save failed: %1; direct save failed: %2")
                .arg(atomicSaveError, file.errorString());
        }
        return false;
    }

    if(file.write(payload) != payload.size())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Atomic save failed: %1; direct save failed: %2")
                .arg(atomicSaveError, file.errorString());
        }
        return false;
    }

    file.close();
    if(file.error() != QFile::NoError)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Atomic save failed: %1; direct save failed: %2")
                .arg(atomicSaveError, file.errorString());
        }
        return false;
    }

    return true;
}

bool GrindingProcessStore::load(const QString &filePath, GrindingProcessData *data, QString *error)
{
    if(data == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Output data pointer is null");
        }
        return false;
    }

    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = file.errorString();
        }
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    if(parseError.error != QJsonParseError::NoError || !doc.isObject())
    {
        if(error != nullptr)
        {
            *error = parseError.errorString();
        }
        return false;
    }

    *data = fromJson(doc.object());
    return true;
}

bool GrindingProcessStore::listProcessFiles(QStringList *fileNames, const QString &dirPath, QString *error)
{
    if(fileNames == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Output file name list pointer is null");
        }
        return false;
    }

    fileNames->clear();
    if(!ensureDirectories(error))
    {
        return false;
    }

    QDir dir(dirPath);
    if(!dir.exists())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Directory does not exist: %1").arg(dirPath);
        }
        return false;
    }

    const QFileInfoList entries = dir.entryInfoList(QStringList{QStringLiteral("*.json")},
                                                    QDir::Files,
                                                    QDir::Name | QDir::IgnoreCase);
    for(const QFileInfo &entry : entries)
    {
        fileNames->append(entry.fileName());
    }

    return true;
}

bool GrindingProcessStore::saveCurrent(const GrindingProcessData &data, QString *error)
{
    GrindingProcessData dataToSave = data;
    dataToSave.process.insert(QStringLiteral("updatedAt"), QDateTime::currentDateTime().toString(Qt::ISODate));
    return save(currentProcessFilePath(), dataToSave, error);
}

bool GrindingProcessStore::loadOrCreateCurrent(GrindingProcessData *data, QString *error)
{
    if(data == nullptr)
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Output data pointer is null");
        }
        return false;
    }

    if(QFileInfo::exists(currentProcessFilePath()))
    {
        return load(currentProcessFilePath(), data, error);
    }

    *data = defaultData();
    data->process.insert(QStringLiteral("id"), QStringLiteral("current"));
    data->process.insert(QStringLiteral("name"), QStringLiteral("Current Grinding Process"));
    return saveCurrent(*data, error);
}

bool GrindingProcessStore::saveCurrentAs(const QString &name, QString *error)
{
    const QString fileName = normalizeFileName(name);
    const QString baseName = QFileInfo(fileName).completeBaseName();
    if(baseName.trimmed().isEmpty())
    {
        if(error != nullptr)
        {
            *error = QStringLiteral("Process name is empty");
        }
        return false;
    }

    GrindingProcessData data;
    if(!loadOrCreateCurrent(&data, error))
    {
        return false;
    }

    data.process.insert(QStringLiteral("id"), baseName);
    data.process.insert(QStringLiteral("name"), baseName);
    data.process.insert(QStringLiteral("updatedAt"), QDateTime::currentDateTime().toString(Qt::ISODate));
    return save(processFilePath(fileName, partsDir()), data, error);
}

bool GrindingProcessStore::loadCurrentFrom(const QString &name, const QString &dirPath, QString *error)
{
    GrindingProcessData data;
    if(!load(processFilePath(name, dirPath), &data, error))
    {
        return false;
    }

    data.process.insert(QStringLiteral("id"), QStringLiteral("current"));
    return saveCurrent(data, error);
}

bool GrindingProcessStore::restoreCurrentFromDefault(QString *error)
{
    const QString defaultTemplatePath = processFilePath(QStringLiteral("default_grinding_process"), templatesDir());
    if(!QFileInfo::exists(defaultTemplatePath))
    {
        if(!saveDefaultTemplate(error))
        {
            return false;
        }
    }

    return loadCurrentFrom(QStringLiteral("default_grinding_process"), templatesDir(), error);
}

bool GrindingProcessStore::saveDefaultTemplate(QString *error)
{
    GrindingProcessData data = defaultData();
    data.process.insert(QStringLiteral("id"), QStringLiteral("default"));
    data.process.insert(QStringLiteral("name"), QStringLiteral("Default Grinding Process"));
    return save(processFilePath(QStringLiteral("default_grinding_process"), templatesDir()), data, error);
}
