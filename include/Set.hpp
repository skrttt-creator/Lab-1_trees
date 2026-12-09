#pragma once

#include <functional>
#include <memory>
#include <utility>
#include <variant>
#include "AVLTree.hpp"
#include "ICollection.hpp"
#include "TreeAlgorithms.hpp"

template <typename T>
class Set : public ICollection<T> {
    static_assert(
        IsValidTreeKey<T>::value,
        "Set element type T must define operator< returning bool and cannot be std::function or a function pointer"
    );

private:
    AVLTree<T, std::monostate> tree;

public:
    Set() = default;

    void insert(const T& value) {
        tree.insert(value, std::monostate{});
    }

    bool remove(const T& value) {
        return tree.remove(value);
    }

    bool contains(const T& value) const {
        return tree.contains(value);
    }

    size_t getSize() const override {
        return tree.getSize();
    }

    bool isEmpty() const override {
        return tree.isEmpty();
    }

    void clear() override {
        tree.clear();
    }

    const ITreeNode<std::pair<const T, std::monostate>>* getRootNode() const {
        return tree.getRootNode();
    }

    std::unique_ptr<IEnumerator<T>> getEnumerator() const override {
        return std::make_unique<KeyEnumerator<T, std::monostate>>(tree.getEnumerator(TraversalOrder::LKP));
    }

    Set<T> unite(const Set<T>& other) const {
        Set<T> result(*this);
        auto it = other.getEnumerator();
        while (it->moveNext()) {
            result.insert(it->getCurrent());
        }
        return result;
    }

    Set<T> intersect(const Set<T>& other) const {
        Set<T> result;
        auto it = getEnumerator();
        while (it->moveNext()) {
            if (other.contains(it->getCurrent())) {
                result.insert(it->getCurrent());
            }
        }
        return result;
    }

    Set<T> difference(const Set<T>& other) const {
        Set<T> result;
        auto it = getEnumerator();
        while (it->moveNext()) {
            if (!other.contains(it->getCurrent())) {
                result.insert(it->getCurrent());
            }
        }
        return result;
    }

    bool isSubsetOf(const Set<T>& other) const {
        auto it = getEnumerator();
        while (it->moveNext()) {
            if (!other.contains(it->getCurrent())) {
                return false;
            }
        }
        return true;
    }

    Set<T> map(TreeAlgorithms::NonDeduced<std::function<T(const T&)>> func) const {
        Set<T> result;
        auto it = getEnumerator();
        while (it->moveNext()) {
            result.insert(func(it->getCurrent()));
        }
        return result;
    }

    Set<T> where(TreeAlgorithms::NonDeduced<std::function<bool(const T&)>> predicate) const {
        Set<T> result;
        auto it = getEnumerator();
        while (it->moveNext()) {
            if (predicate(it->getCurrent())) {
                result.insert(it->getCurrent());
            }
        }
        return result;
    }

    template <typename Acc>
    Acc reduce(TreeAlgorithms::NonDeduced<std::function<Acc(const Acc&, const T&)>> func, Acc initial) const {
        Acc accumulator = initial;
        auto it = getEnumerator();
        while (it->moveNext()) {
            accumulator = func(accumulator, it->getCurrent());
        }
        return accumulator;
    }

    Set<T> operator+(const Set<T>& other) const {
        return unite(other);
    }

    Set<T> operator*(const Set<T>& other) const {
        return intersect(other);
    }

    Set<T> operator-(const Set<T>& other) const {
        return difference(other);
    }

    bool operator<=(const Set<T>& other) const {
        return isSubsetOf(other);
    }

    bool operator==(const Set<T>& other) const {
        return tree == other.tree;
    }

    bool operator!=(const Set<T>& other) const {
        return tree != other.tree;
    }
};
