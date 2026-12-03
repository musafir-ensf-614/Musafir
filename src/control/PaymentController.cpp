#include "control/PaymentController.h"
#include "control/SessionContext.h"
#include "control/BookingController.h"
#include "control/FlightSearchController.h"
#include "data/Database.h"

bool PaymentController::processPayment(int reservationId, double amount, PaymentStrategy &strategy,
                                       QString &message, int newSeats)
{
    // Reject unauthorized access before validating or recording payment details.
    bool authorized = false;
    BookingController accessCheck;
    accessCheck.findReservation(reservationId, authorized);
    if (!authorized) { message = "You are not allowed to access this reservation."; return false; }
    bool approved = strategy.pay(amount, message);

    QString status = approved ? "Completed" : "Failed";
    Payment payment(0, reservationId, amount, strategy.name(), strategy.maskedAccount(), status,
                    QDateTime::currentDateTime());
    if (!approved) {
        if (paymentRepository_.insert(payment) == 0)
            message = "The failed payment attempt could not be saved.";
        return false;
    }
    QSqlDatabase db = Database::instance().connection();
    if (!db.transaction()) { message = "Could not start payment update."; return false; }
    BookingController booking;
    FlightSearchController flightSearch;
    bool found = false;
    Reservation reservation = booking.findReservation(reservationId, found);
    bool flightFound = false;
    Flight flight = found ? flightSearch.findFlight(reservation.flightId(), flightFound) : Flight();
    double difference = 0;
    QString error;
    bool valid = found && flightFound && !flight.hasDeparted() && (newSeats > 0
        ? booking.checkSeatChange(reservationId, newSeats, difference, error)
            && difference > 0 && qAbs(difference - amount) < 0.005
        : reservation.isPending() && qAbs(reservation.totalPrice() - amount) < 0.005);
    if (found && (!flightFound || flight.hasDeparted()) && error.isEmpty())
        error = "This flight has already departed.";
    if (!valid || paymentRepository_.insert(payment) == 0 ||
        !(newSeats > 0 ? booking.modifySeats(reservationId, newSeats, error)
                       : booking.confirmReservation(reservationId, error)) || !db.commit()) {
        db.rollback();
        message = error.isEmpty() ? "Payment and booking could not be saved." : error;
        return false;
    }
    return approved;
}

std::vector<Payment> PaymentController::allPayments()
{
    if (!SessionContext::isAgent()) return {};
    return paymentRepository_.findAll();
}
