#include "MenuManager.h"
#include "Food.h"
#include "Drink.h"
#include <fstream>
#include <sstream>
#include <iostream>

MenuManager::~MenuManager() {
    for (auto item : menuItems) {
        delete item;
    }
    menuItems.clear();
}

bool MenuManager::loadMenuFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "無法開啟菜單檔案: " << filename << std::endl;
        return false;
    }

    // Clean up existing items just in case
    for (auto item : menuItems) {
        delete item;
    }
    menuItems.clear();

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string typeStr, idStr, nameStr, priceStr, spec1, spec2;

        if (std::getline(ss, typeStr, '|') &&
            std::getline(ss, idStr, '|') &&
            std::getline(ss, nameStr, '|') &&
            std::getline(ss, priceStr, '|') &&
            std::getline(ss, spec1, '|') &&
            std::getline(ss, spec2, '|')) {
            
            try {
                int id = std::stoi(idStr);
                double price = std::stod(priceStr);

                if (typeStr == "Food") {
                    bool isVeg = (spec2 == "1");
                    menuItems.push_back(new Food(id, nameStr, price, spec1, isVeg));
                } else if (typeStr == "Drink") {
                    bool canIce = (spec2 == "1");
                    menuItems.push_back(new Drink(id, nameStr, price, spec1, canIce));
                }
            } catch (const std::exception& e) {
                std::cerr << "解析行失敗 [" << line << "]: " << e.what() << std::endl;
            }
        }
    }
    file.close();
    return true;
}

void MenuManager::displayMenu() const {
    std::cout << "\n====================== 本店菜單 ======================\n";
    std::cout << "--- [ 食物類 ] ---------------------------------------\n";
    for (const auto item : menuItems) {
        if (item->getType() == "Food") {
            item->display();
        }
    }
    std::cout << "\n--- [ 飲料類 ] ---------------------------------------\n";
    for (const auto item : menuItems) {
        if (item->getType() == "Drink") {
            item->display();
        }
    }
    std::cout << "======================================================\n";
}

MenuItem* MenuManager::findItemById(int id) const {
    for (auto item : menuItems) {
        if (item->getId() == id) {
            return item;
        }
    }
    return nullptr;
}

const std::vector<MenuItem*>& MenuManager::getMenuItems() const {
    return menuItems;
}
