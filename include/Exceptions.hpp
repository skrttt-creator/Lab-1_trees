#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <exception>
#include <string>

class TreeException : public std::exception {
protected:
    std::string message;
public:
    explicit TreeException(const std::string& msg) : message(msg) {}
    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

class EmptyContainerException : public TreeException {
public:
    explicit EmptyContainerException(const std::string& msg = "Container is empty")
        : TreeException(msg) {}
};

class ElementNotFoundException : public TreeException {
public:
    explicit ElementNotFoundException(const std::string& msg = "Element not found")
        : TreeException(msg) {}
};

class InvalidArgumentException : public TreeException {
public:
    explicit InvalidArgumentException(const std::string& msg = "Invalid argument")
        : TreeException(msg) {}
};

class IndexOutOfRangeException : public TreeException {
public:
    explicit IndexOutOfRangeException(const std::string& msg = "Index out of range")
        : TreeException(msg) {}
};

class FormatParseException : public TreeException {
public:
    explicit FormatParseException(const std::string& msg = "String format parse error")
        : TreeException(msg) {}
};

#endif