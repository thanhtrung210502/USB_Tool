#include "CustomButton.h"

CustomButton::CustomButton(QString text, QString color, QWidget *parent)
    : QPushButton(parent)
{
    setText(text);
    setStyleSheet("QPushButton {"
                  "  background-color: "
                  + color
                  + ";"
                    "  color: white;"
                    "  border-radius: 6px;"
                    "  padding: 12px 24px;"
                    "  font-size: 16px;"
                    "}");
    setFixedWidth(120);
}
