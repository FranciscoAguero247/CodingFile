#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Student.h"

namespace {

bool ReadNonEmptyToken(const std::string& prompt, std::string& out) {
    std::cout << prompt << '\n';
    if (!(std::cin >> out) || out.empty()) {
        std::cout << "Invalid or empty input.\n";
        return false;
    }
    return true;
}

bool LoadUsers(const std::string& filename, std::vector<RegisteredUser>& users) {
    users.clear();
    std::ifstream in_file(filename);
    if (!in_file.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(in_file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream iss(line);
        std::string u_name, u_hash;
        if (std::getline(iss, u_name, ':') &&
            std::getline(iss, u_hash) &&
            !u_name.empty() && !u_hash.empty()) {
            RegisteredUser user;
            user.SetStoredRecord(u_name, u_hash);
            users.push_back(user);
        }
    }
    return true;
}

const RegisteredUser* FindUser(const std::vector<RegisteredUser>& users, const std::string& target_name) {
    for (const auto& user : users) {
        if (user.GetUserName() == target_name) {
            return &user;
        }
    }
    return nullptr;
}

} // namespace

int main() {
    const std::string filename = "Users.db";
    int selection = 0;

    std::cout << "Select from the list below\n";
    std::cout << "1. Create an account\n2. Login\nType in a number\n";
    if (!(std::cin >> selection)) {
        std::cout << "Incorrect selection\n";
        return 1;
    }

    switch (selection) {
        case 1: {
            std::string name, password;
            std::cout << "Welcome, let's create an account\n";
            if (!ReadNonEmptyToken("Create a username (no spaces or colons):", name)) {
                return 1;
            }
            if (name.find(':') != std::string::npos) {
                std::cout << "Username cannot contain ':'.\n";
                return 1;
            }
            if (!ReadNonEmptyToken("Create a password (no spaces):", password)) {
                return 1;
            }

            std::vector<RegisteredUser> existing_users;
            LoadUsers(filename, existing_users);
            if (FindUser(existing_users, name) != nullptr) {
                std::cout << "Username already exists.\n";
                return 1;
            }

            RegisteredUser new_user;
            try {
                new_user.SetCredentials(name, password);
            } catch (const std::exception& ex) {
                std::cout << "Error hashing password: " << ex.what() << '\n';
                return 1;
            }

            std::ofstream out_file(filename, std::ios::app);
            if (!out_file.is_open()) {
                std::cout << "Error opening credentials file for writing.\n";
                return 1;
            }

            out_file << new_user.GetUserName() << ':' << new_user.GetPasswordHash() << '\n';
            out_file.flush();
            if (out_file.fail()) {
                std::cout << "Error writing account data to disk.\n";
                return 1;
            }

            out_file.close();
            if (out_file.fail()) {
                std::cout << "Error closing credentials file.\n";
                return 1;
            }

            std::cout << "Account created.\n";
            break;
        }
        case 2: {
            std::vector<RegisteredUser> users;
            if (!LoadUsers(filename, users) || users.empty()) {
                std::cout << "No saved accounts found. Please create an account first.\n";
                return 0;
            }

            std::string name, password;
            if (!ReadNonEmptyToken("Enter your username:", name) ||
                !ReadNonEmptyToken("Enter your password:", password)) {
                return 1;
            }

            const RegisteredUser* matched = FindUser(users, name);
            if (matched != nullptr && matched->VerifyPassword(password)) {
                std::cout << "Welcome...You're in\n";
            } else {
                std::cout << "Incorrect username or password\n";
            }
            break;
        }
        default: {
            std::cout << "Incorrect selection\n";
            return 1;
        }
    }

    return 0;
}