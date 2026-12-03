#ifndef CUSTOMERDIALOG_H
#define CUSTOMERDIALOG_H

#include <QDialog>
#include <QLineEdit>

#include "control/CustomerController.h"
#include "domain/Customer.h"

class CustomerDialog : public QDialog {
public:
    explicit CustomerDialog(QWidget *parent = nullptr);

    CustomerDialog(const Customer &customer, QWidget *parent = nullptr);

    QString username() const { return usernameEdit_->text().trimmed(); }

private:
    void buildForm();

    void onSave();

    CustomerController customerController_;
    bool isNew_;
    int customerId_;
    QLineEdit *usernameEdit_;
    QLineEdit *passwordEdit_;
    QLineEdit *nameEdit_;
    QLineEdit *emailEdit_;
    QLineEdit *phoneEdit_;
    QLineEdit *addressEdit_;
};

#endif
