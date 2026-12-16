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

    //void drawTranzistorZone(float x1, float x2, float x3, float x4);
    void drawGrid(double gridScale_ = 200, bool useDivisions_ = false, double divisionScale_ = 0, bool useAxes_ = true);
    void drawCoordinates(QPainter& painter); //отображение координат на экране

    double getGridScale() const;
    bool getUseDivisions() const;
    double getDivisionScale() const;
    bool getUseAxes() const;
private:
    QPixmap canvas;

    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    //параметры сетки
    double gridScale = 20.0;
    bool useDivisions = false;
    double divisionScale = 0.0;
    bool useAxes = true;

    //параметры привязки координат
    double gridStep = 0.0;
    QPointF mousePosition;
    QPointF gridPosition;

    //параметр перемещения координат
    QPointF viewOffset = QPointF(0, 0);
    const double moveStep = 0.25;
    bool isDragging = false;
    QPoint lastMousePosition;

    QPointF screenToWorld(const QPointF& pos) const; //перевод координат из рабочей области в экранные
    QPointF worldToScreen(const QPointF& pos) const; //перевод координат из жкранной области в рабочие
    QPointF snapToGrid(const QPointF& pos) const; //привязка координат к сетке


};

