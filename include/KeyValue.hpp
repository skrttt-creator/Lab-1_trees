#pragma once

template <typename K, typename V>
struct KeyValue {
    const K key;
    V value;

    KeyValue(const K& k, const V& v) : key(k), value(v) {}

    bool operator==(const KeyValue& other) const {
        return !(key < other.key) && !(other.key < key) && (value == other.value);
    }

    bool operator!=(const KeyValue& other) const {
        return !(*this == other);
    }
};
