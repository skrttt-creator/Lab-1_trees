#pragma once

#include <functional>
#include "AVLTree.hpp"
#include "IEnumerable.hpp"
#include "KeyValue.hpp"

namespace TreeAlgorithms {

    template <typename T>
    struct TypeIdentity {
        using type = T;
    };

    template <typename T>
    using NonDeduced = typename TypeIdentity<T>::type;

    template <ValidTreeKey K, typename V>
    AVLTree<K, V> map(const IEnumerable<KeyValue<K, V>>& source,
                      NonDeduced<std::function<V(const V&)>> func) {
        AVLTree<K, V> result;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            result.insert(entry.key, func(entry.value));
        }
        return result;
    }

    template <typename U, ValidTreeKey K, typename V>
    AVLTree<K, U> mapValues(const IEnumerable<KeyValue<K, V>>& source,
                            NonDeduced<std::function<U(const K&, const V&)>> func) {
        AVLTree<K, U> result;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            result.insert(entry.key, func(entry.key, entry.value));
        }
        return result;
    }

    template <ValidTreeKey K, typename V>
    AVLTree<K, V> where(const IEnumerable<KeyValue<K, V>>& source,
                        NonDeduced<std::function<bool(const K&, const V&)>> predicate) {
        AVLTree<K, V> result;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            if (predicate(entry.key, entry.value)) {
                result.insert(entry.key, entry.value);
            }
        }
        return result;
    }

    template <typename K, typename V, typename Acc>
    Acc reduce(const IEnumerable<KeyValue<K, V>>& source,
               NonDeduced<std::function<Acc(const Acc&, const K&, const V&)>> func,
               Acc initial) {
        Acc accumulator = initial;
        auto it = source.getEnumerator();
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            accumulator = func(accumulator, entry.key, entry.value);
        }
        return accumulator;
    }

}
