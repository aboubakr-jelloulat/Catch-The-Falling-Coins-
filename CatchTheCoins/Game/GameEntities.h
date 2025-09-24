// ===================================
// FILE: Headers/GameEntities.h
// Game Entities and Components
// ===================================
#pragma once
#include "FixedPoint.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <functional>

// ===================================
// CLEAN ARCHITECTURE - ENTITIES LAYER
// ===================================

/**
 * POSITION COMPONENT
 * Represents 2D position using fixed-point arithmetic for precision
 */
struct Position {
    FixedPoint x, y;

    Position(FixedPoint x = FixedPoint::ZERO(), FixedPoint y = FixedPoint::ZERO())
        : x(x), y(y) {
    }

    // Convert to SFML vector for rendering (fixed -> float conversion)
    [[nodiscard]] sf::Vector2f toSFMLVector() const {
        return sf::Vector2f(x.toFloat(), y.toFloat());
    }

    // Create from SFML vector (float -> fixed conversion)
    static Position fromSFMLVector(const sf::Vector2f& vec) {
        return Position(FixedPoint(vec.x), FixedPoint(vec.y));
    }
};

/**
 * VELOCITY COMPONENT
 * Represents movement speed using fixed-point arithmetic
 */
struct Velocity {
    FixedPoint dx, dy;

    Velocity(FixedPoint dx = FixedPoint::ZERO(), FixedPoint dy = FixedPoint::ZERO())
        : dx(dx), dy(dy) {
    }
};

/**
 * BOUNDING BOX COMPONENT
 * Used for collision detection with fixed-point precision
 */
struct BoundingBox {
    FixedPoint width, height;

    BoundingBox(FixedPoint width = FixedPoint::ZERO(), FixedPoint height = FixedPoint::ZERO())
        : width(width), height(height) {
    }

    // Check if two bounding boxes overlap (AABB collision detection)
    [[nodiscard]] bool overlaps(const Position& pos1, const BoundingBox& box1,
        const Position& pos2, const BoundingBox& box2) const {
        // Fixed-point AABB collision - more precise than floating point
        FixedPoint left1 = pos1.x;
        FixedPoint right1 = pos1.x + box1.width;
        FixedPoint top1 = pos1.y;
        FixedPoint bottom1 = pos1.y + box1.height;

        FixedPoint left2 = pos2.x;
        FixedPoint right2 = pos2.x + box2.width;
        FixedPoint top2 = pos2.y;
        FixedPoint bottom2 = pos2.y + box2.height;

        return (left1 < right2 && right1 > left2 && top1 < bottom2 && bottom1 > top2);
    }
};

// ===================================
// GAME ENTITIES - CORE BUSINESS LOGIC
// ===================================

/**
 * PLAYER ENTITY
 * Represents the player that moves horizontally to catch coins
 * Uses fixed-point arithmetic for consistent movement
 */
class Player {
private:
    Position m_position;
    Velocity m_velocity;
    BoundingBox m_boundingBox;
    FixedPoint m_speed;
    FixedPoint m_screenWidth;  // For boundary checking

public:
    // Constructor with fixed-point parameters
    Player(FixedPoint startX, FixedPoint startY, FixedPoint speed, FixedPoint screenWidth);

    // Update player position based on input and fixed-point physics
    void update(float deltaTime);

    // Movement controls
    void moveLeft();
    void moveRight();
    void stopMoving();

    // Getters (const correctness)
    [[nodiscard]] const Position& getPosition() const { return m_position; }
    [[nodiscard]] const BoundingBox& getBoundingBox() const { return m_boundingBox; }
    [[nodiscard]] sf::Vector2f getRenderPosition() const { return m_position.toSFMLVector(); }

    // Collision detection with another entity
    [[nodiscard]] bool collidesWith(const Position& otherPos, const BoundingBox& otherBox) const;
};

/**
 * COIN ENTITY
 * Represents collectible coins that fall from the top
 * Demonstrates fixed-point physics for consistent falling speed
 */
class Coin {
private:
    Position m_position;
    Velocity m_velocity;
    BoundingBox m_boundingBox;
    bool m_isActive;
    FixedPoint m_fallSpeed;

public:
    // Constructor with fixed-point parameters
    Coin(FixedPoint startX, FixedPoint startY, FixedPoint fallSpeed);

    // Update coin physics using fixed-point arithmetic
    void update(float deltaTime);

    // Getters
    [[nodiscard]] const Position& getPosition() const { return m_position; }
    [[nodiscard]] const BoundingBox& getBoundingBox() const { return m_boundingBox; }
    [[nodiscard]] bool isActive() const { return m_isActive; }
    [[nodiscard]] sf::Vector2f getRenderPosition() const { return m_position.toSFMLVector(); }

    // State management
    void collect() { m_isActive = false; }
    void reset(FixedPoint newX, FixedPoint newY);

    // Check if coin is off-screen (for cleanup)
    [[nodiscard]] bool isOffScreen(FixedPoint screenHeight) const;
};

// ===================================
// OBSERVER PATTERN - SCORE SYSTEM
// ===================================

/**
 * SCORE OBSERVER INTERFACE
 * Implements Observer pattern for loose coupling
 */
class IScoreObserver {
public:
    virtual ~IScoreObserver() = default;
    virtual void onScoreChanged(int newScore) = 0;
    virtual void onCoinCollected() = 0;
};

/**
 * SCORE SYSTEM
 * Subject in Observer pattern - notifies observers of score changes
 */
class ScoreSystem {
private:
    int m_score;
    int m_coinsCollected;
    std::vector<std::weak_ptr<IScoreObserver>> m_observers;

public:
    ScoreSystem() : m_score(0), m_coinsCollected(0) {}

    // Observer pattern methods
    void addObserver(std::shared_ptr<IScoreObserver> observer);
    void removeObserver(std::shared_ptr<IScoreObserver> observer);

    // Score operations
    void addScore(int points);
    void collectCoin();
    void reset();

    // Getters
    [[nodiscard]] int getScore() const { return m_score; }
    [[nodiscard]] int getCoinsCollected() const { return m_coinsCollected; }

private:
    void notifyScoreChanged();
    void notifyCollectedCoin();
};