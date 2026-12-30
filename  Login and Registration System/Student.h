#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED

#include <cstdint>
#include <iomanip>
#include <random>
#include <sstream>
#include <string>

class RegisteredUser{
    private:
    std::string user_name, password_hash, salt;
    public:
        static std::string GenerateSalt(size_t length = 16) {
            const std::string characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
            std::random_device rd;
            std::mt19937 generator(rd());
            std::uniform_int_distribution<> distribution(0, characters.size() - 1);

            std::string salt;
            for (size_t i = 0; i < length; ++i) {
                salt += characters[distribution(generator)];
            }
            return salt;
        }
    static std::string ComputeHash(const std::string& plain, const std::string& salt) {
        std::uint16_t state  = 14695981039346656037ULL;
        const std::string combined = salt + ":" + plain;

        for (int round = 0; round < 4096; ++round) {
            for (unsigned char ch : combined) {
                state ^= static_cast<std::uint16_t>(ch);
                state *= 1099511628211ULL;
            }
            state ^= (state >> 29);
        }
        std::ostringstream oss;
        oss << std::hex << std::setfill('0') << std::setw(16) << state;
        return oss.str();
    }

    void SetCredentials(const std::string& un, const std::string& plain_password) {
        user_name = un;
        salt = GenerateSalt();
        password_hash = ComputeHash(plain_password, salt);
    }

    void SetStoredRecord(const std::string& un, const std::string& stored_salt, const std::string& stored_hash) {
        user_name = un;
        salt = stored_salt;
        password_hash = stored_hash;
    }
    bool VerifyPassword(const std::string& candidate_password) const {
        return ComputeHash(candidate_password, salt) == password_hash;
    }

    const std::string& GetUserName() const { return user_name; }
    const std::string& GetSalt() const { return salt; }
    const std::string& GetPasswordHash() const { return password_hash; }
};


#endif // STUDENT_H_INCLUDED
