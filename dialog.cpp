#include "dialog.h"
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>

Dialog::Dialog(QWidget *parent)
    : QDialog(parent),
    display(nullptr),
    pendingOperator(""),
    storedValue(0.0),
    waitingForOperand(false)
{
    createWidgets();
    createLayout();
    applyStyle();
}

void Dialog::createWidgets()
{
    display = new QLineEdit("0");
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setMinimumHeight(40);
}

void Dialog::createLayout()
{
    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(6);

    // Number buttons 0–9
    QVector<QPushButton*> digits(10);
    for (int i = 0; i <= 9; ++i) {
        digits[i] = new QPushButton(QString::number(i));
        digits[i]->setMinimumSize(40, 40);
        connect(digits[i], &QPushButton::clicked, this, &Dialog::digitPressed);
    }

    QPushButton *dot = new QPushButton(".");
    dot->setMinimumSize(40, 40);
    connect(dot, &QPushButton::clicked, this, &Dialog::decimalPressed);

    QPushButton *add = new QPushButton("+");
    QPushButton *sub = new QPushButton("-");
    QPushButton *mul = new QPushButton("×");
    QPushButton *div = new QPushButton("÷");

    for (auto b : {add, sub, mul, div}) {
        b->setMinimumSize(40, 40);
        connect(b, &QPushButton::clicked, this, &Dialog::operatorPressed);
    }

    QPushButton *eq = new QPushButton("=");
    eq->setMinimumSize(40, 40);
    connect(eq, &QPushButton::clicked, this, &Dialog::equalsPressed);

    QPushButton *c = new QPushButton("C");
    QPushButton *ac = new QPushButton("AC");
    c->setMinimumSize(40, 40);
    ac->setMinimumSize(40, 40);

    connect(c, &QPushButton::clicked, this, &Dialog::clearPressed);
    connect(ac, &QPushButton::clicked, this, &Dialog::allClearPressed);

    // Layout (You can change arrangement freely)
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(display);

    grid->addWidget(ac, 0, 0);
    grid->addWidget(c,  0, 1);
    grid->addWidget(div,0, 2);
    grid->addWidget(mul,0, 3);

    grid->addWidget(digits[7], 1, 0);
    grid->addWidget(digits[8], 1, 1);
    grid->addWidget(digits[9], 1, 2);
    grid->addWidget(sub,       1, 3);

    grid->addWidget(digits[4], 2, 0);
    grid->addWidget(digits[5], 2, 1);
    grid->addWidget(digits[6], 2, 2);
    grid->addWidget(add,       2, 3);

    grid->addWidget(digits[1], 3, 0);
    grid->addWidget(digits[2], 3, 1);
    grid->addWidget(digits[3], 3, 2);
    grid->addWidget(eq,        3, 3, 2, 1);

    grid->addWidget(digits[0], 4, 0, 1, 2);
    grid->addWidget(dot,       4, 2);

    mainLayout->addLayout(grid);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    setLayout(mainLayout);
}

void Dialog::applyStyle()
{
    setWindowTitle("untitled1 - Calculator");
    setFixedSize(260, 320);
}

double Dialog::displayValue() const
{
    bool ok;
    return display->text().toDouble(&ok);
}

void Dialog::setDisplayValue(double value)
{
    display->setText(QString::number(value, 'g', 15));
}

void Dialog::digitPressed()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString d = btn->text();

    if (waitingForOperand) {
        display->setText(d);
        waitingForOperand = false;
    } else {
        if (display->text() == "0")
            display->setText(d);
        else
            display->setText(display->text() + d);
    }
}

void Dialog::decimalPressed()
{
    if (waitingForOperand) {
        display->setText("0");
        waitingForOperand = false;
    }
    if (!display->text().contains('.'))
        display->setText(display->text() + ".");
}

void Dialog::clearPressed()
{
    display->setText("0");
    waitingForOperand = true;
}

void Dialog::allClearPressed()
{
    display->setText("0");
    pendingOperator.clear();
    storedValue = 0.0;
    waitingForOperand = false;
}

void Dialog::operatorPressed()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString op = btn->text();
    double val = displayValue();

    if (!pendingOperator.isEmpty()) {
        if      (pendingOperator == "+") storedValue += val;
        else if (pendingOperator == "-") storedValue -= val;
        else if (pendingOperator == "×") storedValue *= val;
        else if (pendingOperator == "÷") {
            if (val == 0) { display->setText("Error"); pendingOperator=""; waitingForOperand=true; return; }
            storedValue /= val;
        }
        setDisplayValue(storedValue);
    } else {
        storedValue = val;
    }

    pendingOperator = op;
    waitingForOperand = true;
}

void Dialog::equalsPressed()
{
    double val = displayValue();

    if (pendingOperator.isEmpty()) {
        setDisplayValue(val);
        return;
    }

    if      (pendingOperator == "+") storedValue += val;
    else if (pendingOperator == "-") storedValue -= val;
    else if (pendingOperator == "×") storedValue *= val;
    else if (pendingOperator == "÷") {
        if (val == 0) { display->setText("Error"); pendingOperator=""; waitingForOperand=true; return; }
        storedValue /= val;
    }

    setDisplayValue(storedValue);
    pendingOperator.clear();
    waitingForOperand = true;
}
