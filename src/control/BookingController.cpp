#include "control/BookingController.h"
#include "control/SessionContext.h"

#include "data/Database.h"
#include "data/BookingSavepoint.h"
#include "domain/Customer.h"

#include "domain/Flight.h"
#include "domain/Payment.h"

bool BookingController::createReservation(int customerId, int flightId, int seats,
                                          Reservation &reservation, QString &error)
{
    if (!(SessionContext::ownsCustomer(customerId))) { error = "You are not allowed to perform this operation."; return false; }
    BookingSavepoint change;
    if (!change.ready()) { error = "Could not start the booking update."; return false; }
    bool found = false;
    Flight flight = flightRepository_.findById(flightId, found, false);
    if (!found) {
        error = "This flight is no longer available.";
        return false;
    }
    if (flight.hasDeparted()) {
        error = "This flight has already departed.";
        return false;
    }
    if (seats <= 0) {
        error = "Please choose at least one seat.";
        return false;
    }
    if (!flight.hasSeats(seats)) {
        error = QString("Only %1 seats are left on this flight.").arg(flight.availableSeats());
        return false;
    }

    reservation = Reservation(0, customerId, flightId, seats, seats * flight.price(),
                              ReservationStatus::Pending, QDateTime::currentDateTime());
    int id = reservationRepository_.insert(reservation);
    if (id == 0) {
        error = "The reservation could not be saved.";
        return false;
    }
    reservation.setId(id);

    if (!flightRepository_.updateAvailableSeats(flightId, flight.availableSeats() - seats)) {
        error = "The seat count could not be saved."; return false;
    }
    if (!change.commit()) { error = "The booking could not be saved."; return false; }
    return true;
}

bool BookingController::confirmReservation(int reservationId, QString &error)
{
    if (!(SessionContext::isCustomer() || SessionContext::isAgent())) { error = "You are not allowed to perform this operation."; return false; }
    bool found = false;
    Reservation reservation = reservationRepository_.findById(reservationId, found);
    if (found && !SessionContext::canManageCustomer(reservation.customerId())) {
        error = "You are not allowed to access this reservation."; return false;
    }
    if (!found || !reservation.isPending()) {
        error = "Only a pending reservation can be confirmed.";
        return false;
    }
    double netPaid = 0.0;
    for (const Payment &p : paymentRepository_.findByReservation(reservationId)) {
        if (p.isCompleted()) netPaid += p.amount();
        else if (p.status() == "Refunded") netPaid -= p.amount();
    }
    if (netPaid + 0.005 < reservation.totalPrice()) {
        error = "Payment is required before confirming this reservation.";
        return false;
    }
    if (!reservationRepository_.updateStatus(reservationId, ReservationStatus::Confirmed)) {
        error = "The reservation could not be confirmed."; return false;
    }
    return true;
}

bool BookingController::cancelReservation(int reservationId, QString &error)
{
    if (!(SessionContext::isCustomer() || SessionContext::isAgent())) { error = "You are not allowed to perform this operation."; return false; }
    BookingSavepoint change;
    if (!change.ready()) { error = "Could not start the booking update."; return false; }
    bool found = false;
    Reservation reservation = reservationRepository_.findById(reservationId, found);
    if (found && !SessionContext::canManageCustomer(reservation.customerId())) {
        error = "You are not allowed to access this reservation."; return false;
    }
    if (!found) {
        error = "The reservation was not found.";
        return false;
    }
    if (reservation.isCancelled()) {
        error = "This reservation is already cancelled.";
        return false;
    }

    Flight flight = flightRepository_.findById(reservation.flightId(), found);
    if (found && flight.hasDeparted() && reservation.isConfirmed()) {
        error = "This flight has already departed, so the booking cannot be cancelled.";
        return false;
    }

    if (!reservationRepository_.updateStatus(reservationId, ReservationStatus::Cancelled)) {
        error = "The reservation could not be cancelled.";
        return false;
    }

    if (!found || !flightRepository_.updateAvailableSeats(flight.id(), flight.availableSeats() + reservation.seats())) {
        error = "The seats could not be released."; return false;
    }

    if (reservation.isConfirmed() && !recordRefund(reservationId, reservation.totalPrice())) {
        error = "The refund could not be recorded."; return false;
    }
    if (!change.commit()) { error = "The cancellation could not be saved."; return false; }
    return true;
}

bool BookingController::checkSeatChange(int reservationId, int newSeats, double &priceDifference,
                                        QString &error)
{
    if (!(SessionContext::isCustomer() || SessionContext::isAgent())) { error = "You are not allowed to perform this operation."; return false; }
    bool found = false;
    Reservation reservation = reservationRepository_.findById(reservationId, found);
    if (found && !SessionContext::canManageCustomer(reservation.customerId())) {
        error = "You are not allowed to access this reservation."; return false;
    }
    if (!found || !reservation.isConfirmed()) {
        error = "Only a confirmed reservation can be modified.";
        return false;
    }
    Flight flight = flightRepository_.findById(reservation.flightId(), found);
    if (!found || flight.hasDeparted()) {
        error = "This flight has already departed, so the booking cannot be modified.";
        return false;
    }
    if (newSeats <= 0) {
        error = "Please choose at least one seat. To remove all seats, cancel the booking.";
        return false;
    }
    if (newSeats == reservation.seats()) {
        error = "The seat count is the same as before.";
        return false;
    }

    int extraSeats = newSeats - reservation.seats();
    if (extraSeats > 0 && !flight.hasSeats(extraSeats)) {
        error = QString("Only %1 more seats are left on this flight.").arg(flight.availableSeats());
        return false;
    }

    // Extra or removed seats use the same price per seat that was paid at booking time.
    double pricePerSeat = reservation.totalPrice() / reservation.seats();
    priceDifference = extraSeats * pricePerSeat;
    return true;
}

bool BookingController::modifySeats(int reservationId, int newSeats, QString &error)
{
    if (!(SessionContext::isCustomer() || SessionContext::isAgent())) { error = "You are not allowed to perform this operation."; return false; }
    BookingSavepoint change;
    if (!change.ready()) { error = "Could not start the booking update."; return false; }
    double priceDifference = 0.0;
    if (!checkSeatChange(reservationId, newSeats, priceDifference, error))
        return false;

    bool found = false;
    Reservation reservation = reservationRepository_.findById(reservationId, found);
    if (found && !SessionContext::canManageCustomer(reservation.customerId())) {
        error = "You are not allowed to access this reservation."; return false;
    }
    Flight flight = flightRepository_.findById(reservation.flightId(), found);

    int extraSeats = newSeats - reservation.seats();
    double newTotal = reservation.totalPrice() + priceDifference;
    if (priceDifference > 0) {
        double netPaid = 0.0;
        for (const Payment &p : paymentRepository_.findByReservation(reservationId)) {
            if (p.isCompleted()) netPaid += p.amount();
            else if (p.status() == "Refunded") netPaid -= p.amount();
        }
        if (netPaid + 0.005 < newTotal) {
            error = "Additional payment is required before adding seats.";
            return false;
        }
    }
    if (!reservationRepository_.updateSeats(reservationId, newSeats, newTotal)) {
        error = "The reservation could not be changed.";
        return false;
    }
    if (!found || !flightRepository_.updateAvailableSeats(flight.id(), flight.availableSeats() - extraSeats)) {
        error = "The seat count could not be saved."; return false;
    }
    if (priceDifference < 0 && !recordRefund(reservationId, -priceDifference)) {
        error = "The refund could not be recorded."; return false;
    }
    if (!change.commit()) { error = "The modification could not be saved."; return false; }
    return true;
}

std::vector<Reservation> BookingController::reservationsOfCustomer(int customerId)
{
    if (!SessionContext::canManageCustomer(customerId)) return {};
    return reservationRepository_.findByCustomer(customerId);
}

std::vector<Reservation> BookingController::allReservations()
{
    if (!SessionContext::isAgent()) return {};
    return reservationRepository_.findAll();
}

Reservation BookingController::findReservation(int reservationId, bool &found)
{
    Reservation reservation = reservationRepository_.findById(reservationId, found);
    if (found && !SessionContext::canManageCustomer(reservation.customerId())) { found = false; return Reservation(); }
    return reservation;
}

QString BookingController::buildConfirmation(const Reservation &reservation)
{
    if (!SessionContext::canManageCustomer(reservation.customerId())) return QString();
    bool flightFound = false;
    bool customerFound = false;
    Flight flight = flightRepository_.findById(reservation.flightId(), flightFound);
    Customer customer = userRepository_.findCustomerById(reservation.customerId(), customerFound);

    QString text;
    text += "MUSAFIR - BOOKING CONFIRMATION\n";
    text += "==============================\n\n";
    text += "Confirmation code : " + reservation.confirmationCode() + "\n";
    text += "Status            : " + reservation.statusText() + "\n";
    text += "Booked on         : " + reservation.bookedOn().toString("dd MMM yyyy hh:mm") + "\n\n";

    text += "Passenger\n";
    text += "  Name   : " + customer.fullName() + "\n";
    text += "  Email  : " + customer.email() + "\n";
    text += "  Phone  : " + customer.phone() + "\n\n";

    text += "Flight\n";
    text += "  Flight    : " + flight.flightNumber() + " (" + flight.airline() + ")\n";
    text += "  Route     : " + flight.route().label() + "\n";
    text += "  Departure : " + flight.departure().toString("dd MMM yyyy hh:mm") + "\n";
    text += "  Arrival   : " + flight.arrival().toString("dd MMM yyyy hh:mm") + "\n";
    text += "  Aircraft  : " + flight.aircraft().model() + "\n\n";

    text += "Seats        : " + QString::number(reservation.seats()) + "\n";
    text += "Total price  : $" + QString::number(reservation.totalPrice(), 'f', 2) + "\n\n";

    text += "Payments\n";
    std::vector<Payment> payments = paymentRepository_.findByReservation(reservation.id());
    if (payments.empty())
        text += "  No payment recorded.\n";
    for (const Payment &payment : payments) {
        text += QString("  %1  %2  $%3  %4  %5\n")
                    .arg(payment.paidOn().toString("dd MMM yyyy hh:mm"), payment.status(),
                         QString::number(payment.amount(), 'f', 2), payment.method(),
                         payment.account());
    }

    text += "\nThank you for travelling with Musafir.\n";
    return text;
}

bool BookingController::recordRefund(int reservationId, double amount)
{
    // The refund goes back to the method used for the last completed payment.
    QString method = "Refund";
    QString account;
    for (const Payment &payment : paymentRepository_.findByReservation(reservationId)) {
        if (payment.isCompleted()) {
            method = payment.method();
            account = payment.account();
        }
    }
    return paymentRepository_.insert(Payment(0, reservationId, amount, method, account, "Refunded",
                                      QDateTime::currentDateTime())) != 0;
}
