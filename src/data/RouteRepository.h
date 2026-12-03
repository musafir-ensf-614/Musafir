#ifndef ROUTEREPOSITORY_H
#define ROUTEREPOSITORY_H

#include <vector>

#include "domain/Route.h"

class RouteRepository {
public:
    std::vector<Route> findAll();

    bool exists(const QString &origin, const QString &destination);

    int insert(const Route &route);

    bool remove(int routeId);
};

#endif
