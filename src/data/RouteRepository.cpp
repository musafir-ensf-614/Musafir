#include "data/RouteRepository.h"

#include <QSqlQuery>
#include <QVariant>

#include "data/Database.h"

std::vector<Route> RouteRepository::findAll()
{
    std::vector<Route> routes;
    QSqlQuery q(Database::instance().connection());
    q.exec("SELECT id, origin, destination FROM routes ORDER BY origin, destination");
    while (q.next())
        routes.push_back(Route(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString()));
    return routes;
}

bool RouteRepository::exists(const QString &origin, const QString &destination)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT 1 FROM routes WHERE lower(origin) = lower(?) AND lower(destination) = lower(?)");
    q.addBindValue(origin);
    q.addBindValue(destination);
    return q.exec() && q.next();
}

int RouteRepository::insert(const Route &route)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO routes (origin, destination) VALUES (?, ?)");
    q.addBindValue(route.origin());
    q.addBindValue(route.destination());
    if (!q.exec())
        return 0;
    return q.lastInsertId().toInt();
}

bool RouteRepository::remove(int routeId)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("DELETE FROM routes WHERE id = ?");
    q.addBindValue(routeId);
    return q.exec() && q.numRowsAffected() == 1;
}
