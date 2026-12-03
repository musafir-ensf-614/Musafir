#include "domain/PaymentStrategy.h"

#include <QDate>
#include <QStringList>

static bool isDigits(const QString &text, int length)
{
    if (text.length() != length)
        return false;
    for (const QChar &ch : text) {
        if (!ch.isDigit())
            return false;
    }
    return true;
}

static QString withoutSpaces(const QString &text)
{
    QString result = text;
    result.remove(' ');
    return result;
}

static QString maskCard(const QString &cardNumber)
{
    return "**** **** **** " + cardNumber.right(4);
}

CreditCardPayment::CreditCardPayment(const QString &cardNumber, const QString &holderName,
                                     const QString &expiry, const QString &cvv)
    : cardNumber_(withoutSpaces(cardNumber)), holderName_(holderName.trimmed()),
      expiry_(expiry.trimmed()), cvv_(cvv.trimmed())
{
}

QString CreditCardPayment::maskedAccount() const
{
    return maskCard(cardNumber_);
}

bool CreditCardPayment::pay(double amount, QString &message)
{
    if (amount <= 0) {
        message = "The amount must be more than zero.";
        return false;
    }
    if (!isDigits(cardNumber_, 16)) {
        message = "The card number must have 16 digits.";
        return false;
    }
    if (holderName_.isEmpty()) {
        message = "Please enter the name on the card.";
        return false;
    }
    if (!isDigits(cvv_, 3)) {
        message = "The CVV must have 3 digits.";
        return false;
    }

    QStringList parts = expiry_.split('/');
    if (parts.size() != 2 || !isDigits(parts[0], 2) || !isDigits(parts[1], 2)) {
        message = "The expiry date must be in MM/YY format.";
        return false;
    }
    int month = parts[0].toInt();
    int year = 2000 + parts[1].toInt();
    if (month < 1 || month > 12) {
        message = "The expiry month must be between 01 and 12.";
        return false;
    }
    QDate today = QDate::currentDate();
    if (year < today.year() || (year == today.year() && month < today.month())) {
        message = "This card has expired.";
        return false;
    }

    message = "Credit card payment approved.";
    return true;
}

DebitCardPayment::DebitCardPayment(const QString &cardNumber, const QString &pin)
    : cardNumber_(withoutSpaces(cardNumber)), pin_(pin.trimmed())
{
}

QString DebitCardPayment::maskedAccount() const
{
    return maskCard(cardNumber_);
}

bool DebitCardPayment::pay(double amount, QString &message)
{
    if (amount <= 0) {
        message = "The amount must be more than zero.";
        return false;
    }
    if (!isDigits(cardNumber_, 16)) {
        message = "The card number must have 16 digits.";
        return false;
    }
    if (!isDigits(pin_, 4)) {
        message = "The PIN must have 4 digits.";
        return false;
    }
    message = "Debit card payment approved.";
    return true;
}

PayPalPayment::PayPalPayment(const QString &email, const QString &password)
    : email_(email.trimmed()), password_(password)
{
}

QString PayPalPayment::maskedAccount() const
{
    int at = email_.indexOf('@');
    if (at < 0)
        return "***";
    return email_.left(qMin(2, at)) + "***" + email_.mid(at);
}

bool PayPalPayment::pay(double amount, QString &message)
{
    if (amount <= 0) {
        message = "The amount must be more than zero.";
        return false;
    }
    int at = email_.indexOf('@');
    if (at < 1 || email_.indexOf('.', at) < 0) {
        message = "Please enter a valid PayPal email.";
        return false;
    }
    if (password_.isEmpty()) {
        message = "Please enter the PayPal password.";
        return false;
    }
    message = "PayPal payment approved.";
    return true;
}
