#ifndef PAYMENT_H
#define PAYMENT_H

#include <QDateTime>
#include <QString>

class Payment {
public:
    Payment() : id_(0), reservationId_(0), amount_(0.0) {}
    Payment(int id, int reservationId, double amount, const QString &method,
            const QString &account, const QString &status, const QDateTime &paidOn)
        : id_(id), reservationId_(reservationId), amount_(amount), method_(method),
          account_(account), status_(status), paidOn_(paidOn) {}

    int id() const { return id_; }
    int reservationId() const { return reservationId_; }
    double amount() const { return amount_; }
    QString method() const { return method_; }
    QString account() const { return account_; }
    QString status() const { return status_; }
    QDateTime paidOn() const { return paidOn_; }

    void setId(int id) { id_ = id; }

    bool isCompleted() const { return status_ == "Completed"; }

private:
    int id_;
    int reservationId_;
    double amount_;
    QString method_;   // Credit Card, Debit Card or PayPal
    QString account_;  // hidden account text, for example "**** **** **** 1234"
    QString status_;   // Completed, Failed or Refunded
    QDateTime paidOn_;
};

#endif
