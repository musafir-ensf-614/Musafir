#ifndef PANEL_H
#define PANEL_H

#include <QWidget>

class Panel : public QWidget {
public:
    explicit Panel(QWidget *parent = nullptr) : QWidget(parent) {}

    virtual void refresh() = 0;
};

#endif
