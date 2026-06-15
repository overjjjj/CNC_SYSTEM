#ifndef FRM_OFFESTMAGAZINELIST_H
#define FRM_OFFESTMAGAZINELIST_H

#include <QWidget>

namespace Ui {
class Frm_OffestMagazineList;
}

class Frm_OffestMagazineList : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_OffestMagazineList(QWidget *parent = nullptr);
    ~Frm_OffestMagazineList();

private:
    Ui::Frm_OffestMagazineList *ui;
};

#endif // FRM_OFFESTMAGAZINELIST_H
