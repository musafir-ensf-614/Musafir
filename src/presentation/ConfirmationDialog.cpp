#include "presentation/ConfirmationDialog.h"

#include <QFileDialog>
#include <QFontDatabase>
#include <QHBoxLayout>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QTextStream>
#include <QVBoxLayout>

#include "presentation/UiHelpers.h"

ConfirmationDialog::ConfirmationDialog(const QString &confirmationText,
                                       const QString &confirmationCode, QWidget *parent)
    : QDialog(parent), text_(confirmationText), code_(confirmationCode)
{
    setWindowTitle("Booking Confirmation");
    resize(560, 520);

    QPlainTextEdit *view = new QPlainTextEdit(text_);
    view->setReadOnly(true);
    view->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

    QPushButton *saveButton = new QPushButton("Save as Text File");
    QPushButton *closeButton = new QPushButton("Close");
    closeButton->setDefault(true);

    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    buttons->addWidget(saveButton);
    buttons->addWidget(closeButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    layout->addLayout(buttons);

    connect(saveButton, &QPushButton::clicked, this, [this]() { onSave(); });
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
}

void ConfirmationDialog::onSave()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save Confirmation", code_ + ".txt",
                                                    "Text files (*.txt)");
    if (fileName.isEmpty())
        return;

    QSaveFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        Ui::showError(this, "The file could not be saved.");
        return;
    }
    QTextStream out(&file);
    out << text_;
    out.flush();
    if (out.status() != QTextStream::Ok || !file.commit()) {
        Ui::showError(this, "The confirmation could not be saved completely.");
        return;
    }
    Ui::showInfo(this, "The confirmation was saved.");
}
