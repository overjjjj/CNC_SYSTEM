#include "grindingprocessstore.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QSaveFile>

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
        {QStringLiteral("startB2"), 0.0}
    };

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
        {QStringLiteral("measurement"), data.measurement}
    };
}

GrindingProcessData GrindingProcessStore::fromJson(const QJsonObject &object)
{
    GrindingProcessData data = defaultData();

    if(object.value(QStringLiteral("process")).isObject())
    {
        data.process = object.value(QStringLiteral("process")).toObject();
    }
    if(object.value(QStringLiteral("workpiece")).isObject())
    {
        data.workpiece = object.value(QStringLiteral("workpiece")).toObject();
    }
    if(object.value(QStringLiteral("wheel")).isObject())
    {
        data.wheel = object.value(QStringLiteral("wheel")).toObject();
    }
    if(object.value(QStringLiteral("dresser")).isObject())
    {
        data.dresser = object.value(QStringLiteral("dresser")).toObject();
    }
    if(object.value(QStringLiteral("grinding")).isObject())
    {
        data.grinding = object.value(QStringLiteral("grinding")).toObject();
    }
    if(object.value(QStringLiteral("position")).isObject())
    {
        data.position = object.value(QStringLiteral("position")).toObject();
    }
    if(object.value(QStringLiteral("measurement")).isObject())
    {
        data.measurement = object.value(QStringLiteral("measurement")).toObject();
    }

    return data;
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

    QSaveFile file(filePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        if(error != nullptr)
        {
            *error = file.errorString();
        }
        return false;
    }

    const QJsonDocument doc(toJson(data));
    file.write(doc.toJson(QJsonDocument::Indented));
    if(!file.commit())
    {
        if(error != nullptr)
        {
            *error = file.errorString();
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

bool GrindingProcessStore::saveDefaultTemplate(QString *error)
{
    GrindingProcessData data = defaultData();
    data.process.insert(QStringLiteral("id"), QStringLiteral("default"));
    data.process.insert(QStringLiteral("name"), QStringLiteral("Default Grinding Process"));
    return save(processFilePath(QStringLiteral("default_grinding_process"), templatesDir()), data, error);
}
