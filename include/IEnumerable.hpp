#ifndef IENUMERABLE_HPP
#define IENUMERABLE_HPP

#include <memory>

template <typename T>
class IEnumerator {
public:
    virtual ~IEnumerator() = default;
    virtual bool moveNext() = 0;
    virtual const T& getCurrent() const = 0;
    virtual void reset() = 0;
};

template <typename T>
class IEnumerable {
public:
    virtual ~IEnumerable() = default;
    virtual std::unique_ptr<IEnumerator<T>> getEnumerator() const = 0;
};

#endif