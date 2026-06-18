# C++ 個人財務管理系統規格說明書 (v2.0)

本文件詳述「個人財務管理系統 (Personal Finance Tracker)」的完整軟體規格、資料結構、檔案持久化格式、例外處理機制以及開發迭代流程。

---

## 1. 系統規格與需求對照表

本專案完全滿足使用者所要求的各項技術指標：

| 技術要求 | 本專案實作方式 |
| :--- | :--- |
| **1. 類別繼承功能** | 實作 `Transaction` (基底) -> `Income`/`Expense` (衍生) 的繼承體系，展示虛擬函式、多型 (Polymorphism) 與動態綁定。 |
| **2. 讀檔與寫檔功能** | 實作 `wallet_data.csv` 格式的解析與序列化。寫入時採用**安全暫存檔覆蓋機制**，確操持久化的可靠性 (Reliability)。 |
| **3. STL 類別庫應用** | 使用 `std::vector` 與 `std::unique_ptr` 管理記憶體；利用 `std::sort` 配合自訂 Lambda 進行日期/金額排序；使用 `std::map` 計算各分類的支出總額與比例。 |
| **4. 終端機 UI 介面** | 模擬完整的**中文互動式 UI 選單**，支援鍵盤 **↑** / **↓** 鍵選擇與 Enter 鍵確認，並透過 ANSI Escape 進行反白標記。 |
| **5. 規格與迭代流程** | 本文件即為完整規格書；使用 `task.md` 與 `implementation_plan.md` 追蹤與控制迭代流程。 |
| **6. 說明文件** | 最終將產出 `README.md`，內含 Windows 解決中文亂碼的編譯指引、CSV 檔案格式規格、序列化解析機制與可靠性設計。 |

---

## 2. 物件導向類別設計

### 2.1 交易記錄 (Transaction) 繼承體系

* **`Transaction` (抽象基底類別)**
  - 屬性：
    - `int id`: 系統自動生成之唯一編號（自動遞增）。
    - `std::string date`: 日期，格式為 `YYYY-MM-DD`。
    - `double amount`: 金額（正實數）。
    - `std::string note`: 備忘錄。
  - 主要介面：
    - `virtual ~Transaction() = default;` (虛擬解構子，防止記憶體洩漏)
    - `virtual std::string getType() = 0;` (取得交易類型，返回 "Income" 或 "Expense")
    - `virtual void display() = 0;` (多型輸出詳細內容)
    - `virtual std::string toCsvString() const = 0;` (多型轉換為 CSV 格式字串)
    - Getter/Setter 函式。

* **`Income` (衍生自 `Transaction`)**
  - 特有屬性：
    - `std::string source`: 收入來源（例如：薪水、投資回報、零用錢）。
  - 多型實作：
    - `getType()` 回傳 `"Income"`。
    - `display()` 格式化輸出 ID、日期、金額、來源與備忘錄。
    - `toCsvString()` 回傳 `"Income,id,date,amount,note,source"`。

* **`Expense` (衍生自 `Transaction`)**
  - 特有屬性：
    - `std::string category`: 分類（例如：餐飲、交通、娛樂）。
    - `std::string paymentMethod`: 付款方式（例如：現金、信用卡、行動支付）。
  - 多型實作：
    - `getType()` 回傳 `"Expense"`。
    - `display()` 格式化輸出 ID、日期、金額、分類、付款方式與備忘錄。
    - `toCsvString()` 回傳 `"Expense,id,date,amount,note,category,paymentMethod"`。

---

## 3. 檔案儲存與序列化格式規格

本系統將資料持久化於 `wallet_data.csv`，每次讀寫均採用最新格式。

### 3.1 `wallet_data.csv` 格式說明
每行欄位數依據類型有所不同：
* `Income` (6個欄位)：`Income,[ID],[Date],[Amount],[Note],[Source]`
* `Expense` (7個欄位)：`Expense,[ID],[Date],[Amount],[Note],[Category],[PaymentMethod]`

* 範例：
  ```csv
  Income,1,2026-06-15,50000.0,六月份薪水,薪水
  Expense,2,2026-06-16,150.0,午餐吃排骨飯,餐飲,現金
  Expense,3,2026-06-17,45.0,搭捷運,交通,信用卡
  ```

### 3.2 持久化安全可靠性設計
為防止程式存檔時斷電或崩潰造成檔案損毀，檔案寫入流程如下：
1. 寫入資料至臨時檔案：`wallet_data.csv.tmp`。
2. 檢查臨時檔案是否成功開啟且寫入無誤。
3. 關閉臨時檔案。
4. 刪除舊的 `wallet_data.csv`（若存在）。
5. 將臨時檔案 `wallet_data.csv.tmp` 重新命名為 `wallet_data.csv`。

---

## 4. 鍵盤控制選單與輸入驗證防呆

### 4.1 鍵盤控制互動選單
系統在主選單與子選單中，皆不要求使用者輸入數字，而是使用箭頭鍵進行選取：
1. 進入選單時，輸出所有選項。目前所選的項目最前方帶有 `> `，且整行以反白（Reverse Video ANSI 序列 `\033[7m`）顯示。
2. 透過 Windows `<conio.h>` 的 `_getch()` 讀取按鍵。
3. 偵測到 **↑** 鍵 (上) 或 **↓** 鍵 (下) 時，更新所選索引並重繪畫面。
4. 偵測到 **Enter** 鍵時，執行對應選項。

### 4.2 中文亂碼解決方案
在 Windows 平台上，控制台預設採用 CP950 編碼，而我們的源代碼採用 UTF-8。為確保中文能正確顯示不亂碼，程式啟動時會透過 Windows API 設定控制台字元集：
```cpp
#ifdef _WIN32
#include <windows.h>
SetConsoleOutputCP(65001); // 設定輸出字元集為 UTF-8
SetConsoleCP(65001);       // 設定輸入字元集為 UTF-8
#endif
```

### 4.3 輸入防呆驗證
1. **數值輸入**：
   - 當要求輸入金額時，使用 `std::cin` 讀取並檢查是否失敗。
   - 若使用者輸入英文（如 `abc`）或負數，清除錯誤狀態 `cin.clear()`，忽略該行緩衝區 `cin.ignore()`，並引導使用者重新輸入，絕不讓程式崩潰。
2. **日期輸入**：
   - 限制使用者輸入長度為 10 且格式符合 `YYYY-MM-DD` 的字串。
   - 驗證年份、月份（1-12）、日期（1-31）需在合理範圍，並特別驗證閏年與大小月。
