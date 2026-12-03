#ifndef CONFIRMATIONDIALOG_H
#define CONFIRMATIONDIALOG_H

#include <QDialog>
#include <QString>

class ConfirmationDialog : public QDialog {
public:
    ConfirmationDialog(const QString &confirmationText, const QString &confirmationCode,
                       QWidget *parent = nullptr);

private:
    void onSave();

    QString text_;
    QString code_;
};

#endif
