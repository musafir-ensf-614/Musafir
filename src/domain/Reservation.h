#ifndef RESERVATION_H
#define RESERVATION_H

#include <QDateTime>
#include <QString>

enum class ReservationStatus { Pending, Confirmed, Cancelled };

class Reservation {
public:
    Reservation();
    Reservation(int id, int customerId, int flightId, int seats, double totalPrice,
                ReservationStatus status, const QDateTime &bookedOn);

    int id() const { return id_; }
    int customerId() const { return customerId_; }
    int flightId() const { return flightId_; }
    int seats() const { return seats_; }
    double totalPrice() const { return totalPrice_; }
    ReservationStatus status() const { return status_; }
    QDateTime bookedOn() const { return bookedOn_; }

    void setId(int id) { id_ = id; }

    bool isPending() const { return status_ == ReservationStatus::Pending; }
    bool isConfirmed() const { return status_ == ReservationStatus::Confirmed; }
    bool isCancelled() const { return status_ == ReservationStatus::Cancelled; }

    QString confirmationCode() const;

    QString statusText() const;

    static QString statusToText(ReservationStatus status);
    static ReservationStatus statusFromText(const QString &text);

private:
    int id_;
    int customerId_;
    int flightId_;
    int seats_;
    double totalPrice_;
    ReservationStatus status_;
    QDateTime bookedOn_;
};

#endif
