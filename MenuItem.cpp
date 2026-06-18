#include "MenuItem.h"

MenuItem::MenuItem(int id, const std::string& name, double price, const std::string& type)
    : id(id), name(name), price(price), type(type) {}

int MenuItem::getId() const {
    return id;
}

std::string MenuItem::getName() const {
    return name;
}

double MenuItem::getPrice() const {
    return price;
}

std::string MenuItem::getType() const {
    return type;
}
