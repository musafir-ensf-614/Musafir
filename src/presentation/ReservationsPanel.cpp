#include "presentation/ReservationsPanel.h"

#include <QHBoxLayout>
#include <QInputDialog>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/ConfirmationDialog.h"
#include "presentation/PaymentDialog.h"
#include "presentation/UiHelpers.h"

ReservationsPanel::ReservationsPanel(int customerId, QWidget *parent)
    : Panel(parent), customerId_(customerId)
{
    table_ = Ui::createTable({"Code", "Customer", "Flight", "Route", "Departure", "Seats",
                              "Total", "Status", "Booked On"}, this);
    if (customerId_ != 0)
        table_->hideColumn(1);

    QPushButton *viewButton = new QPushButton("View Confirmation");
    QPushButton *modifyButton = new QPushButton("Change Seats");
    QPushButton *cancelButton = new QPushButton("Cancel Booking");
    QPushButton *refreshButton = new QPushButton("Refresh");

    QHBoxLayout *actions = new QHBoxLayout;
    actions->addWidget(refreshButton);
    actions->addStretch();
    actions->addWidget(viewButton);
    actions->addWidget(modifyButton);
    actions->addWidget(cancelButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(table_);
    layout->addLayout(actions);

    connect(viewButton, &QPushButton::clicked, this, [this]() { onViewConfirmation(); });
    connect(modifyButton, &QPushButton::clicked, this, [this]() { onModifySeats(); });
    connect(cancelButton, &QPushButton::clicked, this, [this]() { onCancel(); });
    connect(refreshButton, &QPushButton::clicked, this, [this]() { refresh(); });

    refresh();
}

void ReservationsPanel::refresh()
{
    std::vector<Reservation> reservations = (customerId_ != 0)
        ? bookingController_.reservationsOfCustomer(customerId_)
        : bookingController_.allReservations();

    table_->setRowCount(static_cast<int>(reservations.size()));
    for (int row = 0; row < static_cast<int>(reservations.size()); row++) {
        const Reservation &reservation = reservations[row];

        bool found = false;
        Flight flight = searchController_.findFlight(reservation.flightId(), found);
        Customer customer = customerController_.findCustomer(reservation.customerId(), found);

        Ui::setCell(table_, row, 0, reservation.confirmationCode(), reservation.id());
        Ui::setCell(table_, row, 1, customer.fullName());
        Ui::setCell(table_, row, 2, flight.flightNumber() + " (" + flight.airline() + ")");
        Ui::setCell(table_, row, 3, flight.route().label());
        Ui::setCell(table_, row, 4, Ui::dateTime(flight.departure()));
        Ui::setCell(table_, row, 5, QString::number(reservation.seats()));
        Ui::setCell(table_, row, 6, Ui::money(reservation.totalPrice()));
        Ui::setCell(table_, row, 7, reservation.statusText());
        Ui::setCell(table_, row, 8, Ui::dateTime(reservation.bookedOn()));
    }
}

bool ReservationsPanel::selectedReservation(Reservation &reservation)
{
    int reservationId = Ui::selectedId(table_);
    if (reservationId == 0) {
        Ui::showError(this, "Please select a booking first.");
        return false;
    }
    bool found = false;
    reservation = bookingController_.findReservation(reservationId, found);
    return found;
}

void ReservationsPanel::onViewConfirmation()
{
    Reservation reservation;
    if (!selectedReservation(reservation))
        return;
    ConfirmationDialog dialog(bookingController_.buildConfirmation(reservation),
                              reservation.confirmationCode(), this);
    dialog.exec();
}

void ReservationsPanel::onModifySeats()
{
    Reservation reservation;
    if (!selectedReservation(reservation))
        return;

    bool found = false;
    const Flight flight = searchController_.findFlight(reservation.flightId(), found);
    if (!reservation.isConfirmed() || !found || flight.hasDeparted()) {
        Ui::showError(this, "Only confirmed bookings for upcoming flights can be changed.");
        return;
    }

    bool ok = false;
    int newSeats = QInputDialog::getInt(this, "Change Seats",
                                        QString("Booking %1 has %2 seat(s).\nNew number of seats:")
                                            .arg(reservation.confirmationCode())
                                            .arg(reservation.seats()),
                                        reservation.seats(), 1,
                                        flight.aircraft().totalSeats(), 1, &ok);
    if (!ok)
        return;

    QString error;
    double priceDifference = 0.0;
    if (!bookingController_.checkSeatChange(reservation.id(), newSeats, priceDifference, error)) {
        Ui::showError(this, error);
        return;
    }

    if (priceDifference > 0) {
        if (!Ui::confirm(this, QString("The extra seats cost %1. Continue to payment?")
                                   .arg(Ui::money(priceDifference))))
            return;
        PaymentDialog payment(reservation.id(), priceDifference, this, newSeats);
        if (payment.exec() != QDialog::Accepted)
            return;
    } else {
        if (!Ui::confirm(this, QString("%1 will be refunded. Change the booking?")
                                   .arg(Ui::money(-priceDifference))))
            return;
    }

    if (priceDifference < 0 && !bookingController_.modifySeats(reservation.id(), newSeats, error)) {
        Ui::showError(this, error);
        return;
    }
    Ui::showInfo(this, "The booking was changed.");
    refresh();
}

void ReservationsPanel::onCancel()
{
    Reservation reservation;
    if (!selectedReservation(reservation))
        return;

    QString prompt = QString("Cancel booking %1?").arg(reservation.confirmationCode());
    if (reservation.isConfirmed())
        prompt += " The amount paid will be refunded.";
    if (!Ui::confirm(this, prompt))
        return;

    QString error;
    if (!bookingController_.cancelReservation(reservation.id(), error)) {
        Ui::showError(this, error);
        return;
    }
    Ui::showInfo(this, "The booking was cancelled.");
    refresh();
}
