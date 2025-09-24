#pragma once
#include <cstdint>
#include <type_traits>


 //* FIXED-POINT ARITHMETIC MASTERCLASS
 //* ==================================
 //* Fixed-point numbers represent real numbers using integers.
 //* Format: [Integer Bits][Fractional Bits]
 //*
 //* With 8 fractional bits:
 //* - 1 unit = 256 in fixed-point (1 << 8)
 //* - 0.5 units = 128 in fixed-point
 //* - 0.25 units = 64 in fixed-point
 //*
 //* Benefits in game development:
 //* - Deterministic calculations (no floating-point precision issues)
 //* - Faster on some platforms (especially embedded/mobile)
 //* - Consistent behavior across different hardware
 //* - Better for networked games (same results on all machines)
 //

class FixedPoint32 {
public:

    static constexpr int32_t FRACTIONAL_BITS = 8;
    static constexpr int32_t SCALE_FACTOR = 1 << FRACTIONAL_BITS; // 256
    static constexpr int32_t FRACTIONAL_MASK = SCALE_FACTOR - 1;  // 255

private:
    int32_t m_value; // Internal representation: integer part + fractional part

public:

    constexpr FixedPoint32() : m_value(0) {}

    constexpr explicit FixedPoint32(int32_t integer_value)
        : m_value(integer_value << FRACTIONAL_BITS) 
    {
        
    }


    explicit FixedPoint32(float float_value)
        : m_value(static_cast<int32_t>(float_value* SCALE_FACTOR + 0.5f)) 
    {
       
    }

    explicit FixedPoint32(double double_value)
        : m_value(static_cast<int32_t>(double_value* SCALE_FACTOR + 0.5)) 
    {
    }



    [[nodiscard]] float toFloat() const {
        return static_cast<float>(m_value) / SCALE_FACTOR;
        // Example: value=1280 -> 1280/256 = 5.0f
    }

    // Convert to double
    [[nodiscard]] double toDouble() const {
        return static_cast<double>(m_value) / SCALE_FACTOR;
    }

    // Get integer part (truncate fractional part)
    [[nodiscard]] constexpr int32_t toInt() const {
        return m_value >> FRACTIONAL_BITS; // Right shift = divide by SCALE_FACTOR
        // Example: value=1344 -> 1344>>8 = 5 (fractional part 64/256=0.25 is lost)
    }

    // Get fractional part as 0-255 range
    [[nodiscard]] constexpr int32_t getFractionalPart() const {
        return m_value & FRACTIONAL_MASK; // Keep only lower 8 bits
        // Example: value=1344 -> 1344 & 255 = 64 (represents 0.25)
    }

    // Get raw internal value (for debugging/advanced use)
    [[nodiscard]] constexpr int32_t getRawValue() const { return m_value; }

    // ===== ARITHMETIC OPERATORS =====

    // Addition - direct integer addition works because both operands have same scale
    constexpr FixedPoint32 operator+(const FixedPoint32& other) const {
        return fromRaw(m_value + other.m_value);
    }

    // Subtraction
    constexpr FixedPoint32 operator-(const FixedPoint32& other) const {
        return fromRaw(m_value - other.m_value);
    }

    // Multiplication - multiply then shift right to maintain scale
    constexpr FixedPoint32 operator*(const FixedPoint32& other) const {
        int64_t result = static_cast<int64_t>(m_value) * other.m_value;
        return fromRaw(static_cast<int32_t>(result >> FRACTIONAL_BITS));
        // Example: 2.5 * 3.0 = (640 * 768) >> 8 = 491520 >> 8 = 1920 = 7.5
    }

    // Division - shift left then divide to maintain scale
    constexpr FixedPoint32 operator/(const FixedPoint32& other) const {
        int64_t result = (static_cast<int64_t>(m_value) << FRACTIONAL_BITS) / other.m_value;
        return fromRaw(static_cast<int32_t>(result));
        // Example: 7.5 / 2.5 = (1920 << 8) / 640 = 491520 / 640 = 768 = 3.0
    }

    // ===== ASSIGNMENT OPERATORS =====

    constexpr FixedPoint32& operator+=(const FixedPoint32& other) {
        m_value += other.m_value;
        return *this;
    }

    constexpr FixedPoint32& operator-=(const FixedPoint32& other) {
        m_value -= other.m_value;
        return *this;
    }

    constexpr FixedPoint32& operator*=(const FixedPoint32& other) {
        *this = *this * other;
        return *this;
    }

    constexpr FixedPoint32& operator/=(const FixedPoint32& other) {
        *this = *this / other;
        return *this;
    }

    // ===== COMPARISON OPERATORS =====

    constexpr bool operator==(const FixedPoint32& other) const {
        return m_value == other.m_value;
    }

    constexpr bool operator!=(const FixedPoint32& other) const {
        return m_value != other.m_value;
    }

    constexpr bool operator<(const FixedPoint32& other) const {
        return m_value < other.m_value;
    }

    constexpr bool operator<=(const FixedPoint32& other) const {
        return m_value <= other.m_value;
    }

    constexpr bool operator>(const FixedPoint32& other) const {
        return m_value > other.m_value;
    }

    constexpr bool operator>=(const FixedPoint32& other) const {
        return m_value >= other.m_value;
    }

    // ===== UTILITY FUNCTIONS =====

    // Absolute value
    [[nodiscard]] constexpr FixedPoint32 abs() const {
        return fromRaw(m_value < 0 ? -m_value : m_value);
    }

    // Create from raw internal value (for internal use)
    [[nodiscard]] static constexpr FixedPoint32 fromRaw(int32_t raw_value) {
        FixedPoint32 result;
        result.m_value = raw_value;
        return result;
    }

    // Useful constants
    static constexpr FixedPoint32 ZERO() { return FixedPoint32(0); }
    static constexpr FixedPoint32 ONE() { return FixedPoint32(1); }
    static constexpr FixedPoint32 HALF() { return fromRaw(SCALE_FACTOR / 2); }

    // Fast integer multiplication (when one operand is integer)
    [[nodiscard]] constexpr FixedPoint32 multiplyByInt(int32_t integer) const {
        return fromRaw(m_value * integer);
    }
};

// Type aliases for convenience
using Fixed = FixedPoint32;
using FixedPoint = FixedPoint32;

// ===================================
// FIXED-POINT MATH UTILITIES
// ===================================

namespace FixedMath {
    // Convert degrees to fixed-point radians (approximately)
    [[nodiscard]] constexpr FixedPoint degreesToRadians(FixedPoint degrees) {
        // PI/180 ≈ 0.017453 ≈ 4.476 in fixed-point (with 8 fractional bits)
        return degrees * FixedPoint::fromRaw(4);
    }

    // Lerp (linear interpolation) between two fixed-point values
    [[nodiscard]] constexpr FixedPoint lerp(FixedPoint a, FixedPoint b, FixedPoint t) {
        return a + (b - a) * t;
    }

    // Clamp fixed-point value between min and max
    [[nodiscard]] constexpr FixedPoint clamp(FixedPoint value, FixedPoint min_val, FixedPoint max_val) {
        if (value < min_val) return min_val;
        if (value > max_val) return max_val;
        return value;
    }

    // Distance between two points (simplified - no sqrt for performance)
    [[nodiscard]] constexpr FixedPoint distanceSquared(FixedPoint x1, FixedPoint y1, FixedPoint x2, FixedPoint y2) {
        FixedPoint dx = x2 - x1;
        FixedPoint dy = y2 - y1;
        return dx * dx + dy * dy;
    }
}