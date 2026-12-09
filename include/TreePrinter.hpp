#pragma once

#include <iostream>
#include <string>
#include <utility>
#include <variant>
#include "TreeEnumerator.hpp"
#include "AVLTree.hpp"

namespace TreePrinter {

    namespace detail {

        template <typename T>
        void printValue(std::ostream& os, const T& data) {
            os << data;
        }

        template <typename K, typename V>
        void printValue(std::ostream& os, const std::pair<const K, V>& entry) {
            os << "[" << entry.first << ": " << entry.second << "]";
        }

        template <typename K>
        void printValue(std::ostream& os, const std::pair<const K, std::monostate>& entry) {
            os << entry.first;
        }

        template <typename T>
        void printNode(const ITreeNode<T>* node, const std::string& prefix, bool hasSibling, const char* tag, std::ostream& os) {
            if (!node) {
                return;
            }
            os << prefix << (hasSibling ? "|-- " : "\\-- ") << tag;
            printValue(os, node->getData());
            os << "\n";

            std::string childPrefix = prefix + (hasSibling ? "|   " : "    ");
            if (node->getLeft()) {
                printNode(node->getLeft(), childPrefix, node->getRight() != nullptr, "L: ", os);
            }
            if (node->getRight()) {
                printNode(node->getRight(), childPrefix, false, "R: ", os);
            }
        }

    }

    template <typename T>
    void print(const ITreeNode<T>* root, std::ostream& os = std::cout) {
        if (!root) {
            os << "(empty)\n";
            return;
        }
        detail::printValue(os, root->getData());
        os << "\n";
        if (root->getLeft()) {
            detail::printNode(root->getLeft(), "", root->getRight() != nullptr, "L: ", os);
        }
        if (root->getRight()) {
            detail::printNode(root->getRight(), "", false, "R: ", os);
        }
    }

    template <typename K, typename V>
    void print(const AVLTree<K, V>& tree, std::ostream& os = std::cout) {
        print(tree.getRootNode(), os);
    }

}
