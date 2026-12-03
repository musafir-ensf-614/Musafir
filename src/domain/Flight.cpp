#include "domain/Flight.h"

Flight::Flight() : id_(0), price_(0.0), availableSeats_(0)
{
}

Flight::Flight(int id, const QString &flightNumber, const QString &airline, const Route &route,
               const Aircraft &aircraft, const QDateTime &departure, const QDateTime &arrival,
               double price, int availableSeats)
    : id_(id), flightNumber_(flightNumber), airline_(airline), route_(route), aircraft_(aircraft),
      departure_(departure), arrival_(arrival), price_(price), availableSeats_(availableSeats)
{
}

bool Flight::hasSeats(int count) const
{
    return count > 0 && count <= availableSeats_;
}

bool Flight::hasDeparted() const
{
    return departure_ <= QDateTime::currentDateTime();
}

QString Flight::durationText() const
{
    qint64 minutes = departure_.secsTo(arrival_) / 60;
    return QString("%1h %2m").arg(minutes / 60).arg(minutes % 60);
}

QString Flight::summary() const
{
    return QString("%1 (%2)  %3  %4")
        .arg(flightNumber_, airline_, route_.label(), departure_.toString("dd MMM yyyy hh:mm"));
}
