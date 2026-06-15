#ifndef FRM_GRIND_AND_POLISH_H
#define FRM_GRIND_AND_POLISH_H

#include <QWidget>

namespace Ui {
class Frm_Grind_And_Polish;
}

class Frm_Grind_And_Polish : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Grind_And_Polish(QWidget *parent = nullptr);
    ~Frm_Grind_And_Polish();

private:
    Ui::Frm_Grind_And_Polish *ui;
};

#endif // FRM_GRIND_AND_POLISH_H
