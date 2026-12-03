#ifndef PAYMENTSPANEL_H
#define PAYMENTSPANEL_H

#include <QTableWidget>

#include "control/PaymentController.h"
#include "presentation/Panel.h"

class PaymentsPanel : public Panel {
public:
    explicit PaymentsPanel(QWidget *parent = nullptr);

    void refresh() override;

private:
    PaymentController paymentController_;
    QTableWidget *table_;
};

#endif
