#pragma once

#include <QObject>
#include <QPushButton>

class CustomButton : public QPushButton
{
    Q_OBJECT
public:
    explicit CustomButton(QString text, QString color, QWidget *parent = nullptr);

signals:
};
