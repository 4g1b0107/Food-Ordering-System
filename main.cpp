#include <iostream>
#include <limits>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "MenuManager.h"
#include "CartManager.h"
#include "OrderManager.h"
#include "Food.h"
#include "Drink.h"

// Helper function to safe-read an integer
int readInt(const std::string& prompt, int minVal = std::numeric_limits<int>::min(), int maxVal = std::numeric_limits<int>::max()) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= minVal && value <= maxVal) {
                // Consume remaining newline to avoid issue with subsequent inputs
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            } else {
                std::cout << "輸入數值超出範圍 (" << minVal << " ~ " << maxVal << ")，請重新輸入。\n";
            }
        } else {
            if (std::cin.eof()) {
                std::cout << "\n偵測到輸入結束 (EOF)，程式即將終止。\n";
                std::exit(0);
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "輸入無效，請輸入數字！\n";
        }
    }
}

void showHeader(const std::string& title) {
    std::cout << "\n=============================================\n";
    std::cout << "        " << title << "\n";
    std::cout << "=============================================\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // 設定控制台輸出為 UTF-8 避免中文亂碼
#endif
    
    MenuManager menu;
    if (!menu.loadMenuFromFile("menu.txt")) {
        std::cerr << "錯誤: 無法載入菜單！請確認 menu.txt 檔案是否存在且格式正確。\n";
        std::cout << "請按 Enter 鍵結束程式...";
        std::cin.get();
        return 1;
    }

    CartManager cart(menu);
    OrderManager orderManager;

    while (true) {
        showHeader("美味速點 - 線上點餐系統");
        std::cout << "  1. 瀏覽美味菜單\n";
        std::cout << "  2. 新增商品至購物車\n";
        std::cout << "  3. 查看與修改購物車\n";
        std::cout << "  4. 送出訂單並結帳\n";
        std::cout << "  5. 離開系統\n";
        std::cout << "---------------------------------------------\n";
        
        int choice = readInt("請輸入功能選擇 (1-5): ", 1, 5);

        if (choice == 5) {
            std::cout << "\n感謝您使用本點餐系統，祝您用餐愉快！再見！\n";
            break;
        }

        switch (choice) {
            case 1: {
                menu.displayMenu();
                std::cout << "\n輸入任意數字回主選單：";
                int temp;
                if (!(std::cin >> temp)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                break;
            }
            case 2: {
                menu.displayMenu();
                int itemId = readInt("請輸入要點購的商品 ID (或輸入 0 取消): ");
                if (itemId == 0) break;

                MenuItem* item = menu.findItemById(itemId);
                if (!item) {
                    std::cout << "找不到此商品 ID，請重新確認菜單。\n";
                    break;
                }

                int quantity = readInt("請輸入點購數量: ", 1, 99);
                std::string note = "";

                // Polymorphism check to customize order based on subclass type
                Food* food = dynamic_cast<Food*>(item);
                Drink* drink = dynamic_cast<Drink*>(item);

                if (food) {
                    std::cout << "\n>>> [客製化食品選項] <<<\n";
                    std::cout << "本品項預設辣度為: " << food->getSpicyLevel() << "\n";
                    std::cout << "是否需要調整辣度? [1] 預設 [2] 自訂\n";
                    int spiceOpt = readInt("請選擇 (1-2): ", 1, 2);
                    if (spiceOpt == 2) {
                        std::cout << "請選擇辣度: [1] 不辣 [2] 微辣 [3] 小辣 [4] 中辣 [5] 大辣\n";
                        int spiceChoice = readInt("請選擇 (1-5): ", 1, 5);
                        std::string spiceStr[] = {"不辣", "微辣", "小辣", "中辣", "大辣"};
                        note = spiceStr[spiceChoice - 1];
                    } else {
                        note = food->getSpicyLevel();
                    }
                } else if (drink) {
                    std::cout << "\n>>> [客製化飲料選項] <<<\n";
                    if (drink->getCanIce()) {
                        std::cout << "請選擇冰量: [1] 去冰 [2] 微冰 [3] 少冰 [4] 正常冰\n";
                        int iceChoice = readInt("請選擇 (1-4): ", 1, 4);
                        std::string iceStr[] = {"去冰", "微冰", "少冰", "正常冰"};
                        note += iceStr[iceChoice - 1];
                    } else {
                        note += "固定冰";
                    }

                    std::cout << "請選擇甜度: [1] 無糖 [2] 微糖 [3] 半糖 [4] 少糖 [5] 正常甜\n";
                    int sweetChoice = readInt("請選擇 (1-5): ", 1, 5);
                    std::string sweetStr[] = {"無糖", "微糖", "半糖", "少糖", "正常甜"};
                    note += "/" + sweetStr[sweetChoice - 1];
                }

                cart.addToCart(itemId, quantity, note);
                std::cout << "\n成功將 " << item->getName() << " x " << quantity << " (" << (note.empty() ? "無特殊客製" : note) << ") 加入購物車！\n";
                break;
            }
            case 3: {
                while (true) {
                    cart.displayCart();
                    if (cart.isEmpty()) break;

                    std::cout << "1. 修改商品數量\n";
                    std::cout << "2. 刪除商品品項\n";
                    std::cout << "3. 返回主選單\n";
                    std::cout << "---------------------------------------------\n";
                    int cartOpt = readInt("請選擇操作 (1-3): ", 1, 3);
                    
                    if (cartOpt == 3) break;

                    int targetId = readInt("請輸入商品 ID: ");
                    if (cart.getCartItems().find(targetId) == cart.getCartItems().end()) {
                        std::cout << "該商品不在您的購物車中。\n";
                        continue;
                    }

                    if (cartOpt == 1) {
                        int newQty = readInt("請輸入新的數量 (輸入 0 則刪除): ", 0, 99);
                        cart.updateQuantity(targetId, newQty);
                        std::cout << "已更新數量。\n";
                    } else if (cartOpt == 2) {
                        cart.removeFromCart(targetId);
                        std::cout << "已將商品自購物車中移除。\n";
                    }
                }
                break;
            }
            case 4: {
                cart.displayCart();
                if (cart.isEmpty()) break;

                std::cout << "確定要結帳嗎？ [1] 確定結帳 [2] 返回修改\n";
                int checkoutOpt = readInt("請輸入選擇 (1-2): ", 1, 2);

                if (checkoutOpt == 1) {
                    if (orderManager.checkout(cart, menu, "orders.txt")) {
                        cart.clearCart(); // Checkout successful, empty the cart
                    }
                }
                break;
            }
        }
    }

    return 0;
}
