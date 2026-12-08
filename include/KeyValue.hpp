#pragma once

#include <iostream>
#include <utility>
#include <variant>

template <typename K, typename V>
struct KeyValue {
    K key;
    V value;

    KeyValue() = default;

    KeyValue(const K& k, const V& v) : key(k), value(v) {}

    KeyValue(K&& k, V&& v) : key(std::move(k)), value(std::move(v)) {}

    bool operator==(const KeyValue<K, V>& other) const {
        return !(key < other.key) && !(other.key < key) && value == other.value;
    }

    bool operator!=(const KeyValue<K, V>& other) const {
        return !(*this == other);
    }

    bool operator<(const KeyValue<K, V>& other) const {
        return key < other.key;
    }
};

template <typename K, typename V>
std::ostream& operator<<(std::ostream& os, const KeyValue<K, V>& kv) {
    os << kv.key << ' ' << kv.value;
    return os;
}

template <typename K, typename V>
std::istream& operator>>(std::istream& is, KeyValue<K, V>& kv) {
    is >> kv.key >> kv.value;
    return is;
}

inline std::ostream& operator<<(std::ostream& os, const std::monostate&) {
    return os;
}

inline std::istream& operator>>(std::istream& is, std::monostate&) {
    return is;
}