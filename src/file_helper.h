#ifndef FILE_HELPER_H
#define FILE_HELPER_H

#include <vector>
#include <memory>
#include <string>
#include "transaction.h"

class FileHelper {
private:
    static std::vector<std::string> parseCsvLine(const std::string& line);

public:
    static bool loadTransactions(const std::string& filePath, std::vector<std::unique_ptr<Transaction>>& transactions);
    static bool saveTransactions(const std::string& filePath, const std::vector<std::unique_ptr<Transaction>>& transactions);
};

#endif // FILE_HELPER_H
