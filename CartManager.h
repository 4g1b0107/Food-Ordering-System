#ifndef CARTMANAGER_H
#define CARTMANAGER_H

#include <map>
#include <string>
#include "MenuManager.h"

class CartManager {
private:
    std::map<int, int> cartItems;           // Key: ItemID, Value: Quantity
    std::map<int, std::string> cartNotes;    // Key: ItemID, Value: Customization note
    const MenuManager& menuManager;

public:
    CartManager(const MenuManager& menu);

    void addToCart(int itemId, int quantity, const std::string& note = "");
    void updateQuantity(int itemId, int quantity);
    void removeFromCart(int itemId);
    void displayCart() const;
    double calculateTotal() const;
    const std::map<int, int>& getCartItems() const;
    const std::map<int, std::string>& getCartNotes() const;
    void clearCart();
    bool isEmpty() const;
};

#endif // CARTMANAGER_H
