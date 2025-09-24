// ===================================
// FILE: Headers/GameCore.h
// Game Systems and Manager
// ===================================
#pragma once
#include "GameEntities.h"
#include "Graphics.hpp"
#include <memory>
#include <vector>
#include <random>
#include <chrono>

// ===================================
// CLEAN ARCHITECTURE - USE CASES LAYER
// ===================================


class CollisionSystem {
public:
    // Check collision between player and coins
    // Returns index of collected coin, or -1 if no collision
    [[nodiscard]] int checkPlayerCoinCollisions(const Player& player,
        std::vector<std::unique_ptr<Coin>>& coins);

    // Check if player is within screen boundaries
    [[nodiscard]] bool isPlayerInBounds(const Player& player, FixedPoint screenWidth);
};

/**
 * FACTORY PATTERN - COIN CREATION
 * Creates coins with random positions and consistent physics
 */
class CoinFactory {
private:
    std::random_device m_rd;
    std::mt19937 m_gen;
    std::uniform_real_distribution<float> m_xDistribution;
    FixedPoint m_fallSpeed;
    FixedPoint m_screenWidth;

public:
    CoinFactory(FixedPoint screenWidth, FixedPoint fallSpeed);

    // Factory method - creates coin with random X position
    [[nodiscard]] std::unique_ptr<Coin> createCoin();
};

class InputSystem {
private:
    bool m_leftPressed;
    bool m_rightPressed;

public:
    InputSystem() : m_leftPressed(false), m_rightPressed(false) {}

    // Process SFML input events
    void handleInput(const sf::Event& event);
    void updatePlayerMovement(Player& player);

    // Query input state
    [[nodiscard]] bool isLeftPressed() const { return m_leftPressed; }
    [[nodiscard]] bool isRightPressed() const { return m_rightPressed; }
};

/**
 * RENDERER SYSTEM - FRAMEWORK LAYER
 * Handles all SFML rendering with fixed-point to float conversion
 */
class RenderSystem {
private:
    sf::RenderWindow& m_window;
    sf::RectangleShape m_playerShape;
    sf::CircleShape m_coinShape;
    sf::Font m_font;
    sf::Text m_scoreText;
    sf::Text m_instructionText;

public:
    explicit RenderSystem(sf::RenderWindow& window);

    // Initialize rendering resources
    bool initialize();

    // Render game objects (demonstrates fixed->float conversion)
    void renderPlayer(const Player& player);
    void renderCoins(const std::vector<std::unique_ptr<Coin>>& coins);
    void renderUI(const ScoreSystem& scoreSystem);
    void renderGameOver(const ScoreSystem& scoreSystem);

    // Frame management
    void clear();
    void display();
};

/**
 * GAME MANAGER - SINGLETON PATTERN
 * Coordinates all game systems and implements main game loop
 * Demonstrates fixed-point timing and game state management
 */
class GameManager : public IScoreObserver {
private:
    // Singleton instance
    static std::unique_ptr<GameManager> s_instance;

    // Game systems
    std::unique_ptr<Player> m_player;
    std::vector<std::unique_ptr<Coin>> m_coins;
    std::unique_ptr<ScoreSystem> m_scoreSystem;
    std::unique_ptr<CollisionSystem> m_collisionSystem;
    std::unique_ptr<CoinFactory> m_coinFactory;
    std::unique_ptr<InputSystem> m_inputSystem;
    std::unique_ptr<RenderSystem> m_renderSystem;

    // SFML window
    sf::RenderWindow m_window;

    // Fixed-point game constants
    static constexpr FixedPoint SCREEN_WIDTH = FixedPoint(800);
    static constexpr FixedPoint SCREEN_HEIGHT = FixedPoint(600);
    static constexpr FixedPoint PLAYER_SPEED = FixedPoint(5);
    static constexpr FixedPoint COIN_FALL_SPEED = FixedPoint(2);

    // Game timing using fixed-point for consistency
    FixedPoint m_coinSpawnTimer;
    FixedPoint m_coinSpawnInterval;

    // Game state
    bool m_isRunning;
    bool m_gameOver;

    // Private constructor for Singleton
    GameManager();

public:
    // Singleton access
    static GameManager& getInstance();
    static void destroyInstance();

    // Prevent copy/move
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;
    GameManager(GameManager&&) = delete;
    GameManager& operator=(GameManager&&) = delete;

    // Game lifecycle
    bool initialize();
    void run();
    void shutdown();

    // Observer pattern implementation
    void onScoreChanged(int newScore) override;
    void onCoinCollected() override;

private:
    // Game loop components
    void handleEvents();
    void update(float deltaTime);
    void render();

    // Game logic
    void spawnCoin(float deltaTime);
    void updateCoins(float deltaTime);
    void checkCollisions();
    void cleanupInactiveCoins();
    void resetGame();

    // Fixed-point demonstration methods
    void demonstrateFixedPointArithmetic();
};

// ===================================
// FIXED-POINT LEARNING UTILITIES
// ===================================

namespace FixedPointDemo {
    // Demonstrate fixed-point vs floating-point precision
    void showPrecisionComparison();

    // Show bit shifting operations for fixed-point
    void demonstrateBitShifting();

    // Performance comparison between fixed and float
    void performanceTest();

    // Show conversion examples
    void conversionExamples();
}