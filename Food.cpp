#include "Food.h"
#include <iomanip>

Food::Food(int id, const std::string& name, double price, const std::string& spicyLevel, bool isVegetarian)
    : MenuItem(id, name, price, "Food"), spicyLevel(spicyLevel), isVegetarian(isVegetarian) {}

void Food::display() const {
    std::cout << "[食物] ID: " << std::setw(3) << id 
              << " | 名稱: " << std::setw(16) << std::left << name 
              << " | 價格: $" << std::setw(4) << price
              << " | 辣度: " << std::setw(6) << spicyLevel
              << " | " << (isVegetarian ? "素食" : "葷食")
              << std::right << std::endl;
}

std::string Food::toString() const {
    return "[食物] " + name + " (" + spicyLevel + ", " + (isVegetarian ? "素食" : "葷食") + ")";
}

std::string Food::getSpicyLevel() const {
    return spicyLevel;
}

bool Food::getIsVegetarian() const {
    return isVegetarian;
}
