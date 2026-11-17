#ifndef ICOLLECTION_HPP
#define ICOLLECTION_HPP

#include <cstddef>

template <typename T>
class ICollection {
public:
    virtual ~ICollection() = default;
    virtual void add(const T& item) = 0;
    virtual bool remove(const T& item) = 0;
    virtual bool contains(const T& item) const = 0;
    virtual std::size_t getSize() const = 0;
    virtual bool isEmpty() const = 0;
    virtual void clear() = 0;
    virtual T getFirst() const = 0;
};

#endif