#include "data/FlightRepository.h"

#include <QSqlQuery>
#include <QVariant>

#include "data/Database.h"

static const char *FLIGHT_SELECT =
    "SELECT f.id, f.flight_number, f.airline, f.departure, f.arrival, f.price, f.available_seats, "
    "r.id, r.origin, r.destination, a.id, a.model, a.total_seats "
    "FROM flights f "
    "JOIN routes r ON r.id = f.route_id "
    "JOIN aircraft a ON a.id = f.aircraft_id ";

Flight FlightRepository::readFlight(const QSqlQuery &q)
{
    Route route(q.value(7).toInt(), q.value(8).toString(), q.value(9).toString());
    Aircraft aircraft(q.value(10).toInt(), q.value(11).toString(), q.value(12).toInt());
    return Flight(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(), route, aircraft,
                  QDateTime::fromString(q.value(3).toString(), Qt::ISODate),
                  QDateTime::fromString(q.value(4).toString(), Qt::ISODate),
                  q.value(5).toDouble(), q.value(6).toInt());
}

std::vector<Flight> FlightRepository::search(const QString &origin, const QString &destination,
                                             const QDate &date, const QString &airline,
                                             bool upcomingOnly)
{
    QString sql = QString(FLIGHT_SELECT) +
                  "WHERE f.active = 1 AND r.origin LIKE ? AND r.destination LIKE ? "
                  "AND f.airline LIKE ? ";
    if (date.isValid())
        sql += "AND substr(f.departure, 1, 10) = ? ";
    if (upcomingOnly)
        sql += "AND f.departure > ? ";
    sql += "ORDER BY f.departure";

    QSqlQuery q(Database::instance().connection());
    q.prepare(sql);
    q.addBindValue("%" + origin.trimmed() + "%");
    q.addBindValue("%" + destination.trimmed() + "%");
    q.addBindValue("%" + airline.trimmed() + "%");
    if (date.isValid())
        q.addBindValue(date.toString(Qt::ISODate));
    if (upcomingOnly)
        q.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
    q.exec();

    std::vector<Flight> flights;
    while (q.next())
        flights.push_back(readFlight(q));
    return flights;
}

Flight FlightRepository::findById(int id, bool &found, bool includeInactive)
{
    QSqlQuery q(Database::instance().connection());
    QString sql = QString(FLIGHT_SELECT) + "WHERE f.id = ?";
    if (!includeInactive)
        sql += " AND f.active = 1";
    q.prepare(sql);
    q.addBindValue(id);
    found = q.exec() && q.next();
    if (!found)
        return Flight();
    return readFlight(q);
}

int FlightRepository::insert(const Flight &flight)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO flights (flight_number, airline, route_id, aircraft_id, departure, "
              "arrival, price, available_seats, active) "
              "SELECT ?, ?, ?, id, ?, ?, ?, total_seats, 1 FROM aircraft WHERE id = ?");
    q.addBindValue(flight.flightNumber());
    q.addBindValue(flight.airline());
    q.addBindValue(flight.route().id());
    q.addBindValue(flight.departure().toString(Qt::ISODate));
    q.addBindValue(flight.arrival().toString(Qt::ISODate));
    q.addBindValue(flight.price());
    q.addBindValue(flight.aircraft().id());
    if (!q.exec() || q.numRowsAffected() != 1)
        return 0;
    return q.lastInsertId().toInt();
}

bool FlightRepository::update(const Flight &flight)
{
    QSqlQuery q(Database::instance().connection());
    // Compute inventory in the same write that changes the aircraft and schedule.
    q.prepare("WITH inventory(free_seats) AS ("
              "  SELECT total_seats - (SELECT COALESCE(SUM(seats), 0) FROM reservations "
              "    WHERE flight_id = ? AND status <> 'Cancelled') FROM aircraft WHERE id = ?"
              ") UPDATE flights SET flight_number = ?, airline = ?, route_id = ?, aircraft_id = ?, "
              "departure = ?, arrival = ?, price = ?, available_seats = (SELECT free_seats FROM inventory) "
              "WHERE id = ? AND active = 1 AND (SELECT free_seats FROM inventory) >= 0");
    q.addBindValue(flight.id());
    q.addBindValue(flight.aircraft().id());
    q.addBindValue(flight.flightNumber());
    q.addBindValue(flight.airline());
    q.addBindValue(flight.route().id());
    q.addBindValue(flight.aircraft().id());
    q.addBindValue(flight.departure().toString(Qt::ISODate));
    q.addBindValue(flight.arrival().toString(Qt::ISODate));
    q.addBindValue(flight.price());
    q.addBindValue(flight.id());
    return q.exec() && q.numRowsAffected() == 1;
}

bool FlightRepository::updateAvailableSeats(int flightId, int availableSeats)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("UPDATE flights SET available_seats = ? WHERE id = ?");
    q.addBindValue(availableSeats);
    q.addBindValue(flightId);
    return q.exec() && q.numRowsAffected() == 1;
}

bool FlightRepository::remove(int flightId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("DELETE FROM flights WHERE id = ?");
    q.addBindValue(flightId);
    return q.exec() && q.numRowsAffected() == 1;
}

bool FlightRepository::deactivate(int flightId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("UPDATE flights SET active = 0 WHERE id = ? AND active = 1");
    q.addBindValue(flightId);
    return q.exec() && q.numRowsAffected() == 1;
}

int FlightRepository::countByRoute(int routeId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT COUNT(*) FROM flights WHERE route_id = ?");
    q.addBindValue(routeId);
    if (q.exec() && q.next())
        return q.value(0).toInt();
    return 0;
}

int FlightRepository::countByAircraft(int aircraftId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT COUNT(*) FROM flights WHERE aircraft_id = ?");
    q.addBindValue(aircraftId);
    if (q.exec() && q.next())
        return q.value(0).toInt();
    return 0;
}
