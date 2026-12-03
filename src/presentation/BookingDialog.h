#ifndef BOOKINGDIALOG_H
#define BOOKINGDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QSpinBox>

#include "control/BookingController.h"
#include "domain/Flight.h"

class BookingDialog : public QDialog {
public:
    BookingDialog(const Flight &flight, int customerId, QWidget *parent = nullptr);

private:
    void updateTotal();

    void onContinue();

    BookingController bookingController_;
    Flight flight_;
    int customerId_;
    QSpinBox *seatsSpin_;
    QLabel *totalLabel_;
};

#endif
