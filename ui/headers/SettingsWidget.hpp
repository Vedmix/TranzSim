#pragma once


#include <QDialog>
#include <QTabWidget>
#include <QWidget>


class SettingsWidget : public QDialog
{
    Q_OBJECT
public:
    SettingsWidget(double gridScale, bool useDivisions,double divisionScale, bool useAxes,QWidget *parent = nullptr);
private:

};
