#ifndef FRM_SYS_PANEL_DIAGNOSIS_H
#define FRM_SYS_PANEL_DIAGNOSIS_H

#include <QLabel>
#include <QSettings>
#include <QTableWidget>
#include <QTimer>
#include <QWidget>

class Frm_Sys_Panel_Diagnosis : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Panel_Diagnosis(QWidget *parent = nullptr);
    ~Frm_Sys_Panel_Diagnosis();

signals:
    void SendData(QByteArray strSendData, QString strComWidght, int type = 0, int id = 0);

public slots:
    void SelectButtonSlot(QString btnName);
    void StateRefresh();
    void TimeStart();
    void TimeStop();

private:
    struct PanelGroupView
    {
        QLabel *valueLabel;
        QTableWidget *table;
    };

    void BuildUi();
    void SetPageBackground();
    void InitTable(QTableWidget *table);
    QWidget *CreateGroup(const QString &title, PanelGroupView *group);
    void RefreshGroup(const PanelGroupView &group,
                      const QString &inputName,
                      const QString &lampName,
                      uint32_t inputValue,
                      uint32_t lampValue,
                      const QStringList &bitNames);

    QTimer *timer;
    QSettings *m_sysParameter;
    PanelGroupView m_p2092;
    PanelGroupView m_p2093;
    PanelGroupView m_p2094;
};

#endif // FRM_SYS_PANEL_DIAGNOSIS_H
