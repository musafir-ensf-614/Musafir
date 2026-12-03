#ifndef CUSTOMERSPANEL_H
#define CUSTOMERSPANEL_H

#include <QLineEdit>
#include <QTableWidget>

#include "control/CustomerController.h"
#include "presentation/Panel.h"

class CustomersPanel : public Panel {
public:
    explicit CustomersPanel(QWidget *parent = nullptr);

    void refresh() override;

private:
    void onAdd();
    void onEdit();

    CustomerController customerController_;
    QLineEdit *searchEdit_;
    QTableWidget *table_;
};

#endif
