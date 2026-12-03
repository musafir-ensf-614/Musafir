#ifndef PAYMENTDIALOG_H
#define PAYMENTDIALOG_H

#include <memory>
#include <QComboBox>
#include <QDialog>
#include <QLineEdit>
#include <QStackedWidget>

#include "control/PaymentController.h"
#include "domain/PaymentStrategy.h"

class PaymentDialog : public QDialog {
public:
    PaymentDialog(int reservationId, double amount, QWidget *parent = nullptr, int newSeats = 0);

private:
    std::unique_ptr<PaymentStrategy> createStrategy() const;

    void onPay();

    PaymentController paymentController_;
    int reservationId_;
    double amount_;
    int newSeats_;

    QComboBox *methodCombo_;
    QStackedWidget *pages_;
    QLineEdit *creditNumberEdit_;
    QLineEdit *creditNameEdit_;
    QLineEdit *creditExpiryEdit_;
    QLineEdit *creditCvvEdit_;
    QLineEdit *debitNumberEdit_;
    QLineEdit *debitPinEdit_;
    QLineEdit *paypalEmailEdit_;
    QLineEdit *paypalPasswordEdit_;
};

#endif
