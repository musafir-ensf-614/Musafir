#ifndef PAYMENTSTRATEGY_H
#define PAYMENTSTRATEGY_H

#include <QString>

class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;

    virtual QString name() const = 0;

    virtual QString maskedAccount() const = 0;

    virtual bool pay(double amount, QString &message) = 0;
};

class CreditCardPayment : public PaymentStrategy {
public:
    CreditCardPayment(const QString &cardNumber, const QString &holderName,
                      const QString &expiry, const QString &cvv);

    QString name() const override { return "Credit Card"; }
    QString maskedAccount() const override;
    bool pay(double amount, QString &message) override;

private:
    QString cardNumber_;
    QString holderName_;
    QString expiry_; // MM/YY
    QString cvv_;
};

class DebitCardPayment : public PaymentStrategy {
public:
    DebitCardPayment(const QString &cardNumber, const QString &pin);

    QString name() const override { return "Debit Card"; }
    QString maskedAccount() const override;
    bool pay(double amount, QString &message) override;

private:
    QString cardNumber_;
    QString pin_;
};

class PayPalPayment : public PaymentStrategy {
public:
    PayPalPayment(const QString &email, const QString &password);

    QString name() const override { return "PayPal"; }
    QString maskedAccount() const override;
    bool pay(double amount, QString &message) override;

private:
    QString email_;
    QString password_;
};

#endif
