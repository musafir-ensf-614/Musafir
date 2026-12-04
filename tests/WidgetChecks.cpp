#include <QApplication>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <functional>
#include <iostream>
#include <stdexcept>

#include "control/BookingController.h"
#include "control/LoginController.h"
#include "control/SessionContext.h"
#include "data/Database.h"
#include "presentation/BookingDialog.h"
#include "presentation/ConfirmationDialog.h"
#include "presentation/MainWindow.h"
#include "presentation/PaymentDialog.h"

static void check(bool result, const char *label)
{
    if (!result)
        throw std::runtime_error(label);
    std::cout << "PASS: " << label << '\n';
}

static QPushButton *button(QWidget *parent, const QString &label)
{
    for (auto *candidate : parent->findChildren<QPushButton *>()) {
        if (candidate->text() == label)
            return candidate;
    }
    return nullptr;
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QTemporaryDir temporary;
    try {
        check(temporary.isValid() && Database::instance().open(temporary.filePath("widget.sqlite")),
              "Create isolated widget test database");
        LoginController login;
        QString message;

        struct RoleCase {
            const char *username;
            const char *password;
            QStringList tabs;
        };
        const RoleCase roles[] = {
            {"customer", "customer123", {"Search Flights", "My Bookings", "My Profile"}},
            {"agent", "agent123", {"Flight Schedule", "Customers", "Reservations", "Payments"}},
            {"admin", "admin123", {"Flights", "Routes and Aircraft"}},
        };

        for (const RoleCase &role : roles) {
            auto user = login.login(role.username, role.password, message);
            check(bool(user), role.username);
            SessionContext::begin(user);
            MainWindow window(user);
            auto *tabs = window.findChild<QTabWidget *>();
            QStringList titles;
            for (int index = 0; tabs && index < tabs->count(); ++index) {
                tabs->setCurrentIndex(index);
                titles.append(tabs->tabText(index));
                check(tabs->widget(index) != nullptr, "Role tab constructs and refreshes");
            }
            check(titles == role.tabs, "Role sees exactly its expected tabs");
            if (!SessionContext::isCustomer()) {
                check(!button(&window, "Book Selected Flight"), "Staff layout has no new booking action");
                continue;
            }

            bool promoShown = false;
            bool confirmationShown = false;
            bool paymentAttempted = false;
            std::function<void()> drive;
            drive = [&]() {
                QTimer::singleShot(15, &window, drive);
                QWidget *modal = QApplication::activeModalWidget();
                if (auto *box = qobject_cast<QMessageBox *>(modal)) {
                    if (box->windowTitle() == "Promotion of the Month")
                        promoShown = true;
                    box->accept();
                } else if (auto *confirmation = dynamic_cast<ConfirmationDialog *>(modal)) {
                    auto *text = confirmation->findChild<QPlainTextEdit *>();
                    confirmationShown = text && text->toPlainText().contains("Confirmed")
                        && text->toPlainText().contains("Completed");
                    confirmation->accept();
                } else if (auto *payment = dynamic_cast<PaymentDialog *>(modal)) {
                    if (paymentAttempted) {
                        payment->reject();
                        return;
                    }
                    paymentAttempted = true;
                    payment->findChild<QComboBox *>()->setCurrentIndex(1);
                    for (auto *field : payment->findChildren<QLineEdit *>()) {
                        if (field->isVisible())
                            field->setText(field->echoMode() == QLineEdit::Password
                                               ? "1234" : "1234567812345678");
                    }
                    if (auto *pay = button(payment, "Pay Now"))
                        pay->click();
                } else if (auto *booking = dynamic_cast<BookingDialog *>(modal)) {
                    if (paymentAttempted)
                        booking->reject();
                    else if (auto *next = button(booking, "Continue to Payment"))
                        next->click();
                }
            };
            QTimer::singleShot(15, &window, drive);
            const bool expectedPromotion = QDate::currentDate().day() == 1;
            window.show();
            tabs->setCurrentIndex(0);
            auto *table = tabs->currentWidget()->findChild<QTableWidget *>();
            auto *book = button(tabs->currentWidget(), "Book Selected Flight");
            check(table && table->rowCount() > 0 && book, "Customer search table contains seeded flights");
            const int seatsBefore = table->item(0, 8)->text().toInt();
            table->selectRow(0);
            book->click();
            check(promoShown == expectedPromotion, "Customer dashboard obeys day-one promotion eligibility");
            check(paymentAttempted && confirmationShown, "Booking and debit-payment widgets show a confirmed booking");
            tabs->setCurrentIndex(1);
            auto *history = tabs->currentWidget()->findChild<QTableWidget *>();
            check(history && history->rowCount() == 1 && history->item(0, 7)->text() == "Confirmed",
                  "Confirmed booking appears in customer history");
            tabs->setCurrentIndex(0);
            check(table->item(0, 8)->text().toInt() == seatsBefore - 1,
                  "Search widget shows the reduced seat count");

            tabs->setCurrentIndex(2);
            QLineEdit *nameField = nullptr;
            for (auto *field : tabs->currentWidget()->findChildren<QLineEdit *>()) {
                if (field->text() == user->fullName())
                    nameField = field;
            }
            auto *save = button(tabs->currentWidget(), "Save Changes");
            check(nameField && save, "Profile tab shows the customer's name");
            nameField->setText("Renamed Customer");
            save->click();
            bool headerUpdated = false;
            for (auto *label : window.findChildren<QLabel *>()) {
                if (label->text().startsWith("Renamed Customer  |"))
                    headerUpdated = true;
            }
            check(headerUpdated, "Header shows the new name after a profile update");
        }
        SessionContext::end();
        Database::instance().close();
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
