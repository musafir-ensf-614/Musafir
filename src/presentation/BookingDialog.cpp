#include "presentation/BookingDialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/ConfirmationDialog.h"
#include "presentation/PaymentDialog.h"
#include "presentation/UiHelpers.h"

BookingDialog::BookingDialog(const Flight &flight, int customerId, QWidget *parent)
    : QDialog(parent), flight_(flight), customerId_(customerId)
{
    setWindowTitle("Book Flight");
    setMinimumWidth(440);

    QLabel *title = new QLabel(flight.flightNumber() + "  -  " + flight.airline());
    title->setObjectName("sectionTitle");

    seatsSpin_ = new QSpinBox;
    seatsSpin_->setRange(1, qMax(1, flight.availableSeats()));
    totalLabel_ = new QLabel;
    totalLabel_->setObjectName("sectionTitle");

    QFormLayout *form = new QFormLayout;
    form->addRow("Route", new QLabel(flight.route().label()));
    form->addRow("Departure", new QLabel(Ui::dateTime(flight.departure())));
    form->addRow("Arrival", new QLabel(Ui::dateTime(flight.arrival())));
    form->addRow("Duration", new QLabel(flight.durationText()));
    form->addRow("Aircraft", new QLabel(flight.aircraft().model()));
    form->addRow("Price per seat", new QLabel(Ui::money(flight.price())));
    form->addRow("Seats available", new QLabel(QString::number(flight.availableSeats())));
    form->addRow("Number of seats", seatsSpin_);
    form->addRow("Total price", totalLabel_);

    QPushButton *continueButton = new QPushButton("Continue to Payment");
    continueButton->setDefault(true);
    QPushButton *cancelButton = new QPushButton("Cancel");
    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    buttons->addWidget(cancelButton);
    buttons->addWidget(continueButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addLayout(form);
    layout->addLayout(buttons);

    connect(seatsSpin_, &QSpinBox::valueChanged, this, [this]() { updateTotal(); });
    connect(continueButton, &QPushButton::clicked, this, [this]() { onContinue(); });
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    updateTotal();
}

void BookingDialog::updateTotal()
{
    totalLabel_->setText(Ui::money(seatsSpin_->value() * flight_.price()));
}

void BookingDialog::onContinue()
{
    QString error;
    Reservation reservation;
    if (!bookingController_.createReservation(customerId_, flight_.id(), seatsSpin_->value(),
                                              reservation, error)) {
        Ui::showError(this, error);
        return;
    }

    PaymentDialog payment(reservation.id(), reservation.totalPrice(), this);
    if (payment.exec() != QDialog::Accepted) {
        if (!bookingController_.cancelReservation(reservation.id(), error)) {
            Ui::showError(this, error);
            reject();
            return;
        }
        Ui::showInfo(this, "The payment was not completed, so the booking was not made.");
        return;
    }

    // Payment approval also confirms the reservation in one database transaction.
    bool found = false;
    reservation = bookingController_.findReservation(reservation.id(), found);
    ConfirmationDialog confirmation(bookingController_.buildConfirmation(reservation),
                                    reservation.confirmationCode(), this);
    confirmation.exec();
    accept();
}
