#include "circleio.h"
#include <QFile>
#include <QDataStream>

void CircleIO::writeHeader(QDataStream &out, quint32 count)
{
    FileHeader hdr;
    hdr.magic[0] = 'C';
    hdr.magic[1] = 'F';
    hdr.magic[2] = 'S';
    hdr.magic[3] = '1';
    hdr.circleCount = count;
    hdr.reserved = 0;
    out.writeRawData(reinterpret_cast<const char*>(&hdr), sizeof(FileHeader));
}

bool CircleIO::readHeader(QDataStream &in, FileHeader &hdr, QString *err)
{
    if (in.readRawData(reinterpret_cast<char*>(&hdr), sizeof(FileHeader)) != sizeof(FileHeader)) {
        if (err) *err = QStringLiteral("Cannot read header.");
        return false;
    }
    if (!(hdr.magic[0] == 'C' && hdr.magic[1] == 'F' && hdr.magic[2] == 'S' && hdr.magic[3] == '1')) {
        if (err) *err = QStringLiteral("Bad magic (expected CFS1).");
        return false;
    }
    return true;
}

bool CircleIO::save(const QString &path, const QVector<CircleHeader> &circles, QString *err)
{
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        if (err) *err = f.errorString();
        return false;
    }

    QDataStream out(&f);
    out.setByteOrder(QDataStream::LittleEndian);
    out.setVersion(QDataStream::Qt_6_0);

    writeHeader(out, static_cast<quint32>(circles.size()));

    for (const auto &c : circles) {
        out << c.id << c.centerX << c.centerY << c.radius << c.color;
    }

    return true;
}

bool CircleIO::load(const QString &path, QVector<CircleHeader> &out, QString *err)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (err) *err = f.errorString();
        return false;
    }

    QDataStream in(&f);
    in.setByteOrder(QDataStream::LittleEndian);
    in.setVersion(QDataStream::Qt_6_0);

    FileHeader hdr;
    if (!readHeader(in, hdr, err)) return false;

    out.clear();
    out.reserve(hdr.circleCount);

    for (quint32 i = 0; i < hdr.circleCount; ++i) {
        CircleHeader c;
        in >> c.id >> c.centerX >> c.centerY >> c.radius >> c.color;
        out.push_back(c);
    }
    return true;
}
