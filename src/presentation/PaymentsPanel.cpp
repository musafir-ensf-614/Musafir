#include "presentation/PaymentsPanel.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>

#include "domain/Reservation.h"
#include "presentation/UiHelpers.h"

PaymentsPanel::PaymentsPanel(QWidget *parent) : Panel(parent)
{
    table_ = Ui::createTable({"Payment ID", "Booking Code", "Amount", "Method", "Account",
                              "Status", "Date"}, this);

    QPushButton *refreshButton = new QPushButton("Refresh");
    QHBoxLayout *actions = new QHBoxLayout;
    actions->addWidget(refreshButton);
    actions->addStretch();

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(table_);
    layout->addLayout(actions);

    connect(refreshButton, &QPushButton::clicked, this, [this]() { refresh(); });

    refresh();
}

void PaymentsPanel::refresh()
{
    std::vector<Payment> payments = paymentController_.allPayments();

    table_->setRowCount(static_cast<int>(payments.size()));
    for (int row = 0; row < static_cast<int>(payments.size()); row++) {
        const Payment &payment = payments[row];

        Reservation reservation(payment.reservationId(), 0, 0, 0, 0.0,
                                ReservationStatus::Pending, QDateTime());

        Ui::setCell(table_, row, 0, QString::number(payment.id()), payment.id());
        Ui::setCell(table_, row, 1, reservation.confirmationCode());
        Ui::setCell(table_, row, 2, Ui::money(payment.amount()));
        Ui::setCell(table_, row, 3, payment.method());
        Ui::setCell(table_, row, 4, payment.account());
        Ui::setCell(table_, row, 5, payment.status());
        Ui::setCell(table_, row, 6, Ui::dateTime(payment.paidOn()));
    }
}
