// BoardWidget.h
#ifndef BOARD_WIDGET_H
#define BOARD_WIDGET_H

#include <QtWidgets> // This is now correct!
#include <vector>
#include <QPainter>
#include <QPaintEvent>
#include <QVector>
#include <QPointF>

class BoardWidget : public QWidget // <--- FIX 1: Add ": public QWidget" here
{
private:
    Q_OBJECT

public:
    // <--- FIX 2: Change "QWidget CellSize" to "QWidget *parent"
    // Also, I'm renaming 'BoardSize' to 'boardSize' for consistency with common C++ style (camelCase for parameters)
    explicit BoardWidget(int boardSize, QWidget *parent = nullptr);

    void updateBoard(const std::vector<std::vector<int>>& newBoard);
    void setKnightPosition(int row, int col);
    void addPathPoint(int row, int col); // <--- NEW: To add a point (center of cell) to the path
    void clearPath();
protected:
    void paintEvent(QPaintEvent *event) override;

private:
    std::vector<std::vector<int>> m_board;
    int m_boardSize;
    int m_cellSize;

    QPixmap m_knightImage;
    QPoint m_knightCurrentBoardPos;
    QVector<QPointF> m_pathPoints;
};

#endif // BOARD_WIDGET_H