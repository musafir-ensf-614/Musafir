#ifndef PAYMENTCONTROLLER_H
#define PAYMENTCONTROLLER_H

#include <vector>
#include <QString>

#include "data/PaymentRepository.h"
#include "domain/Payment.h"
#include "domain/PaymentStrategy.h"

class PaymentController {
public:
    bool processPayment(int reservationId, double amount, PaymentStrategy &strategy,
                        QString &message, int newSeats = 0);

    std::vector<Payment> allPayments();

private:
    PaymentRepository paymentRepository_;
};

#endif
