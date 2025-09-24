
#include "GameEntities.h"
// ===================================
// FILE: Source/GameEntities.cpp
// Entity Implementations
// ===================================
#include "../Headers/GameEntities.h"
#include <iostream>
#include <algorithm>

// ===================================
// PLAYER IMPLEMENTATION
// ===================================

Player::Player(FixedPoint startX, FixedPoint startY, FixedPoint speed, FixedPoint screenWidth)
    : m_position(startX, startY)
    , m_velocity(FixedPoint::ZERO(), FixedPoint::ZERO())
    , m_boundingBox(FixedPoint(40), FixedPoint(40)) // 40x40 pixel player
    , m_speed(speed)
    , m_screenWidth(screenWidth) {

    // Demonstrate fixed-point initialization
    std::cout << "Player created at position ("
        << m_position.x.toFloat() << ", " << m_position.y.toFloat()
        << ") with speed " << m_speed.toFloat() << std::endl;
    std::cout << "Internal fixed-point values: ("
        << m_position.x.getRawValue() << ", " << m_position.y.getRawValue()
        << ") with speed " << m_speed.getRawValue() << std::endl;
}

void Player::update(float deltaTime) {
    // Convert deltaTime to fixed-point for consistent physics
    FixedPoint fixedDeltaTime(deltaTime);

    // Apply velocity using fixed-point arithmetic
    // Position += Velocity * DeltaTime (all in fixed-point)
    m_position.x += m_velocity.dx * fixedDeltaTime;
    m_position.y += m_velocity.dy * fixedDeltaTime;

    // Boundary checking using fixed-point comparison
    FixedPoint minX = FixedPoint::ZERO();
    FixedPoint maxX = m_screenWidth - m_boundingBox.width;

    // Clamp player position within screen bounds
    m_position.x = FixedMath::clamp(m_position.x, minX, maxX);

    // Demonstrate bit shifting for debugging
    if (static_cast<int>(deltaTime * 1000) % 1000 == 0) { // Every ~1 second
        std::cout << "Player position: " << m_position.x.toFloat()
            << " (raw: " << m_position.x.getRawValue()
            << ", shifted: " << (m_position.x.getRawValue() >> FixedPoint::FRACTIONAL_BITS) << ")" << std::endl;
    }
}

void Player::moveLeft() {
    // Set negative velocity (moving left)
    // Demonstrate fixed-point negation using subtraction from zero
    m_velocity.dx = FixedPoint::ZERO() - m_speed;

    std::cout << "Moving left with velocity: " << m_velocity.dx.toFloat()
        << " (raw: " << m_velocity.dx.getRawValue() << ")" << std::endl;
}

void Player::moveRight() {
    // Set positive velocity (moving right)
    m_velocity.dx = m_speed;

    std::cout << "Moving right with velocity: " << m_velocity.dx.toFloat()
        << " (raw: " << m_velocity.dx.getRawValue() << ")" << std::endl;
}

void Player::stopMoving() {
    // Stop horizontal movement
    m_velocity.dx = FixedPoint::ZERO();
}

bool Player::collidesWith(const Position& otherPos, const BoundingBox& otherBox) const {
    // Use fixed-point collision detection for precision
    return m_boundingBox.overlaps(m_position, m_boundingBox, otherPos, otherBox);
}

