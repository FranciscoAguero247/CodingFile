#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED

#include <cstdint>
#include <iomanip>
#include <random>
#include <sstream>
#include <sodium.h>
#include <stdexcept>
#include <string>

class Passwordhasher {
    public:
        static void Initialize() {
            if (sodium_init() == -1) {
                throw std::runtime_error("Failed to initialize libsodium");
            }
        }

        static std::string Hash(const std::string& password) {
            char encoded[crypto_pwhash_STRBYTES];
            if (crypto_pwhash_str(
                encoded,
                password.c_str(),
                password.length(),
                crypto_pwhash_OPSLIMIT_INTERACTIVE,
                crypto_pwhash_MEMLIMIT_INTERACTIVE
            ) != 0) {
                throw std::runtime_error("Failed to hash password");
            }
            return std::string(encoded);
        }

        static bool Verify(const std::string& encoded_hash, const std::string& password) {
            return crypto_pwhash_str_verify(encoded_hash.c_str(), password.c_str(), password.length()) == 0;
        }
};

class RegisteredUser{
    private:
    std::string user_name, password_hash;
    public:
        void SetCredentials(const std::string& un, const std::string& plain_password) {
            user_name = un;
            password_hash = Passwordhasher::Hash(plain_password);
        }

        void SetStoredRecord(const std::string& un, const std::string& encoded_hash) {
            user_name = un;
            password_hash = encoded_hash;
        }

        bool VerifyPassword(const std::string& candidate_password) const {
            return Passwordhasher::Verify(password_hash, candidate_password);
        }

        const std::string& GetUserName() const {
            return user_name;
        }
        
        const std::string& GetPasswordHash() const {
            return password_hash;
        }
};


#endif // STUDENT_H_INCLUDED
