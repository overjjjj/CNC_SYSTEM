#ifndef HMIDESIGNSTYLE_H
#define HMIDESIGNSTYLE_H

#include <QString>

class QAbstractItemView;
class QHeaderView;
class QSettings;

class HmiDesignStyle
{
public:
    static QString fontName(QSettings *settings);
    static int mediumFontSize(QSettings *settings);

    static QString appBackground();
    static QString pageBackground();
    static QString panelStyle(const QString &objectName);
    static QString titleBarStyle(const QString &fontName, int pointSize = 13);
    static QString messageBarStyle(const QString &fontName, int pointSize);
    static QString infoTagStyle(const QString &fontName, int pointSize);
    static QString pageTagStyle(const QString &fontName, int pointSize);
    static QString subPageTagStyle(const QString &fontName, int pointSize);
    static QString promptBoxStyle(const QString &fontName);
    static QString navButtonStyle(const QString &fontName, int pointSize, bool selected = false);
    static QString actionButtonStyle(const QString &fontName, int pointSize);
    static QString connectionStateStyle(const QString &state);
    static QString dataViewStyle(const QString &fontName, int pointSize);
    static QString dataHeaderStyle(const QString &fontName, int pointSize);
    static QString valueBoxStyle(const QString &fontName, int pointSize, bool strong = false);
    static QString mutedTextStyle(const QString &fontName, int pointSize);

    static void applyDataView(QAbstractItemView *view, const QString &fontName, int pointSize);
    static void applyHeader(QHeaderView *header, const QString &fontName, int pointSize);
};

#endif // HMIDESIGNSTYLE_H
