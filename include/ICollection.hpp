#pragma once

#include <cstddef>
#include "IEnumerable.hpp"

template <typename T>
class ICollection : public IEnumerable<T> {
public:
    virtual ~ICollection() = default;
    virtual size_t getSize() const = 0;
    virtual bool isEmpty() const = 0;
    virtual void clear() = 0;
};