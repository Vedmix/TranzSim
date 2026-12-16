#include "ui/headers/EditorWidget.hpp"


EditorWidget::EditorWidget(QWidget *parent): QWidget(parent)
{
    setMinimumSize(400, 400);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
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

    drawGrid(gridScale, useDivisions, divisionScale, useAxes);
}

void EditorWidget::drawGrid(double gridScale_, bool useDivisions_, double divisionScale_, bool useAxes_)
{
    gridScale = gridScale_;
    useDivisions = useDivisions_;
    divisionScale = divisionScale_;
    gridStep =  divisionScale_  / gridScale_;
    useAxes = useAxes_;

    if (canvas.size() != size()) {
        canvas = QPixmap(size());
    }
    canvas.fill(Qt::white);

    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor(0, 0, 0), 1));

    const double offsetX = viewOffset.x() * gridScale;
    const double offsetY = viewOffset.y() * gridScale;

    double startX = std::fmod(-offsetX, gridScale);
    if (startX < 0) startX += gridScale;
    for (double x = startX; x < width(); x += gridScale) {
        painter.drawLine(QPointF(x, 0), QPointF(x, height()));
    }

    double startY = std::fmod(height() - 1 + offsetY, gridScale);
    if (startY < 0) startY += gridScale;
    for (double y = startY; y < height(); y += gridScale) {
        painter.drawLine(QPointF(0, y), QPointF(width(), y));
    }

    if (useDivisions){
        painter.setPen(QPen(QColor(220, 220, 220), 1));

        double startDX = std::fmod(-offsetX, divisionScale);
        if (startDX < 0) startDX += divisionScale;
        for (double x = startDX; x < width(); x += divisionScale) {
            painter.drawLine(QPointF(x, 0), QPointF(x, height()));
        }

        double startDY = std::fmod(height() - 1 + offsetY, divisionScale);
        if (startDY < 0) startDY += divisionScale;
        for (double y = startDY; y < height(); y += divisionScale) {
        painter.drawLine(QPointF(0, y), QPointF(width(), y));
        }
    }

    if(useAxes){
        painter.setPen(QPen(QColor(138, 43, 226), 4));

        QPointF origin = worldToScreen(QPointF(0, 0));

        painter.drawLine(QPointF(0, origin.y()),QPointF(width(), origin.y()));
        painter.drawLine(QPointF(origin.x(), 0), QPointF(origin.x(), height()));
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
    return QPointF((pos.x() / gridScale) + viewOffset.x(), ((height() - 1 - pos.y()) / gridScale) + viewOffset.y());
}

QPointF EditorWidget::worldToScreen(const QPointF& pos) const
{
    return QPointF((pos.x() - viewOffset.x()) * gridScale, height() - 1 - (pos.y() - viewOffset.y()) * gridScale);
}

QPointF EditorWidget::snapToGrid(const QPointF& pos) const
{
    return QPointF(qRound(pos.x() / gridStep) * gridStep, qRound(pos.y() / gridStep) * gridStep);
}

void EditorWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Left:
        viewOffset.rx() -= moveStep;
        break;
    case Qt::Key_Right:
        viewOffset.rx() += moveStep;
        break;
    case Qt::Key_Up:
        viewOffset.ry() += moveStep;
        break;
    case Qt::Key_Down:
        viewOffset.ry() -= moveStep;
        break;
    default:
        QWidget::keyPressEvent(event);
        return;
    }

    drawGrid(gridScale, useDivisions, divisionScale, useAxes);
}

void EditorWidget::mouseMoveEvent(QMouseEvent *event)
{
    mousePosition = event->position();

    if (isDragging) {
        QPoint delta = event->pos() - lastMousePosition;

        viewOffset.rx() -= double(delta.x()) / gridScale;
        viewOffset.ry() += double(delta.y()) / gridScale;

        lastMousePosition = event->pos();

        drawGrid(gridScale, useDivisions, divisionScale, useAxes);
    }

    gridPosition = snapToGrid(screenToWorld(mousePosition));

    update();
}

void EditorWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        isDragging = false;
        setCursor(Qt::ArrowCursor);
    }
}

void EditorWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        isDragging = true;
        lastMousePosition = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
}

double EditorWidget::getGridScale() const
{
    return gridScale;
}

bool EditorWidget::getUseDivisions() const
{
    return useDivisions;
}

double EditorWidget::getDivisionScale() const
{
    return divisionScale;
}

bool EditorWidget::getUseAxes() const
{
    return useAxes;
}
