#ifndef DRAWINGCANVAS_H
#define DRAWINGCANVAS_H

#include <QList>
#include <QWidget>
#include "shape.h"

class QPainter;

class DrawingCanvas : public QWidget
{
    Q_OBJECT // ЗАЩИТА: обязателен, так как есть свой сигнал shapesChanged

public:
    explicit DrawingCanvas(QWidget *parent = nullptr);

    void setTool(Tool t);
    void setColor(const QColor &c);
    void setAntialiasing(bool on);
    void clear();
    int shapeCount() const { return m_shapes.size(); }

signals:
    // ЗАЩИТА: Сигнал "количество фигур изменилось", чтобы окно обновило статус.
    void shapesChanged(int count);

protected:
    // ЗАЩИТА: Переопределяем события. Q_OBJECT для этого не нужен,
    // но он уже есть из-за сигнала выше.
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void drawShape(QPainter &p, const Shape &s) const;

    QList<Shape> m_shapes; // Завершенные фигуры (источник картины)
    Shape m_current;       // Фигура в процессе рисования
    bool m_drawing = false;

    Tool m_tool = Tool::Line;
    QColor m_color = Qt::black;
    bool m_antialiasing = true;
};

#endif // DRAWINGCANVAS_H