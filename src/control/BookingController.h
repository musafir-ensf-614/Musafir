#ifndef BOOKINGCONTROLLER_H
#define BOOKINGCONTROLLER_H

#include <vector>
#include <QString>

#include "data/FlightRepository.h"
#include "data/PaymentRepository.h"
#include "data/ReservationRepository.h"
#include "data/UserRepository.h"
#include "domain/Reservation.h"

class BookingController {
public:
    bool createReservation(int customerId, int flightId, int seats, Reservation &reservation,
                           QString &error);

    bool confirmReservation(int reservationId, QString &error);

    bool cancelReservation(int reservationId, QString &error);

    // A positive difference must be paid, a negative one is refunded.
    bool checkSeatChange(int reservationId, int newSeats, double &priceDifference, QString &error);

    bool modifySeats(int reservationId, int newSeats, QString &error);

    std::vector<Reservation> reservationsOfCustomer(int customerId);

    std::vector<Reservation> allReservations();

    Reservation findReservation(int reservationId, bool &found);

    QString buildConfirmation(const Reservation &reservation);

private:
    bool recordRefund(int reservationId, double amount);

    ReservationRepository reservationRepository_;
    FlightRepository flightRepository_;
    PaymentRepository paymentRepository_;
    UserRepository userRepository_;
};

#endif
