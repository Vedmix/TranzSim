#pragma once


#include <QDialog>
#include <QTabWidget>
#include <QWidget>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>

class SettingsWidget : public QDialog
{
    Q_OBJECT
public:
    SettingsWidget(double gridScale, bool useDivisions,double divisionScale, bool useAxes,QWidget *parent = nullptr);

    double getGridScale() const;
    bool getUseDivisions() const;
    double getDivisionScale() const;
    bool getUseAxes() const;
private:
    QTabWidget *tabWidget;
    QWidget *editorTab;

    QDoubleSpinBox *gridScaleSpinBox;
    QCheckBox *useDivisionsCheckBox;
    QDoubleSpinBox *divisionScaleSpinBox;

    QCheckBox *useAxesCheckBox;

    QPushButton *okButton;
    QPushButton *cancelButton;

    void initInterface();
    void initEditorTab();
    void initButtons();


};
