#include "EditorWidget.hpp"
#include "SettingsWidget.hpp"
#include <QMainWindow>
#include <QPushButton>
#include <QApplication>
#include <QWidget>
#include <QIcon>
#include <QMenu>
#include <QMenuBar>
#include <QList>
#include <QVBoxLayout>
#include <QLabel>
#include <QHBoxLayout>
#include <QDebug>
#include <QStyle>
#include <QFileDialog>
#include <QSplitter>
#include <QTimer>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

    void initMenu();
    void initCentralWidget();
    void initProjectBar();
    void initEditor();

    void createProjectWidget();
    void createOpenFilesWidget();

    ~MainWindow();
private slots:
    void openFile();
    void openSettings();
private:
    QWidget *centralWidget;

    QWidget *projectBarWidget;
    QWidget *projectWidget;
    QWidget *fileIsOpenWidget;

    EditorWidget *editorWidget;

    QSplitter *splitter;

    QList<QString> menuNames = {"File","Edit","Options"};

    QList<QString> fileActionNames = {"New file", "New project", "Open file", "Open project", "Save", "Close file", "Close project", "Quit"};
    QList<QString> fileActionIcons = {":/pics/newF.png", ":/pics/newP.png", ":/pics/openF.png", ":/pics/openP.png", ":/pics/save.png", ":/pics/close.png", ":/pics/close.png", ":/pics/quit.png", };

    QList<QString> editActionNames = {"Redo", "Undo"};
    QList<QString> editActionIcons = {":/pics/redo.png", ":/pics/undo.png"};

    QList<QString> optionsActionNames = {"General", "Style"};
    QList<QString> optionsActionIcons = {":/pics/general.png", ":/pics/style.png"};
};
