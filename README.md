# C++ 個人財務管理系統 (Personal Finance Tracker) v2.0

這是一個使用現代 C++ 語言開發的控制台個人財務管理系統，用於記錄收支、分類統計支出，並產出文字統計圖表。

本版本特別實作了 **Windows 控制台 UTF-8 編碼設定（解決中文亂碼）**，以及 **鍵盤上下鍵移動與反白選取的互動選單 (TUI)**。

---

## 1. 編譯指引 (Compilation Guidelines)

本專案可以直接使用 `g++` 命令進行編譯。請確保您的系統中已安裝編譯器（如 GCC 6.3.0 或以上版本）。

### 編譯命令
開啟終端機（CMD 或 PowerShell），切換到專案根目錄，執行以下命令：
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp src/transaction.cpp src/finance_manager.cpp src/file_helper.cpp -o FinanceTracker.exe
```

---

## 2. 解決 Windows 中文亂碼與 ANSI 支援

在 Windows 平台上，控制台預設採用 CP950 編碼，而程式原始檔採用 UTF-8 編碼，直接輸出會導致中文變成亂碼。

本專案在 `src/main.cpp` 的 `setupConsole()` 函式中做了解決方案：
1. 使用 Windows API：`SetConsoleOutputCP(65001)` 與 `SetConsoleCP(65001)` 將控制台的輸入與輸出編碼強制切換為 UTF-8。
2. 啟用虛擬終端機處理模式 (`ENABLE_VIRTUAL_TERMINAL_PROCESSING`)，使 Windows 控制台能夠支援 ANSI 逸出字元（用於實現**選單反白**效果）。

這保證了不論在 Windows 7/10/11 的 CMD 還是 PowerShell 中，中文與反白選單皆能完美呈現。

---

## 3. 資料規格格式說明 (Specification Format)

本系統將資料持久化於根目錄下的 `wallet_data.csv`，每次讀寫均採用最新格式，不考慮往回相容。

### 欄位格式設計
* **收入 (Income)**
  - 格式：`Income,[ID],[Date],[Amount],[Note],[Source]`
  - 範例：`Income,1,2026-06-15,50000.0,六月份薪水,薪水`
* **支出 (Expense)**
  - 格式：`Expense,[ID],[Date],[Amount],[Note],[Category],[PaymentMethod]`
  - 範例：`Expense,2,2026-06-16,150.0,午餐吃排骨飯,餐飲,現金`

---

## 4. 解析與序列化機制 (Parsing & Serialization)

* **反序列化 (讀檔載入)**：
  - 啟動時自動調用 `FileHelper::loadTransactions`。
  - 使用 `std::getline` 讀取每行 CSV 資料，並以 `std::stringstream` 對欄位進行拆分。
  - 依據第一個欄位（`Income` 或 `Expense`）動態實體化（`new`）對應的衍生類別，並放入 `std::unique_ptr` 智慧指標，最後將指標加入 `std::vector` 容器。
  - 自動掃描最大 ID，將自動遞增計數器設為 `max_id + 1`，避免 ID 衝突。
* **序列化 (存檔寫入)**：
  - 離開時，系統會調用 `FinanceManager::saveData`。
  - 遍歷所有交易記錄，呼叫多型虛擬函式 `toCsvString()` 轉為符合格式的 CSV 字串並寫入。

---

## 5. 持久化可靠性設計 (Persistence Reliability)

為了防止存檔中途斷電或當機導致檔案毀損，本系統實作了**原子安全寫入機制**：
1. **臨時寫入**：先將資料寫入臨時檔 `wallet_data.csv.tmp`。
2. **安全驗證**：只有在臨時檔成功寫入且順利關閉串流後，才判定資料寫入無誤。
3. **更名覆蓋**：刪除舊有的 `wallet_data.csv`，再將臨時檔 `wallet_data.csv.tmp` 重新命名為 `wallet_data.csv`。

---

## 6. C++ 特性與 TUI 設計

1. **類別繼承與多型 (Polymorphism)**
   - 基底類別 `Transaction` 宣告了虛擬解構子、`virtual void display()` 與 `virtual std::string getType()`。
   - `Income` 與 `Expense` 衍生自 `Transaction`，並各自覆寫了 `display()` 函式以呈現專屬欄位（如來源、分類與付款方式）。
2. **STL 容器與演算法 (STL)**
   - 使用 `std::vector<std::unique_ptr<Transaction>>` 管理動態記憶體。
   - 使用 `std::sort` 搭配自訂 Lambda 進行交易日期與交易金額的雙向排序。
   - 使用 `std::map<std::string, double>` 對支出的 `category` 進行加總，並在終端機輸出動態比例長條圖（ASCII Bar Chart）。
3. **上下鍵鍵盤控制選單**
   - 整合 Windows `<conio.h>` 的 `_getch()` 讀取箭頭按鍵碼。
   - 使用 ANSI 逸出字元 `\033[7m`（反白）與 `\033[0m`（重設）動態顯示當前游標所指項目。
