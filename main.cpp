#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <random>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <memory>
#include <array>
#include <cmath>

#define SND_SPECIAL "Audio/pluck_002.ogg"
#define SND_HIT     "Audio/error_001.ogg"
#define SND_GAMEOVER "Audio/glitch_001.ogg"
#define SND_REGULAR  "Audio/tick_001.ogg"

using namespace sf;
using namespace std;

// Game constants
const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 700;
const float PLAYER_SPEED = 350.0f;
const float DOT_SPEED = 200.0f;
const float DOT_SPAWN_RATE = 1.0f;
const float PLAYER_SIZE = 25.0f;
const float DOT_SIZE = 12.0f;

// UI Colors (Kid-Friendly, Dark Theme)
const Color PRIMARY_COLOR(52, 152, 255);    // Sky Blue
const Color BUTTON_COLOR(52, 152, 255);     // Sky Blue
const Color BUTTON_HOVER(102, 204, 255);    // Lighter Sky Blue
const Color BUTTON_PRESSED(0, 102, 204);    // Deep Blue
const Color DANGER_COLOR(255, 99, 132);     // Fun Red
const Color WARNING_COLOR(255, 221, 51);    // Gold/Yellow
const Color DARK_COLOR(24, 34, 54);         // Deep Navy
const Color LIGHT_COLOR(236, 240, 241);     // Light Gray
const Color BACKGROUND_COLOR(18, 22, 33);   // Very Dark Blue

// Game states
enum GameState {
    MAIN_MENU, SETTINGS, HIGH_SCORES, PLAYING, PAUSED, GAME_OVER, ABOUT
};

// Settings structure
struct GameSettings {
    float playerSpeed = PLAYER_SPEED;
    float dotSpeed = DOT_SPEED;
    float spawnRate = DOT_SPAWN_RATE;
    int difficulty = 1; // 1=Easy, 2=Medium, 3=Hard
    bool soundEnabled = true;
    bool showFPS = false;
};

// High score entry
struct HighScore {
    string playerName;
    int score;
    string date;

    HighScore() : playerName(""), score(0), date("") {}
    HighScore(const string& name, int s, const string& d) : playerName(name), score(s), date(d) {}

    bool operator>(const HighScore& other) const {
        return score > other.score;
    }
};

// Enhanced Dot structure with particle effects
struct Dot {
    CircleShape shape;
    Vector2f velocity;
    Color originalColor;
    float lifetime;
    bool isSpecial;

    Dot(float x, float y, bool special = false)
        : shape(), velocity(0, DOT_SPEED), originalColor(special ? WARNING_COLOR : DANGER_COLOR),
          lifetime(0), isSpecial(special)
    {
        shape.setRadius(special ? DOT_SIZE * 1.5f : DOT_SIZE);
        shape.setPosition(Vector2f(x, y));
        shape.setFillColor(originalColor);
        shape.setOrigin(Vector2f(shape.getRadius(), shape.getRadius()));
    }

    void update(float deltaTime) {
        shape.move(velocity * deltaTime);
        lifetime += deltaTime;

        // Pulsing effect for special dots
        if (isSpecial) {
            float pulse = sin(lifetime * 8.0f) * 0.3f + 0.7f;
            Color pulsedColor = originalColor;
            pulsedColor.a = static_cast<uint8_t>(255 * pulse);
            shape.setFillColor(pulsedColor);
        }
    }

    bool isOffScreen() const {
        return shape.getPosition().y > WINDOW_HEIGHT + shape.getRadius();
    }

    FloatRect getBounds() const {
        return shape.getGlobalBounds();
    }
};

// Button class for UI
class Button {
private:
    RectangleShape buttonShape;
    Text buttonText;
    Color normalColor;
    Color hoverColor;
    Color pressedColor;
    bool isHovered;
    bool isPressed;
    float scale; // For animation
    static sf::SoundBuffer clickBuffer;
    static bool bufferLoaded;
    std::unique_ptr<sf::Sound> clickSound;

public:
    Button(Vector2f position, Vector2f size, const string& text, const Font& font)
        : buttonShape(), buttonText(font, text, 20),
          normalColor(BUTTON_COLOR), hoverColor(BUTTON_HOVER),
          pressedColor(BUTTON_PRESSED), isHovered(false), isPressed(false), scale(1.0f)
    {
        buttonShape.setPosition(position);
        buttonShape.setSize(size);
        buttonShape.setFillColor(normalColor);
        buttonShape.setOutlineThickness(2);
        buttonShape.setOutlineColor(LIGHT_COLOR);

        // Center text in button
        FloatRect textBounds = buttonText.getLocalBounds();
        buttonText.setOrigin(Vector2f(textBounds.size.x / 2, textBounds.size.y / 2));
        buttonText.setPosition(position + size / 2.0f);

        // Load click sound buffer once
        if (!bufferLoaded) {
            bufferLoaded = clickBuffer.loadFromFile("Audio/click_003.ogg");
        }
        clickSound = std::make_unique<sf::Sound>(clickBuffer);
    }

    void handleMouseMove(Vector2f mousePos) {
        isHovered = buttonShape.getGlobalBounds().contains(mousePos);
        if (isHovered && !isPressed) {
            buttonShape.setFillColor(hoverColor);
            // Animate scale up
            if (scale < 1.1f) scale += 0.08f;
            if (scale > 1.1f) scale = 1.1f;
        } else if (!isPressed) {
            buttonShape.setFillColor(normalColor);
            // Animate scale down
            if (scale > 1.0f) scale -= 0.08f;
            if (scale < 1.0f) scale = 1.0f;
        }
    }

    bool handleMouseClick(Vector2f mousePos) {
        if (buttonShape.getGlobalBounds().contains(mousePos)) {
            isPressed = true;
            buttonShape.setFillColor(pressedColor);
            scale = 0.95f;
            if (clickSound) clickSound->play();
            return true;
        }
        return false;
    }

    void handleMouseRelease() {
        isPressed = false;
        if (isHovered) {
            buttonShape.setFillColor(hoverColor);
            scale = 1.1f;
        } else {
            buttonShape.setFillColor(normalColor);
            scale = 1.0f;
        }
    }

    void draw(RenderWindow& window) {
        // Animate scale back to normal if not hovered/pressed
        if (!isHovered && !isPressed && scale > 1.0f) {
            scale -= 0.08f;
            if (scale < 1.0f) scale = 1.0f;
        }
        Vector2f pos = buttonShape.getPosition();
        Vector2f size = buttonShape.getSize();
        buttonShape.setOrigin(Vector2f(size.x / 2, size.y / 2));
        buttonShape.setPosition(Vector2f(pos.x + size.x / 2, pos.y + size.y / 2));
        buttonShape.setScale(Vector2f(scale, scale));
        buttonText.setScale(Vector2f(scale, scale));
        window.draw(buttonShape);
        window.draw(buttonText);
        // Reset origin/position for next frame
        buttonShape.setScale(Vector2f(1.0f, 1.0f));
        buttonText.setScale(Vector2f(1.0f, 1.0f));
        buttonShape.setOrigin(Vector2f(0, 0));
        buttonShape.setPosition(pos);
    }

    void setText(const string& text) {
        buttonText.setString(text);
        FloatRect textBounds = buttonText.getLocalBounds();
        Vector2f buttonPos = buttonShape.getPosition();
        Vector2f buttonSize = buttonShape.getSize();
        buttonText.setOrigin(Vector2f(textBounds.size.x / 2, textBounds.size.y / 2));
        buttonText.setPosition(buttonPos + buttonSize / 2.0f);
    }
};

// Static member definitions
sf::SoundBuffer Button::clickBuffer;
bool Button::bufferLoaded = false;

// Enhanced Player class with effects
class Player {
private:
    CircleShape shape;
    Vector2f velocity;
    float invulnerabilityTime;
    bool isInvulnerable;
    Color originalColor;

public:
    Player()
        : shape(), velocity(0, 0), invulnerabilityTime(0), isInvulnerable(false), originalColor(PRIMARY_COLOR)
    {
        shape.setRadius(PLAYER_SIZE);
        shape.setPosition(Vector2f(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 80.0f));
        shape.setFillColor(originalColor);
        shape.setOrigin(Vector2f(PLAYER_SIZE, PLAYER_SIZE));
        shape.setOutlineThickness(3);
        shape.setOutlineColor(LIGHT_COLOR);
    }

    void update(float deltaTime, float playerSpeed) {
        // Handle input
        velocity.x = 0;
        if (Keyboard::isKeyPressed(Keyboard::Scan::Left) || Keyboard::isKeyPressed(Keyboard::Scan::A)) {
            velocity.x = -playerSpeed;
        }
        if (Keyboard::isKeyPressed(Keyboard::Scan::Right) || Keyboard::isKeyPressed(Keyboard::Scan::D)) {
            velocity.x = playerSpeed;
        }

        // Update position
        shape.move(velocity * deltaTime);

        // Keep player within screen bounds
        Vector2f pos = shape.getPosition();
        if (pos.x - PLAYER_SIZE < 50) {
            shape.setPosition(Vector2f(50 + PLAYER_SIZE, pos.y));
        }
        if (pos.x + PLAYER_SIZE > WINDOW_WIDTH - 50) {
            shape.setPosition(Vector2f(WINDOW_WIDTH - 50 - PLAYER_SIZE, pos.y));
        }

        // Handle invulnerability
        if (isInvulnerable) {
            invulnerabilityTime -= deltaTime;
            if (invulnerabilityTime <= 0) {
                isInvulnerable = false;
                shape.setFillColor(originalColor);
            } else {
                // Flashing effect
                float alpha = sin(invulnerabilityTime * 20.0f) * 0.5f + 0.5f;
                Color flashColor = originalColor;
                flashColor.a = static_cast<uint8_t>(255 * alpha);
                shape.setFillColor(flashColor);
            }
        }
    }

    void draw(RenderWindow& window) {
        window.draw(shape);
    }

    FloatRect getBounds() const {
        if (isInvulnerable) return FloatRect(); // No collision when invulnerable
        return shape.getGlobalBounds();
    }

    Vector2f getPosition() const {
        return shape.getPosition();
    }

    void reset() {
        shape.setPosition(Vector2f(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 80.0f));
        velocity = Vector2f(0, 0);
        isInvulnerable = false;
        shape.setFillColor(originalColor);
    }

    void makeInvulnerable(float duration = 2.0f) {
        isInvulnerable = true;
        invulnerabilityTime = duration;
    }

    bool getInvulnerable() const { return isInvulnerable; }
};

// Simple cloud for animated background
struct Cloud {
    Vector2f pos;
    float speed;
    float size;
    Cloud(float x, float y, float s, float sz) : pos(x, y), speed(s), size(sz) {}
};

// Enhanced Game class with modern UI
class Game {
private:
    RenderWindow window;
    Player player;
    vector<Dot> dots;
    vector<HighScore> highScores;

    // Game state
    GameState gameState;
    GameState previousState;
    GameSettings settings;
    int score;
    int lives;
    int highScore;
    float dotSpawnTimer;
    float gameTime;
    float specialDotTimer;
    string playerName;

    // Random number generation
    random_device rd;
    mt19937 gen;
    uniform_real_distribution<float> dis;

    // UI Components
    Font font;
    vector<Button> menuButtons;
    vector<Button> settingsButtons;
    vector<Button> gameButtons;

    // Text elements
    Text titleText;
    Text scoreText;
    Text livesText;
    Text fpsText;
    Text gameTimeText;

    // Background elements
    RectangleShape background;
    RectangleShape sidePanel;
    RectangleShape gameArea;

    // Clock for delta time and FPS
    Clock clock;
    Clock fpsCounter;
    int frameCount;
    float currentFPS;

    // Animated background clouds
    vector<Cloud> clouds;

    // Sound effects
    sf::SoundBuffer specialBuffer, hitBuffer, gameOverBuffer, regularBuffer;
    std::unique_ptr<sf::Sound> specialSound, hitSound, gameOverSound, regularSound;

public:
    Game()
        : window(), player(), dots(), highScores(),
          gameState(MAIN_MENU), previousState(MAIN_MENU), settings(), score(0), lives(3), highScore(0),
          dotSpawnTimer(0), gameTime(0), specialDotTimer(0), playerName("Player"),
          rd(), gen(rd()), dis(50.0f, WINDOW_WIDTH - 100.0f),
          font(), menuButtons(), settingsButtons(), gameButtons(),
          titleText(font, "", 48), scoreText(font, "", 20), livesText(font, "", 20),
          fpsText(font, "", 14), gameTimeText(font, "", 16),
          background(), sidePanel(), gameArea(),
          clock(), fpsCounter(), frameCount(0), currentFPS(0)
    {
        window.create(VideoMode(Vector2u(WINDOW_WIDTH, WINDOW_HEIGHT)),
                     "Dot Dodger - Modern Edition",
                     Style::Titlebar | Style::Close);
        window.setFramerateLimit(144);

        gameState = MAIN_MENU;
        previousState = MAIN_MENU;
        score = 0;
        lives = 3;
        gameTime = 0;
        dotSpawnTimer = 0;
        specialDotTimer = 0;
        playerName = "Player";

        // Load font
        if (!font.openFromFile("arial.ttf")) {
            cerr << "Failed to load arial.ttf - using default font\n";
        }

        setupUI();
        loadHighScores();
        setupBackground();

        // Load sound effects
        specialBuffer.loadFromFile(SND_SPECIAL);
        specialSound = std::make_unique<sf::Sound>(specialBuffer);
        hitBuffer.loadFromFile(SND_HIT);
        hitSound = std::make_unique<sf::Sound>(hitBuffer);
        gameOverBuffer.loadFromFile(SND_GAMEOVER);
        gameOverSound = std::make_unique<sf::Sound>(gameOverBuffer);
        regularBuffer.loadFromFile(SND_REGULAR);
        regularSound = std::make_unique<sf::Sound>(regularBuffer);
    }

    void setupBackground() {
        // Main background
        background.setSize(Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
        background.setFillColor(BACKGROUND_COLOR);

        // Side panel for UI
        sidePanel.setSize(Vector2f(200, WINDOW_HEIGHT));
        sidePanel.setPosition(Vector2f(WINDOW_WIDTH - 200, 0));
        sidePanel.setFillColor(DARK_COLOR);
        sidePanel.setOutlineThickness(2);
        sidePanel.setOutlineColor(PRIMARY_COLOR);

        // Game area
        gameArea.setSize(Vector2f(WINDOW_WIDTH - 200, WINDOW_HEIGHT));
        gameArea.setPosition(Vector2f(0, 0));
        gameArea.setFillColor(Color(BACKGROUND_COLOR.r + 10,
                                  BACKGROUND_COLOR.g + 10,
                                  BACKGROUND_COLOR.b + 10));
        gameArea.setOutlineThickness(2);
        gameArea.setOutlineColor(PRIMARY_COLOR);

        // Add clouds for animated background
        for (int i = 0; i < 6; ++i) {
            float x = static_cast<float>(rand() % (WINDOW_WIDTH - 200));
            float y = 40.0f + 60.0f * (i % 3);
            float speed = 10.0f + 10.0f * (i % 3);
            float size = 80.0f + 40.0f * (i % 2);
            clouds.emplace_back(x, y, speed, size);
        }
    }

    void setupUI() {
        // Title
        titleText.setFont(font);
        titleText.setString("DOT DODGER");
        titleText.setCharacterSize(48);
        titleText.setFillColor(PRIMARY_COLOR);
        titleText.setStyle(Text::Bold);

        // Game UI texts
        scoreText.setFont(font);
        scoreText.setCharacterSize(20);
        scoreText.setFillColor(LIGHT_COLOR);
        scoreText.setPosition(Vector2f(WINDOW_WIDTH - 190, 20));

        livesText.setFont(font);
        livesText.setCharacterSize(20);
        livesText.setFillColor(LIGHT_COLOR);
        livesText.setPosition(Vector2f(WINDOW_WIDTH - 190, 50));

        gameTimeText.setFont(font);
        gameTimeText.setCharacterSize(16);
        gameTimeText.setFillColor(LIGHT_COLOR);
        gameTimeText.setPosition(Vector2f(WINDOW_WIDTH - 190, 80));

        fpsText.setFont(font);
        fpsText.setCharacterSize(14);
        fpsText.setFillColor(BUTTON_HOVER);
        fpsText.setPosition(Vector2f(WINDOW_WIDTH - 190, 110));

        setupButtons();
    }

    void setupButtons() {
        menuButtons.clear();
        settingsButtons.clear();
        gameButtons.clear();

        // Main menu buttons
        menuButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 300), Vector2f(200, 50), "Play Game", font);
        menuButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 370), Vector2f(200, 50), "Settings", font);
        menuButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 440), Vector2f(200, 50), "High Scores", font);
        menuButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 510), Vector2f(200, 50), "About", font);
        menuButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 580), Vector2f(200, 50), "Exit", font);

        // Settings buttons
        settingsButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 250), Vector2f(200, 40), "Easy Mode", font);
        settingsButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 300), Vector2f(200, 40), "Medium Mode", font);
        settingsButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 350), Vector2f(200, 40), "Hard Mode", font);
        settingsButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 420), Vector2f(200, 40),
                                    settings.showFPS ? "Hide FPS" : "Show FPS", font);
        settingsButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 500), Vector2f(200, 40), "Back", font);

        // Game buttons (pause menu)
        gameButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 300), Vector2f(200, 50), "Resume", font);
        gameButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 370), Vector2f(200, 50), "Settings", font);
        gameButtons.emplace_back(Vector2f(WINDOW_WIDTH/2 - 100, 440), Vector2f(200, 50), "Main Menu", font);
    }

    void loadHighScores() {
        highScores.clear();
        ifstream file("highscores.txt");
        if (file.is_open()) {
            string line;
            while (getline(file, line) && highScores.size() < 10) {
                stringstream ss(line);
                string name, date;
                int score;
                if (getline(ss, name, ',') && ss >> score && getline(ss, date)) {
                    highScores.push_back({name, score, date});
                }
            }
            file.close();
        }

        // Sort high scores
        sort(highScores.begin(), highScores.end(), greater<HighScore>());

        // Set high score
        highScore = highScores.empty() ? 0 : highScores[0].score;
    }

    void saveHighScores() {
        ofstream file("highscores.txt");
        if (file.is_open()) {
            for (const auto& hs : highScores) {
                file << hs.playerName << "," << hs.score << "," << hs.date << "\n";
            }
            file.close();
        }
    }

    void addHighScore(int finalScore) {
        if (finalScore > 0) {
            // Get current date
            time_t now = time(0);
            string date = ctime(&now);
            date.pop_back(); // Remove newline

            highScores.push_back({playerName, finalScore, date});
            sort(highScores.begin(), highScores.end(), greater<HighScore>());

            // Keep only top 10
            if (highScores.size() > 10) {
                highScores.resize(10);
            }

            saveHighScores();
            highScore = highScores[0].score;
        }
    }

    void run() {
        while (window.isOpen()) {
            float deltaTime = clock.restart().asSeconds();

            handleEvents();
            update(deltaTime);
            render();
            updateFPS(deltaTime);
        }
    }

    void updateFPS(float /*deltaTime*/) {
        frameCount++;
        if (fpsCounter.getElapsedTime().asSeconds() >= 1.0f) {
            currentFPS = frameCount / fpsCounter.getElapsedTime().asSeconds();
            frameCount = 0;
            fpsCounter.restart();
        }
    }

    void handleEvents() {
        while (auto event = window.pollEvent()) {
            if (event->is<Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
                handleKeyPress(keyPressed->code);
            }

            if (const auto* mouseMove = event->getIf<Event::MouseMoved>()) {
                handleMouseMove(Vector2f(mouseMove->position.x, mouseMove->position.y));
            }

            if (const auto* mouseButton = event->getIf<Event::MouseButtonPressed>()) {
                if (mouseButton->button == Mouse::Button::Left) {
                    handleMouseClick(Vector2f(mouseButton->position.x, mouseButton->position.y));
                }
            }

            if (const auto* mouseReleased = event->getIf<Event::MouseButtonReleased>()) {
                if (mouseReleased->button == Mouse::Button::Left) {
                    handleMouseRelease();
                }
            }
        }
    }

    void handleKeyPress(Keyboard::Key key) {
        switch (gameState) {
            case PLAYING:
                if (key == Keyboard::Key::Escape || key == Keyboard::Key::P) {
                    previousState = PLAYING;
                    gameState = PAUSED;
                }
                break;

            case PAUSED:
                if (key == Keyboard::Key::Escape || key == Keyboard::Key::P) {
                    gameState = PLAYING;
                }
                break;

            case MAIN_MENU:
                if (key == Keyboard::Key::Enter || key == Keyboard::Key::Space) {
                    startGame();
                }
                break;

            case GAME_OVER:
                if (key == Keyboard::Key::Space) {
                    gameState = MAIN_MENU;
                }
                break;

            default:
                if (key == Keyboard::Key::Escape) {
                    gameState = MAIN_MENU;
                }
                break;
        }
    }

    void handleMouseMove(Vector2f mousePos) {
        switch (gameState) {
            case MAIN_MENU:
                for (auto& button : menuButtons) {
                    button.handleMouseMove(mousePos);
                }
                break;

            case SETTINGS:
                for (auto& button : settingsButtons) {
                    button.handleMouseMove(mousePos);
                }
                break;

            case PAUSED:
                for (auto& button : gameButtons) {
                    button.handleMouseMove(mousePos);
                }
                break;

            default:
                break;
        }
    }

    void handleMouseClick(Vector2f mousePos) {
        switch (gameState) {
            case MAIN_MENU:
                handleMenuClick(mousePos);
                break;

            case SETTINGS:
                handleSettingsClick(mousePos);
                break;

            case PAUSED:
                handlePauseClick(mousePos);
                break;

            default:
                break;
        }
    }

    void handleMouseRelease() {
        for (auto& button : menuButtons) button.handleMouseRelease();
        for (auto& button : settingsButtons) button.handleMouseRelease();
        for (auto& button : gameButtons) button.handleMouseRelease();
    }

    void handleMenuClick(Vector2f mousePos) {
        if (menuButtons[0].handleMouseClick(mousePos)) { // Play
            startGame();
        } else if (menuButtons[1].handleMouseClick(mousePos)) { // Settings
            gameState = SETTINGS;
        } else if (menuButtons[2].handleMouseClick(mousePos)) { // High Scores
            gameState = HIGH_SCORES;
        } else if (menuButtons[3].handleMouseClick(mousePos)) { // About
            gameState = ABOUT;
        } else if (menuButtons[4].handleMouseClick(mousePos)) { // Exit
            window.close();
        }
    }

    void handleSettingsClick(Vector2f mousePos) {
        if (settingsButtons[0].handleMouseClick(mousePos)) { // Easy
            settings.difficulty = 1;
            settings.dotSpeed = DOT_SPEED * 0.7f;
            settings.playerSpeed = PLAYER_SPEED * 1.2f;
            settings.spawnRate = DOT_SPAWN_RATE * 1.5f;
        } else if (settingsButtons[1].handleMouseClick(mousePos)) { // Medium
            settings.difficulty = 2;
            settings.dotSpeed = DOT_SPEED;
            settings.playerSpeed = PLAYER_SPEED;
            settings.spawnRate = DOT_SPAWN_RATE;
        } else if (settingsButtons[2].handleMouseClick(mousePos)) { // Hard
            settings.difficulty = 3;
            settings.dotSpeed = DOT_SPEED * 1.5f;
            settings.playerSpeed = PLAYER_SPEED * 0.8f;
            settings.spawnRate = DOT_SPAWN_RATE * 0.6f;
        } else if (settingsButtons[3].handleMouseClick(mousePos)) { // Toggle FPS
            settings.showFPS = !settings.showFPS;
            settingsButtons[3].setText(settings.showFPS ? "Hide FPS" : "Show FPS");
        } else if (settingsButtons[4].handleMouseClick(mousePos)) { // Back
            gameState = MAIN_MENU;
        }
    }

    void handlePauseClick(Vector2f mousePos) {
        if (gameButtons[0].handleMouseClick(mousePos)) { // Resume
            gameState = PLAYING;
        } else if (gameButtons[1].handleMouseClick(mousePos)) { // Settings
            previousState = PAUSED;
            gameState = SETTINGS;
        } else if (gameButtons[2].handleMouseClick(mousePos)) { // Main Menu
            gameState = MAIN_MENU;
        }
    }

    void update(float deltaTime) {
        if (gameState == PLAYING) {
            gameTime += deltaTime;

            // Update player
            player.update(deltaTime, settings.playerSpeed);

            // Spawn regular dots
            dotSpawnTimer += deltaTime;
            if (dotSpawnTimer >= settings.spawnRate) {
                spawnDot();
                dotSpawnTimer = 0;
            }

            // Spawn special dots occasionally
            specialDotTimer += deltaTime;
            if (specialDotTimer >= 15.0f) {
                spawnSpecialDot();
                specialDotTimer = 0;
            }

            // Update dots
            for (auto& dot : dots) {
                dot.update(deltaTime);
            }

            // Remove off-screen dots and increase score
            dots.erase(remove_if(dots.begin(), dots.end(),
                [this](const Dot& dot) {
                    if (dot.isOffScreen()) {
                        score += dot.isSpecial ? 50 : 10;
                        if (!dot.isSpecial && regularSound) regularSound->play();
                        return true;
                    }
                    return false;
                }), dots.end());

            // Check collisions
            checkCollisions();

            // Update text
            updateGameText();

            // Increase difficulty over time
            if (gameTime > 30.0f && static_cast<int>(gameTime) % 30 == 0) {
                settings.dotSpeed *= 1.02f;
                settings.spawnRate *= 0.98f;
            }

            // Check game over
            if (lives <= 0) {
                addHighScore(score);
                if (gameOverSound) gameOverSound->play();
                gameState = GAME_OVER;
            }
        }
    }

    void render() {

        window.clear(BACKGROUND_COLOR);

        // Animate and draw clouds (background)
        for (auto& cloud : clouds) {
            cloud.pos.x += cloud.speed * clock.getElapsedTime().asSeconds() * 0.2f;
            if (cloud.pos.x > WINDOW_WIDTH - 200 + cloud.size) cloud.pos.x = -cloud.size;
            CircleShape c1(cloud.size / 2);
            c1.setFillColor(Color(255, 255, 255, 60));
            c1.setPosition(Vector2f(cloud.pos.x, cloud.pos.y));
            CircleShape c2(cloud.size / 2.5f);
            c2.setFillColor(Color(255, 255, 255, 50));
            c2.setPosition(Vector2f(cloud.pos.x + cloud.size * 0.4f, cloud.pos.y + cloud.size * 0.1f));
            CircleShape c3(cloud.size / 3.5f);
            c3.setFillColor(Color(255, 255, 255, 40));
            c3.setPosition(Vector2f(cloud.pos.x - cloud.size * 0.3f, cloud.pos.y + cloud.size * 0.2f));
            window.draw(c1);
            window.draw(c2);
            window.draw(c3);
        }

        // Draw background elements
        window.draw(background);

        switch (gameState) {
            case MAIN_MENU:
                renderMainMenu();
                break;

            case SETTINGS:
                renderSettings();
                break;

            case HIGH_SCORES:
                renderHighScores();
                break;

            case ABOUT:
                renderAbout();
                break;

            case PLAYING:
                renderGame();
                break;

            case PAUSED:
                renderGame();
                renderPauseOverlay();
                break;

            case GAME_OVER:
                renderGame();
                renderGameOver();
                break;
        }

        window.display();
    }

    void renderMainMenu() {
        // Title
        FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setPosition(Vector2f((WINDOW_WIDTH - titleBounds.size.x) / 2, 150));
        window.draw(titleText);

        // Subtitle
        Text subtitle(font, "Modern Edition", 24);
        subtitle.setFillColor(BUTTON_HOVER);
        FloatRect subBounds = subtitle.getLocalBounds();
        subtitle.setPosition(Vector2f((WINDOW_WIDTH - subBounds.size.x) / 2, 210));
        window.draw(subtitle);

        // Buttons
        for (auto& button : menuButtons) {
            button.draw(window);
        }

        // High score display
        Text hsText(font, "High Score: " + to_string(highScore), 20);
        hsText.setFillColor(WARNING_COLOR);
        FloatRect hsBounds = hsText.getLocalBounds();
        hsText.setPosition(Vector2f((WINDOW_WIDTH - hsBounds.size.x) / 2, 650));
        window.draw(hsText);
    }

    void renderSettings() {
        // Title
        Text title(font, "SETTINGS", 36);
        title.setFillColor(PRIMARY_COLOR);
        FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(Vector2f((WINDOW_WIDTH - titleBounds.size.x) / 2, 100));
        window.draw(title);

        // Current difficulty display
        string diffName = (settings.difficulty == 1) ? "Easy" :
                         (settings.difficulty == 2) ? "Medium" : "Hard";
        Text diffText(font, "Current Difficulty: " + diffName, 20);
        diffText.setFillColor(LIGHT_COLOR);
        FloatRect diffBounds = diffText.getLocalBounds();
        diffText.setPosition(Vector2f((WINDOW_WIDTH - diffBounds.size.x) / 2, 200));
        window.draw(diffText);

        // Buttons
        for (auto& button : settingsButtons) {
            button.draw(window);
        }
    }

    void renderHighScores() {
        // Title
        Text title(font, "HIGH SCORES", 36);
        title.setFillColor(PRIMARY_COLOR);
        FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(Vector2f((WINDOW_WIDTH - titleBounds.size.x) / 2, 50));
        window.draw(title);

        // High scores list
        for (size_t i = 0; i < min(highScores.size(), size_t(10)); ++i) {
            stringstream ss;
            ss << (i + 1) << ". " << highScores[i].playerName
               << " - " << highScores[i].score << " (" << highScores[i].date << ")";
            Text scoreEntry(font, ss.str(), 18);
            scoreEntry.setFillColor(LIGHT_COLOR);
            scoreEntry.setPosition(Vector2f(WINDOW_WIDTH / 2 - 200, 120 + i * 30));
            window.draw(scoreEntry);
        }

        // Back instruction
        Text backText(font, "Press ESC to go back", 16);
        backText.setFillColor(BUTTON_HOVER);
        FloatRect backBounds = backText.getLocalBounds();
        backText.setPosition(Vector2f((WINDOW_WIDTH - backBounds.size.x) / 2, 600));
        window.draw(backText);
    }

    void renderAbout() {
        // Title
        Text title(font, "ABOUT", 36);
        title.setFillColor(PRIMARY_COLOR);
        FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(Vector2f((WINDOW_WIDTH - titleBounds.size.x) / 2, 100));
        window.draw(title);

        // About text
        array<string, 17> aboutLines = {
            "Dot Dodger - Modern Edition",
            "",
            "A classic arcade-style survival game",
            "built with C++ and SFML 3.0.0",
            "",
            "Controls:",
            "A/D or Arrow Keys - Move",
            "P or ESC - Pause",
            "Space - Start/Restart",
            "",
            "Features:",
            "- Multiple difficulty levels",
            "- High score tracking",
            "- Modern UI design",
            "- Smooth animations",
            "- Special bonus dots",
            "Press ESC to go back"
        };

        for (size_t i = 0; i < aboutLines.size(); ++i) {
            Text line(font, aboutLines[i], 16);
            line.setFillColor(LIGHT_COLOR);
            FloatRect lineBounds = line.getLocalBounds();
            line.setPosition(Vector2f((WINDOW_WIDTH - lineBounds.size.x) / 2, 180 + i * 25));
            window.draw(line);
        }
    }

    void renderGame() {
        // Draw game area
        window.draw(gameArea);
        window.draw(sidePanel);

        // Draw game objects
        player.draw(window);

        for (const auto& dot : dots) {
            window.draw(dot.shape);
        }

        // Draw UI text
        window.draw(scoreText);
        window.draw(livesText);
        window.draw(gameTimeText);

        if (settings.showFPS) {
            window.draw(fpsText);
        }

        // Draw progress bar for next special dot
        float progress = specialDotTimer / 15.0f;
        RectangleShape progressBar(Vector2f(180 * progress, 10));
        progressBar.setPosition(Vector2f(WINDOW_WIDTH - 190, 140));
        progressBar.setFillColor(WARNING_COLOR);
        window.draw(progressBar);

        RectangleShape progressBg(Vector2f(180, 10));
        progressBg.setPosition(Vector2f(WINDOW_WIDTH - 190, 140));
        progressBg.setFillColor(Color(255, 255, 255, 50));
        progressBg.setOutlineThickness(1);
        progressBg.setOutlineColor(LIGHT_COLOR);
        window.draw(progressBg);

        Text progressText(font, "Special Dot", 12);
        progressText.setFillColor(LIGHT_COLOR);
        progressText.setPosition(Vector2f(WINDOW_WIDTH - 190, 155));
        window.draw(progressText);
    }

    void renderPauseOverlay() {
        // Semi-transparent overlay
        RectangleShape overlay(Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
        overlay.setFillColor(Color(0, 0, 0, 128));
        window.draw(overlay);

        // Pause title
        Text pauseTitle(font, "PAUSED", 48);
        pauseTitle.setFillColor(PRIMARY_COLOR);
        FloatRect pauseBounds = pauseTitle.getLocalBounds();
        pauseTitle.setPosition(Vector2f((WINDOW_WIDTH - pauseBounds.size.x) / 2, 200));
        window.draw(pauseTitle);

        // Buttons
        for (auto& button : gameButtons) {
            button.draw(window);
        }
    }

    void renderGameOver() {
        // Semi-transparent overlay
        RectangleShape overlay(Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
        overlay.setFillColor(Color(0, 0, 0, 150));
        window.draw(overlay);

        // Game Over title
        Text gameOverTitle(font, "GAME OVER", 48);
        gameOverTitle.setFillColor(DANGER_COLOR);
        FloatRect goBounds = gameOverTitle.getLocalBounds();
        gameOverTitle.setPosition(Vector2f((WINDOW_WIDTH - goBounds.size.x) / 2, 200));
        window.draw(gameOverTitle);

        // Final score
        Text finalScore(font, "Final Score: " + to_string(score), 24);
        finalScore.setFillColor(LIGHT_COLOR);
        FloatRect fsBounds = finalScore.getLocalBounds();
        finalScore.setPosition(Vector2f((WINDOW_WIDTH - fsBounds.size.x) / 2, 280));
        window.draw(finalScore);

        // Time survived
        int minutes = static_cast<int>(gameTime) / 60;
        int seconds = static_cast<int>(gameTime) % 60;
        Text timeText(font, "Time: " + to_string(minutes) + "m " + to_string(seconds) + "s", 20);
        timeText.setFillColor(LIGHT_COLOR);
        FloatRect ttBounds = timeText.getLocalBounds();
        timeText.setPosition(Vector2f((WINDOW_WIDTH - ttBounds.size.x) / 2, 320));
        window.draw(timeText);

        // New high score notification
        if (!highScores.empty() && score == highScores[0].score && score > 0) {
            Text newHsText(font, "NEW HIGH SCORE!", 28);
            newHsText.setFillColor(WARNING_COLOR);
            FloatRect nhsBounds = newHsText.getLocalBounds();
            newHsText.setPosition(Vector2f((WINDOW_WIDTH - nhsBounds.size.x) / 2, 360));
            window.draw(newHsText);
        }

        // Continue instruction
        Text continueText(font, "Press SPACE to return to main menu", 18);
        continueText.setFillColor(BUTTON_HOVER);
        FloatRect ctBounds = continueText.getLocalBounds();
        continueText.setPosition(Vector2f((WINDOW_WIDTH - ctBounds.size.x) / 2, 450));
        window.draw(continueText);
    }

    void spawnDot() {
        float x = dis(gen);
        bool special = (rand() % 100) < 5; // 5% chance for special dot
        dots.emplace_back(x, -DOT_SIZE, special);
    }

    void spawnSpecialDot() {
        float x = dis(gen);
        dots.emplace_back(x, -DOT_SIZE, true);
    }

    void checkCollisions() {
        if (player.getInvulnerable()) return;

        FloatRect playerBounds = player.getBounds();

        for (auto it = dots.begin(); it != dots.end(); ++it) {
            if (playerBounds.findIntersection(it->getBounds())) {
                if (it->isSpecial) {
                    // Special dot gives bonus points instead of damage
                    score += 100;
                    player.makeInvulnerable(1.0f);
                    if (specialSound) specialSound->play();
                } else {
                    lives--;
                    player.makeInvulnerable(2.0f);
                    if (hitSound) hitSound->play();
                }
                it = dots.erase(it);
                break; // Only one collision per frame
            }
        }
    }

    void updateGameText() {
        scoreText.setString("Score: " + to_string(score));

        livesText.setString("Lives: " + to_string(lives));

        int minutes = static_cast<int>(gameTime) / 60;
        int seconds = static_cast<int>(gameTime) % 60;
        gameTimeText.setString("Time: " + to_string(minutes) + ":" +
                              (seconds < 10 ? "0" : "") + to_string(seconds));

        if (settings.showFPS) {
            fpsText.setString("FPS: " + to_string(static_cast<int>(currentFPS)));
        }
    }

    void startGame() {
        gameState = PLAYING;
        score = 0;
        lives = 3;
        gameTime = 0;
        dotSpawnTimer = 0;
        specialDotTimer = 0;
        dots.clear();
        player.reset();

        // Reset settings based on difficulty
        switch (settings.difficulty) {
            case 1: // Easy
                settings.dotSpeed = DOT_SPEED * 0.7f;
                settings.playerSpeed = PLAYER_SPEED * 1.2f;
                settings.spawnRate = DOT_SPAWN_RATE * 1.5f;
                break;
            case 2: // Medium
                settings.dotSpeed = DOT_SPEED;
                settings.playerSpeed = PLAYER_SPEED;
                settings.spawnRate = DOT_SPAWN_RATE;
                break;
            case 3: // Hard
                settings.dotSpeed = DOT_SPEED * 1.5f;
                settings.playerSpeed = PLAYER_SPEED * 0.8f;
                settings.spawnRate = DOT_SPAWN_RATE * 0.6f;
                break;
        }

        updateGameText();
    }
};

#define SND_SPECIAL "Audio/pluck_002.ogg"
#define SND_HIT     "Audio/error_001.ogg"
#define SND_GAMEOVER "Audio/glitch_001.ogg"
#define SND_REGULAR  "Audio/tick_001.ogg"

int main() {
    try {
        Game game;
        game.run();
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
