#ifndef FRM_OFFSET_PARAMETER_H
#define FRM_OFFSET_PARAMETER_H

#include <QWidget>

namespace Ui {
class Frm_Offset_Parameter;
}

class Frm_Offset_Parameter : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Offset_Parameter(QWidget *parent = nullptr);
    ~Frm_Offset_Parameter();

private:
    Ui::Frm_Offset_Parameter *ui;
};

#endif // FRM_OFFSET_PARAMETER_H
