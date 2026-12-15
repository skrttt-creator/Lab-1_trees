#pragma once

#include <sstream>
#include <string>
#include "KeyValue.hpp"
#include "AVLTree.hpp"
#include "IEnumerable.hpp"
#include "Exceptions.hpp"

namespace TreeSerializer {

    namespace detail {

        template <typename T>
        void writeItem(std::ostream& os, const T& item) {
            os << item;
        }

        template <typename K, typename V>
        void writeItem(std::ostream& os, const KeyValue<K, V>& entry) {
            os << entry.key << ' ' << entry.value;
        }

    }

    template <typename T>
    std::string toString(const IEnumerable<T>& collection) {
        std::ostringstream oss;
        auto it = collection.getEnumerator();
        bool first = true;
        while (it->moveNext()) {
            if (!first) {
                oss << ' ';
            }
            detail::writeItem(oss, it->getCurrent());
            first = false;
        }
        return oss.str();
    }

    template <ValidTreeKey K, typename V>
    std::string toString(const AVLTree<K, V>& tree, TraversalOrder order = TraversalOrder::KLP) {
        std::ostringstream oss;
        auto it = tree.getEnumerator(order);
        bool first = true;
        while (it->moveNext()) {
            if (!first) {
                oss << ' ';
            }
            detail::writeItem(oss, it->getCurrent());
            first = false;
        }
        return oss.str();
    }

    template <ValidTreeKey K, typename V>
    AVLTree<K, V> fromString(const std::string& str) {
        AVLTree<K, V> tree;
        std::istringstream iss(str);
        while (true) {
            iss >> std::ws;
            if (iss.eof()) {
                break;
            }
            K key{};
            V value{};
            if (!(iss >> key >> value)) {
                throw FormatParseException("Failed to parse key-value pair from string");
            }
            tree.insert(key, value);
        }
        return tree;
    }

}
