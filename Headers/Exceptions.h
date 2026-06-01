#pragma once
#include <exception>
#include <string>

class InvalidQuantityException : public std::exception {
private:
    std::string message;
public:
    explicit InvalidQuantityException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};