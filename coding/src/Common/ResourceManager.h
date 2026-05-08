#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include <QPixmap>
#include <QSoundEffect>
#include <QFont>
#include <QUrl>
#include <QColor>
#include <QString>
#include <memory>

/// Singleton resource manager for managing game resources
/// Uses Meyer's Singleton pattern to ensure thread-safe initialization and proper cleanup
class ResourceManager
{
private:
    ResourceManager() = default;
    ~ResourceManager() = default;

public:
    /// Gets the background pixmap
    /// @return Reference to the background pixmap
    static QPixmap& backgroundPixmap();
    
    /// Gets the hit sound effect
    /// @return Pointer to the hit sound effect
    static QSoundEffect* hitSound();
    
    /// Gets the miss sound effect
    /// @return Pointer to the miss sound effect
    static QSoundEffect* missSound();
    
    /// Gets the success sound effect
    /// @return Pointer to the success sound effect
    static QSoundEffect* successSound();
    
    /// Gets the failure sound effect
    /// @return Pointer to the failure sound effect
    static QSoundEffect* failureSound();
    
    /// Gets the button style sheet template
    /// @return Style sheet string with placeholders for colors
    static QString buttonStyleSheet();
    
    /// Gets the status font
    /// @return The font used for status display
    static QFont statusFont();
    
    /// Gets the apple font
    /// @return The font used for displaying letters on apples
    static QFont appleFont();
    
    /// Gets the hit effect font
    /// @return The font used for hit effects
    static QFont hitEffectFont();
    
    /// Gets the badge font
    /// @return The font used for mode badges
    static QFont badgeFont();

private:
    /// Background pixmap lazy getter
    static QPixmap& getBackgroundPixmap();
    
    /// Hit sound lazy getter
    static std::unique_ptr<QSoundEffect>& getHitSound();
    
    /// Miss sound lazy getter
    static std::unique_ptr<QSoundEffect>& getMissSound();
    
    /// Success sound lazy getter
    static std::unique_ptr<QSoundEffect>& getSuccessSound();
    
    /// Failure sound lazy getter
    static std::unique_ptr<QSoundEffect>& getFailureSound();
};

#endif // RESOURCEMANAGER_H
