#include "presentation/LoginWindow.h"

#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/CustomerDialog.h"
#include "presentation/UiHelpers.h"

LoginWindow::LoginWindow(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Musafir - Login");
    setMinimumWidth(380);

    QLabel *title = new QLabel("Musafir");
    title->setObjectName("appTitle");
    title->setAlignment(Qt::AlignCenter);

    QLabel *subtitle = new QLabel("Flight Reservation System");
    subtitle->setAlignment(Qt::AlignCenter);

    usernameEdit_ = new QLineEdit;
    passwordEdit_ = new QLineEdit;
    passwordEdit_->setEchoMode(QLineEdit::Password);

    QFormLayout *form = new QFormLayout;
    form->addRow("Username", usernameEdit_);
    form->addRow("Password", passwordEdit_);

    QPushButton *loginButton = new QPushButton("Log In");
    loginButton->setDefault(true);
    QPushButton *registerButton = new QPushButton("Create Customer Account");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 24, 30, 24);
    layout->setSpacing(12);
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(10);
    layout->addLayout(form);
    layout->addWidget(loginButton);
    layout->addWidget(registerButton);

    connect(loginButton, &QPushButton::clicked, this, [this]() { onLogin(); });
    connect(registerButton, &QPushButton::clicked, this, [this]() { onRegister(); });
}

void LoginWindow::onLogin()
{
    QString error;
    user_ = loginController_.login(usernameEdit_->text(), passwordEdit_->text(), error);
    if (!user_) {
        Ui::showError(this, error);
        passwordEdit_->clear();
        return;
    }
    accept();
}

void LoginWindow::onRegister()
{
    CustomerDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Ui::showInfo(this, "Your account was created. You can log in now.");
        usernameEdit_->setText(dialog.username());
        passwordEdit_->setFocus();
    }
}
