#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <memory>
#include <QDialog>
#include <QLineEdit>

#include "control/LoginController.h"
#include "domain/User.h"

class LoginWindow : public QDialog {
public:
    explicit LoginWindow(QWidget *parent = nullptr);

    std::shared_ptr<User> user() const { return user_; }

private:
    void onLogin();

    void onRegister();

    LoginController loginController_;
    std::shared_ptr<User> user_;
    QLineEdit *usernameEdit_;
    QLineEdit *passwordEdit_;
};

#endif
