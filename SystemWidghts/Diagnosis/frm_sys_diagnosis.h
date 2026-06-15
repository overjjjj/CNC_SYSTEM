#ifndef FRM_SYS_DIAGNOSIS_H
#define FRM_SYS_DIAGNOSIS_H

#include <QWidget>

namespace Ui {
class Frm_Sys_Diagnosis;
}

class Frm_Sys_Diagnosis : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Diagnosis(QWidget *parent = nullptr);
    ~Frm_Sys_Diagnosis();

private:
    Ui::Frm_Sys_Diagnosis *ui;
};

#endif // FRM_SYS_DIAGNOSIS_H
