#include "../grindingprocessstore.h"

#include <QCoreApplication>
#include <QDir>
#include <QJsonObject>
#include <QStringList>
#include <QTemporaryDir>

#include <cstdio>

static int fail(const QString &message)
{
    std::fprintf(stderr, "%s\n", message.toLocal8Bit().constData());
    return 1;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    GrindingProcessData data = GrindingProcessStore::defaultData();
    QStringList errors;
    if(!GrindingProcessStore::validate(data, &errors))
    {
        return fail(QStringLiteral("Default data should be valid: %1").arg(errors.join(QStringLiteral("; "))));
    }

    QJsonObject legacy;
    legacy.insert(QStringLiteral("process"), QJsonObject{{QStringLiteral("name"), QStringLiteral("Legacy")}});
    legacy.insert(QStringLiteral("workpiece"), QJsonObject{{QStringLiteral("innerDiameter"), 25.0}});

    const GrindingProcessData loadedLegacy = GrindingProcessStore::fromJson(legacy);
    if(loadedLegacy.process.value(QStringLiteral("version")).toString() != QStringLiteral("1.0"))
    {
        return fail(QStringLiteral("Missing default process.version after legacy merge"));
    }
    if(loadedLegacy.workpiece.value(QStringLiteral("outerDiameter")).toDouble(-1.0) != 0.0)
    {
        return fail(QStringLiteral("Missing default workpiece.outerDiameter after legacy merge"));
    }
    if(loadedLegacy.workpiece.value(QStringLiteral("innerDiameter")).toDouble() != 25.0)
    {
        return fail(QStringLiteral("Legacy workpiece.innerDiameter was not preserved"));
    }

    GrindingProcessData invalid = data;
    invalid.grinding.insert(QStringLiteral("passCount"), -1);
    if(GrindingProcessStore::validate(invalid, &errors))
    {
        return fail(QStringLiteral("Invalid passCount should fail validation"));
    }

    QTemporaryDir tempDir;
    if(!tempDir.isValid())
    {
        return fail(QStringLiteral("Failed to create temporary directory"));
    }

    const QString filePath = QDir(tempDir.path()).filePath(QStringLiteral("smoke_process.json"));
    data.process.insert(QStringLiteral("name"), QStringLiteral("Smoke Process"));
    QString error;
    if(!GrindingProcessStore::save(filePath, data, &error))
    {
        return fail(QStringLiteral("Save failed: %1").arg(error));
    }

    GrindingProcessData roundTrip;
    if(!GrindingProcessStore::load(filePath, &roundTrip, &error))
    {
        return fail(QStringLiteral("Load failed: %1").arg(error));
    }
    if(roundTrip.process.value(QStringLiteral("name")).toString() != QStringLiteral("Smoke Process"))
    {
        return fail(QStringLiteral("Round-trip process.name mismatch"));
    }

    QDir::setCurrent(tempDir.path());
    GrindingProcessData currentProcess;
    if(!GrindingProcessStore::loadOrCreateCurrent(&currentProcess, &error))
    {
        return fail(QStringLiteral("Load/create current process failed: %1").arg(error));
    }
    if(currentProcess.process.value(QStringLiteral("id")).toString() != QStringLiteral("current"))
    {
        return fail(QStringLiteral("Current process id mismatch"));
    }

    currentProcess.workpiece.insert(QStringLiteral("innerDiameter"), 32.0);
    if(!GrindingProcessStore::saveCurrent(currentProcess, &error))
    {
        return fail(QStringLiteral("Save current process failed: %1").arg(error));
    }

    GrindingProcessData reloadedCurrent;
    if(!GrindingProcessStore::loadOrCreateCurrent(&reloadedCurrent, &error))
    {
        return fail(QStringLiteral("Reload current process failed: %1").arg(error));
    }
    if(reloadedCurrent.workpiece.value(QStringLiteral("innerDiameter")).toDouble() != 32.0)
    {
        return fail(QStringLiteral("Current process round-trip value mismatch"));
    }

    if(!GrindingProcessStore::saveCurrentAs(QStringLiteral("part_a"), &error))
    {
        return fail(QStringLiteral("Save current as part_a failed: %1").arg(error));
    }

    currentProcess.workpiece.insert(QStringLiteral("innerDiameter"), 48.0);
    if(!GrindingProcessStore::saveCurrent(currentProcess, &error))
    {
        return fail(QStringLiteral("Save modified current process failed: %1").arg(error));
    }
    if(!GrindingProcessStore::saveCurrentAs(QStringLiteral("part_b.json"), &error))
    {
        return fail(QStringLiteral("Save current as part_b failed: %1").arg(error));
    }

    QStringList files;
    if(!GrindingProcessStore::listProcessFiles(&files, GrindingProcessStore::partsDir(), &error))
    {
        return fail(QStringLiteral("List process files failed: %1").arg(error));
    }
    if(!files.contains(QStringLiteral("part_a.json")) || !files.contains(QStringLiteral("part_b.json")))
    {
        return fail(QStringLiteral("Saved process files missing from list: %1").arg(files.join(QStringLiteral(","))));
    }

    if(!GrindingProcessStore::loadCurrentFrom(QStringLiteral("part_a"), GrindingProcessStore::partsDir(), &error))
    {
        return fail(QStringLiteral("Load part_a as current failed: %1").arg(error));
    }

    GrindingProcessData loadedPartA;
    if(!GrindingProcessStore::loadOrCreateCurrent(&loadedPartA, &error))
    {
        return fail(QStringLiteral("Reload part_a current failed: %1").arg(error));
    }
    if(loadedPartA.workpiece.value(QStringLiteral("innerDiameter")).toDouble() != 32.0)
    {
        return fail(QStringLiteral("Loaded part_a current value mismatch"));
    }
    if(loadedPartA.process.value(QStringLiteral("id")).toString() != QStringLiteral("current"))
    {
        return fail(QStringLiteral("Loaded current process id should be current"));
    }

    loadedPartA.workpiece.insert(QStringLiteral("innerDiameter"), 64.0);
    if(!GrindingProcessStore::saveCurrent(loadedPartA, &error))
    {
        return fail(QStringLiteral("Save current before restore default failed: %1").arg(error));
    }
    if(!GrindingProcessStore::restoreCurrentFromDefault(&error))
    {
        return fail(QStringLiteral("Restore current from default failed: %1").arg(error));
    }

    GrindingProcessData restoredDefault;
    if(!GrindingProcessStore::loadOrCreateCurrent(&restoredDefault, &error))
    {
        return fail(QStringLiteral("Reload restored default failed: %1").arg(error));
    }
    if(restoredDefault.workpiece.value(QStringLiteral("innerDiameter")).toDouble() != 0.0)
    {
        return fail(QStringLiteral("Restored default value mismatch"));
    }

    std::fprintf(stderr, "GrindingProcessStore smoke test passed\n");
    return 0;
}
