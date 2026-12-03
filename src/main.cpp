#include <QApplication>
#include <QDate>
#include <QMessageBox>
#include <QStyle>
#include <QStyleFactory>
#include <QTimer>

#include "control/PromotionController.h"
#include "control/SessionContext.h"
#include "data/Database.h"
#include "presentation/LoginWindow.h"
#include "presentation/MainWindow.h"

static const char *STYLE_SHEET =
    "QLabel#appTitle { font-size: 24px; font-weight: bold; color: #1f4e79; }"
    "QLabel#sectionTitle { font-size: 15px; font-weight: bold; }"
    "QLabel#hint { color: #666666; }"
    "QPushButton { padding: 6px 14px; }"
    "QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox, QDateEdit, QDateTimeEdit { padding: 4px; }"
    "QHeaderView::section { background-color: #1f4e79; color: white; padding: 5px; border: none; }"
    "QTabBar::tab { padding: 8px 18px; }";

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Musafir");

    app.setStyle(QStyleFactory::create("Fusion"));
    app.setPalette(app.style()->standardPalette());
    app.setStyleSheet(STYLE_SHEET);

    QString databasePath = QApplication::applicationDirPath() + "/musafir.db";
    if (!Database::instance().open(databasePath)) {
        QMessageBox::critical(nullptr, "Musafir",
                              "The database could not be opened.\n" + Database::instance().lastError());
        return 1;
    }

    PromotionController promotionController;
    QDate promotionDate = QDate::currentDate();
    promotionController.selectMonthlyPromotion(promotionDate);
    QTimer calendarTimer;
    QObject::connect(&calendarTimer, &QTimer::timeout, &app, [&]() {
        const QDate today = QDate::currentDate();
        if (today != promotionDate) {
            promotionDate = today;
            promotionController.selectMonthlyPromotion(today);
        }
    });
    calendarTimer.start(60000);

    while (true) {
        LoginWindow login;
        if (login.exec() != QDialog::Accepted)
            break;

        SessionContext::begin(login.user());
        MainWindow window(login.user());
        window.show();
        app.exec();
        SessionContext::end();

        if (!window.logoutRequested())
            break;
    }

    Database::instance().close();
    return 0;
}
