#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <memory>
#include <QLabel>
#include <QMainWindow>
#include <QTabWidget>

#include "control/PromotionController.h"
#include "domain/User.h"

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(std::shared_ptr<User> user, QWidget *parent = nullptr);

    bool logoutRequested() const { return logoutRequested_; }

private:
    void buildTabs();

    void onTabChanged(int index);

    void showPromotion();

    void updateUserLabel();

    std::shared_ptr<User> user_;
    PromotionController promotionController_;
    QTabWidget *tabs_;
    QLabel *userLabel_;
    bool logoutRequested_;
};

#endif
