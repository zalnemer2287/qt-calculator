
---

# 🧮 3. Qt Calculator — README

```md
# Qt Calculator

A desktop calculator application built with C++ and Qt.

## Features
- Basic arithmetic operations (+, -, *, /)
- Power function
- Memory functions (MC, MR, MS, M+, M-)
- Change sign (+/-)
- Clear display
- Responsive button input

## Tech Stack
- C++
- Qt Widgets
- Qt Designer
- qmake

## Project Structure
- `main.cpp` – application entry point
- `calc.cpp / .h` – application logic
- `calc.ui` – UI layout
- `.pro` file – Qt project configuration

## How to Run

### Option 1 (Recommended)
1. Install Qt and Qt Creator
2. Clone or download this repository
3. Open the `.pro` file
3. Configure project (Desktop Kit)
4. Click Run

### Option 2 (Command Line)

```bash
qmake
make
./QtCalculator
