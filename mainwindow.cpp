#include "mainwindow.h"
#include "drawingcanvas.h"

#include <QCheckBox>
#include <QDebug>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    setupUi();
    refreshStatus();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUi()
{
    setWindowTitle("Графический редактор — QPainter");
    resize(680, 560);

    m_rootLayout = new QVBoxLayout(this);
    m_rootLayout->setContentsMargins(12, 12, 12, 12);
    m_rootLayout->setSpacing(8);

    // Холст (растягивается)
    m_canvas = new DrawingCanvas(this);
    m_rootLayout->addWidget(m_canvas, 1);

    // Панель инструментов (Линия / Прямоугольник / Эллипс)
    m_toolRow = new QHBoxLayout();
    m_lineBtn = new QPushButton("Линия", this);
    m_rectBtn = new QPushButton("Прямоугольник", this);
    m_ellipseBtn = new QPushButton("Эллипс", this);

    // Делаем кнопки "тумблерами"
    m_lineBtn->setCheckable(true);
    m_rectBtn->setCheckable(true);
    m_ellipseBtn->setCheckable(true);
    m_lineBtn->setChecked(true); // По умолчанию линия

    m_toolRow->addWidget(m_lineBtn);
    m_toolRow->addWidget(m_rectBtn);
    m_toolRow->addWidget(m_ellipseBtn);
    m_toolRow->addStretch();
    m_rootLayout->addLayout(m_toolRow);

    // Панель цветов
    m_colorRow = new QHBoxLayout();
    auto makeColorButton = [this](const QColor &c) {
        auto *b = new QPushButton(this);
        b->setFixedSize(36, 24);
        b->setStyleSheet(QString("background-color: %1; border: 1px solid #888;").arg(c.name()));
        b->setToolTip(c.name());
        // ЗАЩИТА (ЛР3): Лямбда с захватом this и цвета.
        connect(b, &QPushButton::clicked, this, [this, c]() { setColor(c); });
        m_colorRow->addWidget(b);
    };

    makeColorButton(Qt::black);
    makeColorButton(QColor("#e74c3c")); // Красный
    makeColorButton(QColor("#2ecc71")); // Зеленый
    makeColorButton(QColor("#3498db")); // Синий

    m_colorRow->addStretch();
    m_rootLayout->addLayout(m_colorRow);

    // Сглаживание и кнопка очистки
    auto *miscRow = new QHBoxLayout();
    m_aaCheck = new QCheckBox("Сглаживание (Antialiasing)", this);
    m_aaCheck->setChecked(true);
    m_clearBtn = new QPushButton("Очистить", this);

    miscRow->addWidget(m_aaCheck);
    miscRow->addStretch();
    miscRow->addWidget(m_clearBtn);
    m_rootLayout->addLayout(miscRow);

    // Статусная строка
    m_status = new QLabel(this);
    m_status->setWordWrap(true);
    m_rootLayout->addWidget(m_status);

    // Подключения сигналов
    connect(m_lineBtn, &QPushButton::clicked, this, &MainWindow::selectLine);
    connect(m_rectBtn, &QPushButton::clicked, this, &MainWindow::selectRect);
    connect(m_ellipseBtn, &QPushButton::clicked, this, &MainWindow::selectEllipse);
    connect(m_aaCheck, &QCheckBox::toggled, this, &MainWindow::toggleAntialiasing);
    connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::clearCanvas);

    // Сигнал от холста: обновить статус (ЛР3: лямбда с контекстом)
    connect(m_canvas, &DrawingCanvas::shapesChanged, this, [this](int) {
        refreshStatus();
    });
}

void MainWindow::setTool(Tool t)
{
    m_tool = t;
    m_canvas->setTool(t);
    // Обновляем состояние кнопок
    m_lineBtn->setChecked(t == Tool::Line);
    m_rectBtn->setChecked(t == Tool::Rect);
    m_ellipseBtn->setChecked(t == Tool::Ellipse);
    refreshStatus();
}

void MainWindow::setColor(const QColor &c)
{
    m_color = c;
    m_canvas->setColor(c);
}

void MainWindow::refreshStatus()
{
    m_status->setText(QString("Инструмент: %1 | Цвет: %2 | Фигур: %3")
                          .arg(m_tool == Tool::Line ? "Линия" :
                                   (m_tool == Tool::Rect ? "Прямоугольник" : "Эллипс"))
                          .arg(m_color.name())
                          .arg(m_canvas->shapeCount()));
}

// --- Слоты ---
void MainWindow::selectLine()    { setTool(Tool::Line); }
void MainWindow::selectRect()    { setTool(Tool::Rect); }
void MainWindow::selectEllipse() { setTool(Tool::Ellipse); }

void MainWindow::toggleAntialiasing(bool on)
{
    m_canvas->setAntialiasing(on);
}

void MainWindow::clearCanvas()
{
    m_canvas->clear();
}