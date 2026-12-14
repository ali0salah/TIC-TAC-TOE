#include "tictactoe/gui/MainWindow.hpp"

#include <QButtonGroup>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>

namespace tictactoe::gui {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), aiTimer_(new QTimer(this)) {
    aiTimer_->setSingleShot(true);
    aiTimer_->setInterval(260);
    connect(aiTimer_, &QTimer::timeout, this, &MainWindow::onAiTurnTimeout);

    setupUi();
    applyStyling();

    // Initialize game with default UI settings: Player vs Computer, Hard, You=X, You first.
    onModeOrConfigChanged();
}

void MainWindow::setupUi() {
    setWindowTitle("Tic-Tac-Toe");
    setMinimumSize(400, 560);

    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(20, 16, 20, 18);
    rootLayout->setSpacing(12);

    // Game mode selector
    auto* modeGroup = new QGroupBox("Game mode", central);
    auto* modeLayout = new QVBoxLayout(modeGroup);
    modeLayout->setSpacing(6);

    pvpRadio_ = new QRadioButton("Player vs Player", modeGroup);
    pvcRadio_ = new QRadioButton("Player vs Computer", modeGroup);
    pvcRadio_->setChecked(true);

    auto* radioGroup = new QButtonGroup(this);
    radioGroup->addButton(pvpRadio_);
    radioGroup->addButton(pvcRadio_);

    modeLayout->addWidget(pvpRadio_);
    modeLayout->addWidget(pvcRadio_);
    rootLayout->addWidget(modeGroup);

    // Options panel (Difficulty, Symbol, First Move)
    auto* optionsLayout = new QFormLayout();
    optionsLayout->setHorizontalSpacing(12);
    optionsLayout->setVerticalSpacing(8);

    difficultyCombo_ = new QComboBox(central);
    difficultyCombo_->addItem("Easy", static_cast<int>(Difficulty::Easy));
    difficultyCombo_->addItem("Medium", static_cast<int>(Difficulty::Medium));
    difficultyCombo_->addItem("Hard", static_cast<int>(Difficulty::Hard));
    difficultyCombo_->setCurrentIndex(2);  // Hard

    symbolCombo_ = new QComboBox(central);
    symbolCombo_->addItem("X", static_cast<int>(Mark::X));
    symbolCombo_->addItem("O", static_cast<int>(Mark::O));

    firstMoveCombo_ = new QComboBox(central);
    firstMoveCombo_->addItem("You", static_cast<int>(FirstMover::Player1));
    firstMoveCombo_->addItem("Computer", static_cast<int>(FirstMover::Player2));

    optionsLayout->addRow("Difficulty:", difficultyCombo_);
    optionsLayout->addRow("Play as:", symbolCombo_);
    optionsLayout->addRow("First move:", firstMoveCombo_);
    rootLayout->addLayout(optionsLayout);

    // 3x3 Board centered
    boardWidget_ = new BoardWidget(central);
    auto* boardContainer = new QHBoxLayout();
    boardContainer->addStretch();
    boardContainer->addWidget(boardWidget_);
    boardContainer->addStretch();
    rootLayout->addLayout(boardContainer);

    // Status line
    statusLabel_ = new QLabel(central);
    statusLabel_->setAlignment(Qt::AlignCenter);
    statusLabel_->setObjectName("statusLabel");
    rootLayout->addWidget(statusLabel_);

    // Scoreboard
    scoreLabel_ = new QLabel(central);
    scoreLabel_->setAlignment(Qt::AlignCenter);
    scoreLabel_->setObjectName("scoreLabel");
    rootLayout->addWidget(scoreLabel_);

    // Action buttons
    auto* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);

    newRoundButton_ = new QPushButton("New Round", central);
    newRoundButton_->setObjectName("primaryButton");
    resetScoreButton_ = new QPushButton("Reset Score", central);
    resetScoreButton_->setObjectName("secondaryButton");

    buttonLayout->addWidget(newRoundButton_);
    buttonLayout->addWidget(resetScoreButton_);
    rootLayout->addLayout(buttonLayout);

    // Connections
    connect(pvpRadio_, &QRadioButton::toggled, this, &MainWindow::onModeOrConfigChanged);
    connect(symbolCombo_, &QComboBox::currentIndexChanged, this, &MainWindow::onModeOrConfigChanged);
    connect(firstMoveCombo_, &QComboBox::currentIndexChanged, this, &MainWindow::onModeOrConfigChanged);
    connect(difficultyCombo_, &QComboBox::currentIndexChanged, this, &MainWindow::onDifficultyChanged);
    connect(boardWidget_, &BoardWidget::cellClicked, this, &MainWindow::onCellClicked);
    connect(newRoundButton_, &QPushButton::clicked, this, &MainWindow::onNewRound);
    connect(resetScoreButton_, &QPushButton::clicked, this, &MainWindow::onResetScore);
}

void MainWindow::applyStyling() {
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #f3f4f6;
            color: #1f2937;
            font-family: "Segoe UI", Arial, sans-serif;
            font-size: 13px;
        }
        QGroupBox {
            font-weight: 600;
            border: 1px solid #d1d5db;
            border-radius: 6px;
            margin-top: 8px;
            padding: 10px 10px 8px 10px;
            background-color: #ffffff;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 4px;
        }
        QComboBox {
            background-color: #ffffff;
            border: 1px solid #d1d5db;
            border-radius: 5px;
            padding: 4px 8px;
            min-height: 24px;
        }
        QComboBox:disabled {
            background-color: #e5e7eb;
            color: #9ca3af;
        }
        QLabel#statusLabel {
            font-size: 15px;
            font-weight: 700;
            color: #111827;
            padding: 2px 0;
        }
        QLabel#scoreLabel {
            font-size: 13px;
            color: #374151;
            padding-bottom: 4px;
        }
        QPushButton {
            border-radius: 6px;
            padding: 8px 16px;
            font-weight: 600;
            min-height: 22px;
        }
        QPushButton#primaryButton {
            background-color: #1565c0;
            color: #ffffff;
            border: none;
        }
        QPushButton#primaryButton:hover {
            background-color: #1976d2;
        }
        QPushButton#primaryButton:pressed {
            background-color: #0d47a1;
        }
        QPushButton#secondaryButton {
            background-color: #e5e7eb;
            color: #1f2937;
            border: 1px solid #d1d5db;
        }
        QPushButton#secondaryButton:hover {
            background-color: #d1d5db;
        }
    )");
}

void MainWindow::updateFirstMoveLabels() {
    updatingControls_ = true;
    const bool isPvc = pvcRadio_->isChecked();
    difficultyCombo_->setEnabled(isPvc);
    firstMoveCombo_->setItemText(0, isPvc ? "You" : "Player 1");
    firstMoveCombo_->setItemText(1, isPvc ? "Computer" : "Player 2");
    updatingControls_ = false;
}

void MainWindow::onModeOrConfigChanged() {
    if (updatingControls_) {
        return;
    }
    aiTimer_->stop();
    updateFirstMoveLabels();

    const GameMode mode = pvcRadio_->isChecked() ? GameMode::PlayerVsComputer : GameMode::PlayerVsPlayer;
    const auto difficulty = static_cast<Difficulty>(difficultyCombo_->currentData().toInt());
    const auto mark = static_cast<Mark>(symbolCombo_->currentData().toInt());
    const auto firstMover = static_cast<FirstMover>(firstMoveCombo_->currentData().toInt());

    try {
        game_.configure(mode, difficulty, mark, firstMover);
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Configuration Error", ex.what());
        return;
    }

    refreshUi();
    scheduleAiMoveIfNeeded();
}

void MainWindow::onDifficultyChanged() {
    if (updatingControls_) {
        return;
    }
    const auto difficulty = static_cast<Difficulty>(difficultyCombo_->currentData().toInt());
    try {
        game_.setDifficulty(difficulty);
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Difficulty Error", ex.what());
    }
}

void MainWindow::onCellClicked(int row, int col) {
    if (!game_.isCurrentPlayerHuman() || game_.status() != GameStatus::InProgress) {
        return;
    }

    try {
        if (!game_.submitHumanMove(Position{row, col})) {
            return;
        }
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Invalid Move", ex.what());
        return;
    }

    refreshUi();
    scheduleAiMoveIfNeeded();
}

void MainWindow::onNewRound() {
    aiTimer_->stop();
    game_.startNewRound();
    refreshUi();
    scheduleAiMoveIfNeeded();
}

void MainWindow::onResetScore() {
    aiTimer_->stop();
    game_.resetScores();
    refreshUi();
    scheduleAiMoveIfNeeded();
}

void MainWindow::onAiTurnTimeout() {
    if (game_.status() != GameStatus::InProgress || game_.isCurrentPlayerHuman()) {
        return;
    }
    try {
        game_.advanceTurn();
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "AI Error", ex.what());
    }
    refreshUi();
}

void MainWindow::scheduleAiMoveIfNeeded() {
    if (game_.status() == GameStatus::InProgress && !game_.isCurrentPlayerHuman()) {
        aiTimer_->start();
    }
}

void MainWindow::refreshUi() {
    boardWidget_->setBoard(game_.board());

    const GameStatus st = game_.status();
    const bool humanTurn = (st == GameStatus::InProgress) && game_.isCurrentPlayerHuman();
    boardWidget_->setInteractive(humanTurn);

    if (st == GameStatus::InProgress) {
        const Player& active = game_.currentPlayer();
        boardWidget_->setActiveMark(active.symbol());
        const QString markStr = QString::fromStdString(markToString(active.symbol()));
        if (game_.mode() == GameMode::PlayerVsComputer) {
            if (active.isHuman()) {
                statusLabel_->setText(QString("Your turn (%1)").arg(markStr));
            } else {
                statusLabel_->setText(QString("Computer thinking (%1)...").arg(markStr));
            }
        } else {
            statusLabel_->setText(QString("%1's turn (%2)")
                                      .arg(QString::fromStdString(active.name()), markStr));
        }
    } else if (st == GameStatus::Draw) {
        statusLabel_->setText("Draw! Nobody wins.");
    } else {
        const Mark winnerMark = (st == GameStatus::XWon) ? Mark::X : Mark::O;
        const bool p1Won = (winnerMark == game_.player1Mark());
        const Player& winner = p1Won ? game_.player1() : game_.player2();
        const QString markStr = QString::fromStdString(markToString(winnerMark));
        if (game_.mode() == GameMode::PlayerVsComputer && p1Won) {
            statusLabel_->setText(QString("You win! (%1)").arg(markStr));
        } else {
            statusLabel_->setText(QString("%1 wins! (%2)")
                                      .arg(QString::fromStdString(winner.name()), markStr));
        }
    }

    const ScoreBoard& sc = game_.scores();
    const QString p1Label = (game_.mode() == GameMode::PlayerVsComputer) ? "You" : "Player 1";
    const QString p2Label = (game_.mode() == GameMode::PlayerVsComputer) ? "Computer" : "Player 2";
    scoreLabel_->setText(QString("Score  -  %1: %2    %3: %4    Draws: %5")
                             .arg(p1Label)
                             .arg(sc.player1Wins())
                             .arg(p2Label)
                             .arg(sc.player2Wins())
                             .arg(sc.draws()));
}

}  // namespace tictactoe::gui
