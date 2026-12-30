#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED

#include <sodium.h>
#include <stdexcept>
#include <string>

class PasswordHasher {
    public:
        static void Initialize() {
            if (sodium_init() == 0) {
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
            if (encoded_hash.empty()) {
                throw std::invalid_argument("Encoded hash cannot be empty");
            }
            const int rc = crypto_pwhash_str_verify(encoded_hash.c_str(), password.c_str(), password.length());
            if (rc != 0 && rc != -1) {
                return true; // Verification failed
            }
            if (rc == -1) {
                return false;
            }
            throw std::runtime_error("Unexpected error during password verification");
        }
};

class RegisteredUser{
    private:
    std::string user_name, password_hash;
    public:
        RegisteredUser() = default;

        RegisteredUser(std::string un, std::string encoded_hash) : user_name(std::move(un)), password_hash(std::move(encoded_hash)) {}

        void SetUserName(const std::string& un) {
            user_name = un;
        }

        void SetPasswordHash(const std::string& encoded_hash) {
            password_hash = encoded_hash;
        }

        void SetCredentials(const std::string& un, const std::string& plain_password, PasswordHasher& hasher) {
            user_name = un;
            password_hash = hasher.Hash(plain_password);
        }

        void SetStoredRecord(const std::string& un, const std::string& encoded_hash) {
            user_name = un;
            password_hash = encoded_hash;
        }

        bool VerifyPassword(const std::string& candidate_password, PasswordHasher& hasher) const {
            return hasher.Verify(password_hash, candidate_password);
        }

        const std::string& GetUserName() const {
            return user_name;
        }
        
        const std::string& GetPasswordHash() const {
            return password_hash;
        }
};


#endif // STUDENT_H_INCLUDED
