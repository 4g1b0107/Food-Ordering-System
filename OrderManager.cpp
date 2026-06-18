#include "OrderManager.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <iomanip>
#include <cstdlib>

bool OrderManager::checkout(const CartManager& cart, const MenuManager& menu, const std::string& filename) {
    if (cart.isEmpty()) {
        std::cout << "購物車為空，無法進行結帳！\n";
        return false;
    }

    std::ofstream file(filename, std::ios::app); // 使用 Append 模式追加
    if (!file.is_open()) {
        std::cerr << "無法開啟或建立訂單檔案: " << filename << std::endl;
        return false;
    }

    int orderId = generateOrderId();
    std::string timeStr = getCurrentTime();
    double total = cart.calculateTotal();

    // 終端機顯示明細
    std::cout << "\n====================== 結帳成功 ======================\n";
    std::cout << "訂單編號: #" << orderId << "\n";
    std::cout << "點餐時間: " << timeStr << "\n";
    std::cout << "------------------------------------------------------\n";

    // 寫入檔案
    file << "==================================================\n";
    file << "訂單編號：#" << orderId << "\n";
    file << "訂單時間：" << timeStr << "\n";
    file << "--------------------------------------------------\n";

    for (const auto& pair : cart.getCartItems()) {
        int itemId = pair.first;
        int quantity = pair.second;
        MenuItem* item = menu.findItemById(itemId);

        if (item) {
            double subtotal = item->getPrice() * quantity;
            
            std::string note = "";
            const auto& notes = cart.getCartNotes();
            auto it = notes.find(itemId);
            if (it != notes.end()) {
                note = " (" + it->second + ")";
            }

            // 終端機顯示
            std::cout << " - " << std::left << std::setw(24) << (item->getName() + note)
                      << " x " << std::setw(4) << quantity 
                      << "NT$ " << subtotal << "\n";

            // 寫入檔案
            file << " - " << std::left << std::setw(24) << (item->getName() + note)
                 << " x " << std::setw(4) << quantity 
                 << "NT$ " << subtotal << "\n";
        }
    }

    std::cout << "------------------------------------------------------\n";
    std::cout << "總金額：NT$ " << total << "\n";
    std::cout << "您的訂單已成功寫入 " << filename << "\n";
    std::cout << "感謝您的光臨！\n";
    std::cout << "======================================================\n";

    file << "--------------------------------------------------\n";
    file << "總計金額：NT$ " << total << "\n";
    file << "==================================================\n\n";

    file.close();
    return true;
}

std::string OrderManager::getCurrentTime() const {
    std::time_t now = std::time(nullptr);
    char buffer[80];
#if defined(_MSC_VER)
    std::tm ltm;
    localtime_s(&ltm, &now);
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &ltm);
#else
    std::tm* ltm = std::localtime(&now);
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);
#endif
    return std::string(buffer);
}

int OrderManager::generateOrderId() {
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }
    return 10000 + (std::rand() % 90000); // 隨機生成 10000 至 99999 的訂單編號
}
