//
// Created by Andrew Berman on 7/30/25.
//
#include <BoardWidget.h> // Make sure BoardWidget.h includes QPainter, QFont, QPen, QBrush, QColor, QDebug
#include <QtWidgets> // This usually pulls in many common Qt GUI classes, but explicit is sometimes better
#include <QColor>    // Explicit include for QColor
#include <QDebug>    // Explicit include for qDebug()

// Constructor
BoardWidget::BoardWidget(int boardSize, QWidget *parent):
    QWidget(parent),
    m_boardSize(boardSize),
    m_cellSize(50),
    m_knightCurrentBoardPos(-1,-1) {
    setFixedSize(m_boardSize * m_cellSize, m_boardSize * m_cellSize);
    m_board.resize(m_boardSize, std::vector<int>(m_boardSize, 0));
    if (!m_knightImage.load("../Knight.png")) { // Assuming you'll use Qt Resource System
        qWarning() << "Failed to load knight.png image!";
    } else {
        m_knightImage = m_knightImage.scaled(m_cellSize, m_cellSize,
                                             Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
}

void BoardWidget::setKnightPosition (int row, int col) {
    if (row >= 0 && row < m_boardSize && col >= 0 && col < m_boardSize) {
        m_knightCurrentBoardPos.setX(col);
        m_knightCurrentBoardPos.setY(row);
        update();
    } else {
        qWarning() << "Invalid knight position set: (" << row << "," << col << ")";
        m_knightCurrentBoardPos = QPoint(-1, -1); // Set off-board for invalid positions
        update();
    }
}

void BoardWidget::addPathPoint(int row, int col) {
    // Calculate the center pixel coordinates of the cell
    qreal centerX = static_cast<qreal>(col * m_cellSize) + (m_cellSize / 2.0);
    qreal centerY = static_cast<qreal>(row * m_cellSize) + (m_cellSize / 2.0);
    m_pathPoints.append(QPointF(centerX, centerY));
    update(); // Request repaint to show the new segment of the path
}

void BoardWidget::clearPath() {
    m_pathPoints.clear();
    update(); // Request repaint to clear the visual path
}
// updateBoard method (remains the same)
void BoardWidget::updateBoard(const std::vector<std::vector<int>>& newBoard) {
    if (newBoard.size() == m_boardSize && (m_boardSize == 0 || newBoard[0].size() == m_boardSize)) {
        m_board = newBoard;
        update(); // Request a repaint, which will call paintEvent()
    } else {
        qWarning() << "Board size mismatch in updateBoard! Expected:" << m_boardSize << "x" << m_boardSize
                   << " Got:" << newBoard.size() << "x" << (newBoard.empty() ? 0 : newBoard[0].size());
    }
}

// REMOVE the separate paintBoard() function entirely. Its logic goes into paintEvent().


// paintEvent method - All drawing logic goes here
void BoardWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this); // CORRECT way to initialize QPainter for a QWidget
    painter.setRenderHint(QPainter::Antialiasing);

    // Define your colors (correcting white, as before)
    QColor green(144,238,144); // Light green
    QColor white(255,255,255); // CORRECTED: This is pure WHITE

    // --- 1. Fill all grid cells with alternating colors ---
    // This part should be here to ensure all cells are always colored
    for (int i = 0; i < m_boardSize; ++i) { // Row index
        for (int j = 0; j < m_boardSize; ++j) { // Column index
            QRect cellRect(j * m_cellSize, i * m_cellSize, m_cellSize, m_cellSize);

            // Determine color based on cell position for checkerboard
            QColor fillColor = ((i + j) % 2 == 0) ? green : white;

            painter.fillRect(cellRect, fillColor); // Fill the rectangle with the chosen color
        }
    }

    // --- 2. Draw the Grid Lines (on top of the filled cells) ---
    // This part should be here to ensure grid lines are always drawn
    painter.setPen(Qt::black); // Set pen color for the grid lines
    for (int i = 0; i <= m_boardSize; ++i) {
        // Horizontal lines
        painter.drawLine(0, i * m_cellSize, width(), i * m_cellSize);
        // Vertical lines
        painter.drawLine(i * m_cellSize, 0, i * m_cellSize, height());
    }

    if (m_pathPoints.size() > 1) { // Need at least two points to draw a line segment
        QPen pathPen(Qt::black); // Choose your desired color for the path line
        pathPen.setWidth(3);   // Set the thickness of the line
        pathPen.setCapStyle(Qt::RoundCap); // Makes line endings rounded for a cleaner look
        painter.setPen(pathPen);

        // Loop through the path points and draw lines between consecutive ones
        for (int i = 0; i < m_pathPoints.size() - 1; ++i) {
            painter.drawLine(m_pathPoints.at(i), m_pathPoints.at(i+1));
        }
    }

    // --- 3. Draw the Numbers on the Board (on top of the grid lines and fills) ---
    // This part should also be here, drawing based on the *current* m_board state
    if (!m_knightImage.isNull() && m_knightCurrentBoardPos.x() != -1 && m_knightCurrentBoardPos.y() != -1) {
        // Calculate the top-left pixel coordinates for the knight's current cell
        int pixelX = m_knightCurrentBoardPos.x() * m_cellSize;
        int pixelY = m_knightCurrentBoardPos.y() * m_cellSize;

        // Draw the scaled knight image
        painter.drawPixmap(pixelX, pixelY, m_knightImage);
    }
}