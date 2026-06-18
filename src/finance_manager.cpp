#include "finance_manager.h"
#include "file_helper.h"
#include <algorithm>

FinanceManager::FinanceManager(const std::string& path)
    : filePath(path), nextId(1) {}

bool FinanceManager::loadData() {
    bool ok = FileHelper::loadTransactions(filePath, transactions);
    if (ok) {
        int maxId = 0;
        for (const auto& tx : transactions) {
            if (tx->getId() > maxId) {
                maxId = tx->getId();
            }
        }
        nextId = maxId + 1;
    } else {
        nextId = 1;
    }
    return ok;
}

bool FinanceManager::saveData() {
    return FileHelper::saveTransactions(filePath, transactions);
}

void FinanceManager::addTransaction(std::unique_ptr<Transaction> tx) {
    if (tx) {
        if (tx->getId() <= 0) {
            tx->setId(nextId++);
        } else if (tx->getId() >= nextId) {
            nextId = tx->getId() + 1;
        }
        transactions.push_back(std::move(tx));
    }
}

bool FinanceManager::deleteTransactionById(int id) {
    for (auto it = transactions.begin(); it != transactions.end(); ++it) {
        if ((*it)->getId() == id) {
            transactions.erase(it);
            return true;
        }
    }
    return false;
}

const std::vector<std::unique_ptr<Transaction>>& FinanceManager::getTransactions() const {
    return transactions;
}

void FinanceManager::sortTransactionsByDate(bool ascending) {
    std::sort(transactions.begin(), transactions.end(), [ascending](const auto& a, const auto& b) {
        if (ascending) {
            return a->getDate() < b->getDate();
        } else {
            return a->getDate() > b->getDate();
        }
    });
}

void FinanceManager::sortTransactionsByAmount(bool ascending) {
    std::sort(transactions.begin(), transactions.end(), [ascending](const auto& a, const auto& b) {
        if (ascending) {
            return a->getAmount() < b->getAmount();
        } else {
            return a->getAmount() > b->getAmount();
        }
    });
}

double FinanceManager::getTotalIncome() const {
    double total = 0.0;
    for (const auto& tx : transactions) {
        if (tx->getType() == "Income") {
            total += tx->getAmount();
        }
    }
    return total;
}

double FinanceManager::getTotalExpense() const {
    double total = 0.0;
    for (const auto& tx : transactions) {
        if (tx->getType() == "Expense") {
            total += tx->getAmount();
        }
    }
    return total;
}

double FinanceManager::getNetFlow() const {
    return getTotalIncome() - getTotalExpense();
}

std::map<std::string, double> FinanceManager::getExpensesByCategory() const {
    std::map<std::string, double> categoryMap;
    for (const auto& tx : transactions) {
        if (tx->getType() == "Expense") {
            Expense* exp = dynamic_cast<Expense*>(tx.get());
            if (exp) {
                categoryMap[exp->getCategory()] += exp->getAmount();
            }
        }
    }
    return categoryMap;
}
