#include "presentation/CustomersPanel.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/CustomerDialog.h"
#include "presentation/UiHelpers.h"

CustomersPanel::CustomersPanel(QWidget *parent) : Panel(parent)
{
    searchEdit_ = new QLineEdit;
    searchEdit_->setPlaceholderText("Search by name, username or email");
    QPushButton *searchButton = new QPushButton("Search");

    QHBoxLayout *filters = new QHBoxLayout;
    filters->addWidget(new QLabel("Customer"));
    filters->addWidget(searchEdit_);
    filters->addWidget(searchButton);

    table_ = Ui::createTable({"ID", "Username", "Full Name", "Email", "Phone", "Address"}, this);

    QPushButton *addButton = new QPushButton("Add Customer");
    QPushButton *editButton = new QPushButton("Edit Customer");
    QHBoxLayout *actions = new QHBoxLayout;
    actions->addStretch();
    actions->addWidget(addButton);
    actions->addWidget(editButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(filters);
    layout->addWidget(table_);
    layout->addLayout(actions);

    connect(searchButton, &QPushButton::clicked, this, [this]() { refresh(); });
    connect(searchEdit_, &QLineEdit::returnPressed, this, [this]() { refresh(); });
    connect(addButton, &QPushButton::clicked, this, [this]() { onAdd(); });
    connect(editButton, &QPushButton::clicked, this, [this]() { onEdit(); });

    refresh();
}

void CustomersPanel::refresh()
{
    std::vector<Customer> customers = customerController_.findCustomers(searchEdit_->text());

    table_->setRowCount(static_cast<int>(customers.size()));
    for (int row = 0; row < static_cast<int>(customers.size()); row++) {
        const Customer &customer = customers[row];
        Ui::setCell(table_, row, 0, QString::number(customer.id()), customer.id());
        Ui::setCell(table_, row, 1, customer.username());
        Ui::setCell(table_, row, 2, customer.fullName());
        Ui::setCell(table_, row, 3, customer.email());
        Ui::setCell(table_, row, 4, customer.phone());
        Ui::setCell(table_, row, 5, customer.address());
    }
}

void CustomersPanel::onAdd()
{
    CustomerDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted)
        refresh();
}

void CustomersPanel::onEdit()
{
    int customerId = Ui::selectedId(table_);
    if (customerId == 0) {
        Ui::showError(this, "Please select a customer first.");
        return;
    }
    bool found = false;
    Customer customer = customerController_.findCustomer(customerId, found);
    if (!found)
        return;

    CustomerDialog dialog(customer, this);
    if (dialog.exec() == QDialog::Accepted)
        refresh();
}
