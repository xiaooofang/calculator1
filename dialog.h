#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

class QLineEdit;
class QPushButton;

class Dialog : public QDialog
{
    Q_OBJECT
public:
    explicit Dialog(QWidget *parent = nullptr);

private slots:
    void digitPressed();
    void decimalPressed();
    void clearPressed();       // C
    void allClearPressed();    // AC
    void operatorPressed();
    void equalsPressed();

private:
    void createWidgets();
    void createLayout();
    void applyStyle();

    double displayValue() const;
    void setDisplayValue(double value);

    QLineEdit *display;
    QString pendingOperator;
    double storedValue;
    bool waitingForOperand;
};

#endif // DIALOG_H
