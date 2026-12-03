#include "data/ReservationRepository.h"

#include <QSqlQuery>
#include <QVariant>

#include "data/Database.h"

static const char *RESERVATION_SELECT =
    "SELECT id, customer_id, flight_id, seats, total_price, status, booked_on FROM reservations ";

Reservation ReservationRepository::readReservation(const QSqlQuery &q)
{
    return Reservation(q.value(0).toInt(), q.value(1).toInt(), q.value(2).toInt(),
                       q.value(3).toInt(), q.value(4).toDouble(),
                       Reservation::statusFromText(q.value(5).toString()),
                       QDateTime::fromString(q.value(6).toString(), Qt::ISODate));
}

int ReservationRepository::insert(const Reservation &reservation)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO reservations (customer_id, flight_id, seats, total_price, status, booked_on) "
              "VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(reservation.customerId());
    q.addBindValue(reservation.flightId());
    q.addBindValue(reservation.seats());
    q.addBindValue(reservation.totalPrice());
    q.addBindValue(reservation.statusText());
    q.addBindValue(reservation.bookedOn().toString(Qt::ISODate));
    if (!q.exec())
        return 0;
    return q.lastInsertId().toInt();
}

Reservation ReservationRepository::findById(int id, bool &found)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare(QString(RESERVATION_SELECT) + "WHERE id = ?");
    q.addBindValue(id);
    found = q.exec() && q.next();
    if (!found)
        return Reservation();
    return readReservation(q);
}

std::vector<Reservation> ReservationRepository::findByCustomer(int customerId)
{
    std::vector<Reservation> list;
    QSqlQuery q(Database::instance().connection());
    q.prepare(QString(RESERVATION_SELECT) + "WHERE customer_id = ? ORDER BY id DESC");
    q.addBindValue(customerId);
    q.exec();
    while (q.next())
        list.push_back(readReservation(q));
    return list;
}

std::vector<Reservation> ReservationRepository::findAll()
{
    std::vector<Reservation> list;
    QSqlQuery q(Database::instance().connection());
    q.exec(QString(RESERVATION_SELECT) + "ORDER BY id DESC");
    while (q.next())
        list.push_back(readReservation(q));
    return list;
}

bool ReservationRepository::updateStatus(int reservationId, ReservationStatus status)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("UPDATE reservations SET status = ? WHERE id = ?");
    q.addBindValue(Reservation::statusToText(status));
    q.addBindValue(reservationId);
    return q.exec() && q.numRowsAffected() == 1;
}

bool ReservationRepository::updateSeats(int reservationId, int seats, double totalPrice)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("UPDATE reservations SET seats = ?, total_price = ? WHERE id = ?");
    q.addBindValue(seats);
    q.addBindValue(totalPrice);
    q.addBindValue(reservationId);
    return q.exec() && q.numRowsAffected() == 1;
}

int ReservationRepository::bookedSeats(int flightId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT COALESCE(SUM(seats), 0) FROM reservations "
              "WHERE flight_id = ? AND status <> 'Cancelled'");
    q.addBindValue(flightId);
    if (q.exec() && q.next())
        return q.value(0).toInt();
    return 0;
}

int ReservationRepository::countByFlight(int flightId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT COUNT(*) FROM reservations WHERE flight_id = ?");
    q.addBindValue(flightId);
    if (q.exec() && q.next())
        return q.value(0).toInt();
    return 0;
}
