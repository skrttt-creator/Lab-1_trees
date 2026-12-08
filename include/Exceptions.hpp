#pragma once

#include <stdexcept>
#include <string>

class TreeException : public std::runtime_error {
public:
    explicit TreeException(const std::string& message)
        : std::runtime_error(message) {}
};

class KeyNotFoundException : public TreeException {
public:
    explicit KeyNotFoundException(const std::string& message)
        : TreeException(message) {}
};

class EmptyCollectionException : public TreeException {
public:
    explicit EmptyCollectionException(const std::string& message)
        : TreeException(message) {}
};

class InvalidArgumentException : public TreeException {
public:
    explicit InvalidArgumentException(const std::string& message)
        : TreeException(message) {}
};

class FormatParseException : public TreeException {
public:
    explicit FormatParseException(const std::string& message)
        : TreeException(message) {}
};

class InvalidOperationException : public TreeException {
public:
    explicit InvalidOperationException(const std::string& message)
        : TreeException(message) {}
};