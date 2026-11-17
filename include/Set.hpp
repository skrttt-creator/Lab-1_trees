#ifndef SET_HPP
#define SET_HPP

#include <functional>
#include <string>
#include "BinarySearchTree.hpp"

template <typename T>
class Set : public ICollection<T>, public IEnumerable<T> {
private:
    BinarySearchTree<T> tree;

public:
    Set() = default;
    Set(const Set<T>& other) : tree(other.tree) {}
    Set(Set<T>&& other) noexcept : tree(std::move(other.tree)) {}

    explicit Set(const BinarySearchTree<T>& bst) : tree(bst) {}

    Set<T>& operator=(const Set<T>& other) {
        if (this != &other) {
            tree = other.tree;
        }
        return *this;
    }

    Set<T>& operator=(Set<T>&& other) noexcept {
        if (this != &other) {
            tree = std::move(other.tree);
        }
        return *this;
    }

    ~Set() override = default;

    bool insert(const T& item) {
        return tree.insert(item);
    }

    void add(const T& item) override {
        tree.add(item);
    }

    bool remove(const T& item) override {
        return tree.remove(item);
    }

    bool contains(const T& item) const override {
        return tree.contains(item);
    }

    std::size_t getSize() const override {
        return tree.getSize();
    }

    bool isEmpty() const override {
        return tree.isEmpty();
    }

    void clear() override {
        tree.clear();
    }

    T getFirst() const override {
        return tree.getFirst();
    }

    std::unique_ptr<IEnumerator<T>> getEnumerator() const override {
        return tree.getEnumerator(TraversalOrder::LKP);
    }

    Set<T> map(std::function<T(const T&)> func) const {
        return Set<T>(tree.map(func));
    }

    Set<T> where(std::function<bool(const T&)> predicate) const {
        return Set<T>(tree.where(predicate));
    }

    T reduce(std::function<T(const T&, const T&)> func, const T& initial) const {
        return tree.reduce(func, initial);
    }

    Set<T> unionWith(const Set<T>& other) const {
        return Set<T>(tree.merge(other.tree));
    }

    Set<T> intersectWith(const Set<T>& other) const {
        Set<T> result;
        auto it = getEnumerator();
        while (it->moveNext()) {
            const T& val = it->getCurrent();
            if (other.contains(val)) {
                result.insert(val);
            }
        }
        return result;
    }

    Set<T> differenceWith(const Set<T>& other) const {
        Set<T> result;
        auto it = getEnumerator();
        while (it->moveNext()) {
            const T& val = it->getCurrent();
            if (!other.contains(val)) {
                result.insert(val);
            }
        }
        return result;
    }

    bool isSubsetOf(const Set<T>& other) const {
        if (getSize() > other.getSize()) return false;
        auto it = getEnumerator();
        while (it->moveNext()) {
            if (!other.contains(it->getCurrent())) {
                return false;
            }
        }
        return true;
    }

    bool equals(const Set<T>& other) const {
        return tree == other.tree;
    }

    std::string toString() const {
        return tree.toString(TraversalOrder::LKP);
    }

    void fromString(const std::string& str) {
        tree.fromString(str, TraversalOrder::KLP);
    }

    Set<T> operator+(const Set<T>& other) const {
        return unionWith(other);
    }

    Set<T> operator*(const Set<T>& other) const {
        return intersectWith(other);
    }

    Set<T> operator-(const Set<T>& other) const {
        return differenceWith(other);
    }

    bool operator==(const Set<T>& other) const {
        return equals(other);
    }

    bool operator!=(const Set<T>& other) const {
        return !equals(other);
    }

    bool operator<=(const Set<T>& other) const {
        return isSubsetOf(other);
    }

    const BinarySearchTree<T>& getInternalTree() const {
        return tree;
    }
};

#endif