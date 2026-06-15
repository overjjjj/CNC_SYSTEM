#ifndef FRM_SYS_DIAGN_H
#define FRM_SYS_DIAGN_H

#include <QWidget>
#include "frm_sys_mainaxisstatis_diag.h"

namespace Ui {
class Frm_Sys_Diagn;
}

class Frm_Sys_Diagn : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Diagn(QWidget *parent = nullptr);
    ~Frm_Sys_Diagn();

private:
    Ui::Frm_Sys_Diagn *ui;
};

#endif // FRM_SYS_DIAGN_H
