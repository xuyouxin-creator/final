#include "file_helper.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdio> // for std::remove and std::rename

#ifdef _WIN32
#include <direct.h>
inline int makeDirectory(const std::string& path) {
    return _mkdir(path.c_str());
}
#else
#include <sys/stat.h>
#include <sys/types.h>
inline int makeDirectory(const std::string& path) {
    return mkdir(path.c_str(), 0777);
}
#endif

// Helper function to check if file exists
bool fileExists(const std::string& filePath) {
    std::ifstream file(filePath);
    return file.good();
}

// Helper to ensure parent directory exists
void ensureParentDirectoryExists(const std::string& filePath) {
    size_t lastSlash = filePath.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        std::string dir = filePath.substr(0, lastSlash);
        if (!dir.empty()) {
            makeDirectory(dir);
        }
    }
}

std::vector<std::string> FileHelper::parseCsvLine(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, ',')) {
        tokens.push_back(token);
    }
    return tokens;
}

bool FileHelper::loadTransactions(const std::string& filePath, std::vector<std::unique_ptr<Transaction>>& transactions) {
    transactions.clear();
    if (!fileExists(filePath)) {
        return true;
    }

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for reading: " << filePath << std::endl;
        return false;
    }

    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        lineNum++;
        if (line.empty()) continue;

        std::vector<std::string> tokens = parseCsvLine(line);
        if (tokens.size() < 6) {
            std::cerr << "Warning: Skipping malformed line " << lineNum << " in " << filePath << std::endl;
            continue;
        }

        std::string type = tokens[0];
        int id = 0;
        try {
            id = std::stoi(tokens[1]);
        } catch (...) {
            std::cerr << "Warning: Invalid ID on line " << lineNum << ". Skipping." << std::endl;
            continue;
        }
        std::string date = tokens[2];
        double amount = 0;
        try {
            amount = std::stod(tokens[3]);
        } catch (...) {
            std::cerr << "Warning: Invalid amount on line " << lineNum << ". Skipping." << std::endl;
            continue;
        }
        std::string note = tokens[4];

        if (type == "Income") {
            std::string source = tokens[5];
            transactions.push_back(std::make_unique<Income>(id, date, amount, note, source));
        } else if (type == "Expense") {
            if (tokens.size() < 7) {
                std::cerr << "Warning: Malformed Expense (missing payment method) on line " << lineNum << ". Skipping." << std::endl;
                continue;
            }
            std::string category = tokens[5];
            std::string paymentMethod = tokens[6];
            transactions.push_back(std::make_unique<Expense>(id, date, amount, note, category, paymentMethod));
        } else {
            std::cerr << "Warning: Unknown transaction type '" << type << "' on line " << lineNum << ". Skipping." << std::endl;
        }
    }
    file.close();
    return true;
}

bool FileHelper::saveTransactions(const std::string& filePath, const std::vector<std::unique_ptr<Transaction>>& transactions) {
    ensureParentDirectoryExists(filePath);

    std::string tempPath = filePath + ".tmp";
    std::ofstream file(tempPath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open temporary file for writing: " << tempPath << std::endl;
        return false;
    }

    for (const auto& tx : transactions) {
        file << tx->toCsvString() << "\n";
    }
    file.close();

    // Reliable swap
    if (fileExists(filePath)) {
        std::remove(filePath.c_str());
    }
    if (std::rename(tempPath.c_str(), filePath.c_str()) != 0) {
        std::cerr << "Error: Failed to rename temp file to " << filePath << std::endl;
        return false;
    }
    return true;
}
