#ifndef RESERVATIONREPOSITORY_H
#define RESERVATIONREPOSITORY_H

#include <vector>

#include "domain/Reservation.h"

class ReservationRepository {
public:
    int insert(const Reservation &reservation);

    Reservation findById(int id, bool &found);

    std::vector<Reservation> findByCustomer(int customerId);

    std::vector<Reservation> findAll();

    bool updateStatus(int reservationId, ReservationStatus status);

    bool updateSeats(int reservationId, int seats, double totalPrice);

    // Adds up the seats of all pending and confirmed reservations on a flight.
    int bookedSeats(int flightId);

    int countByFlight(int flightId);

private:
    Reservation readReservation(const class QSqlQuery &q);
};

#endif
