#ifndef ORDERMANAGER_H
#define ORDERMANAGER_H

#include <string>
#include "CartManager.h"
#include "MenuManager.h"

class OrderManager {
public:
    OrderManager() = default;

    bool checkout(const CartManager& cart, const MenuManager& menu, const std::string& filename);

private:
    std::string getCurrentTime() const;
    int generateOrderId();
};

#endif // ORDERMANAGER_H
