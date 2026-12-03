#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <QString>

class Aircraft {
public:
    Aircraft() : id_(0), totalSeats_(0) {}
    Aircraft(int id, const QString &model, int totalSeats)
        : id_(id), model_(model), totalSeats_(totalSeats) {}

    int id() const { return id_; }
    QString model() const { return model_; }
    int totalSeats() const { return totalSeats_; }

    QString label() const { return QString("%1 (%2 seats)").arg(model_).arg(totalSeats_); }

private:
    int id_;
    QString model_;
    int totalSeats_;
};

#endif
