#ifndef FOOD_H
#define FOOD_H

#include "MenuItem.h"

class Food : public MenuItem {
private:
    std::string spicyLevel;
    bool isVegetarian;

public:
    Food(int id, const std::string& name, double price, const std::string& spicyLevel, bool isVegetarian);

    void display() const override;
    std::string toString() const override;

    std::string getSpicyLevel() const;
    bool getIsVegetarian() const;
};

#endif // FOOD_H
