#include "presentation/ProfilePanel.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/UiHelpers.h"

ProfilePanel::ProfilePanel(int customerId, QWidget *parent)
    : Panel(parent), customerId_(customerId)
{
    QLabel *title = new QLabel("My Profile");
    title->setObjectName("sectionTitle");

    usernameEdit_ = new QLineEdit;
    usernameEdit_->setReadOnly(true);
    nameEdit_ = new QLineEdit;
    emailEdit_ = new QLineEdit;
    phoneEdit_ = new QLineEdit;
    addressEdit_ = new QLineEdit;

    QFormLayout *form = new QFormLayout;
    form->addRow("Username", usernameEdit_);
    form->addRow("Full name", nameEdit_);
    form->addRow("Email", emailEdit_);
    form->addRow("Phone", phoneEdit_);
    form->addRow("Address", addressEdit_);

    QPushButton *saveButton = new QPushButton("Save Changes");
    QHBoxLayout *actions = new QHBoxLayout;
    actions->addWidget(saveButton);
    actions->addStretch();

    QVBoxLayout *column = new QVBoxLayout;
    column->addWidget(title);
    column->addLayout(form);
    column->addLayout(actions);
    column->addStretch();

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addLayout(column, 1);
    layout->addStretch(1);

    connect(saveButton, &QPushButton::clicked, this, [this]() { onSave(); });
    refresh();
}

void ProfilePanel::refresh()
{
    bool found = false;
    Customer customer = customerController_.findCustomer(customerId_, found);
    if (!found)
        return;
    usernameEdit_->setText(customer.username());
    nameEdit_->setText(customer.fullName());
    emailEdit_->setText(customer.email());
    phoneEdit_->setText(customer.phone());
    addressEdit_->setText(customer.address());
}

void ProfilePanel::onSave()
{
    Customer customer(customerId_, usernameEdit_->text(), nameEdit_->text().trimmed(),
                      emailEdit_->text().trimmed(), phoneEdit_->text().trimmed(),
                      addressEdit_->text().trimmed());
    QString error;
    if (!customerController_.updateCustomer(customer, error)) {
        Ui::showError(this, error);
        return;
    }
    emit profileSaved(customer.fullName());
    Ui::showInfo(this, "Your profile was saved.");
}
