#ifndef PROFILEPANEL_H
#define PROFILEPANEL_H

#include <QLineEdit>

#include "control/CustomerController.h"
#include "presentation/Panel.h"

class ProfilePanel : public Panel {
    Q_OBJECT

public:
    explicit ProfilePanel(int customerId, QWidget *parent = nullptr);

    void refresh() override;

signals:
    // Sent after the profile is saved, so the window can show the new name.
    void profileSaved(const QString &fullName);

private:
    void onSave();

    CustomerController customerController_;
    int customerId_;
    QLineEdit *usernameEdit_;
    QLineEdit *nameEdit_;
    QLineEdit *emailEdit_;
    QLineEdit *phoneEdit_;
    QLineEdit *addressEdit_;
};

#endif
