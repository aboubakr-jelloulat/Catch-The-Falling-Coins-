// ===================================
// FILE: Source/main.cpp
// Main Entry Point
// ===================================
#include "../Headers/GameCore.h"
#include <iostream>

/**
 * MAIN ENTRY POINT
 * Demonstrates complete fixed-point arithmetic game
 */
int main() {
    std::cout << "=== CATCH THE COINS - FIXED-POINT ARITHMETIC DEMO ===" << std::endl;
    std::cout << "This game demonstrates:" << std::endl;
    std::cout << "- Fixed-point arithmetic with 8 fractional bits" << std::endl;
    std::cout << "- Clean Architecture principles" << std::endl;
    std::cout << "- Design patterns (Singleton, Factory, Observer)" << std::endl;
    std::cout << "- Bit shifting for fixed-point operations" << std::endl;
    std::cout << std::endl;

    // Demonstrate fixed-point concepts before starting game
    FixedPointDemo::showPrecisionComparison();
    FixedPointDemo::demonstrateBitShifting();
    FixedPointDemo::conversionExamples();

    std::cout << "Starting game..." << std::endl;
    std::cout << "Controls: A/D or Left/Right arrows to move" << std::endl;
    std::cout << "ESC to quit" << std::endl;

    try {
        // Get singleton instance and run game
        GameManager& game = GameManager::getInstance();

        if (!game.initialize()) {
            std::cerr << "Failed to initialize game!" << std::endl;
            return -1;
        }

        game.run(); // Main game loop with fixed-point physics
        game.shutdown();

        GameManager::destroyInstance();

    }
    catch (const std::exception& e) {
        std::cerr << "Game error: " << e.what() << std::endl;
        return -1;
    }

    std::cout << "Game ended. Thank you for playing!" << std::endl;
    return 0;
}