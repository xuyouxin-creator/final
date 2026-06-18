# C++ 個人財務管理系統 (Personal Finance Tracker) v3.0

這是一個使用現代 C++ 語言開發的控制台個人財務管理系統，具備使用者帳號登入功能，能為每個帳號提供獨立的記帳流水帳，並支援依月份進行財務分組與支出類別比例分析。

本版本特別實作了：
1. **多使用者帳號登入系統**（帳密存檔隔離、密碼雜湊加密、輸入遮罩防護）。
2. **單月收支財務總覽與支出比例分析**（動態月份列表選單、單月 ASCII 長條比例圖）。
3. **Windows 控制台 UTF-8 編碼設定**（解決中文亂碼，並啟用 ANSI 反白控制台 TUI 選單）。

---

## 1. 編譯指引 (Compilation Guidelines)

使用 `g++` 進行編譯，開啟終端機（CMD 或 PowerShell），切換至專案根目錄，執行以下命令：
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp src/transaction.cpp src/finance_manager.cpp src/file_helper.cpp src/user_manager.cpp -o FinanceTracker.exe
```

---

## 2. 帳號系統與資料庫結構 (User System & Files)

當系統啟動時，會自動維護以下資料檔案（均儲存於專案根目錄下）：

### A. 使用者認證檔案 (`users.csv`)
* **用途**：儲存註冊使用者的帳號名稱與密碼的雜湊值。
* **格式**：`[username],[password_hash]`
  * 密碼透過標準 C++ `std::hash` 加鹽雜湊 (Salted Hash) 進行防護，不會以明文形式儲存。
* **密碼輸入防護**：登入或註冊輸入密碼時，控制台會自動以星號 `*` 遮蔽輸入內容，並支援退格鍵 (`Backspace`) 修正。

### B. 個別使用者記帳檔案 (`wallet_data_<username>.csv`)
* **用途**：登入成功後，系統會根據登入帳號載入對應的專屬檔案。
* **數據隔離**：不同使用者登入，只會讀寫屬於自己的流水帳檔案（例如 `wallet_data_alice.csv`），達成完全的資料獨立。

---

## 3. 按月分組統計功能 (Monthly Grouping)

在「財務報表與統計」選單中，除了所有時間的加總，新增了月份篩選：
* **動態月份提取**：系統會自動遍歷該帳號的歷史交易，提取所有日期的年月（格式為 `YYYY-MM`，如 `2026-06`），插入排序容器中，動態形成可選月份選單。
* **單月收支統計**：選擇特定月份後，可加總出該月份的總收入、總支出與淨存額。
* **單月支出比例**：加總該月份各分類支出，並繪製單月專屬的 ASCII 比例長條圖。

---

## 4. 資料規格格式說明 (Specification Format)

### `wallet_data_<username>.csv` 格式：
* **收入 (Income)**
  - 格式：`Income,[ID],[Date],[Amount],[Note],[Source]`
  - 範例：`Income,1,2026-06-15,50000.0,六月份薪水,薪水`
* **支出 (Expense)**
  - 格式：`Expense,[ID],[Date],[Amount],[Note],[Category],[PaymentMethod]`
  - 範例：`Expense,2,2026-06-16,150.0,午餐吃排骨飯,餐飲,現金`

---

## 5. 持久化可靠性設計 (Persistence Reliability)

系統每次存檔皆使用**原子寫入機制**：
1. **臨時寫入**：先將資料寫入臨時檔 `*.csv.tmp`。
2. **安全驗證**：只有在臨時檔成功寫入且順利關閉串流後，才判定資料寫入無誤。
3. **更名覆蓋**：刪除舊有的檔案，再將臨時檔 `*.csv.tmp` 重新命名為目標檔案。這確保了在檔案寫入過程中遭遇斷電或異常時，資料絕不毀損。
