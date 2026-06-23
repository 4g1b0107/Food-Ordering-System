# 美味速點 - 終端機版線上點餐系統 (C++ 期末專案)

本專案為 C++ 撰寫的線上點餐系統（Food Ordering System），特別針對學術期末專案要求進行設計，完整呈現物件導向設計（OOP）、類別繼承與多型、檔案讀寫持久化存取、STL 標準函式庫之整合，並提供防呆且完整的終端機互動式介面（Command-Line Interface, CLI）。

---

## 🌟 核心設計規格與評分要求對應

### 1. 類別繼承與多型功能 (OOP Inheritance & Polymorphism)

*   **商品繼承體系**：
    *   **基底類別** `MenuItem`：定義商品通用屬性（商品 ID、名稱、單價、商品類型）。
    *   **衍生類別** `Food`（食物類）：繼承自 `MenuItem`，擴充「預設辣度」與「素食/葷食」屬性。
    *   **衍生類別** `Drink`（飲料類）：繼承自 `MenuItem`，擴充「容量規格 (M/L)」與「可調冰/固定冰」屬性。
*   **多型呈現**：
    *   抽象基底類別中的虛擬函式 `display()` 與 `toString()` 宣告為純虛擬函式 (`= 0`)。
    *   在執行期，`MenuManager` 及 `CartManager` 透過基底指標 `MenuItem*` 進行動態綁定（Dynamic Binding），呼叫各自衍生類別的 `display()` 來格式化輸出客製化的商品資訊。

### 2. 檔案讀寫與資料持久化 (File I/O Persistence)

*   **系統採用 `|` 分隔格式**：將資料存入純文字檔案，程式啟動時自動載入，異動時同步寫入：
    *   `menu.txt`：存取所有美味菜單品項（格式：`類別|ID|品名|單價|特色1|特色2`，特色2為二進制旗標：食物為 `1` 素食 / `0` 葷食，飲料為 `1` 可調冰 / `0` 固定冰）。
    *   `orders.txt`：儲存已結帳之歷史訂單。結帳時由 `OrderManager` 以追加（Append）模式即時寫入隨機產生的訂單編號、點餐時間、品項明細及總計金額。

### 3. STL 標準類別庫應用 (STL Integration)

*   `std::vector`：動態儲存 `MenuManager` 中的所有 `MenuItem*`，並在解構子中統一執行 `delete` 以釋放記憶體，避免 Memory Leak。
*   `std::map`：`CartManager` 使用 `std::map<int, int>` 儲存購物車內品項與其數量（Key: Item ID, Value: Quantity），並使用 `std::map<int, std::string>` 儲存客製化甜度冰量或辣度備註。
*   `<iomanip>`：於終端機輸出菜單明細與購物車列表時，使用 `std::setw` 與 `std::left`/`std::right` 進行精準的寬度對齊控制，呈現整齊的表格排版。

### 4. 終端機模擬完整的 UI 操作介面 (Interactive Terminal UI)

*   **防死鎖與防呆設計**：在 `readInt()` 中全面進行防呆處理。當使用者輸入英文、符號或遇到輸入流結束 (EOF) 時，系統能妥善處理，徹底杜絕因非法輸入引起的終端機卡死與無限迴圈問題。
*   **客製化選項提問**：加入商品時會根據品項多型類型（食物或飲料）自動跳出客製化調整。例如：食物類詢問是否自訂辣度；可調冰飲料詢問冰量（去冰/微冰/少冰/正常冰）與甜度（無糖/微糖/半糖/少糖/正常甜）。

---

## 📐 系統類別圖 (Class Diagram)

```mermaid
classDiagram
    direction TB

    %% 基底類別
    class MenuItem {
        <<Abstract>>
        #int id
        #string name
        #double price
        #string type
        +MenuItem(id, name, price, type)
        +~MenuItem() virtual
        +display() void*
        +toString() string*
        +getId() int
        +getName() string
        +getPrice() double
        +getType() string
    }

    %% 衍生類別 - 食物
    class Food {
        -string spicyLevel
        -bool isVegetarian
        +Food(id, name, price, spicyLevel, isVegetarian)
        +display() void
        +toString() string
        +getSpicyLevel() string
        +getIsVegetarian() bool
    }

    %% 衍生類別 - 飲料
    class Drink {
        -string size
        -bool canIce
        +Drink(id, name, price, size, canIce)
        +display() void
        +toString() string
        +getSize() string
        +getCanIce() bool
    }

    %% 菜單管理器
    class MenuManager {
        -vector~MenuItem*~ menuItems
        +MenuManager()
        +~MenuManager()
        +loadMenuFromFile(filename) bool
        +displayMenu() void
        +findItemById(id) MenuItem*
        +getMenuItems() const vector~MenuItem*~&
    }

    %% 購物車管理器
    class CartManager {
        -map~int, int~ cartItems
        -map~int, string~ cartNotes
        -const MenuManager& menuManager
        +CartManager(menu)
        +addToCart(itemId, quantity, note) void
        +updateQuantity(itemId, quantity) void
        +removeFromCart(itemId) void
        +displayCart() void
        +calculateTotal() double
        +getCartItems() map~int, int~&
        +getCartNotes() map~int, string~&
        +clearCart() void
        +isEmpty() bool
    }

    %% 訂單管理器
    class OrderManager {
        +OrderManager()
        +checkout(cart, menu, filename) bool
        -getCurrentTime() string
        -generateOrderId() int
    }

    %% 繼承關係
    MenuItem <|-- Food : 繼承
    MenuItem <|-- Drink : 繼承

    %% 關聯與組合關係
    MenuManager *--> MenuItem : 管理多個
    CartManager --> MenuManager : 引用查詢
    OrderManager ..> CartManager : 結帳處理
    OrderManager ..> MenuManager : 查詢品項資訊
```

---

## 🛠️ 開發與編譯環境

### 編譯指令
本專案支援標準 C++17 以上編譯環境（如 MinGW / GCC）。請於專案目錄下執行以下指令進行編譯：
```bash
g++ -std=c++17 *.cpp -o FoodOrderingSystem.exe
```

### 執行程式
編譯完成後，執行產生的可執行檔即可進入系統：
```bash
./FoodOrderingSystem.exe
```