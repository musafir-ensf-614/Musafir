#ifndef FLIGHTSEARCHCONTROLLER_H
#define FLIGHTSEARCHCONTROLLER_H

#include <vector>
#include <QDate>
#include <QString>

#include "data/FlightRepository.h"
#include "domain/Flight.h"

class FlightSearchController {
public:
    std::vector<Flight> searchFlights(const QString &origin, const QString &destination,
                                      const QDate &date, const QString &airline);

    Flight findFlight(int flightId, bool &found);

private:
    FlightRepository flightRepository_;
};

#endif
