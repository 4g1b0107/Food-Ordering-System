#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include <vector>
#include <string>
#include "MenuItem.h"

class MenuManager {
private:
    std::vector<MenuItem*> menuItems;

public:
    MenuManager() = default;
    ~MenuManager();

    // Prevent copying to avoid double deletion of pointers
    MenuManager(const MenuManager&) = delete;
    MenuManager& operator=(const MenuManager&) = delete;

    bool loadMenuFromFile(const std::string& filename);
    void displayMenu() const;
    MenuItem* findItemById(int id) const;
    const std::vector<MenuItem*>& getMenuItems() const;
};

#endif // MENUMANAGER_H
