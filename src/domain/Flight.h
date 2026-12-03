#ifndef FLIGHT_H
#define FLIGHT_H

#include <QDateTime>
#include <QString>

#include "domain/Aircraft.h"
#include "domain/Route.h"

class Flight {
public:
    Flight();
    Flight(int id, const QString &flightNumber, const QString &airline, const Route &route,
           const Aircraft &aircraft, const QDateTime &departure, const QDateTime &arrival,
           double price, int availableSeats);

    int id() const { return id_; }
    QString flightNumber() const { return flightNumber_; }
    QString airline() const { return airline_; }
    Route route() const { return route_; }
    Aircraft aircraft() const { return aircraft_; }
    QDateTime departure() const { return departure_; }
    QDateTime arrival() const { return arrival_; }
    double price() const { return price_; }
    int availableSeats() const { return availableSeats_; }

    void setId(int id) { id_ = id; }
    void setAvailableSeats(int seats) { availableSeats_ = seats; }

    bool hasSeats(int count) const;

    bool hasDeparted() const;

    QString durationText() const;

    QString summary() const;

private:
    int id_;
    QString flightNumber_;
    QString airline_;
    Route route_;
    Aircraft aircraft_;
    QDateTime departure_;
    QDateTime arrival_;
    double price_;
    int availableSeats_;
};

#endif
