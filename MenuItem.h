#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>
#include <iostream>

class MenuItem {
protected:
    int id;
    std::string name;
    double price;
    std::string type; // "Food" or "Drink"

public:
    MenuItem(int id, const std::string& name, double price, const std::string& type);
    virtual ~MenuItem() = default;

    virtual void display() const = 0;
    virtual std::string toString() const = 0;

    int getId() const;
    std::string getName() const;
    double getPrice() const;
    std::string getType() const;
};

#endif // MENUITEM_H
