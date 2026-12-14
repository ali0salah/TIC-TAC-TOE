#include "tictactoe/gui/BoardWidget.hpp"

#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <algorithm>

namespace tictactoe::gui {

BoardWidget::BoardWidget(QWidget* parent) : QWidget(parent) {
    setMouseTracking(true);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

void BoardWidget::setBoard(const Board& board) {
    board_ = board;
    update();
}

void BoardWidget::setActiveMark(Mark mark) {
    activeMark_ = mark;
    update();
}

void BoardWidget::setInteractive(bool interactive) {
    interactive_ = interactive;
    if (!interactive_) {
        hoveredCell_.reset();
    }
    setCursor(interactive_ ? Qt::PointingHandCursor : Qt::ArrowCursor);
    update();
}

QSize BoardWidget::sizeHint() const {
    return QSize(300, 300);
}

QSize BoardWidget::minimumSizeHint() const {
    return QSize(240, 240);
}

QRectF BoardWidget::boardRect() const {
    const qreal margin = 10.0;
    const qreal side = std::min(width(), height()) - 2.0 * margin;
    const qreal left = (width() - side) / 2.0;
    const qreal top = (height() - side) / 2.0;
    return QRectF(left, top, side, side);
}

std::optional<Position> BoardWidget::cellAtPoint(const QPointF& pt) const {
    const QRectF rect = boardRect();
    if (!rect.contains(pt)) {
        return std::nullopt;
    }
    const qreal cellW = rect.width() / Board::kSize;
    const qreal cellH = rect.height() / Board::kSize;
    const int col = std::clamp(static_cast<int>((pt.x() - rect.left()) / cellW), 0, Board::kSize - 1);
    const int row = std::clamp(static_cast<int>((pt.y() - rect.top()) / cellH), 0, Board::kSize - 1);
    return Position{row, col};
}

void BoardWidget::drawMark(QPainter& painter, const QRectF& cellRect, Mark mark, bool isGhost) const {
    if (mark == Mark::None) {
        return;
    }
    const qreal pad = cellRect.width() * 0.24;
    const QRectF r = cellRect.adjusted(pad, pad, -pad, -pad);
    const qreal strokeWidth = std::max(4.0, cellRect.width() * 0.085);

    QColor color = (mark == Mark::X) ? QColor(21, 101, 192) : QColor(211, 47, 47);
    if (isGhost) {
        color.setAlpha(75);
    }

    QPen pen(color, strokeWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    if (mark == Mark::X) {
        painter.drawLine(r.topLeft(), r.bottomRight());
        painter.drawLine(r.topRight(), r.bottomLeft());
    } else {
        painter.drawEllipse(r);
    }
}

void BoardWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF rect = boardRect();
    const qreal cellW = rect.width() / Board::kSize;
    const qreal cellH = rect.height() / Board::kSize;

    // White board background
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::white);
    painter.drawRoundedRect(rect, 8.0, 8.0);

    // Highlight winning cells if round is won
    const auto winLine = board_.winningLine();
    if (winLine.has_value()) {
        const Position cells[3] = {winLine->start, winLine->middle, winLine->end};
        painter.setBrush(QColor(232, 245, 233));
        for (const Position& p : cells) {
            const QRectF cRect(rect.left() + p.col * cellW,
                               rect.top() + p.row * cellH,
                               cellW,
                               cellH);
            painter.drawRect(cRect);
        }
    } else if (interactive_ && hoveredCell_.has_value() && board_.isEmpty(*hoveredCell_)) {
        // Subtle hover highlight
        const QRectF cRect(rect.left() + hoveredCell_->col * cellW,
                           rect.top() + hoveredCell_->row * cellH,
                           cellW,
                           cellH);
        painter.setBrush(QColor(245, 247, 250));
        painter.drawRect(cRect);
    }

    // Grid border and inner lines
    QPen gridPen(QColor(55, 65, 81), 2.0);
    painter.setPen(gridPen);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(rect);

    for (int i = 1; i < Board::kSize; ++i) {
        const qreal x = rect.left() + i * cellW;
        const qreal y = rect.top() + i * cellH;
        painter.drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
        painter.drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
    }

    // Draw marks and hover ghost
    for (int r = 0; r < Board::kSize; ++r) {
        for (int c = 0; c < Board::kSize; ++c) {
            const Position pos{r, c};
            const QRectF cellRect(rect.left() + c * cellW,
                                  rect.top() + r * cellH,
                                  cellW,
                                  cellH);
            const Mark m = board_.at(pos);
            if (m != Mark::None) {
                drawMark(painter, cellRect, m, false);
            } else if (interactive_ && hoveredCell_.has_value() && *hoveredCell_ == pos) {
                drawMark(painter, cellRect, activeMark_, true);
            }
        }
    }

    // Draw strike-through line on win
    if (winLine.has_value()) {
        auto centerOf = [&](Position p) {
            return QPointF(rect.left() + (p.col + 0.5) * cellW,
                           rect.top() + (p.row + 0.5) * cellH);
        };
        const Mark winner = board_.checkWinner();
        QColor lineColor = (winner == Mark::X) ? QColor(21, 101, 192, 180) : QColor(211, 47, 47, 180);
        QPen winPen(lineColor, 5.0, Qt::SolidLine, Qt::RoundCap);
        painter.setPen(winPen);
        painter.drawLine(centerOf(winLine->start), centerOf(winLine->end));
    }
}

void BoardWidget::mouseMoveEvent(QMouseEvent* event) {
    if (!interactive_) {
        return;
    }
    const auto cell = cellAtPoint(event->position());
    if (cell != hoveredCell_) {
        hoveredCell_ = cell;
        update();
    }
}

void BoardWidget::leaveEvent(QEvent* /*event*/) {
    if (hoveredCell_.has_value()) {
        hoveredCell_.reset();
        update();
    }
}

void BoardWidget::mousePressEvent(QMouseEvent* event) {
    if (!interactive_ || event->button() != Qt::LeftButton) {
        return;
    }
    const auto cell = cellAtPoint(event->position());
    if (cell.has_value() && board_.isEmpty(*cell)) {
        emit cellClicked(cell->row, cell->col);
    }
}

}  // namespace tictactoe::gui
