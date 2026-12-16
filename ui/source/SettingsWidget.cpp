#include "ui/headers/SettingsWidget.hpp"

SettingsWidget::SettingsWidget(double gridScale, bool useDivisions,double divisionScale, bool useAxes,QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Settings");
    setMinimumSize(400, 300);
}
