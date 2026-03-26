#include "mainwindow.h"
#include <QComboBox>
#include <QDebug>
#include <QLabel>
#include <QSerialPortInfo>
#include <QTabWidget>
#include <QVBoxLayout>
#include "ConfigWidget.h"

const char *versionTool = "v1.1";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->setWindowTitle(QString("USB Tool") + versionTool);

    serial.setBaudRate(QSerialPort::Baud115200);
    serial.setDataBits(QSerialPort::Data8);
    serial.setParity(QSerialPort::NoParity);
    serial.setStopBits(QSerialPort::OneStop);
    serial.setFlowControl(QSerialPort::NoFlowControl);

    QWidget *central = new QWidget;
    QVBoxLayout *pVbox = new QVBoxLayout(central);

    setCentralWidget(central);

    // COM port selection layout
    QHBoxLayout *hBox1 = new QHBoxLayout();
    hBox1->addWidget(new QLabel("COM Port"));

    comboBox = new QComboBox();
    comboBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    hBox1->addWidget(comboBox);

    refreshBtn = new QPushButton("Refresh");
    hBox1->addWidget(refreshBtn);

    mConnectBtn = new QPushButton("OPEN");
    hBox1->addWidget(mConnectBtn);

    pVbox->addLayout(hBox1);

    // Tab widget
    QTabWidget *tab = new QTabWidget();

    tab->addTab(new ConfigWidget(&serial), "Configuration");

    pVbox->addWidget(tab);

    setStyleSheet("QWidget {"
                  "   font-size: 11pt;"
                  "}");

    connect(refreshBtn, &QPushButton::pressed, this, &MainWindow::refreshComPortInfo);
    connect(mConnectBtn, &QPushButton::pressed, this, &MainWindow::onConnectBtn);

    refreshComPortInfo();
}

MainWindow::~MainWindow() {}

void MainWindow::refreshComPortInfo()
{
    comboBox->clear();

    const auto portList = QSerialPortInfo::availablePorts();

    QStringList ports;
    for (const QSerialPortInfo &info : portList) {
        ports << info.portName() + " - " + info.description();
    }

    static const QRegularExpression re("(\\d+)");

    std::sort(ports.begin(), ports.end(), [](const QString &a, const QString &b) {
        int na = re.match(a).captured(1).toInt();
        int nb = re.match(b).captured(1).toInt();
        return na < nb;
    });
    comboBox->addItems(ports);

    if (comboBox->count() == 0) {
        comboBox->addItem("No COM ports found");
    }
}

void MainWindow::onConnectBtn()
{
    if (mConnectBtn->text() == "OPEN") {
        QString text = comboBox->currentText();
        QString comPortName = text.left(text.indexOf(" - "));
        serial.setPortName(comPortName);

        if (serial.open(QIODevice::ReadWrite)) {
            comboBox->setDisabled(true);
            refreshBtn->setDisabled(true);
            mConnectBtn->setText("CLOSE");
        } else {
            qDebug() << "Error open com port";
            comboBox->setDisabled(false);
            refreshBtn->setDisabled(false);
        }
    } else {
        serial.close();
        comboBox->setDisabled(false);
        refreshBtn->setDisabled(false);
        mConnectBtn->setText("OPEN");
    }
}
