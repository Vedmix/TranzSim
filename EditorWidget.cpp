#include "EditorWidget.hpp"


EditorWidget::EditorWidget(QWidget *parent): QWidget(parent)
{
    setMinimumSize(400, 400);
}

EditorWidget::~EditorWidget() = default;

void EditorWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.drawPixmap(0, 0, canvas);
}
void EditorWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    drawGrid(gridScale, useDivisions, divisionScale);
}

void EditorWidget::drawGrid(int gridScale_, bool useDivisions_, int divisionScale_)
{
    gridScale = gridScale_;
    useDivisions = useDivisions_;
    divisionScale = divisionScale_;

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
        painter.drawLine(0, y, width(), y);
    }

    if (useDivisions){
        painter.setPen(QPen(QColor(220, 220, 220), 1));

        for (int x = 0; x < width(); x += divisionScale) {
            painter.drawLine(x, 0, x, height());
        }
        for (int y = 0; y < height(); y += divisionScale) {
            painter.drawLine(0, y, width(), y);
        }
    }

    painter.end();
    update();
}


