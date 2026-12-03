#include "presentation/CustomerDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QVBoxLayout>

#include "presentation/UiHelpers.h"

CustomerDialog::CustomerDialog(QWidget *parent) : QDialog(parent), isNew_(true), customerId_(0)
{
    setWindowTitle("New Customer Profile");
    buildForm();
}

CustomerDialog::CustomerDialog(const Customer &customer, QWidget *parent)
    : QDialog(parent), isNew_(false), customerId_(customer.id())
{
    setWindowTitle("Edit Customer Profile");
    buildForm();

    usernameEdit_->setText(customer.username());
    usernameEdit_->setReadOnly(true);
    nameEdit_->setText(customer.fullName());
    emailEdit_->setText(customer.email());
    phoneEdit_->setText(customer.phone());
    addressEdit_->setText(customer.address());
}

void CustomerDialog::buildForm()
{
    setMinimumWidth(420);

    usernameEdit_ = new QLineEdit;
    passwordEdit_ = new QLineEdit;
    passwordEdit_->setEchoMode(QLineEdit::Password);
    nameEdit_ = new QLineEdit;
    emailEdit_ = new QLineEdit;
    phoneEdit_ = new QLineEdit;
    addressEdit_ = new QLineEdit;

    QFormLayout *form = new QFormLayout;
    form->addRow("Username", usernameEdit_);
    if (isNew_)
        form->addRow("Password", passwordEdit_);
    form->addRow("Full name", nameEdit_);
    form->addRow("Email", emailEdit_);
    form->addRow("Phone", phoneEdit_);
    form->addRow("Address", addressEdit_);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    connect(buttons, &QDialogButtonBox::accepted, this, [this]() { onSave(); });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void CustomerDialog::onSave()
{
    QString error;
    bool ok;
    if (isNew_) {
        ok = customerController_.registerCustomer(usernameEdit_->text(), passwordEdit_->text(),
                                                  nameEdit_->text(), emailEdit_->text(),
                                                  phoneEdit_->text(), addressEdit_->text(), error);
    } else {
        Customer customer(customerId_, usernameEdit_->text(), nameEdit_->text().trimmed(),
                          emailEdit_->text().trimmed(), phoneEdit_->text().trimmed(),
                          addressEdit_->text().trimmed());
        ok = customerController_.updateCustomer(customer, error);
    }

    if (!ok) {
        Ui::showError(this, error);
        return;
    }
    accept();
}
