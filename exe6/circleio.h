#ifndef CIRCLEIO_H
#define CIRCLEIO_H

#include <QColor>
#include <QString>
#include <QVector>
#include <QDataStream>

struct CircleHeader {
    quint32 id;
    float centerX;
    float centerY;
    float radius;
    QColor color;
};

struct FileHeader {
    char magic[4];
    quint32 circleCount;
    quint32 reserved;
};

class CircleIO
{
public:
    static bool save(const QString &path, const QVector<CircleHeader> &circles, QString *err = nullptr);
    static bool load(const QString &path, QVector<CircleHeader> &out, QString *err = nullptr);

private:
    static void writeHeader(QDataStream &out, quint32 count);
    static bool readHeader(QDataStream &in, FileHeader &hdr, QString *err = nullptr);
};

#endif // CIRCLEIO_H
