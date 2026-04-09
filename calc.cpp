// Qt Calculator Application
// Author: Zaid Alnemer

#include "calc.h"
#include "ui_calc.h"
#include <cmath>
#include <QRegularExpression>

/* Defining Tracked Variables */

double calcVal = 0.0; // Holds current value of calculation
double memVal = 0.0; // Holds current value stored in memory

// Will define if this was the last math button clicked
bool divTrigger = false;
bool multTrigger = false;
bool addTrigger = false;
bool subTrigger = false;
bool powTrigger = false;

// Constructor
Calc::Calc(QWidget *parent) : QMainWindow(parent), ui(new Ui::Calc) {
    ui->setupUi(this); // Setup the UI
    this->setFixedSize(QSize(610,260)); // Setting window size and making it fixed (i.e. user cannot resize)
    this->setWindowIcon(QIcon(":/imgs/calculator.png")); // Setting Window Icon
    this->setWindowTitle(tr("Calculator")); // Setting window title
    ui->Display->setText(QString::number(calcVal)); // Put 0.0 in Display

    QPushButton *numButtons[10]; // Will hold references to all the number buttons

    // Cycle through locating the buttons
    for(int i = 0; i < 10; ++i) {
        QString butName = "Button" + QString::number(i);

        // Get the buttons by name and add to array
        numButtons[i] = Calc::findChild<QPushButton *>(butName);

        // When the button is released call num_pressed()
        connect(numButtons[i], SIGNAL(released()), this, SLOT(NumPressed()));
    }

    // Connect signals and slots for math buttons
    connect(ui->Add, SIGNAL(released()), this, SLOT(MathButtonPressed()));
    connect(ui->Subtract, SIGNAL(released()), this, SLOT(MathButtonPressed()));
    connect(ui->Multiply, SIGNAL(released()), this, SLOT(MathButtonPressed()));
    connect(ui->Divide, SIGNAL(released()), this, SLOT(MathButtonPressed()));
    connect(ui->Power, SIGNAL(released()), this, SLOT(MathButtonPressed()));

    // Connect signals and slots for mem buttons
    connect(ui->MemAdd, SIGNAL(released()), this, SLOT(MemButtonPressed()));
    connect(ui->MemSubtract, SIGNAL(released()), this, SLOT(MemButtonPressed()));
    connect(ui->MemStore, SIGNAL(released()), this, SLOT(MemButtonPressed()));
    connect(ui->MemClear, SIGNAL(released()), this, SLOT(MemButtonPressed()));
    connect(ui->MemRecall, SIGNAL(released()), this, SLOT(MemButtonPressed()));

    connect(ui->Equals, SIGNAL(released()), this, SLOT(EqualButtonPressed())); // Connect equals button functionality

    connect(ui->ChangeSign, SIGNAL(released()), this, SLOT(ChangeNumberSign())); // Connect change sign button functionality

    connect(ui->Clear, SIGNAL(released()), this, SLOT(ClearDisplay())); // Connect AC button to functionality
}

Calc::~Calc() {
    delete ui;
}

void Calc::NumPressed(){
    QPushButton *button = (QPushButton *)sender(); // Sender returns a pointer to the button pressed

    QString butVal = button->text(); // Get number on button

    QString displayVal = ui->Display->text(); // Get the value in the display

    if((displayVal.toDouble() == 0) || (displayVal.toDouble() == 0.0)) {
        ui->Display->setText(butVal); // calcVal = butVal.toDouble();
    } else {
        QString newVal = displayVal + butVal; // Put the new number to the right of whats there

        double dblNewVal = newVal.toDouble(); // Double version of number

        // Set value in display and allow up to 16 digits before using exponents
        ui->Display->setText(QString::number(dblNewVal, 'g', 16));
    }
}

void Calc::MathButtonPressed() {
    // Cancel out previous math button clicks
    divTrigger = false;
    multTrigger = false;
    addTrigger = false;
    subTrigger = false;
    powTrigger = false;

    // Store current value in Display
    QString displayVal = ui->Display->text();
    calcVal = displayVal.toDouble();

    QPushButton *button = (QPushButton *)sender(); // Sender returns a pointer to the button pressed

    QString butVal = button->text(); // Get math symbol on the button

    if(QString::compare(butVal, "/", Qt::CaseInsensitive) == 0) {
        divTrigger = true;
    } else if(QString::compare(butVal, "*", Qt::CaseInsensitive) == 0) {
        multTrigger = true;
    } else if(QString::compare(butVal, "+", Qt::CaseInsensitive) == 0) {
        addTrigger = true;
    } else if(QString::compare(butVal, "-", Qt::CaseInsensitive) == 0) {
        subTrigger = true;
    } else {
        powTrigger = true;
    }
    ui->Display->setText(""); // Clear display
}

void Calc::EqualButtonPressed() {
    // Holds new calculation
    double solution = 0.0;

    // Get value in display
    QString displayVal = ui->Display->text();
    double dblDisplayVal = displayVal.toDouble();

    // Make sure a math button was pressed
    if(addTrigger || subTrigger || multTrigger || divTrigger || powTrigger) {
        if(addTrigger){
            solution = calcVal + dblDisplayVal;
        } else if(subTrigger){
            solution = calcVal - dblDisplayVal;
        } else if(multTrigger){
            solution = calcVal * dblDisplayVal;
        } else if (divTrigger) {
            solution = calcVal / dblDisplayVal;
        } else {
            solution = pow(calcVal, dblDisplayVal);
        }
    }
    ui->Display->setText(QString::number(solution)); // Put solution in display
}

void Calc::MemButtonPressed() {
    QPushButton *button = (QPushButton *)sender(); // Sender returns a pointer to the button pressed
    QString butVal = button->text(); // Get symbol on the button

    // Get value in display
    QString displayVal = ui->Display->text();
    double dblDisplayVal = displayVal.toDouble();

    if(QString::compare(butVal, "MC", Qt::CaseInsensitive) == 0) {
        memVal = 0.0;
    } else if(QString::compare(butVal, "MS", Qt::CaseInsensitive) == 0) {
        memVal = dblDisplayVal;
    } else if(QString::compare(butVal, "MR", Qt::CaseInsensitive) == 0) {
        ui->Display->setText(QString::number(memVal)); // Put memValue in display
    } else if(QString::compare(butVal, "M+", Qt::CaseInsensitive) == 0) {
        memVal += dblDisplayVal;
    } else {
        memVal -= dblDisplayVal;
    }
}

void Calc::ChangeNumberSign() {
    QString displayVal = ui->Display->text(); // Get the value in the display

    QRegularExpression reg("[-+]?[0-9.]*");

    // If it is a number change the sign
    if (reg.match(displayVal).hasMatch()) {
        double dblDisplayVal = displayVal.toDouble();
        double dblDisplayValSign = -1 * dblDisplayVal;

        ui->Display->setText(QString::number(dblDisplayValSign)); // Put solution in display
    }
}

void Calc::ClearDisplay() {
    ui->Display->clear(); // Clear Display
    calcVal = 0.0; // Clear Calc Value
    ui->Display->setText(QString::number(calcVal)); // Put 0.0 in Display
}
