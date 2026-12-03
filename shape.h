#ifndef SHAPE_H
#define SHAPE_H

#include <QColor>
#include <QPoint>

// Инструмент: какую фигуру рисует мышь.
enum class Tool { Line, Rect, Ellipse };

// ЗАЩИТА: Фигура — это чистые ДАННЫЕ.
// Она не знает, как себя рисовать (это делает QPainter).
// Цвет хранится внутри фигуры, поэтому старые фигуры
// не перекрашиваются при смене текущего цвета.
struct Shape
{
    Tool tool = Tool::Line;
    QPoint start;
    QPoint end;
    QColor penColor = Qt::black;       // Контур (QPen)
    QColor fillColor = Qt::transparent; // Заливка (QBrush)
    int penWidth = 2;
};

#endif // SHAPE_H