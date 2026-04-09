// Qt Calculator Application
// Author: Zaid Alnemer

// Making sure that this header is not included more than once as that can lead to a lot of problems
#ifndef CALC_H
#define CALC_H

#include <QMainWindow>

// Use the standard UI namespace which is tied to the .ui file (under the forms folder)
namespace Ui { class Calc; }

class Calc : public QMainWindow {
    // Declares our class as a QObject which is the base class for all Qt objects
    Q_OBJECT // QObjects handle events

public:
    // Declare a constructor and by passing nullptr we state this widget has no parent
    explicit Calc(QWidget *parent = nullptr);

    ~Calc(); // Destructor which is going to free resources like any other destructor

private:
    Ui::Calc *ui;

    // These slots are executed when a signal is submitted (Ex. Number button is clicked)
private slots :
    void NumPressed();
    void MathButtonPressed();
    void EqualButtonPressed();
    void ChangeNumberSign();
    void ClearDisplay();
    void MemButtonPressed();
};

#endif // CALC_H
