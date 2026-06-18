#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <memory>
#include <map>
#include <set>
#include <conio.h>
#include "finance_manager.h"
#include "user_manager.h"

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
void setupConsole() {
    // Set console code page to UTF-8 to prevent garbled Chinese characters
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    // Enable virtual terminal processing for ANSI escape sequences (highlighting)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
}
#else
void setupConsole() {}
#endif

// Clear std::cin fail state and buffer
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double readDouble(const std::string& prompt, double minVal) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (val >= minVal) {
                return val;
            }
        }
        std::cout << "❌ 輸入錯誤！請輸入大於或等於 " << minVal << " 的數值。\n";
        clearInput();
    }
}

std::string readString(const std::string& prompt, bool allowEmpty = false) {
    std::string val;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, val);
        if (allowEmpty || !val.empty()) {
            return val;
        }
        std::cout << "❌ 輸入內容不可為空，請重新輸入。\n";
    }
}

// Read password with masking (*)
std::string readPassword(const std::string& prompt) {
    std::cout << prompt;
    std::string password;
    char ch;
    while (true) {
        ch = _getch();
        if (ch == 13 || ch == 10) { // Enter key
            std::cout << std::endl;
            break;
        } else if (ch == 8) { // Backspace key
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b"; // Erase character on terminal
            }
        } else if (ch >= 32 && ch <= 126) { // Printable chars
            password.push_back(ch);
            std::cout << "*";
        }
    }
    return password;
}

bool isValidDate(const std::string& dateStr) {
    if (dateStr.length() != 10) return false;
    if (dateStr[4] != '-' || dateStr[7] != '-') return false;
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(dateStr[i])) return false;
    }
    int year = std::stoi(dateStr.substr(0, 4));
    int month = std::stoi(dateStr.substr(5, 2));
    int day = std::stoi(dateStr.substr(8, 2));

    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    
    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (isLeap) daysInMonth[1] = 29;
    }
    if (day < 1 || day > daysInMonth[month - 1]) return false;

    return true;
}

std::string readDate(const std::string& prompt) {
    std::string date;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, date);
        if (isValidDate(date)) {
            return date;
        }
        std::cout << "❌ 日期格式錯誤！請使用 YYYY-MM-DD 格式 (例如: 2026-06-18)。\n";
    }
}

// Arrow-key menu selection utility
int getMenuSelection(const std::vector<std::string>& menuOptions, const std::string& title) {
    int selected = 0;
    int numOptions = static_cast<int>(menuOptions.size());
    
    while (true) {
        std::cout << "\033[H\033[J"; // Clear screen
        std::cout << "==================================================\n";
        std::cout << "         " << title << "\n";
        std::cout << "==================================================\n";
        for (int i = 0; i < numOptions; ++i) {
            if (i == selected) {
                // Reverse highlighted text
                std::cout << "  \033[7m> " << menuOptions[i] << " \033[0m\n";
            } else {
                std::cout << "    " << menuOptions[i] << "\n";
            }
        }
        std::cout << "==================================================\n";
        std::cout << "(請使用 ↑ / ↓ 鍵移動，Enter 鍵確認選擇)\n";

        int ch = _getch();
        if (ch == 224 || ch == 0) { // Arrow key prefix
            int spec = _getch();
            if (spec == 72) { // Up arrow
                selected--;
                if (selected < 0) selected = numOptions - 1;
            } else if (spec == 80) { // Down arrow
                selected++;
                if (selected >= numOptions) selected = 0;
            }
        } else if (ch == 13 || ch == 10) { // Enter key
            return selected;
        }
    }
}

void handleViewAllTransactions(const FinanceManager& manager) {
    std::cout << "\033[H\033[J";
    std::cout << "==================================================\n";
    std::cout << "               所有歷史流水帳記錄\n";
    std::cout << "==================================================\n";
    const auto& list = manager.getTransactions();
    if (list.empty()) {
        std::cout << "目前沒有任何帳目記錄。\n";
    } else {
        for (const auto& tx : list) {
            tx->display();
        }
    }
    std::cout << "==================================================\n";
    std::cout << "\n按任意鍵返回選單...";
    _getch();
}

void handleAddIncome(FinanceManager& manager) {
    std::cout << "\033[H\033[J";
    std::cout << "==================================================\n";
    std::cout << "               新增收入項目\n";
    std::cout << "==================================================\n";
    std::string date = readDate("請輸入交易日期 [YYYY-MM-DD]: ");
    double amount = readDouble("請輸入收入金額: ", 0.01);
    std::string source = readString("請輸入收入來源 (如：薪水、投資、零用錢): ");
    std::string note = readString("請輸入備忘錄 (選填): ", true);

    manager.addTransaction(std::make_unique<Income>(0, date, amount, note, source));
    std::cout << "\n✅ 收入記錄新增成功！\n";
    std::cout << "\n按任意鍵返回選單...";
    _getch();
}

void handleAddExpense(FinanceManager& manager) {
    std::cout << "\033[H\033[J";
    std::cout << "==================================================\n";
    std::cout << "               新增支出項目\n";
    std::cout << "==================================================\n";
    std::string date = readDate("請輸入交易日期 [YYYY-MM-DD]: ");
    double amount = readDouble("請輸入支出金額: ", 0.01);
    std::string category = readString("請輸入支出分類 (如：餐飲、交通、娛樂): ");
    std::string paymentMethod = readString("請輸入付款方式 (如：現金、信用卡、行動支付): ");
    std::string note = readString("請輸入備忘錄 (選填): ", true);

    manager.addTransaction(std::make_unique<Expense>(0, date, amount, note, category, paymentMethod));
    std::cout << "\n✅ 支出記錄新增成功！\n";
    std::cout << "\n按任意鍵返回選單...";
    _getch();
}

void handleDeleteTransaction(FinanceManager& manager) {
    std::cout << "\033[H\033[J";
    std::cout << "==================================================\n";
    std::cout << "               刪除帳目記錄\n";
    std::cout << "==================================================\n";
    const auto& list = manager.getTransactions();
    if (list.empty()) {
        std::cout << "目前無任何交易記錄。\n";
        std::cout << "\n按任意鍵返回選單...";
        _getch();
        return;
    }
    
    for (const auto& tx : list) {
        tx->display();
    }
    std::cout << "--------------------------------------------------\n";
    
    int id;
    while (true) {
        std::cout << "請輸入欲刪除項目的編號 (ID) [輸入 0 取消]: ";
        if (std::cin >> id) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (id == 0) return;
            if (manager.deleteTransactionById(id)) {
                std::cout << "✅ 項目刪除成功！\n";
                break;
            } else {
                std::cout << "❌ 找不到編號為 " << id << " 的項目，請重新輸入。\n";
            }
        } else {
            std::cout << "❌ 無效輸入，請輸入一個整數編號。\n";
            clearInput();
        }
    }
    std::cout << "\n按任意鍵返回選單...";
    _getch();
}

void handleSortMenu(FinanceManager& manager) {
    std::vector<std::string> sortOptions = {
        "按金額大小 (由小到大)",
        "按金額大小 (由大到小)",
        "按日期先後 (由舊到新)",
        "按日期先後 (由新到舊)",
        "返回上一頁"
    };

    while (true) {
        int choice = getMenuSelection(sortOptions, "帳目記錄排序設定");
        if (choice == 0) {
            manager.sortTransactionsByAmount(true);
            std::cout << "\n✅ 已成功按金額由小到大排序。\n";
            std::cout << "\n按任意鍵返回選單...";
            _getch();
            break;
        } else if (choice == 1) {
            manager.sortTransactionsByAmount(false);
            std::cout << "\n✅ 已成功按金額由大到小排序。\n";
            std::cout << "\n按任意鍵返回選單...";
            _getch();
            break;
        } else if (choice == 2) {
            manager.sortTransactionsByDate(true);
            std::cout << "\n✅ 已成功按日期由舊到新排序。\n";
            std::cout << "\n按任意鍵返回選單...";
            _getch();
            break;
        } else if (choice == 3) {
            manager.sortTransactionsByDate(false);
            std::cout << "\n✅ 已成功按日期由新到舊排序。\n";
            std::cout << "\n按任意鍵返回選單...";
            _getch();
            break;
        } else {
            break;
        }
    }
}

void handleTransactionSubmenu(FinanceManager& manager) {
    std::vector<std::string> options = {
        "查看所有交易紀錄",
        "新增收入項目",
        "新增支出項目",
        "刪除特定帳目",
        "排序帳目記錄",
        "返回主選單"
    };

    while (true) {
        int choice = getMenuSelection(options, "帳目管理選單 (TUI)");
        if (choice == 0) {
            handleViewAllTransactions(manager);
        } else if (choice == 1) {
            handleAddIncome(manager);
        } else if (choice == 2) {
            handleAddExpense(manager);
        } else if (choice == 3) {
            handleDeleteTransaction(manager);
        } else if (choice == 4) {
            handleSortMenu(manager);
        } else {
            break;
        }
    }
}

void handleCashFlowReport(const FinanceManager& manager) {
    std::cout << "\033[H\033[J";
    std::cout << "==================================================\n";
    std::cout << "               收支財務總覽 (所有時間)\n";
    std::cout << "==================================================\n";
    double income = manager.getTotalIncome();
    double expense = manager.getTotalExpense();
    double net = manager.getNetFlow();

    std::cout << "  總收入金額:   $" << std::fixed << std::setprecision(2) << income << "\n";
    std::cout << "  總支出金額:   $" << std::fixed << std::setprecision(2) << expense << "\n";
    std::cout << "  ------------------------------------------------\n";
    if (net >= 0) {
        std::cout << "  當前總資產(淨存額):  +$" << std::fixed << std::setprecision(2) << net << " (盈餘)\n";
    } else {
        std::cout << "  當前總資產(淨存額):  -$" << std::fixed << std::setprecision(2) << -net << " (透支！)\n";
    }
    std::cout << "==================================================\n";
    std::cout << "\n按任意鍵返回選單...";
    _getch();
}

void handleMonthlyCashFlowReport(const FinanceManager& manager) {
    std::vector<std::string> months = manager.getAvailableMonths();
    if (months.empty()) {
        std::cout << "\033[H\033[J";
        std::cout << "==================================================\n";
        std::cout << "               按月份查看收支總覽\n";
        std::cout << "==================================================\n";
        std::cout << "目前尚無任何交易歷史月份。\n";
        std::cout << "==================================================\n";
        std::cout << "\n按任意鍵返回...";
        _getch();
        return;
    }

    std::vector<std::string> options = months;
    options.push_back("返回上一頁");

    int choice = getMenuSelection(options, "請選擇欲查看收支的月份");
    if (choice >= 0 && choice < static_cast<int>(months.size())) {
        std::string selectedMonth = months[choice];
        double income = manager.getMonthlyIncome(selectedMonth);
        double expense = manager.getMonthlyExpense(selectedMonth);
        double net = income - expense;

        std::cout << "\033[H\033[J";
        std::cout << "==================================================\n";
        std::cout << "             單月收支財務總覽 (" << selectedMonth << ")\n";
        std::cout << "==================================================\n";
        std::cout << "  該月總收入:   $" << std::fixed << std::setprecision(2) << income << "\n";
        std::cout << "  該月總支出:   $" << std::fixed << std::setprecision(2) << expense << "\n";
        std::cout << "  ------------------------------------------------\n";
        if (net >= 0) {
            std::cout << "  單月淨存額:   +$" << std::fixed << std::setprecision(2) << net << " (盈餘)\n";
        } else {
            std::cout << "  單月淨存額:   -$" << std::fixed << std::setprecision(2) << -net << " (透支！)\n";
        }
        std::cout << "==================================================\n";
        std::cout << "\n按任意鍵返回選單...";
        _getch();
    }
}

void handleExpensesByCategoryReport(const FinanceManager& manager) {
    auto categories = manager.getExpensesByCategory();
    double totalExpense = manager.getTotalExpense();
    
    std::cout << "\033[H\033[J";
    std::cout << "==================================================\n";
    std::cout << "               支出類別統計分析 (所有時間)\n";
    std::cout << "==================================================\n";
    if (categories.empty() || totalExpense <= 0) {
        std::cout << "目前無任何支出記錄可供分析。\n";
    } else {
        std::cout << std::left << std::setw(15) << "支出類別" << " | " << std::setw(12) << "總金額" << " | 比例 | 比例圖\n";
        std::cout << "--------------------------------------------------\n";
        for (const auto& pair : categories) {
            double pct = (pair.second / totalExpense) * 100.0;
            int bars = static_cast<int>(pct / 4); // 1 bar per 4%
            std::string barStr(bars, '#');
            std::cout << std::left << std::setw(15) << pair.first << " | "
                      << "$" << std::setw(11) << std::fixed << std::setprecision(2) << pair.second << " | "
                      << std::setw(5) << std::fixed << std::setprecision(1) << pct << "% | "
                      << barStr << "\n";
        }
        std::cout << "--------------------------------------------------\n";
        std::cout << "總支出金額: $" << std::fixed << std::setprecision(2) << totalExpense << "\n";
    }
    std::cout << "==================================================\n";
    std::cout << "\n按任意鍵返回選單...";
    _getch();
}

void handleMonthlyExpensesByCategoryReport(const FinanceManager& manager) {
    std::vector<std::string> months = manager.getAvailableMonths();
    if (months.empty()) {
        std::cout << "\033[H\033[J";
        std::cout << "==================================================\n";
        std::cout << "             單月支出類別統計分析\n";
        std::cout << "==================================================\n";
        std::cout << "目前尚無任何交易歷史月份。\n";
        std::cout << "==================================================\n";
        std::cout << "\n按任意鍵返回...";
        _getch();
        return;
    }

    std::vector<std::string> options = months;
    options.push_back("返回上一頁");

    int choice = getMenuSelection(options, "請選擇欲查看支出的月份");
    if (choice >= 0 && choice < static_cast<int>(months.size())) {
        std::string selectedMonth = months[choice];
        auto categories = manager.getMonthlyExpensesByCategory(selectedMonth);
        double totalExpense = manager.getMonthlyExpense(selectedMonth);

        std::cout << "\033[H\033[J";
        std::cout << "==================================================\n";
        std::cout << "             單月支出類別統計 (" << selectedMonth << ")\n";
        std::cout << "==================================================\n";
        if (categories.empty() || totalExpense <= 0) {
            std::cout << "該月份沒有任何支出記錄。\n";
        } else {
            std::cout << std::left << std::setw(15) << "支出類別" << " | " << std::setw(12) << "總金額" << " | 比例 | 比例圖\n";
            std::cout << "--------------------------------------------------\n";
            for (const auto& pair : categories) {
                double pct = (pair.second / totalExpense) * 100.0;
                int bars = static_cast<int>(pct / 4); // 1 bar per 4%
                std::string barStr(bars, '#');
                std::cout << std::left << std::setw(15) << pair.first << " | "
                          << "$" << std::setw(11) << std::fixed << std::setprecision(2) << pair.second << " | "
                          << std::setw(5) << std::fixed << std::setprecision(1) << pct << "% | "
                          << barStr << "\n";
            }
            std::cout << "--------------------------------------------------\n";
            std::cout << "該月總支出金額: $" << std::fixed << std::setprecision(2) << totalExpense << "\n";
        }
        std::cout << "==================================================\n";
        std::cout << "\n按任意鍵返回選單...";
        _getch();
    }
}

void handleReportsSubmenu(const FinanceManager& manager) {
    std::vector<std::string> options = {
        "收支財務總覽 (所有時間)",
        "依月份查看收支總覽 (按月篩選)",
        "支出類別統計比例 (所有時間)",
        "依月份查看支出類別比例 (按月篩選)",
        "返回主選單"
    };

    while (true) {
        int choice = getMenuSelection(options, "財務報表與統計分析");
        if (choice == 0) {
            handleCashFlowReport(manager);
        } else if (choice == 1) {
            handleMonthlyCashFlowReport(manager);
        } else if (choice == 2) {
            handleExpensesByCategoryReport(manager);
        } else if (choice == 3) {
            handleMonthlyExpensesByCategoryReport(manager);
        } else {
            break;
        }
    }
}

// User registration & login controller loop
std::string handleUserSession(UserManager& userManager) {
    std::vector<std::string> menuOptions = {
        "登入現有帳號 (Login)",
        "註冊全新帳號 (Register)",
        "離開系統 (Exit)"
    };

    while (true) {
        int choice = getMenuSelection(menuOptions, "個人財務管理系統 - 登入入口");
        if (choice == 0) {
            std::cout << "\033[H\033[J";
            std::cout << "==================================================\n";
            std::cout << "               帳號登入驗證\n";
            std::cout << "==================================================\n";
            std::string username = readString("請輸入帳號名稱: ");
            std::string password = readPassword("請輸入帳號密碼: ");

            if (userManager.authenticateUser(username, password)) {
                std::cout << "\n🎉 登入成功！歡迎回來，" << username << "。\n";
                std::cout << "按任意鍵進入帳本...";
                _getch();
                return username;
            } else {
                std::cout << "\n❌ 登入失敗！帳號或密碼錯誤。\n";
                std::cout << "按任意鍵返回...";
                _getch();
            }
        } 
        else if (choice == 1) {
            std::cout << "\033[H\033[J";
            std::cout << "==================================================\n";
            std::cout << "               註冊全新帳號\n";
            std::cout << "==================================================\n";
            std::string username = readString("請輸入新註冊帳號名稱: ");
            if (userManager.userExists(username)) {
                std::cout << "\n❌ 註冊失敗！該帳號已存在，請使用其他名稱。\n";
                std::cout << "按任意鍵返回...";
                _getch();
                continue;
            }
            std::string password = readPassword("請輸入新註冊帳號密碼: ");
            if (userManager.registerUser(username, password)) {
                std::cout << "\n🎉 帳號註冊成功！現在您可以登入此帳號。\n";
            } else {
                std::cout << "\n❌ 帳號註冊失敗！寫入認證檔時發生錯誤。\n";
            }
            std::cout << "按任意鍵返回...";
            _getch();
        } 
        else {
            return "";
        }
    }
}

int main() {
    setupConsole();
    
    // User credentials file path in root directory
    UserManager userManager("users.csv");
    if (!userManager.loadUsers()) {
        std::cerr << "Warning: Fails to load user database users.csv." << std::endl;
    }

    std::string loggedInUser = handleUserSession(userManager);
    if (loggedInUser.empty()) {
        std::cout << "\n謝謝使用，系統已結束。\n";
        return 0;
    }

    // Dynamic ledger file bound to the logged-in username
    std::string dbName = "wallet_data_" + loggedInUser + ".csv";
    FinanceManager manager(dbName);
    
    std::cout << "\033[H\033[J";
    std::cout << "正在載入您的專屬帳本 [" << dbName << "]...\n";
    if (manager.loadData()) {
        std::cout << "✅ 資料載入成功！共讀入 " << manager.getTransactions().size() << " 筆歷史記錄。\n";
    } else {
        std::cout << "⚠️  讀取失敗。已為您建立全新的空白記帳檔。\n";
    }
    std::cout << "按任意鍵進入主選單...";
    _getch();

    std::vector<std::string> mainMenuOptions = {
        "記帳流水帳管理",
        "財務報表與統計",
        "儲存並離開"
    };

    std::string menuTitle = "個人財務管理系統 - 目前使用者: " + loggedInUser;

    while (true) {
        int choice = getMenuSelection(mainMenuOptions, menuTitle);
        if (choice == 0) {
            handleTransactionSubmenu(manager);
        } else if (choice == 1) {
            handleReportsSubmenu(manager);
        } else if (choice == 2) {
            std::cout << "\n正在儲存您的流水帳，請稍後...\n";
            if (manager.saveData()) {
                std::cout << "✅ 所有資料已安全存檔！謝謝使用。\n";
            } else {
                std::cout << "❌ 存檔失敗！請檢查系統寫入權限。\n";
                _getch();
            }
            break;
        }
    }
    return 0;
}
