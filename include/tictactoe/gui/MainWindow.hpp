#pragma once

#include "tictactoe/Game.hpp"
#include "tictactoe/gui/BoardWidget.hpp"

#include <QComboBox>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QRadioButton>
#include <QTimer>

namespace tictactoe::gui {

/**
 * @brief Main Qt6 application window for the Tic-Tac-Toe game.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onCellClicked(int row, int col);
    void onModeOrConfigChanged();
    void onDifficultyChanged();
    void onNewRound();
    void onResetScore();
    void onAiTurnTimeout();

private:
    void setupUi();
    void applyStyling();
    void updateFirstMoveLabels();
    void refreshUi();
    void scheduleAiMoveIfNeeded();

    Game game_;

    QRadioButton* pvpRadio_{nullptr};
    QRadioButton* pvcRadio_{nullptr};
    QComboBox* difficultyCombo_{nullptr};
    QComboBox* symbolCombo_{nullptr};
    QComboBox* firstMoveCombo_{nullptr};

    BoardWidget* boardWidget_{nullptr};
    QLabel* statusLabel_{nullptr};
    QLabel* scoreLabel_{nullptr};
    QPushButton* newRoundButton_{nullptr};
    QPushButton* resetScoreButton_{nullptr};

    QTimer* aiTimer_{nullptr};
    bool updatingControls_{false};
};

}  // namespace tictactoe::gui
