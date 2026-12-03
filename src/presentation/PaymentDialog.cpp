#include "presentation/PaymentDialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/UiHelpers.h"

PaymentDialog::PaymentDialog(int reservationId, double amount, QWidget *parent, int newSeats)
    : QDialog(parent), reservationId_(reservationId), amount_(amount), newSeats_(newSeats)
{
    setWindowTitle("Payment");
    setMinimumWidth(420);

    QLabel *amountLabel = new QLabel("Amount to pay: " + Ui::money(amount));
    amountLabel->setObjectName("sectionTitle");

    methodCombo_ = new QComboBox;
    methodCombo_->addItems({"Credit Card", "Debit Card", "PayPal"});

    creditNumberEdit_ = new QLineEdit;
    creditNumberEdit_->setPlaceholderText("16 digits");
    creditNameEdit_ = new QLineEdit;
    creditExpiryEdit_ = new QLineEdit;
    creditExpiryEdit_->setPlaceholderText("MM/YY");
    creditCvvEdit_ = new QLineEdit;
    creditCvvEdit_->setPlaceholderText("3 digits");
    creditCvvEdit_->setEchoMode(QLineEdit::Password);
    QWidget *creditPage = new QWidget;
    QFormLayout *creditForm = new QFormLayout(creditPage);
    creditForm->addRow("Card number", creditNumberEdit_);
    creditForm->addRow("Name on card", creditNameEdit_);
    creditForm->addRow("Expiry", creditExpiryEdit_);
    creditForm->addRow("CVV", creditCvvEdit_);

    debitNumberEdit_ = new QLineEdit;
    debitNumberEdit_->setPlaceholderText("16 digits");
    debitPinEdit_ = new QLineEdit;
    debitPinEdit_->setPlaceholderText("4 digits");
    debitPinEdit_->setEchoMode(QLineEdit::Password);
    QWidget *debitPage = new QWidget;
    QFormLayout *debitForm = new QFormLayout(debitPage);
    debitForm->addRow("Card number", debitNumberEdit_);
    debitForm->addRow("PIN", debitPinEdit_);

    paypalEmailEdit_ = new QLineEdit;
    paypalPasswordEdit_ = new QLineEdit;
    paypalPasswordEdit_->setEchoMode(QLineEdit::Password);
    QWidget *paypalPage = new QWidget;
    QFormLayout *paypalForm = new QFormLayout(paypalPage);
    paypalForm->addRow("PayPal email", paypalEmailEdit_);
    paypalForm->addRow("Password", paypalPasswordEdit_);

    pages_ = new QStackedWidget;
    pages_->addWidget(creditPage);
    pages_->addWidget(debitPage);
    pages_->addWidget(paypalPage);

    QFormLayout *methodForm = new QFormLayout;
    methodForm->addRow("Payment method", methodCombo_);

    QPushButton *payButton = new QPushButton("Pay Now");
    payButton->setDefault(true);
    QPushButton *cancelButton = new QPushButton("Cancel");
    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    buttons->addWidget(cancelButton);
    buttons->addWidget(payButton);

    QLabel *note = new QLabel("This is a simulated payment. No real money is charged.");
    note->setObjectName("hint");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(amountLabel);
    layout->addLayout(methodForm);
    layout->addWidget(pages_);
    layout->addWidget(note);
    layout->addLayout(buttons);

    connect(methodCombo_, &QComboBox::currentIndexChanged, pages_, &QStackedWidget::setCurrentIndex);
    connect(payButton, &QPushButton::clicked, this, [this]() { onPay(); });
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

std::unique_ptr<PaymentStrategy> PaymentDialog::createStrategy() const
{
    switch (methodCombo_->currentIndex()) {
    case 0:
        return std::make_unique<CreditCardPayment>(creditNumberEdit_->text(), creditNameEdit_->text(),
                                                   creditExpiryEdit_->text(), creditCvvEdit_->text());
    case 1:
        return std::make_unique<DebitCardPayment>(debitNumberEdit_->text(), debitPinEdit_->text());
    default:
        return std::make_unique<PayPalPayment>(paypalEmailEdit_->text(), paypalPasswordEdit_->text());
    }
}

void PaymentDialog::onPay()
{
    std::unique_ptr<PaymentStrategy> strategy = createStrategy();

    QString message;
    if (!paymentController_.processPayment(reservationId_, amount_, *strategy, message, newSeats_)) {
        Ui::showError(this, "Payment failed. " + message);
        return;
    }
    Ui::showInfo(this, message);
    accept();
}
