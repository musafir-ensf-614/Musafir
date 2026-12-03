#include "data/AircraftRepository.h"

#include <QSqlQuery>
#include <QVariant>

#include "data/Database.h"

std::vector<Aircraft> AircraftRepository::findAll()
{
    std::vector<Aircraft> list;
    QSqlQuery q(Database::instance().connection());
    q.exec("SELECT id, model, total_seats FROM aircraft ORDER BY model");
    while (q.next())
        list.push_back(Aircraft(q.value(0).toInt(), q.value(1).toString(), q.value(2).toInt()));
    return list;
}

int AircraftRepository::insert(const Aircraft &aircraft)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO aircraft (model, total_seats) VALUES (?, ?)");
    q.addBindValue(aircraft.model());
    q.addBindValue(aircraft.totalSeats());
    if (!q.exec())
        return 0;
    return q.lastInsertId().toInt();
}

bool AircraftRepository::remove(int aircraftId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("DELETE FROM aircraft WHERE id = ?");
    q.addBindValue(aircraftId);
    return q.exec() && q.numRowsAffected() == 1;
}
