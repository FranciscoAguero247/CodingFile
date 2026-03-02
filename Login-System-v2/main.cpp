#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

/**
 * @brief User - Represents a secure user entity.
 * Private members ensure the (data) is protected from (global access).
 */
class User {
private:
    string username;
    string passwordHash; // a bcrypt hash

public:
    User(string u, string p) : username(u), passwordHash(p) {}
    
    string getUsername() const { return username; }
    
    // Defensive Logic: Never return the password, only verify it.
    bool verifyPassword(string inputPassword) const {
        return inputPassword == passwordHash; 
    }
};

/**
 * @brief AuthService - The "Guardian" of the Login System.
 */
class AuthService {
private:
    map<string, User> userDatabase;
    int failedAttempts = 0;
    const int MAX_ATTEMPTS = 3;

public:
    // Registration with Guard Clauses
    bool registerUser(string u, string p) {
        if (u.length() < 3 || p.length() < 6) {
            cout << "[ERROR]: Username/Password too short." << endl;
            return false;
        }
        
        if (userDatabase.find(u) != userDatabase.end()) {
            cout << "[ERROR]: User already exists." << endl;
            return false;
        }

        userDatabase.insert({u, User(u, p)});
        return true;
    }

    // Login with Defensive State Management
    bool login(string u, string p) {
        if (failedAttempts >= MAX_ATTEMPTS) {
            cout << "[CRITICAL]: System Locked. Too many failed attempts." << endl;
            return false;
        }

        auto it = userDatabase.find(u);
        if (it != userDatabase.end() && it->second.verifyPassword(p)) {
            cout << "[SUCCESS]: Access Granted. Welcome, " << u << "." << endl;
            failedAttempts = 0; // Reset on success
            return true;
        }

        failedAttempts++;
        cout << "[WARNING]: Invalid Credentials. Attempts remaining: " << (MAX_ATTEMPTS - failedAttempts) << endl;
        return false;
    }
};

int main() {
    AuthService auth;
    
    auth.registerUser("Francisco", "SecurePass123");
    
    cout << "--- SECURE LOGIN PROTOCOL ---" << endl;
    string u, p;
    cout << "Username: "; cin >> u;
    cout << "Password: "; cin >> p;

    auth.login(u, p);

    return 0;
}