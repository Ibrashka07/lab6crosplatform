#include "drawingcanvas.h"
#include <QDebug>
#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QPalette>

DrawingCanvas::DrawingCanvas(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(480, 360);
    // ЗАЩИТА: Делаем фон холста белым, чтобы рисовать было видно.
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
    setAutoFillBackground(true);
}

void DrawingCanvas::setTool(Tool t) { m_tool = t; }
void DrawingCanvas::setColor(const QColor &c) { m_color = c; }

void DrawingCanvas::setAntialiasing(bool on) {
    m_antialiasing = on;
    update(); // ЗАЩИТА: эффект виден только после перерисовки
}

void DrawingCanvas::clear() {
    m_shapes.clear();
    m_drawing = false;
    update();
    emit shapesChanged(0); // Сообщаем окну
}

void DrawingCanvas::paintEvent(QPaintEvent * /*event*/)
{
    // ЗАЩИТА: QPainter создается ЛОКАЛЬНО и только здесь.
    // Его нельзя хранить как поле класса!
    QPainter p(this);

    // ЗАЩИТА: Сглаживание (Antialiasing) включаем ДО рисования примитивов.
    p.setRenderHint(QPainter::Antialiasing, m_antialiasing);

    // 1. Рисуем все завершенные фигуры из списка
    for (const Shape &s : m_shapes) {
        drawShape(p, s);
    }

    // 2. Рисуем "резиновую нить" (фигуру в процессе)
    if (m_drawing) {
        drawShape(p, m_current);
    }
}

void DrawingCanvas::drawShape(QPainter &p, const Shape &s) const
{
    // ЗАЩИТА: Перо (QPen) задает контур.
    p.setPen(QPen(s.penColor, s.penWidth));

    // ЗАЩИТА: normalized() нужен, чтобы прямоугольник правильно рисовался
    // при протяжке влево-вверх (когда start > end).
    const QRect rect = QRect(s.start, s.end).normalized();

    switch (s.tool) {
    case Tool::Line:
        p.setBrush(Qt::NoBrush); // Линия не заливается
        p.drawLine(s.start, s.end);
        break;
    case Tool::Rect:
        p.setBrush(QBrush(s.fillColor)); // Заливка
        p.drawRect(rect);
        break;
    case Tool::Ellipse:
        p.setBrush(QBrush(s.fillColor)); // Заливка
        p.drawEllipse(rect);
        break;
    }
}

void DrawingCanvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;

    m_drawing = true;
    m_current = Shape();
    m_current.tool = m_tool;
    m_current.penColor = m_color;
    m_current.fillColor = m_color;
    m_current.fillColor.setAlpha(60); // Полупрозрачная заливка

    m_current.start = event->position().toPoint(); // Qt 6
    m_current.end = m_current.start;

    update(); // ЗАЩИТА: Просим перерисовать (показать точку)
}

void DrawingCanvas::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_drawing) return;

    m_current.end = event->position().toPoint();

    // ЗАЩИТА: Каждое движение мыши вызывает update().
    // Qt схлопнет это в одну перерисовку, чтобы не было мерцания.
    update();
}

void DrawingCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || !m_drawing) return;

    m_current.end = event->position().toPoint();
    m_shapes.append(m_current); // Фиксируем фигуру в данных
    m_drawing = false;

    update();
    emit shapesChanged(m_shapes.size());
}