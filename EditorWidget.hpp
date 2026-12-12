#pragma once
#include <QWidget>
#include <QPointF>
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
    void drawGrid(double gridScale_ = 200, bool useDivisions_ = false, double divisionScale_ = 0);
    void drawCoordinates(QPainter& painter); //отображение координат на экране
    //void drawAces(int w, int h);
    //void drawTranzistorZone(float x1, float x2, float x3, float x4);
private:
    QPixmap canvas;

    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

    //параметры сетки
    double gridScale = 20.0;
    bool useDivisions = false;
    double divisionScale = 0.0;

    //параметры привязки координат
    double gridStep = 0.0;
    QPointF mousePosition;
    QPointF gridPosition;

    QPointF screenToWorld(const QPointF& pos) const; //перевод координат из рабочей области в экранные
    QPointF worldToScreen(const QPointF& pos) const; //перевод координат из жкранной области в рабочие
    QPointF snapToGrid(const QPointF& pos) const; //привязка координат к сетке


};

