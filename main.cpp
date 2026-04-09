// Qt Calculator Application
// Author: Zaid Alnemer

#include "calc.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv); // The main application

    // Create and open the calculator
    Calc calculator;
    calculator.show();

    return app.exec(); // Display the calculator
}
