#ifndef CIRCLE_H
#define CIRCLE_H

#include <QPointF>
#include <QColor>
#include <QDataStream>

// Struct header lưu thông tin 1 hình tròn
struct FileHeader
{
    int id;
    double centerX;
    double centerY;
    double radius;
    QColor color;

    // serialize / deserialize
    friend QDataStream &operator<<(QDataStream &out, const CircleHeader &c)
    {
        out << c.id;
        out << c.centerX;
        out << c.centerY;
        out << c.radius;
        out << c.color;
        return out;
    }

    friend QDataStream &operator>>(QDataStream &in, CircleHeader &c)
    {
        in >> c.id;
        in >> c.centerX;
        in >> c.centerY;
        in >> c.radius;
        in >> c.color;
        return in;
    }
};

#endif // CIRCLE_H
