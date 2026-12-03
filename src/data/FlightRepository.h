#ifndef FLIGHTREPOSITORY_H
#define FLIGHTREPOSITORY_H

#include <vector>
#include <QDate>
#include <QString>

#include "domain/Flight.h"

class FlightRepository {
public:
    std::vector<Flight> search(const QString &origin, const QString &destination,
                               const QDate &date, const QString &airline, bool upcomingOnly);

    // History can include removed flights. New bookings require an active flight.
    Flight findById(int id, bool &found, bool includeInactive = true);

    int insert(const Flight &flight);

    bool update(const Flight &flight);

    bool updateAvailableSeats(int flightId, int availableSeats);

    bool remove(int flightId);

    bool deactivate(int flightId);

    int countByRoute(int routeId);
    int countByAircraft(int aircraftId);

private:
    Flight readFlight(const class QSqlQuery &q);
};

#endif
