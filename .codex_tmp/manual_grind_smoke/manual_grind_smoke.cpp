#define private public
#define protected public
#include "OffsetWidghts/frm_offset_grind_manual.h"
#undef protected
#undef private

#include "grindingparameterpreviewrules.h"
#include "grindingprocessstore.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <iostream>

int MainWindow::m_nCurrentPrecision = 3;
int MainWindow::m_nWidghtIndexLast = 0;
int MainWindow::m_nWidghtIndexNow = 0;
QString MainWindow::m_strWidghtNameNow = QString();

static bool require(bool condition, const QString &message)
{
    if(!condition)
    {
        std::cerr << message.toStdString() << std::endl;
        return false;
    }
    return true;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);

    const QString baseDir = QDir::currentPath() + QStringLiteral("/smoke_runtime");
    QDir().mkpath(baseDir);
    if(!QDir::setCurrent(baseDir))
    {
        std::cerr << "Failed to set current dir" << std::endl;
        return 1;
    }

    QString error;
    Frm_Offset_Grind_Manual page;
    if(!require(page.lineEdit_ManualGrindAndPolish.size() == 36, QStringLiteral("Expected 36 manual line edits")))
    {
        return 2;
    }

    for(int i = 0; i < page.lineEdit_ManualGrindAndPolish.size(); ++i)
    {
        page.lineEdit_ManualGrindAndPolish.at(i)->setText(QString::number(i + 1));
    }

    if(!page.SaveUiToCurrentProcess(&error))
    {
        std::cerr << QStringLiteral("SaveUiToCurrentProcess failed: %1").arg(error).toStdString() << std::endl;
        return 3;
    }

    GrindingProcessData current;
    if(!GrindingProcessStore::loadOrCreateCurrent(&current, &error))
    {
        std::cerr << QStringLiteral("loadOrCreateCurrent failed: %1").arg(error).toStdString() << std::endl;
        return 4;
    }

    if(!require(current.manualGrinding.value(QStringLiteral("field01")).toDouble() == 1.0, QStringLiteral("field01 mismatch after save"))
        || !require(current.manualGrinding.value(QStringLiteral("field36")).toDouble() == 36.0, QStringLiteral("field36 mismatch after save")))
    {
        return 5;
    }

    if(!GrindingProcessStore::saveCurrentAs(QStringLiteral("manual_smoke_case"), &error))
    {
        std::cerr << QStringLiteral("saveCurrentAs failed: %1").arg(error).toStdString() << std::endl;
        return 6;
    }

    page.lineEdit_ManualGrindAndPolish.at(0)->setText(QStringLiteral("999"));
    if(!page.SaveUiToCurrentProcess(&error))
    {
        std::cerr << QStringLiteral("second SaveUiToCurrentProcess failed: %1").arg(error).toStdString() << std::endl;
        return 7;
    }

    if(!GrindingProcessStore::loadCurrentFrom(QStringLiteral("manual_smoke_case"), GrindingProcessStore::partsDir(), &error))
    {
        std::cerr << QStringLiteral("loadCurrentFrom failed: %1").arg(error).toStdString() << std::endl;
        return 8;
    }
    page.LoadCurrentProcessToUi();
    if(!require(page.lineEdit_ManualGrindAndPolish.at(0)->text().startsWith(QStringLiteral("1")), QStringLiteral("UI reload mismatch after loadCurrentFrom")))
    {
        return 9;
    }

    if(!GrindingProcessStore::restoreCurrentFromDefault(&error))
    {
        std::cerr << QStringLiteral("restoreCurrentFromDefault failed: %1").arg(error).toStdString() << std::endl;
        return 10;
    }
    page.LoadCurrentProcessToUi();
    GrindingProcessData restored;
    if(!GrindingProcessStore::loadOrCreateCurrent(&restored, &error))
    {
        std::cerr << QStringLiteral("reload after restore failed: %1").arg(error).toStdString() << std::endl;
        return 11;
    }
    if(!require(restored.manualGrinding.value(QStringLiteral("field01")).toDouble() == 0.0, QStringLiteral("Expected field01 to reset to 0 after restore default"))
        || !require(restored.manualGrinding.value(QStringLiteral("field36")).toDouble() == 0.0, QStringLiteral("Expected field36 to reset to 0 after restore default")))
    {
        return 12;
    }

    for(int i = 0; i < page.lineEdit_ManualGrindAndPolish.size(); ++i)
    {
        page.lineEdit_ManualGrindAndPolish.at(i)->setText(QString::number(i + 1));
    }
    const GrindingParameterPreviewRules rules = GrindingParameterPreviewRuleSet::manualRules();
    QString preview;
    if(!page.BuildDownloadPreview(page.lineEdit_ManualGrindAndPolish,
                                  rules.pVariables,
                                  rules.parameterNames,
                                  rules.units,
                                  rules.ranges,
                                  rules.confirmationNotes,
                                  rules.enumIndexes,
                                  rules.nonNegativeIndexes,
                                  QStringLiteral("manual"),
                                  &preview,
                                  &error))
    {
        std::cerr << QStringLiteral("BuildDownloadPreview failed: %1").arg(error).toStdString() << std::endl;
        return 12;
    }

    QString previewPath;
    if(!page.SaveDownloadPreview(preview, &previewPath, &error))
    {
        std::cerr << QStringLiteral("SaveDownloadPreview failed: %1").arg(error).toStdString() << std::endl;
        return 13;
    }

    if(!require(QFileInfo::exists(previewPath), QStringLiteral("Preview file missing"))
        || !require(preview.contains(QStringLiteral("P2001 = 1")), QStringLiteral("Preview content missing expected P2001 line")))
    {
        return 14;
    }

    std::cout << "OK\n";
    std::cout << QDir::toNativeSeparators(baseDir).toStdString() << std::endl;
    std::cout << QDir::toNativeSeparators(previewPath).toStdString() << std::endl;
    return 0;
}
