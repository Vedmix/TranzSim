#include "ui/headers/MainWindow.hpp"
#include "ui/headers/EditorWidget.hpp"

MainWindow::MainWindow(QWidget* parent): QMainWindow(parent)
{
    setWindowTitle("TranzSim");
    resize(1920, 1080);
    setWindowIcon(QIcon(":/pics/icon.png"));
    splitter = new QSplitter(Qt::Horizontal, this);

    setCentralWidget(splitter);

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
            connect(action, &QAction::triggered, this, &MainWindow::openFile);
            break;
        case(3):
            connect(action, &QAction::triggered, this, &MainWindow::openFile);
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
            connect(action, &QAction::triggered,this, &MainWindow::openSettings);
            break;
        }
        action->setIcon(QIcon(optionsActionIcons[i]));
        optionsMenu->addAction(action);
    }
}

void MainWindow::initCentralWidget(){
    initProjectBar();
    initEditor();

    splitter->setContentsMargins(5, 5, 5, 5);
    splitter->addWidget(projectBarWidget);
    splitter->addWidget(editorWidget);

    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 4);

    splitter->setSizes({300, 1200});
}

void MainWindow::initProjectBar(){
    projectBarWidget = new QWidget();

    QVBoxLayout *projectBarLayout = new QVBoxLayout(projectBarWidget);

    createProjectWidget();
    createOpenFilesWidget();

    projectBarLayout->setContentsMargins(5, 5, 5, 5);
    projectBarLayout->setSpacing(10);
    projectBarLayout->addWidget(projectWidget, 4);
    projectBarLayout->addWidget(fileIsOpenWidget, 2);
}

void MainWindow::createProjectWidget(){
    projectWidget = new QWidget();
    QVBoxLayout *projectLayout = new QVBoxLayout(projectWidget);

    QWidget *header = new QWidget();
    QHBoxLayout *headerLayout = new QHBoxLayout(header);
    QLabel *title = new QLabel("Project:");
    headerLayout->addWidget(title);

    QWidget *content = new QWidget();
    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    QLabel* emptyProject = new QLabel("No active projects");
    contentLayout->addWidget(emptyProject, 0, Qt::AlignCenter);
    content->setStyleSheet("background: #dddddd;");
    projectLayout->setContentsMargins(0, 0, 0, 0);
    projectLayout->addWidget(header, 1);
    projectLayout->addWidget(content, 20);



}

void MainWindow::createOpenFilesWidget(){
    fileIsOpenWidget = new QWidget();
    QVBoxLayout *fileIsOpenLayout = new QVBoxLayout(fileIsOpenWidget);

    QWidget *header = new QWidget();
    QHBoxLayout *headerLayout = new QHBoxLayout(header);
    QLabel *title = new QLabel("Open files:");
    headerLayout->addWidget(title);


    QWidget *content = new QWidget();
    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    QLabel *emptyFile = new QLabel("No active files");
    contentLayout->addWidget(emptyFile, 0, Qt::AlignCenter);
    content->setStyleSheet("background-color: #dddddd;");

    fileIsOpenLayout->setContentsMargins(0, 0, 0, 0);
    fileIsOpenLayout->addWidget(header, 1);
    fileIsOpenLayout->addWidget(content, 10);

}

void MainWindow::initEditor(){
    editorWidget = new EditorWidget(this);
    editorWidget->drawGrid(100, true, 20, true);
}

MainWindow::~MainWindow() {}

void MainWindow::openFile()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Open File"),
        "",
        tr("All Files (*)")
        );

    if (fileName.isEmpty()) {
        qDebug() << "Canceled";
        return;
    }

    qDebug() << "Selected file:" << fileName;
}

void MainWindow::openSettings()
{
    SettingsWidget window(editorWidget->getGridScale(),editorWidget->getUseDivisions(),editorWidget->getDivisionScale(),editorWidget->getUseAxes(),this);

    if (window.exec() == QDialog::Accepted) {
        editorWidget->drawGrid(window.getGridScale(),window.getUseDivisions(),window.getDivisionScale(),window.getUseAxes());
    }
}
