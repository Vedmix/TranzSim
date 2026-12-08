#pragma once
#include <QWidget>
#include <QPoint>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>
#include <QResizeEvent>

class EditorWidget : public QWidget
{
    Q_OBJECT
public:
    EditorWidget(QWidget *parent = nullptr);
    ~EditorWidget();

    //void drawGrid(int scale, bool useDivisions, int w, int h);
    void drawGrid(int gridScale_ = 200, bool useDivisions_ = false, int divisionScale_ = 0);
    //void drawAces(int w, int h);
    //void drawTranzistorZone(float x1, float x2, float x3, float x4);
private:
    QPixmap canvas;
    int gridScale = 20;
    bool useDivisions = false;
    int divisionScale = 0;

    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

};

