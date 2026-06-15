#include "frm_offestmagazinelist.h"
#include "ui_frm_offestmagazinelist.h"

Frm_OffestMagazineList::Frm_OffestMagazineList(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Frm_OffestMagazineList)
{
    ui->setupUi(this);
}

Frm_OffestMagazineList::~Frm_OffestMagazineList()
{
    delete ui;
}
