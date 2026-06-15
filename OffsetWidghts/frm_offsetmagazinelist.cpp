#include "frm_offsetmagazinelist.h"
#include "ui_frm_offsetmagazinelist.h"

Frm_OffsetMagazineList::Frm_OffsetMagazineList(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_OffsetMagazineList)
{
    ui->setupUi(this);
}

Frm_OffsetMagazineList::~Frm_OffsetMagazineList()
{
    delete ui;
}
