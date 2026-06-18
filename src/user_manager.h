#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <string>
#include <map>

class UserManager {
private:
    std::map<std::string, std::string> users; // username -> password_hash
    std::string filePath;

    std::string hashPassword(const std::string& password) const;

public:
    UserManager(const std::string& path = "users.csv");
    
    bool loadUsers();
    bool saveUsers();

    bool registerUser(const std::string& username, const std::string& password);
    bool authenticateUser(const std::string& username, const std::string& password) const;
    bool userExists(const std::string& username) const;
};

#endif // USER_MANAGER_H
