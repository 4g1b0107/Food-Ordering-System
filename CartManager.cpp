#include "CartManager.h"
#include <iostream>
#include <iomanip>

CartManager::CartManager(const MenuManager& menu) : menuManager(menu) {}

void CartManager::addToCart(int itemId, int quantity, const std::string& note) {
    if (quantity <= 0) return;
    cartItems[itemId] += quantity;
    if (!note.empty()) {
        if (!cartNotes[itemId].empty()) {
            // If there's an existing note, append or overwrite. We overwrite/append.
            cartNotes[itemId] = note;
        } else {
            cartNotes[itemId] = note;
        }
    }
}

void CartManager::updateQuantity(int itemId, int quantity) {
    if (quantity <= 0) {
        removeFromCart(itemId);
    } else {
        cartItems[itemId] = quantity;
    }
}

void CartManager::removeFromCart(int itemId) {
    cartItems.erase(itemId);
    cartNotes.erase(itemId);
}

void CartManager::displayCart() const {
    if (cartItems.empty()) {
        std::cout << "\n您的購物車是空的！\n";
        return;
    }

    std::cout << "\n====================== 購物車明細 ======================\n";
    std::cout << std::left 
              << std::setw(8) << "商品ID" 
              << std::setw(18) << "品名" 
              << std::setw(8) << "單價" 
              << std::setw(8) << "數量" 
              << std::setw(10) << "小計" 
              << "備註" << std::endl;
    std::cout << "--------------------------------------------------------\n";
    
    double total = 0;
    for (const auto& pair : cartItems) {
        int itemId = pair.first;
        int quantity = pair.second;
        MenuItem* item = menuManager.findItemById(itemId);
        
        if (item) {
            double subtotal = item->getPrice() * quantity;
            total += subtotal;
            
            std::string note = "";
            auto it = cartNotes.find(itemId);
            if (it != cartNotes.end()) {
                note = it->second;
            }

            std::cout << std::left 
                      << std::setw(8) << itemId 
                      << std::setw(18) << item->getName() 
                      << "$" << std::setw(7) << item->getPrice() 
                      << std::setw(8) << quantity 
                      << "$" << std::setw(9) << subtotal 
                      << note << std::endl;
        }
    }
    std::cout << "--------------------------------------------------------\n";
    std::cout << std::right << std::setw(40) << "總金額：$" << total << "\n";
    std::cout << "========================================================\n";
}

double CartManager::calculateTotal() const {
    double total = 0;
    for (const auto& pair : cartItems) {
        int itemId = pair.first;
        int quantity = pair.second;
        MenuItem* item = menuManager.findItemById(itemId);
        if (item) {
            total += item->getPrice() * quantity;
        }
    }
    return total;
}

const std::map<int, int>& CartManager::getCartItems() const {
    return cartItems;
}

const std::map<int, std::string>& CartManager::getCartNotes() const {
    return cartNotes;
}

void CartManager::clearCart() {
    cartItems.clear();
    cartNotes.clear();
}

bool CartManager::isEmpty() const {
    return cartItems.empty();
}
