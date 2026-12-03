#include "control/FlightManagementController.h"
#include "control/SessionContext.h"
#include <cmath>

std::vector<Flight> FlightManagementController::allFlights()
{
    if (!SessionContext::isAdmin()) return {};
    return flightRepository_.search("", "", QDate(), "", false);
}

bool FlightManagementController::validateFlight(const Flight &flight, QString &error)
{
    if (flight.flightNumber().trimmed().isEmpty()) {
        error = "Please enter the flight number.";
        return false;
    }
    if (flight.airline().trimmed().isEmpty()) {
        error = "Please enter the airline.";
        return false;
    }
    if (flight.route().id() == 0) {
        error = "Please choose a route.";
        return false;
    }
    if (flight.aircraft().id() == 0) {
        error = "Please choose an aircraft.";
        return false;
    }
    if (!flight.departure().isValid() || !flight.arrival().isValid() ||
        flight.arrival() <= flight.departure()) {
        error = "The arrival time must be after the departure time.";
        return false;
    }
    if (!std::isfinite(flight.price()) || flight.price() <= 0) {
        error = "The price must be more than zero.";
        return false;
    }
    return true;
}

bool FlightManagementController::addFlight(const Flight &flight, QString &error)
{
    if (!(SessionContext::isAdmin())) { error = "You are not allowed to perform this operation."; return false; }
    if (!validateFlight(flight, error))
        return false;

    if (flightRepository_.insert(flight) == 0) {
        error = "The flight could not be saved.";
        return false;
    }
    return true;
}

bool FlightManagementController::updateFlight(const Flight &flight, QString &error)
{
    if (!(SessionContext::isAdmin())) { error = "You are not allowed to perform this operation."; return false; }
    if (!validateFlight(flight, error))
        return false;

    if (!flightRepository_.update(flight)) {
        error = "The flight could not be saved. Check that the aircraft can fit all booked seats.";
        return false;
    }
    return true;
}

bool FlightManagementController::removeFlight(int flightId, QString &error)
{
    if (!(SessionContext::isAdmin())) { error = "You are not allowed to perform this operation."; return false; }
    bool found = false;
    Flight flight = flightRepository_.findById(flightId, found, false);
    if (!found) {
        error = "The flight was not found.";
        return false;
    }

    if (!flight.hasDeparted() && reservationRepository_.bookedSeats(flightId) > 0) {
        error = "This flight has active bookings. Cancel the bookings first.";
        return false;
    }

    // A flight that appears in booking history is only hidden, so the history stays complete.
    bool ok;
    if (reservationRepository_.countByFlight(flightId) > 0)
        ok = flightRepository_.deactivate(flightId);
    else
        ok = flightRepository_.remove(flightId);

    if (!ok)
        error = "The flight could not be removed.";
    return ok;
}

std::vector<Route> FlightManagementController::allRoutes()
{
    if (!SessionContext::isAdmin()) return {};
    return routeRepository_.findAll();
}

bool FlightManagementController::addRoute(const QString &origin, const QString &destination,
                                          QString &error)
{
    if (!(SessionContext::isAdmin())) { error = "You are not allowed to perform this operation."; return false; }
    QString from = origin.trimmed();
    QString to = destination.trimmed();
    if (from.isEmpty() || to.isEmpty()) {
        error = "Please enter both the origin and the destination.";
        return false;
    }
    if (from.compare(to, Qt::CaseInsensitive) == 0) {
        error = "The origin and the destination must be different.";
        return false;
    }
    if (routeRepository_.exists(from, to)) {
        error = "This route already exists.";
        return false;
    }
    if (routeRepository_.insert(Route(0, from, to)) == 0) {
        error = "The route could not be saved.";
        return false;
    }
    return true;
}

bool FlightManagementController::removeRoute(int routeId, QString &error)
{
    if (!(SessionContext::isAdmin())) { error = "You are not allowed to perform this operation."; return false; }
    if (flightRepository_.countByRoute(routeId) > 0) {
        error = "This route is used by one or more flights and cannot be removed.";
        return false;
    }
    if (!routeRepository_.remove(routeId)) {
        error = "The route could not be removed.";
        return false;
    }
    return true;
}

std::vector<Aircraft> FlightManagementController::allAircraft()
{
    if (!SessionContext::isAdmin()) return {};
    return aircraftRepository_.findAll();
}

bool FlightManagementController::addAircraft(const QString &model, int totalSeats, QString &error)
{
    if (!(SessionContext::isAdmin())) { error = "You are not allowed to perform this operation."; return false; }
    if (model.trimmed().isEmpty()) {
        error = "Please enter the aircraft model.";
        return false;
    }
    if (totalSeats <= 0) {
        error = "The number of seats must be more than zero.";
        return false;
    }
    if (aircraftRepository_.insert(Aircraft(0, model.trimmed(), totalSeats)) == 0) {
        error = "The aircraft could not be saved.";
        return false;
    }
    return true;
}

bool FlightManagementController::removeAircraft(int aircraftId, QString &error)
{
    if (!(SessionContext::isAdmin())) { error = "You are not allowed to perform this operation."; return false; }
    if (flightRepository_.countByAircraft(aircraftId) > 0) {
        error = "This aircraft is used by one or more flights and cannot be removed.";
        return false;
    }
    if (!aircraftRepository_.remove(aircraftId)) {
        error = "The aircraft could not be removed.";
        return false;
    }
    return true;
}
