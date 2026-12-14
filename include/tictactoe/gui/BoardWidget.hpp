#pragma once

#include "tictactoe/Board.hpp"
#include "tictactoe/Types.hpp"

#include <QWidget>
#include <optional>

namespace tictactoe::gui {

/**
 * @brief Custom QWidget that renders the 3x3 Tic-Tac-Toe board and emits cell clicks.
 */
class BoardWidget : public QWidget {
    Q_OBJECT

public:
    explicit BoardWidget(QWidget* parent = nullptr);

    void setBoard(const Board& board);
    void setActiveMark(Mark mark);
    void setInteractive(bool interactive);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void cellClicked(int row, int col);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    QRectF boardRect() const;
    std::optional<Position> cellAtPoint(const QPointF& pt) const;
    void drawMark(QPainter& painter, const QRectF& cellRect, Mark mark, bool isGhost) const;

    Board board_;
    Mark activeMark_{Mark::X};
    bool interactive_{true};
    std::optional<Position> hoveredCell_;
};

}  // namespace tictactoe::gui
