#ifndef DRINK_H
#define DRINK_H

#include "MenuItem.h"

class Drink : public MenuItem {
private:
    std::string size; // "M" or "L"
    bool canIce;      // Whether ice level is customizable

public:
    Drink(int id, const std::string& name, double price, const std::string& size, bool canIce);

    void display() const override;
    std::string toString() const override;

    std::string getSize() const;
    bool getCanIce() const;
};

#endif // DRINK_H
