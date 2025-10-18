#include "mainwindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QColorDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QDataStream>
#include <cstring>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    m_circleWidget(new CircleWidget(this))
{
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);

    QPushButton *btnColor = new QPushButton("Đổi màu");
    QPushButton *btnClear = new QPushButton("Clear");
    QPushButton *btnSave  = new QPushButton("Lưu .bin");
    QPushButton *btnOpen  = new QPushButton("Mở .bin");

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(btnColor);
    btnLayout->addWidget(btnClear);
    btnLayout->addWidget(btnSave);
    btnLayout->addWidget(btnOpen);

    layout->addLayout(btnLayout);
    layout->addWidget(m_circleWidget, 1);

    setCentralWidget(central);
    resize(800, 600);

    connect(btnColor, &QPushButton::clicked, this, &MainWindow::onChangeColor);
    connect(btnClear, &QPushButton::clicked, this, &MainWindow::onClear);
    connect(btnSave,  &QPushButton::clicked, this, &MainWindow::onSave);
    connect(btnOpen,  &QPushButton::clicked, this, &MainWindow::onOpen);
}

void MainWindow::onChangeColor()
{
    QColor c = QColorDialog::getColor(m_circleWidget->currentColor(), this, "Chọn màu");
    if (c.isValid())
        m_circleWidget->setCurrentColor(c);
}

void MainWindow::onClear()
{
    m_circleWidget->clearCircles();
}

void MainWindow::onSave()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Lưu file", "", "Binary (*.bin)");
    if (fileName.isEmpty()) return;

    QFile f(fileName);
    if (!f.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Lỗi", "Không thể mở file để ghi!");
        return;
    }

    QVector<Circle> list = m_circleWidget->circles();

    // Ghi header
    FileHeader header;
    std::memcpy(header.magic, "CIR", 4);
    header.version = 1;
    header.count = list.size();
    f.write(reinterpret_cast<char*>(&header), sizeof(FileHeader));

    // Ghi từng hình tròn
    for (const Circle &c : list) {
        FileData data;
        data.x = c.x;
        data.y = c.y;
        data.r = c.r;
        data.red = c.color.red();
        data.green = c.color.green();
        data.blue = c.color.blue();
        f.write(reinterpret_cast<char*>(&data), sizeof(FileData));
    }

    f.close();
}

void MainWindow::onOpen()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Mở file", "", "Binary (*.bin)");
    if (fileName.isEmpty()) return;

    QFile f(fileName);
    if (!f.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Lỗi", "Không thể mở file để đọc!");
        return;
    }

    // Đọc header
    FileHeader header;
    if (f.read(reinterpret_cast<char*>(&header), sizeof(FileHeader)) != sizeof(FileHeader)) {
        QMessageBox::warning(this, "Lỗi", "File không hợp lệ!");
        return;
    }

    if (std::memcmp(header.magic, "CIR", 3) != 0) {
        QMessageBox::warning(this, "Lỗi", "Định dạng file không đúng!");
        return;
    }

    QVector<Circle> list;
    for (quint32 i = 0; i < header.count; i++) {
        FileData data;
        if (f.read(reinterpret_cast<char*>(&data), sizeof(FileData)) != sizeof(FileData))
            break;
        Circle c;
        c.x = data.x;
        c.y = data.y;
        c.r = data.r;
        c.color = QColor(data.red, data.green, data.blue);
        list.append(c);
    }

    f.close();
    m_circleWidget->setCircles(list);
}
