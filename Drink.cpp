#include "Drink.h"
#include <iomanip>

Drink::Drink(int id, const std::string& name, double price, const std::string& size, bool canIce)
    : MenuItem(id, name, price, "Drink"), size(size), canIce(canIce) {}

void Drink::display() const {
    std::cout << "[飲料] ID: " << std::setw(3) << id 
              << " | 名稱: " << std::setw(16) << std::left << name 
              << " | 價格: $" << std::setw(4) << price
              << " | 規格: " << std::setw(6) << size
              << " | " << (canIce ? "可調冰" : "固定冰")
              << std::right << std::endl;
}

std::string Drink::toString() const {
    return "[飲料] " + name + " (" + size + ")";
}

std::string Drink::getSize() const {
    return size;
}

bool Drink::getCanIce() const {
    return canIce;
}
