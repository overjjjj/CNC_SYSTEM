#ifndef FRM_OFFSETMAGAZINELIST_H
#define FRM_OFFSETMAGAZINELIST_H

#include <QWidget>

namespace Ui {
class Frm_OffsetMagazineList;
}

class Frm_OffsetMagazineList : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_OffsetMagazineList(QWidget *parent = nullptr);
    ~Frm_OffsetMagazineList();

private:
    Ui::Frm_OffsetMagazineList *ui;
};

#endif // FRM_OFFSETMAGAZINELIST_H
