#include "user_manager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdio>

// Helper to check if file exists
static bool fileExists(const std::string& filePath) {
    std::ifstream file(filePath);
    return file.good();
}

UserManager::UserManager(const std::string& path) : filePath(path) {}

std::string UserManager::hashPassword(const std::string& password) const {
    std::hash<std::string> hasher;
    // Simple salted hash
    return std::to_string(hasher(password + "_finance_salt_2026_"));
}

bool UserManager::loadUsers() {
    users.clear();
    if (!fileExists(filePath)) {
        return true;
    }

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open users file: " << filePath << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string username, hash;
        if (std::getline(ss, username, ',') && std::getline(ss, hash, ',')) {
            users[username] = hash;
        }
    }
    file.close();
    return true;
}

bool UserManager::saveUsers() {
    std::string tempPath = filePath + ".tmp";
    std::ofstream file(tempPath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open temporary users file: " << tempPath << std::endl;
        return false;
    }

    for (const auto& pair : users) {
        file << pair.first << "," << pair.second << "\n";
    }
    file.close();

    // Reliable replace
    if (fileExists(filePath)) {
        std::remove(filePath.c_str());
    }
    if (std::rename(tempPath.c_str(), filePath.c_str()) != 0) {
        std::cerr << "Error: Failed to update users file." << std::endl;
        return false;
    }
    return true;
}

bool UserManager::registerUser(const std::string& username, const std::string& password) {
    if (userExists(username)) {
        return false;
    }
    users[username] = hashPassword(password);
    return saveUsers();
}

bool UserManager::authenticateUser(const std::string& username, const std::string& password) const {
    auto it = users.find(username);
    if (it == users.end()) {
        return false;
    }
    return it->second == hashPassword(password);
}

bool UserManager::userExists(const std::string& username) const {
    return users.find(username) != users.end();
}
