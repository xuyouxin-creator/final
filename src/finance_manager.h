#ifndef FINANCE_MANAGER_H
#define FINANCE_MANAGER_H

#include <vector>
#include <memory>
#include <string>
#include <map>
#include "transaction.h"

class FinanceManager {
private:
    std::vector<std::unique_ptr<Transaction>> transactions;
    std::string filePath;
    int nextId;

public:
    FinanceManager(const std::string& path = "wallet_data.csv");

    bool loadData();
    bool saveData();

    // Transaction Management
    void addTransaction(std::unique_ptr<Transaction> tx);
    bool deleteTransactionById(int id);
    const std::vector<std::unique_ptr<Transaction>>& getTransactions() const;

    // Sorting (STL std::sort with lambda)
    void sortTransactionsByDate(bool ascending = true);
    void sortTransactionsByAmount(bool ascending = true);

    // Statistics & Reports
    double getTotalIncome() const;
    double getTotalExpense() const;
    double getNetFlow() const; // Current Net Assets
    std::map<std::string, double> getExpensesByCategory() const;

    // Monthly breakdown functions
    std::vector<std::string> getAvailableMonths() const;
    double getMonthlyIncome(const std::string& month) const;
    double getMonthlyExpense(const std::string& month) const;
    std::map<std::string, double> getMonthlyExpensesByCategory(const std::string& month) const;
};

#endif // FINANCE_MANAGER_H
