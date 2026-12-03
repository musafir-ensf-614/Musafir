#ifndef ROUTE_H
#define ROUTE_H

#include <QString>

class Route {
public:
    Route() : id_(0) {}
    Route(int id, const QString &origin, const QString &destination)
        : id_(id), origin_(origin), destination_(destination) {}

    int id() const { return id_; }
    QString origin() const { return origin_; }
    QString destination() const { return destination_; }

    QString label() const { return origin_ + " -> " + destination_; }

private:
    int id_;
    QString origin_;
    QString destination_;
};

#endif
