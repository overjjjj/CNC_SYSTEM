#ifndef FRM_MESSAGE_BOX_H
#define FRM_MESSAGE_BOX_H

#include <QWidget>

namespace Ui {
class Frm_Message_Box;
}

class Frm_Message_Box : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Message_Box(QWidget *parent = nullptr);
    ~Frm_Message_Box();

private:
    Ui::Frm_Message_Box *ui;
};

#endif // FRM_MESSAGE_BOX_H
