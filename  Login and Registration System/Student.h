#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED

#include <iostream>

class RegisteredUser{
    private:
    std::string user_name, password;
    public:
    void SetUserName( const std::string un){
        user_name = un;
    }

    std::string GetUserName(){
        return user_name;
    }

    void SetPassword(const std::string psswrd){
        password = psswrd;
    }

    std::string GetPassword() const{
        return password;
    }

};

#endif // STUDENT_H_INCLUDED
