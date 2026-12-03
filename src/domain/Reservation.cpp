#include "domain/Reservation.h"

Reservation::Reservation()
    : id_(0), customerId_(0), flightId_(0), seats_(0), totalPrice_(0.0),
      status_(ReservationStatus::Pending)
{
}

Reservation::Reservation(int id, int customerId, int flightId, int seats, double totalPrice,
                         ReservationStatus status, const QDateTime &bookedOn)
    : id_(id), customerId_(customerId), flightId_(flightId), seats_(seats),
      totalPrice_(totalPrice), status_(status), bookedOn_(bookedOn)
{
}

QString Reservation::confirmationCode() const
{
    return QString("MSF-%1").arg(id_, 6, 10, QChar('0'));
}

QString Reservation::statusText() const
{
    return statusToText(status_);
}

QString Reservation::statusToText(ReservationStatus status)
{
    switch (status) {
    case ReservationStatus::Pending:
        return "Pending";
    case ReservationStatus::Confirmed:
        return "Confirmed";
    case ReservationStatus::Cancelled:
        return "Cancelled";
    }
    return "Pending";
}

ReservationStatus Reservation::statusFromText(const QString &text)
{
    if (text == "Confirmed")
        return ReservationStatus::Confirmed;
    if (text == "Cancelled")
        return ReservationStatus::Cancelled;
    return ReservationStatus::Pending;
}
