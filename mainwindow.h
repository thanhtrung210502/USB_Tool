#pragma once

#include <QComboBox>
#include <QMainWindow>
#include <QPushButton>
#include <QSerialPort>

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    QComboBox *comboBox;
    QPushButton *refreshBtn;
    QPushButton *mConnectBtn;
    QSerialPort serial;

    void refreshComPortInfo();

private slots:
    void onConnectBtn(void);

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};
