#ifndef GUIDEFORM_PITCH_H
#define GUIDEFORM_PITCH_H

#include <QWidget>

namespace Ui {
class GuideForm_Pitch;
}

class GuideForm_Pitch : public QWidget
{
    Q_OBJECT

public:
    explicit GuideForm_Pitch(QWidget *parent = nullptr);
    ~GuideForm_Pitch();

private:
    Ui::GuideForm_Pitch *ui;
};

#endif // GUIDEFORM_PITCH_H
