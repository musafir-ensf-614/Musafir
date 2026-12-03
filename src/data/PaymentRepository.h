#ifndef PAYMENTREPOSITORY_H
#define PAYMENTREPOSITORY_H

#include <vector>

#include "domain/Payment.h"

class PaymentRepository {
public:
    int insert(const Payment &payment);

    std::vector<Payment> findAll();

    std::vector<Payment> findByReservation(int reservationId);

private:
    Payment readPayment(const class QSqlQuery &q);
};

#endif
