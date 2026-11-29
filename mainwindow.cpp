#include "mainwindow.hpp"

MainWindow::MainWindow(QWidget* parent): QMainWindow(parent)
{
    setWindowTitle("TranzSim");
    resize(1920, 1080);
    setWindowIcon(QIcon("pics/icon.png"));
    centralWidget = new QWidget(this);

    mainLayout = new QHBoxLayout(centralWidget);

    setCentralWidget(centralWidget);

    initMenu();
    initCentralWidget();
}

void MainWindow::initMenu(){

    QMenuBar *bar = menuBar();
    QMenu *fileMenu = nullptr;
    QMenu *editMenu = nullptr;
    QMenu *optionsMenu = nullptr;

    for (int i=0; i < menuNames.size(); ++i){
        QMenu *menu = bar->addMenu(menuNames[i]);
        switch(i){
        case(0):
            fileMenu = menu;
            break;
        case(1):
            editMenu = menu;
            break;
        case(2):
            optionsMenu = menu;
            break;
        }
    }

    for (int i=0; i < fileActionNames.size(); ++i){
        QAction *action = new QAction(fileActionNames[i], this);
        switch(i){
        case(0):
            break;
        case(1):
            break;
        case(2):
            break;
        case(3):
            break;
        case(4):
            break;
        case(5):
            break;
        case(6):
            break;
        case(7):
            connect(action, &QAction::triggered, qApp, &QApplication::quit);
            break;
        }
        action->setIcon(QIcon(fileActionIcons[i]));
        fileMenu->addAction(action);
    }

    for (int i=0; i < editActionNames.size(); ++i){
        QAction *action = new QAction(editActionNames[i], this);
        switch(i){
        case(0):
            break;
        case(1):
            break;
        }
        action->setIcon(QIcon(editActionIcons[i]));
        editMenu->addAction(action);
    }

    for (int i=0; i < optionsActionNames.size(); ++i){
        QAction *action = new QAction(optionsActionNames[i], this);
        switch(i){
        case(0):
            break;
        case(1):
            break;
        }
        action->setIcon(QIcon(optionsActionIcons[i]));
        optionsMenu->addAction(action);
    }
}

void MainWindow::initCentralWidget(){
    initProjectBar();
    initEditor();

    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->addWidget(projectBarWidget, 1);
    mainLayout->addWidget(editorWidget, 4);
}

void MainWindow::initProjectBar(){
    projectBarWidget = new QWidget();

    fileIsOpenWidget = new QWidget();
    projectWidget = new QWidget();

    projectWidget->setStyleSheet("background-color: #90EE90;");
    fileIsOpenWidget->setStyleSheet("background-color: #87CEEB;");

    QVBoxLayout *projectBarLayout = new QVBoxLayout(projectBarWidget);
    QVBoxLayout *projectLayout = new QVBoxLayout(projectWidget);
    QVBoxLayout *fileIsOpenLayout = new QVBoxLayout(fileIsOpenWidget);

    projectBarLayout->setContentsMargins(5, 5, 5, 5);
    projectBarLayout->setSpacing(10);
    projectBarLayout->addWidget(projectWidget, 4);
    projectBarLayout->addWidget(fileIsOpenWidget, 2);
}

void MainWindow::initEditor(){
    editorWidget = new QWidget();
    editorWidget->setStyleSheet("background-color: #F08080;");
    QVBoxLayout *editorLayout = new QVBoxLayout(editorWidget);


}

MainWindow::~MainWindow() {}
