#ifndef FRM_SYS_AXIS_PROGRAM_H
#define FRM_SYS_AXIS_PROGRAM_H

#include <QWidget>

namespace Ui {
class Frm_Sys_Axis_Program;
}

class Frm_Sys_Axis_Program : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Sys_Axis_Program(QWidget *parent = nullptr);
    ~Frm_Sys_Axis_Program();

private:
    Ui::Frm_Sys_Axis_Program *ui;
};

#endif // FRM_SYS_AXIS_PROGRAM_H
