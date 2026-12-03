#ifndef FLIGHTMANAGEMENTCONTROLLER_H
#define FLIGHTMANAGEMENTCONTROLLER_H

#include <vector>
#include <QString>

#include "data/AircraftRepository.h"
#include "data/FlightRepository.h"
#include "data/ReservationRepository.h"
#include "data/RouteRepository.h"
#include "domain/Aircraft.h"
#include "domain/Flight.h"
#include "domain/Route.h"

class FlightManagementController {
public:
    std::vector<Flight> allFlights();

    bool addFlight(const Flight &flight, QString &error);

    bool updateFlight(const Flight &flight, QString &error);

    bool removeFlight(int flightId, QString &error);

    std::vector<Route> allRoutes();
    bool addRoute(const QString &origin, const QString &destination, QString &error);
    bool removeRoute(int routeId, QString &error);

    std::vector<Aircraft> allAircraft();
    bool addAircraft(const QString &model, int totalSeats, QString &error);
    bool removeAircraft(int aircraftId, QString &error);

private:
    bool validateFlight(const Flight &flight, QString &error);

    FlightRepository flightRepository_;
    RouteRepository routeRepository_;
    AircraftRepository aircraftRepository_;
    ReservationRepository reservationRepository_;
};

#endif
