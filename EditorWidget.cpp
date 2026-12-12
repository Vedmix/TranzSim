#include "EditorWidget.hpp"


EditorWidget::EditorWidget(QWidget *parent): QWidget(parent)
{
    setMinimumSize(400, 400);
    setMouseTracking(true);
}

EditorWidget::~EditorWidget() = default;

void EditorWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.drawPixmap(0, 0, canvas);

    drawCoordinates(painter);

}
void EditorWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    drawGrid(gridScale, useDivisions, divisionScale);
}

void EditorWidget::drawGrid(double gridScale_, bool useDivisions_, double divisionScale_)
{
    gridScale = gridScale_;
    useDivisions = useDivisions_;
    divisionScale = divisionScale_;
    gridStep =  divisionScale_  / gridScale_;

    if (canvas.size() != size()) {
        canvas = QPixmap(size());
    }
    canvas.fill(Qt::white);

    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor(0, 0, 0), 1));

    for (int x = 0; x < width(); x += gridScale) {
        painter.drawLine(x, 0, x, height());
    }
    for (int y = 0; y < height(); y += gridScale) {
        int screenY = height() - 1 - y;
        painter.drawLine(0, screenY, width(), screenY);
    }

    if (useDivisions){
        painter.setPen(QPen(QColor(220, 220, 220), 1));

        for (int x = 0; x < width(); x += divisionScale) {
            painter.drawLine(x, 0, x, height());
        }
        for (int y = 0; y < height(); y += divisionScale) {
            int screenY = height() - 1 - y;
            painter.drawLine(0, screenY, width(), screenY);
        }
    }

    painter.end();
    update();
}

void EditorWidget::drawCoordinates(QPainter& painter)
{
    QString text = QString("X: %1  Y: %2").arg(gridPosition.x()).arg(gridPosition.y());

    QRectF textRect( mousePosition.x() + 15, mousePosition.y() + 15, 125, 25);

    painter.save();

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(40, 40, 40, 220));
    painter.drawRoundedRect(textRect, 5, 5);

    painter.setPen(Qt::white);
    painter.drawText(textRect, Qt::AlignCenter, text);

    painter.restore();
}


QPointF EditorWidget::screenToWorld(const QPointF& pos) const
{
    return QPointF( pos.x() / gridScale, (height() - 1 - pos.y()) / gridScale);
}

QPointF EditorWidget::worldToScreen(const QPointF& pos) const
{
    return QPointF(pos.x() * gridScale, (height() - 1 - pos.y()) * gridScale);
}

QPointF EditorWidget::snapToGrid(const QPointF& pos) const
{
    return QPointF(qRound(pos.x() / gridStep) * gridStep, qRound(pos.y() / gridStep) * gridStep);
}

void EditorWidget::mouseMoveEvent(QMouseEvent *event)
{
    mousePosition = event->position();

    gridPosition = snapToGrid(screenToWorld(mousePosition));

    update();
}
