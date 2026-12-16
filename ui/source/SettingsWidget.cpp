#include "ui/headers/SettingsWidget.hpp"

SettingsWidget::SettingsWidget(double gridScale, bool useDivisions,double divisionScale, bool useAxes,QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Settings");
    setMinimumSize(400, 300);

    initInterface();
}

void SettingsWidget::initInterface()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    tabWidget = new QTabWidget();

    initEditorTab();
    initButtons();

    tabWidget->addTab(editorTab, "Editor");

    mainLayout->addWidget(tabWidget);

    QHBoxLayout *buttonLayout = new QHBoxLayout();

    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);

    mainLayout->addLayout(buttonLayout);

    connect(okButton, &QPushButton::clicked,this, &QDialog::accept);

    connect(cancelButton, &QPushButton::clicked,this, &QDialog::reject);
}

void SettingsWidget::initEditorTab()
{
    editorTab = new QWidget();

    QVBoxLayout *mainLayout = new QVBoxLayout(editorTab);

    QGroupBox *gridGroup = new QGroupBox("Grid");
    QFormLayout *gridLayout = new QFormLayout(gridGroup);

    gridScaleSpinBox = new QDoubleSpinBox();
    gridScaleSpinBox->setRange(1, 1000);
    gridScaleSpinBox->setDecimals(1);

    useDivisionsCheckBox = new QCheckBox("Show divisions");

    divisionScaleSpinBox = new QDoubleSpinBox();
    divisionScaleSpinBox->setRange(1, 1000);
    divisionScaleSpinBox->setDecimals(1);

    gridLayout->addRow("Grid scale:", gridScaleSpinBox);
    gridLayout->addRow(useDivisionsCheckBox);
    gridLayout->addRow("Division scale:", divisionScaleSpinBox);

    QGroupBox *displayGroup = new QGroupBox("Display");
    QVBoxLayout *displayLayout = new QVBoxLayout(displayGroup);

    useAxesCheckBox = new QCheckBox("Show coordinate axes");

    displayLayout->addWidget(useAxesCheckBox);

    mainLayout->addWidget(gridGroup);
    mainLayout->addWidget(displayGroup);
    mainLayout->addStretch();
}

void SettingsWidget::initButtons()
{
    okButton = new QPushButton("OK");
    cancelButton = new QPushButton("Cancel");
}


double SettingsWidget::getGridScale() const
{
    return gridScaleSpinBox->value();
}

bool SettingsWidget::getUseDivisions() const
{
    return useDivisionsCheckBox->isChecked();
}

double SettingsWidget::getDivisionScale() const
{
    return divisionScaleSpinBox->value();
}

bool SettingsWidget::getUseAxes() const
{
    return useAxesCheckBox->isChecked();
}
