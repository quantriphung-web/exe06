#include "circlewidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QtMath>

CircleWidget::CircleWidget(QWidget *parent)
    : QWidget(parent), m_currentColor(Qt::black), m_drawing(false)
{
    setMinimumSize(600, 400);
    setAutoFillBackground(true);
}

void CircleWidget::setCurrentColor(const QColor &c)
{
    m_currentColor = c;
}

void CircleWidget::clearCircles()
{
    m_circles.clear();
    update();
}

void CircleWidget::setCircles(const QVector<Circle> &list)
{
    m_circles = list;
    update();
}

void CircleWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    for (const Circle &c : m_circles) {
        QPen pen(c.color, 2);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush); // rỗng ruột
        p.drawEllipse(QPoint(c.x, c.y), c.r, c.r);
    }
}

void CircleWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_startPos = event->pos();
        m_drawing = true;
    }
}

void CircleWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_drawing && event->button() == Qt::LeftButton) {
        int dx = event->pos().x() - m_startPos.x();
        int dy = event->pos().y() - m_startPos.y();
        int r = qSqrt(dx * dx + dy * dy);

        Circle c;
        c.x = m_startPos.x();
        c.y = m_startPos.y();
        c.r = r;
        c.color = m_currentColor;
        m_circles.append(c);

        m_drawing = false;
        update();
    }
}
