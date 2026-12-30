#include <iostream>
#include <fstream>
#include "Student.h"

bool LoadUserCredentials(RegisteredUser &user) {
    std::ifstream UserFile("User's Login Credentials.txt");
    if (!UserFile.is_open()) {
        return false; // File doesn't exist or can't be opened
    }

    std::string name, password;
    if (std::getline(UserFile, name) && std::getline(UserFile, password)) {
        user.SetUserName(name);
        user.SetPassword(password);
        UserFile.close();
        return true; // Successfully loaded credentials
    }

    UserFile.close();
    return false; // Failed to read credentials
}

int main()
{
    const std::string filename = "User's Login Credentials.txt";
    std::string name, users_password;
    int selection = 0;
    RegisteredUser User1;

    std::cout << "Select from the list below\n";
    std::cout << "1. Create an account\n2. Login\n Type in a number\n";
    if(!(std::cin >> selection)) {
        std::cerr << "Invalid input. Please enter a number.\n";
        return 1; // Exit with error
    }

    switch(selection){
        case 1: {
            std::cout << "Welcome, let's create an account\n";
            std::ofstream UserFile(filename);
            if (!UserFile.is_open()) {
                std::cerr << "Error opening file for writing.\n";
                return 1; // Exit with error
            }

            std::cout << "Create a username\n";
            std::cin >> name;
            UserFile << name << '\n';
            User1.SetUserName(name);

            std::cout << "Create a password\n";
            std::cin >> users_password;
            UserFile << users_password << '\n';
            User1.SetPassword(users_password);

            UserFile.close();
            break;
        }
        case 2: {
            if (!LoadUserCredentials(User1)) {
                std::cerr << "No account found. Please create an account first.\n";
                return 1; // Exit with error
            }
            std::cout << "Enter your username\n";
            std::cin >> name;
            std::cout << "Enter your password\n";
            std::cin >> users_password;
            if(name == User1.GetUserName() && users_password == User1.GetPassword()){
                std::cout << "Welcome...You're in\n";
                std::ifstream ReadFile(filename);
                if (!ReadFile.is_open()) {
                    std::cerr << "Error opening file for reading.\n";
                    return 1; // Exit with error
                }
                std::string read_text;
                while (std::getline(ReadFile, read_text)) {
                    std::cout << read_text << '\n';
                }
                ReadFile.close();
            }
            else{
                std::cout << "Incorrect username or password\n";
            }
        break;
    }
    default:{
        std::cout <<"Incorrect selection";
        break;}
    }
    return 0;
}
