# Dot Dodger Game - Modern Edition

A modern, feature-rich 2D arcade-style game built with C++ and SFML 3.0.0. Navigate through an intuitive UI with multiple pages and features just like a professional application.

## 🎮 Game Description

Dot Dodger Modern Edition is a sophisticated survival game featuring a complete application-style interface. Control a blue player circle to avoid falling red dots while enjoying modern UI design, multiple game modes, settings management, and comprehensive high score tracking.

### 🌟 Modern Features
- **Professional UI Design**: Clean, modern interface with multiple pages/screens
- **Main Menu System**: Navigate between Play, Settings, High Scores, and About pages
- **Multiple Difficulty Levels**: Easy, Medium, and Hard modes with different gameplay parameters
- **High Score System**: Automatic saving and loading of top 10 scores with timestamps
- **Settings Management**: Customizable difficulty, FPS display toggle, and more
- **Pause System**: Full pause functionality with overlay menu
- **Game Statistics**: Real-time display of score, lives, time survived, and optional FPS
- **Special Bonus Dots**: Golden dots that provide bonus points instead of damage
- **Progressive Difficulty**: Game gradually becomes more challenging over time
- **Invulnerability System**: Brief invulnerability period after taking damage
- **Visual Effects**: Smooth animations, pulsing effects, and modern color scheme
- **Window Management**: Professional application window with proper styling

### Core Gameplay Features
- **Enhanced Player Movement**: Smooth, responsive left/right movement with improved physics
- **Dynamic Obstacle System**: Regular red dots and special golden bonus dots
- **Advanced Scoring**: 10 points per regular dot, 50 points per bonus dot, 100 points for special collisions
- **Lives System**: Start with 3 lives, lose one for collision with red dots
- **Time Tracking**: Precise game time measurement and display
- **Collision Detection**: Pixel-perfect collision detection with visual feedback

## 🕹️ Controls

| Key | Action |
|-----|--------|
| **A** or **Left Arrow** | Move player left |
| **D** or **Right Arrow** | Move player right |
| **P** or **Escape** | Pause game (during play) |
| **Space** | Start game / Restart / Select menu option |
| **Enter** | Alternative start game (from main menu) |
| **Escape** | Return to main menu (from any page) |
| **Mouse** | Click buttons and navigate UI |

## 🎯 Game Modes & Difficulty

### Difficulty Levels
- **Easy Mode**: Slower dots, faster player movement, longer spawn intervals
- **Medium Mode**: Balanced gameplay with standard settings
- **Hard Mode**: Faster dots, slower player movement, shorter spawn intervals

### Special Elements
- **Red Dots**: Standard obstacles that damage the player (-1 life)
- **Golden Dots**: Special bonus dots that provide 100 points and brief invulnerability
- **Progressive Difficulty**: Game speed increases every 30 seconds of survival

## 🛠️ Prerequisites

### Required Software
1. **Code::Blocks IDE** - Any recent version
2. **MinGW-w64 GCC Compiler** - Should be included with Code::Blocks
3. **SFML 3.0.0** - Simple and Fast Multimedia Library

### SFML Setup
This project requires SFML 3.0.0. The project is already configured to look for SFML at:
```
../../../../../../SFML/SFML-3.0.0/
```

Make sure you have SFML 3.0.0 extracted and placed in the correct relative path from your project folder.

## 📁 Project Structure

```
Dot Dogder/
├── main.cpp              # Main game source code with modern features
├── Dot Dogder.cbp        # Code::Blocks project file
├── Dot Dogder.layout     # Code::Blocks layout file
├── README.md             # This documentation file
├── highscores.txt        # High scores data file (auto-generated)
├── arial.ttf             # Font file (optional, improves text rendering)
├── bin/                  # Compiled executables (created during build)
│   ├── Debug/
│   └── Release/
└── obj/                  # Object files (created during build)
    ├── Debug/
    └── Release/
```

## 🖥️ User Interface

### Application Pages
1. **Main Menu**: Game title, play button, settings, high scores, about, and exit options
2. **Settings Page**: Difficulty selection, FPS toggle, and other game options
3. **High Scores Page**: Top 10 scores with player names and timestamps
4. **About Page**: Game information, controls guide, and credits
5. **Game Screen**: Live gameplay with side panel showing statistics
6. **Pause Overlay**: In-game pause menu with resume, settings, and main menu options
7. **Game Over Screen**: Final statistics and options to restart or return to menu

### Modern UI Elements
- **Clickable Buttons**: Hover effects, press animations, and visual feedback
- **Color-Coded Interface**: Professional color scheme with blue, green, and red themes
- **Side Panel**: Real-time game statistics during gameplay
- **Progress Indicators**: Visual progress bar for special dot spawning
- **Overlay Systems**: Semi-transparent overlays for pause and game over states
- **Responsive Design**: Proper text centering and layout management

## 🔧 Building the Project

### Method 1: Using Code::Blocks IDE
1. Open Code::Blocks
2. Open the project file: `Dot Dogder.cbp`
3. Select build configuration:
   - **Debug**: For development with debugging symbols
   - **Release**: For optimized final build
4. Press **F9** or click **Build → Build** to compile
5. Press **Ctrl+F10** or click **Build → Run** to execute

### Method 2: Command Line (if MinGW is in PATH)
```bash
# Navigate to project directory
cd "path/to/Dot Dogder"

# Compile (Debug)
g++ -Wall -fexceptions -g -std=c++17 -I"../../../../../../SFML/SFML-3.0.0/include" -c main.cpp -o obj/Debug/main.o

# Link (Debug)
g++ -L"../../../../../../SFML/SFML-3.0.0/lib" -o "bin/Debug/Dot Dogder.exe" obj/Debug/main.o -lsfml-graphics-d -lsfml-window-d -lsfml-system-d
```

## 🎯 Build Configurations

### Debug Configuration
- Includes debugging symbols (`-g`)
- Uses debug versions of SFML libraries (`-d` suffix)
- Optimized for debugging experience
- Executable: `bin/Debug/Dot Dogder.exe`

### Release Configuration
- Optimized for performance (`-O2`)
- Stripped symbols (`-s`)
- Uses release versions of SFML libraries
- Smaller executable size
- Executable: `bin/Release/Dot Dogder.exe`

## 📚 Code Architecture

The game is built with modern object-oriented design principles:

### Core Classes & Components
- **`Game`**: Main application class managing all game states, UI, and logic
- **`Player`**: Enhanced player class with invulnerability system and visual effects
- **`Dot`**: Dynamic dot structure supporting regular and special types with animations
- **`Button`**: Comprehensive UI button class with hover, click, and visual states
- **`GameSettings`**: Configuration structure for difficulty and preferences
- **`HighScore`**: Data structure for score tracking with timestamps

### Application States
- **`MAIN_MENU`**: Primary navigation hub with professional layout
- **`SETTINGS`**: Comprehensive settings management page
- **`HIGH_SCORES`**: Score leaderboard with persistent storage
- **`ABOUT`**: Information and credits page
- **`PLAYING`**: Active gameplay with enhanced mechanics
- **`PAUSED`**: Pause state with overlay menu system
- **`GAME_OVER`**: End screen with statistics and restart options

### Advanced Features
- **Delta Time Movement**: Frame-rate independent smooth movement system
- **Event-Driven UI**: Mouse and keyboard event handling for all interface elements
- **Persistent Data**: Automatic high score saving and loading
- **Visual Effects**: Particle-like animations, transparency effects, and color transitions
- **Progressive Gameplay**: Dynamic difficulty scaling and special event timing
- **Collision System**: Advanced collision detection with invulnerability mechanics
- **Statistics Tracking**: Comprehensive game statistics and performance monitoring

## 🐛 Troubleshooting

### Common Issues

1. **"SFML headers not found"**
   - Verify SFML 3.0.0 is installed in the correct path
   - Check the include path in Code::Blocks settings

2. **"Linking errors"**
   - Ensure SFML libraries are in the specified lib directory
   - Verify you're using the correct SFML library names for your build configuration

3. **"Game window doesn't appear"**
   - Make sure SFML DLLs are in the same directory as the executable or in system PATH
   - For SFML 3.0.0, you might need: `sfml-graphics-3.dll`, `sfml-window-3.dll`, `sfml-system-3.dll`

4. **Text not displaying properly**
   - The game tries to load `arial.ttf` for text rendering
   - If not found, it falls back to SFML's default font
   - You can place a font file named `arial.ttf` in the project directory for better text rendering

### Performance Tips
- Use Release build for best performance
- The game is capped at 60 FPS for consistent gameplay
- Adjust `DOT_SPAWN_RATE` in the source code to change difficulty

## 🔄 Customization & Modding

The modern architecture makes customization easy:

### Gameplay Constants (in main.cpp)
```cpp
const int WINDOW_WIDTH = 1000;        // Application window width
const int WINDOW_HEIGHT = 700;        // Application window height
const float PLAYER_SPEED = 350.0f;    // Base player movement speed
const float DOT_SPEED = 200.0f;       // Base falling dot speed
const float DOT_SPAWN_RATE = 1.0f;    // Base dots per second
const float PLAYER_SIZE = 25.0f;      // Player circle radius
const float DOT_SIZE = 12.0f;         // Dot circle radius
```

### UI Color Scheme
```cpp
const Color PRIMARY_COLOR(52, 152, 219);    // Main blue theme
const Color SECONDARY_COLOR(46, 204, 113);  // Green accents
const Color DANGER_COLOR(231, 76, 60);      // Red warnings
const Color WARNING_COLOR(241, 196, 15);    // Yellow highlights
const Color DARK_COLOR(44, 62, 80);         // Dark UI elements
const Color BACKGROUND_COLOR(30, 39, 46);   // Main background
```

### Easy Modifications
- **Difficulty Parameters**: Adjust speed multipliers and spawn rates
- **Special Dot Frequency**: Change the 5% spawn chance for golden dots
- **UI Layout**: Modify button positions and sizes
- **Color Themes**: Create new color schemes for different visual styles
- **Scoring System**: Adjust point values for different actions
- **Game Progression**: Modify how difficulty increases over time

## 📄 License

This project is created for educational purposes. SFML is licensed under the zlib/png license.

## 🤝 Contributing & Enhancement Ideas

This modern game architecture supports easy expansion:

### Potential Enhancements
- **Sound System**: Add background music and sound effects using SFML Audio
- **Particle Effects**: Implement explosion effects for dot collisions
- **Power-ups**: Add temporary shields, slow-motion, or multi-life power-ups
- **Animated Backgrounds**: Create dynamic background patterns or parallax scrolling
- **Achievement System**: Track and display various gameplay achievements
- **Online Leaderboards**: Network integration for global high score sharing
- **Custom Themes**: Player-selectable visual themes and color schemes
- **Game Modes**: Survival mode, time attack, or endless mode variations
- **Controller Support**: Gamepad input for enhanced accessibility
- **Screen Effects**: Screen shake, flash effects, and visual feedback improvements

### Code Quality Features
- **Configuration Files**: External config files for easy settings modification
- **Localization**: Multi-language support for international players
- **Error Handling**: Comprehensive error checking and recovery systems
- **Performance Optimization**: Advanced rendering techniques and memory management
- **Unit Testing**: Automated testing framework for reliable development

## 📞 Support

If you encounter issues:
1. Check that SFML 3.0.0 is properly installed
2. Verify Code::Blocks project settings
3. Ensure all required DLLs are available at runtime
4. Try building in both Debug and Release modes

Happy gaming! 🎮
