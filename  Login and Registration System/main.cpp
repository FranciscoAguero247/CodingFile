#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
#include "Student.h"

namespace {

class FileLockGuard {
private:
    int fd_;
    bool locked_;

public:
    FileLockGuard(int fd, short lock_type) : fd_(fd), locked_(false) {
        struct flock fl {};
        fl.l_type = lock_type;
        fl.l_whence = SEEK_SET;
        fl.l_start = 0;
        fl.l_len = 0; // Lock whole file

        while (::fcntl(fd_, F_SETLKW, &fl) == -1) {
            if (errno != EINTR) {
                throw std::runtime_error(std::string("Failed to acquire file lock: ") + std::strerror(errno));
            }
        }
        locked_ = true;
    }

    ~FileLockGuard() {
        if (locked_) {
            struct flock fl {};
            fl.l_type = F_UNLCK;
            fl.l_whence = SEEK_SET;
            fl.l_start = 0;
            fl.l_len = 0;
            ::fcntl(fd_, F_SETLK, &fl);
        }
    }

    FileLockGuard(const FileLockGuard&) = delete;
    FileLockGuard& operator=(const FileLockGuard&) = delete;
};

class PosixFd {
private:
    int fd_;

public:
    explicit PosixFd(int fd) : fd_(fd) {}
    ~PosixFd() {
        if (fd_ >= 0) {
            ::close(fd_);
        }
    }

    int get() const { return fd_; }
    bool valid() const { return fd_ >= 0; }

    void CloseChecked() {
        if (fd_ >= 0) {
            int current = fd_;
            fd_ = -1;
            while (::close(current) == -1) {
                if (errno != EINTR) {
                    throw std::runtime_error(std::string("Error closing file: ") + std::strerror(errno));
                }
            }
        }
    }

    PosixFd(const PosixFd&) = delete;
    PosixFd& operator=(const PosixFd&) = delete;
};

bool WriteAll(int fd, const std::string& data) {
    std::size_t total_written = 0;
    while (total_written < data.size()) {
        const ssize_t n = ::write(fd, data.data() + total_written, data.size() - total_written);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }
        total_written += static_cast<std::size_t>(n);
    }
    return true;
}

std::string ReadAllFromFd(int fd) {
    if (::lseek(fd, 0, SEEK_SET) == -1) {
        throw std::runtime_error(std::string("Failed to seek credentials file: ") + std::strerror(errno));
    }
    std::string content;
    char buf[4096];
    while (true) {
        const ssize_t n = ::read(fd, buf, sizeof(buf));
        if (n > 0) {
            content.append(buf, static_cast<std::size_t>(n));
        } else if (n == 0) {
            break;
        } else {
            if (errno == EINTR) {
                continue;
            }
            throw std::runtime_error(std::string("Failed to read credentials file: ") + std::strerror(errno));
        }
    }
    return content;
}

bool ReadNonEmptyToken(const std::string& prompt, std::string& out) {
    std::cout << prompt << '\n';
    if (!(std::cin >> out) || out.empty()) {
        std::cout << "Invalid or empty input.\n";
        return false;
    }
    return true;
}

bool ParseUsersFromContent(const std::string& content, std::vector<RegisteredUser>& users, bool& had_corrupt_lines) {
    users.clear();
    had_corrupt_lines = false;

    std::istringstream all_lines(content);
    std::string line;
    std::size_t line_num = 0;

    while (std::getline(all_lines, line)) {
        ++line_num;
        if (line.empty()) {
            continue;
        }
        const std::size_t sep = line.find(':');
        if (sep == std::string::npos || sep == 0 || sep + 1 >= line.size()) {
            std::cerr << "Warning: malformed credential record on line " << line_num << ".\n";
            had_corrupt_lines = true;
            continue;
        }
        const std::string u_name = line.substr(0, sep);
        const std::string u_hash = line.substr(sep + 1);
        users.emplace_back(u_name, u_hash);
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
    PasswordHasher hasher;
    try {
        PasswordHasher::Initialize();
    } catch (const std::exception& ex) {
        std::cerr << "Initialization error: " << ex.what() << '\n';
        return 1;
    }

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

            RegisteredUser new_user;
            try {
                new_user.SetCredentials(name, password, hasher);
            } catch (const std::exception& ex) {
                std::cerr << "Error hashing password: " << ex.what() << '\n';
                return 1;
            }

            try {
                // Restrictive 0600 permissions so other local users cannot read hashes
                PosixFd db_fd(::open(filename.c_str(), O_CREAT | O_RDWR, S_IRUSR | S_IWUSR));
                if (!db_fd.valid()) {
                    std::cerr << "Error opening credentials file: " << std::strerror(errno) << '\n';
                    return 1;
                }

                // Ensure permissions are 0600 even if file already existed with looser mode
                ::fchmod(db_fd.get(), S_IRUSR | S_IWUSR);

                FileLockGuard lock(db_fd.get(), F_WRLCK);

                const std::string existing_data = ReadAllFromFd(db_fd.get());
                std::vector<RegisteredUser> existing_users;
                bool had_corrupt = false;
                ParseUsersFromContent(existing_data, existing_users, had_corrupt);
                if (had_corrupt) {
                    std::cerr << "Warning: existing credentials file contains malformed records.\n";
                }

                if (FindUser(existing_users, name) != nullptr) {
                    std::cout << "Username already exists.\n";
                    return 1;
                }

                if (::lseek(db_fd.get(), 0, SEEK_END) == -1) {
                    std::cerr << "Error seeking to end of credentials file: " << std::strerror(errno) << '\n';
                    return 1;
                }

                const std::string record = new_user.GetUserName() + ':' + new_user.GetPasswordHash() + '\n';
                if (!WriteAll(db_fd.get(), record) || ::fsync(db_fd.get()) == -1) {
                    std::cerr << "Error writing account data to disk: " << std::strerror(errno) << '\n';
                    return 1;
                }

                db_fd.CloseChecked();
                std::cout << "Account created.\n";
            } catch (const std::exception& ex) {
                std::cerr << "Account creation failed: " << ex.what() << '\n';
                return 1;
            }
            break;
        }
        case 2: {
            std::string name, password;
            if (!ReadNonEmptyToken("Enter your username:", name) ||
                !ReadNonEmptyToken("Enter your password:", password)) {
                return 1;
            }

            std::vector<RegisteredUser> users;
            bool had_corrupt = false;
            try {
                PosixFd db_fd(::open(filename.c_str(), O_RDONLY));
                if (!db_fd.valid()) {
                    if (errno == ENOENT) {
                        std::cout << "No saved accounts found. Please create an account first.\n";
                        return 0;
                    }
                    std::cerr << "Error opening credentials file: " << std::strerror(errno) << '\n';
                    return 1;
                }

                FileLockGuard lock(db_fd.get(), F_RDLCK);
                const std::string content = ReadAllFromFd(db_fd.get());
                ParseUsersFromContent(content, users, had_corrupt);
                db_fd.CloseChecked();
            } catch (const std::exception& ex) {
                std::cerr << "Error reading credentials: " << ex.what() << '\n';
                return 1;
            }

            if (users.empty()) {
                if (had_corrupt) {
                    std::cerr << "Credentials file contains only malformed records.\n";
                } else {
                    std::cout << "No saved accounts found. Please create an account first.\n";
                }
                return 0;
            }

            const RegisteredUser* matched = FindUser(users, name);
            if (matched == nullptr) {
                std::cout << "Incorrect username or password\n";
                return 0;
            }

            try {
                if (matched->VerifyPassword(password, hasher)) {
                    std::cout << "Welcome...You're in\n";
                } else {
                    std::cout << "Incorrect username or password\n";
                }
            } catch (const std::exception& ex) {
                std::cerr << "Verification error: " << ex.what() << '\n';
                return 1;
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