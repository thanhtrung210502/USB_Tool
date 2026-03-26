#include "ConfigWidget.h"
#include <QDebug>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QRegularExpressionMatchIterator>
#include <QStringList>
#include <QVBoxLayout>
#include "CustomButton.h"

const QStringList configParams = {"ID",
                                  "IMEI",
                                  "URL",
                                  "GW",
                                  "SUPAD1",
                                  "SUPAD2",
                                  "SUBAD1",
                                  "SUBAD2",
                                  "SUBAD3",
                                  "PERM",
                                  "PERS",
                                  "BAT",
                                  "LEVELINS",
                                  "RAINEN",
                                  "SIM2",
                                  "RES"};

void ConfigWidget::onGetButtonPressed()
{
    qDebug() << "Get button";

    if (!serial->isOpen()) {
        serial->open(QIODevice::ReadWrite);
        qDebug("Can open com port");
        return;
    }

    // Send message
    serial->write("GET_CONFIG\r\n");
}

void ConfigWidget::onSetButtonPressed()
{
    QString setConfigMsg = buildSetConfigMessage();

    setConfigMsg += "\r\n";

    serial->write(setConfigMsg.toUtf8());
}

void ConfigWidget::onDataReceived()
{
    rxBuffer = serial->readAll();
    qDebug() << "Rx: " << rxBuffer;

    // Loop all
    parseConfig(rxBuffer);
}

ConfigWidget::ConfigWidget(QSerialPort *serial, QWidget *parent)
    : serial{serial}
    , QWidget{parent}
{
    // Layout full
    QVBoxLayout *pLayout = new QVBoxLayout();
    setLayout(pLayout);

    // Form layout
    QFormLayout *pForm = new QFormLayout();
    pLayout->addLayout(pForm);

    for (const QString &name : configParams) {
        QLineEdit *edit = new QLineEdit;
        edit->setObjectName(name);
        pForm->addRow(name, edit);
    }

    // Button layout
    pGetConfigButton = new CustomButton("GET", "#1565C0");
    pSetConfigButton = new CustomButton("SET", "#27ae60");

    QHBoxLayout *pButtonLayout = new QHBoxLayout();
    pLayout->addLayout(pButtonLayout);

    pButtonLayout->addStretch();
    pButtonLayout->addWidget(pGetConfigButton);
    pButtonLayout->addSpacing(20);
    pButtonLayout->addWidget(pSetConfigButton);
    pButtonLayout->addStretch();

    // Connect serial
    QObject::connect(serial, &QSerialPort::readyRead, this, &ConfigWidget::onDataReceived);
    QObject::connect(pGetConfigButton,
                     &QPushButton::pressed,
                     this,
                     &ConfigWidget::onGetButtonPressed);
    QObject::connect(pSetConfigButton,
                     &QPushButton::pressed,
                     this,
                     &ConfigWidget::onSetButtonPressed);
}

void ConfigWidget::parseConfig(const QString &msg)
{
    QStringList tokens = msg.split(' ', Qt::SkipEmptyParts);

    QString currentKey;
    QString currentValue;

    auto commit = [&]() {
        if (!currentKey.isEmpty()) {
            QLineEdit *edit = this->findChild<QLineEdit *>(currentKey);
            if (edit) {
                edit->setText(currentValue.trimmed());
            }
        }
    };

    for (const QString &token : tokens) {
        int pos = token.indexOf(':');

        if (pos != -1) {
            // lưu field trước
            commit();

            currentKey = token.left(pos);
            currentValue = token.mid(pos + 1);
        } else {
            // phần tiếp của value
            currentValue += " " + token;
        }
    }

    commit(); // lưu field cuối
}

QString ConfigWidget::buildSetConfigMessage()
{
    QStringList keys = {"ID",
                        "IMEI",
                        "URL",
                        "GW",
                        "SUPAD",
                        "SUBAD",
                        "PERM",
                        "PERS",
                        "BAT",
                        "LEVELINS",
                        "RAINEN",
                        "SIM2",
                        "RES"};

    QString msg = "SET_CONFIG";

    for (const QString &key : keys) {
        QLineEdit *edit = this->findChild<QLineEdit *>(key);
        if (edit) {
            msg += " " + key + ":" + edit->text();
        }
    }

    return msg;
}
