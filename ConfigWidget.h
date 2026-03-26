#pragma once

#include <QByteArray>
#include <QObject>
#include <QSerialPort>
#include <QWidget>
#include "CustomButton.h"

class ConfigWidget : public QWidget
{
    Q_OBJECT
private:
    CustomButton *pGetConfigButton;
    CustomButton *pSetConfigButton;
    QSerialPort *serial;
    QByteArray rxBuffer;

    void parseConfig(const QString &msg);
    QString buildSetConfigMessage(void);

private slots:
    void onGetButtonPressed(void);
    void onSetButtonPressed(void);
    void onDataReceived();

public:
    explicit ConfigWidget(QSerialPort *serial, QWidget *parent = nullptr);

signals:
};
