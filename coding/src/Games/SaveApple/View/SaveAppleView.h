#ifndef SAVEAPPLEVIEW_H
#define SAVEAPPLEVIEW_H

#include "Common/GameBaseWidget.h"
#include "Games/SaveApple/Model/SaveAppleModel.h"
#include <QPushButton>

/// View for the Save Apple game
/// Handles rendering and user interface interactions
class SaveAppleView : public GameBaseWidget
{
    Q_OBJECT

public:
    /// Constructor
    /// @param model The game model
    /// @param parent Parent widget
    explicit SaveAppleView(SaveAppleModel *model, QWidget *parent = nullptr);

    /// Starts the game
    void startGame() override { emit startRequested(); }
    
    /// Pauses the game
    void pauseGame() override { emit pauseRequested(); }
    
    /// Stops the game
    void stopGame() override { emit stopRequested(); }
    
    /// Opens settings dialog
    void applySettings() override { emit settingsRequested(); }
    
    /// Sets the game mode
    /// @param mode Game mode: 0 = Standard, 1 = Custom
    void setGameMode(int mode);

signals:
    /// Emitted when start is requested
    void startRequested();
    
    /// Emitted when pause is requested
    void pauseRequested();
    
    /// Emitted when stop is requested
    void stopRequested();
    
    /// Emitted when settings is requested
    void settingsRequested();
    
    /// Emitted when a key is pressed
    /// @param letter The character that was pressed
    void keyPressed(QChar letter);
    
    /// Emitted when returning to main menu
    void backToMain();

protected:
    /// Handles paint event
    void paintEvent(QPaintEvent *e) override;
    
    /// Handles key press event
    void keyPressEvent(QKeyEvent *e) override;
    
    /// Handles resize event
    void resizeEvent(QResizeEvent *event) override;

private:
    /// Draws the background
    void drawBackground(QPainter &p);
    
    /// Draws the status panel
    void drawStatusPanel(QPainter &p);
    
    /// Draws the mode badge
    void drawModeBadge(QPainter &p);

    SaveAppleModel* model_;           ///< The game model
    QPushButton* start_btn_;          ///< Start button
    QPushButton* pause_btn_;          ///< Pause button
    QPushButton* stop_btn_;           ///< Stop button
    QPushButton* settings_btn_;       ///< Settings button
    QPushButton* exit_btn_;           ///< Exit button
    QSize old_size_;                  ///< Previous size for resizing
    const QSize reference_size_{1024, 768};  ///< Reference size for scaling
    int game_mode_{0};                ///< Game mode: 0 = Standard, 1 = Custom
};

#endif // SAVEAPPLEVIEW_H
