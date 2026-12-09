#pragma once

#include <functional>
#include <utility>
#include "AVLTree.hpp"
#include "IEnumerable.hpp"

namespace TreeAlgorithms {

    template <typename T>
    struct TypeIdentity {
        using type = T;
    };

    template <typename T>
    using NonDeduced = typename TypeIdentity<T>::type;

    template <typename K, typename V>
    AVLTree<K, V> map(const IEnumerable<std::pair<const K, V>>& source,
                      NonDeduced<std::function<V(const V&)>> func) {
        AVLTree<K, V> result;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            result.insert(entry.first, func(entry.second));
        }
        return result;
    }

    template <typename U, typename K, typename V>
    AVLTree<K, U> mapValues(const IEnumerable<std::pair<const K, V>>& source,
                            NonDeduced<std::function<U(const K&, const V&)>> func) {
        AVLTree<K, U> result;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            result.insert(entry.first, func(entry.first, entry.second));
        }
        return result;
    }

    template <typename K, typename V>
    AVLTree<K, V> where(const IEnumerable<std::pair<const K, V>>& source,
                        NonDeduced<std::function<bool(const K&, const V&)>> predicate) {
        AVLTree<K, V> result;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            if (predicate(entry.first, entry.second)) {
                result.insert(entry.first, entry.second);
            }
        }
        return result;
    }

    template <typename K, typename V, typename Acc>
    Acc reduce(const IEnumerable<std::pair<const K, V>>& source,
               NonDeduced<std::function<Acc(const Acc&, const K&, const V&)>> func,
               Acc initial) {
        Acc accumulator = initial;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            accumulator = func(accumulator, entry.first, entry.second);
        }
        return accumulator;
    }

}
