#define private public
#define protected public
#include "OffsetWidghts/frm_offset_measurement.h"
#include "ui_frm_offset_measurement.h"
#undef protected
#undef private

#include "grindingprocessstore.h"

#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <cmath>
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
    Frm_Offset_Measurement page;

    page.ui->radioButton_3->setChecked(true);
    page.ui->lineEdit->setText(QStringLiteral("measurement_case"));
    page.ui->lineEdit_2->setText(QStringLiteral("1.1"));
    page.ui->lineEdit_3->setText(QStringLiteral("2.2"));
    page.ui->lineEdit_4->setText(QStringLiteral("3.3"));
    page.ui->lineEdit_5->setText(QStringLiteral("4.4"));
    page.ui->lineEdit_6->setText(QStringLiteral("5"));
    page.ui->lineEdit_7->setText(QStringLiteral("6.6"));
    page.ui->lineEdit_8->setText(QStringLiteral("7.7"));
    page.ui->lineEdit_9->setText(QStringLiteral("8.8"));
    page.ui->lineEdit_10->setText(QStringLiteral("9.9"));
    page.ui->lineEdit_11->setText(QStringLiteral("10.1"));
    page.ui->lineEdit_12->setText(QStringLiteral("11.2"));
    page.ui->lineEdit_13->setText(QStringLiteral("12.3"));
    page.ui->lineEdit_14->setText(QStringLiteral("13.4"));
    page.ui->lineEdit_15->setText(QStringLiteral("14.5"));
    page.ui->lineEdit_16->setText(QStringLiteral("15.6"));

    if(!page.SaveUiToCurrentProcess(&error))
    {
        std::cerr << QStringLiteral("SaveUiToCurrentProcess failed: %1").arg(error).toStdString() << std::endl;
        return 2;
    }

    GrindingProcessData current;
    if(!GrindingProcessStore::loadOrCreateCurrent(&current, &error))
    {
        std::cerr << QStringLiteral("loadOrCreateCurrent failed: %1").arg(error).toStdString() << std::endl;
        return 3;
    }

    if(!require(current.process.value(QStringLiteral("name")).toString() == QStringLiteral("measurement_case"), QStringLiteral("process name mismatch"))
        || !require(current.measurement.value(QStringLiteral("mode")).toString() == QStringLiteral("position"), QStringLiteral("measurement mode mismatch"))
        || !require(current.measurement.value(QStringLiteral("count")).toInt() == 5, QStringLiteral("measurement count mismatch"))
        || !require(std::fabs(current.measurement.value(QStringLiteral("startB2")).toDouble() - 15.6) < 0.0001, QStringLiteral("measurement startB2 mismatch")))
    {
        return 4;
    }

    if(!GrindingProcessStore::saveCurrentAs(QStringLiteral("measurement_smoke_case"), &error))
    {
        std::cerr << QStringLiteral("saveCurrentAs failed: %1").arg(error).toStdString() << std::endl;
        return 5;
    }

    page.ui->radioButton->setChecked(true);
    page.ui->lineEdit_2->setText(QStringLiteral("99"));
    if(!page.SaveUiToCurrentProcess(&error))
    {
        std::cerr << QStringLiteral("second SaveUiToCurrentProcess failed: %1").arg(error).toStdString() << std::endl;
        return 6;
    }

    if(!GrindingProcessStore::loadCurrentFrom(QStringLiteral("measurement_smoke_case"), GrindingProcessStore::partsDir(), &error))
    {
        std::cerr << QStringLiteral("loadCurrentFrom failed: %1").arg(error).toStdString() << std::endl;
        return 7;
    }
    page.LoadCurrentProcessToUi();
    if(!require(page.ui->radioButton_3->isChecked(), QStringLiteral("UI mode reload mismatch"))
        || !require(page.ui->lineEdit_2->text().startsWith(QStringLiteral("1.1")), QStringLiteral("UI value reload mismatch")))
    {
        return 8;
    }

    if(!GrindingProcessStore::restoreCurrentFromDefault(&error))
    {
        std::cerr << QStringLiteral("restoreCurrentFromDefault failed: %1").arg(error).toStdString() << std::endl;
        return 9;
    }
    page.LoadCurrentProcessToUi();
    GrindingProcessData restored;
    if(!GrindingProcessStore::loadOrCreateCurrent(&restored, &error))
    {
        std::cerr << QStringLiteral("reload after restore failed: %1").arg(error).toStdString() << std::endl;
        return 10;
    }
    if(!require(restored.measurement.value(QStringLiteral("mode")).toString() == QStringLiteral("diameter"), QStringLiteral("default mode mismatch"))
        || !require(restored.measurement.value(QStringLiteral("count")).toInt() == 1, QStringLiteral("default count mismatch"))
        || !require(restored.measurement.value(QStringLiteral("probeDiameter")).toDouble() == 0.0, QStringLiteral("default probeDiameter mismatch")))
    {
        return 11;
    }

    page.ui->radioButton_2->setChecked(true);
    page.ui->lineEdit->setText(QStringLiteral("preview_case"));
    page.ui->lineEdit_2->setText(QStringLiteral("21.1"));
    page.ui->lineEdit_3->setText(QStringLiteral("22.2"));
    page.ui->lineEdit_4->setText(QStringLiteral("23.3"));
    page.ui->lineEdit_5->setText(QStringLiteral("24.4"));
    page.ui->lineEdit_6->setText(QStringLiteral("3"));
    page.ui->lineEdit_7->setText(QStringLiteral("26.6"));
    page.ui->lineEdit_8->setText(QStringLiteral("27.7"));
    page.ui->lineEdit_9->setText(QStringLiteral("28.8"));
    page.ui->lineEdit_10->setText(QStringLiteral("29.9"));
    page.ui->lineEdit_11->setText(QStringLiteral("30.1"));
    page.ui->lineEdit_12->setText(QStringLiteral("31.2"));
    page.ui->lineEdit_13->setText(QStringLiteral("32.3"));
    page.ui->lineEdit_14->setText(QStringLiteral("33.4"));
    page.ui->lineEdit_15->setText(QStringLiteral("34.5"));
    page.ui->lineEdit_16->setText(QStringLiteral("35.6"));

    QJsonObject measurement;
    QString processName;
    if(!page.ReadMeasurementToJson(&measurement, &processName, &error))
    {
        std::cerr << QStringLiteral("ReadMeasurementToJson failed: %1").arg(error).toStdString() << std::endl;
        return 12;
    }

    QString preview;
    if(!page.BuildDownloadPreview(measurement, processName, &preview, &error))
    {
        std::cerr << QStringLiteral("BuildDownloadPreview failed: %1").arg(error).toStdString() << std::endl;
        return 13;
    }

    QString previewPath;
    if(!page.SaveDownloadPreview(preview, &previewPath, &error))
    {
        std::cerr << QStringLiteral("SaveDownloadPreview failed: %1").arg(error).toStdString() << std::endl;
        return 14;
    }

    if(!require(QFileInfo::exists(previewPath), QStringLiteral("Preview file missing"))
        || !require(preview.contains(QStringLiteral("measurement.mode = diameter")), QStringLiteral("Preview missing mode line"))
        || !require(preview.contains(QStringLiteral("measurement.startB2 = 35.600")), QStringLiteral("Preview missing startB2 line")))
    {
        return 15;
    }

    std::cout << "OK\n";
    std::cout << QDir::toNativeSeparators(baseDir).toStdString() << std::endl;
    std::cout << QDir::toNativeSeparators(previewPath).toStdString() << std::endl;
    return 0;
}
