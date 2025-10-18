#ifndef CIRCLEWIDGET_H
#define CIRCLEWIDGET_H

#include <QWidget>
#include <QVector>
#include <QColor>


struct FileData {
    int x;
    int y;
    int r;
    int red;
    int green;
    int blue;
};

struct FileHeader {
    char magic[4];
    quint32 version;
    quint32 count;
};

struct Circle {
    int x, y;
    int r;
    QColor color;
};

class CircleWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CircleWidget(QWidget *parent = nullptr);

    void setCurrentColor(const QColor &c);
    QColor currentColor() const { return m_currentColor; }

    void clearCircles();
    QVector<Circle> circles() const { return m_circles; }
    void setCircles(const QVector<Circle> &list);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QVector<Circle> m_circles;
    QColor m_currentColor;
    QPoint m_startPos;
    bool m_drawing;
};

#endif // CIRCLEWIDGET_H
