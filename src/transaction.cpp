#include "transaction.h"
#include <iomanip>

Transaction::Transaction(int id, const std::string& date, double amount, const std::string& note)
    : id(id), date(date), amount(amount), note(note) {}

// Income implementation
Income::Income(int id, const std::string& date, double amount, const std::string& note, const std::string& source)
    : Transaction(id, date, amount, note), source(source) {}

void Income::display() {
    std::cout << std::left << std::setw(8) << "[收入]"
              << "編號: " << std::setw(4) << id
              << " | 日期: " << std::setw(10) << date
              << " | 金額: +" << std::setw(9) << std::fixed << std::setprecision(2) << amount
              << " | 來源: " << std::setw(12) << source
              << " | 備忘錄: " << note << std::endl;
}

std::string Income::toCsvString() const {
    return "Income," + std::to_string(id) + "," + date + "," + std::to_string(amount) + "," + note + "," + source;
}

// Expense implementation
Expense::Expense(int id, const std::string& date, double amount, const std::string& note, const std::string& category, const std::string& paymentMethod)
    : Transaction(id, date, amount, note), category(category), paymentMethod(paymentMethod) {}

void Expense::display() {
    std::cout << std::left << std::setw(8) << "[支出]"
              << "編號: " << std::setw(4) << id
              << " | 日期: " << std::setw(10) << date
              << " | 金額: -" << std::setw(9) << std::fixed << std::setprecision(2) << amount
              << " | 分類: " << std::setw(12) << category
              << " | 付款: " << std::setw(10) << paymentMethod
              << " | 備忘錄: " << note << std::endl;
}

std::string Expense::toCsvString() const {
    return "Expense," + std::to_string(id) + "," + date + "," + std::to_string(amount) + "," + note + "," + category + "," + paymentMethod;
}
