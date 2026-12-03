#include "control/FlightSearchController.h"
#include "control/SessionContext.h"

std::vector<Flight> FlightSearchController::searchFlights(const QString &origin,
                                                          const QString &destination,
                                                          const QDate &date, const QString &airline)
{
    if (!(SessionContext::isCustomer() || SessionContext::isAgent())) return {};
    return flightRepository_.search(origin, destination, date, airline, true);
}

Flight FlightSearchController::findFlight(int flightId, bool &found)
{
    if (!(SessionContext::isCustomer() || SessionContext::isAgent())) { found = false; return Flight(); }
    return flightRepository_.findById(flightId, found);
}
