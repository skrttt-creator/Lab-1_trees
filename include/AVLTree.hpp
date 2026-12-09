#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>
#include "ICollection.hpp"
#include "TreeEnumerator.hpp"
#include "Exceptions.hpp"


template <typename K, typename = void>
struct IsValidTreeKey : std::false_type {};

template <typename K>
struct IsValidTreeKey<K, std::void_t<
    decltype(std::declval<const K&>() < std::declval<const K&>())
>> : std::bool_constant<
    std::is_convertible_v<decltype(std::declval<const K&>() < std::declval<const K&>()), bool> &&
    !std::is_function_v<std::remove_pointer_t<std::decay_t<K>>>
> {};

template <typename K, typename V>
class AVLTree : public ICollection<std::pair<const K, V>> {
    static_assert(
        IsValidTreeKey<K>::value,
        "AVLTree key type K must define operator< returning bool and cannot be std::function or a function pointer"
    );

private:
    struct Node : public ITreeNode<std::pair<const K, V>> {
        std::pair<const K, V> data;
        Node* left;
        Node* right;
        int height;

        Node(const K& key, const V& value)
            : data(key, value), left(nullptr), right(nullptr), height(1) {}

        const std::pair<const K, V>& getData() const override {
            return data;
        }

        const ITreeNode<std::pair<const K, V>>* getLeft() const override {
            return left;
        }

        const ITreeNode<std::pair<const K, V>>* getRight() const override {
            return right;
        }
    };

    Node* root;
    size_t count;

    // Рантайм-защита ключа: отсекает NaN для вещественных чисел (float/double/long double)
    // и проверяет иррефлексивность строгого порядка (key < key всегда должно быть false).
    static void validateKey(const K& key) {
        if constexpr (std::is_floating_point_v<K>) {
            if (std::isnan(key)) {
                throw InvalidArgumentException("Key cannot be NaN");
            }
        }
        if (key < key) {
            throw InvalidArgumentException("Key violates strict weak ordering (key < key is true)");
        }
    }

    static bool entriesEqual(const std::pair<const K, V>& a, const std::pair<const K, V>& b) {
        return !(a.first < b.first) && !(b.first < a.first) && (a.second == b.second);
    }

    int getNodeHeight(const Node* node) const {
        return node ? node->height : 0;
    }

    void updateHeight(Node* node) {
        node->height = 1 + std::max(getNodeHeight(node->left), getNodeHeight(node->right));
    }

    int getBalanceFactor(const Node* node) const {
        return node ? getNodeHeight(node->left) - getNodeHeight(node->right) : 0;
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* t2 = x->right;
        x->right = y;
        y->left = t2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* t2 = y->left;
        y->left = x;
        x->right = t2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node* balance(Node* node) {
        updateHeight(node);
        int bf = getBalanceFactor(node);
        if (bf > 1) {
            if (getBalanceFactor(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        if (bf < -1) {
            if (getBalanceFactor(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        return node;
    }

    Node* insertNode(Node* node, const K& key, const V& value, bool& inserted) {
        if (!node) {
            inserted = true;
            return new Node(key, value);
        }
        if (key < node->data.first) {
            node->left = insertNode(node->left, key, value, inserted);
        } else if (node->data.first < key) {
            node->right = insertNode(node->right, key, value, inserted);
        } else {
            node->data.second = value;
            inserted = false;
            return node;
        }
        return balance(node);
    }

    Node* findMin(Node* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    Node* removeMin(Node* node) {
        if (!node->left) {
            return node->right;
        }
        node->left = removeMin(node->left);
        return balance(node);
    }

    Node* removeNode(Node* node, const K& key, bool& removed) {
        if (!node) {
            removed = false;
            return nullptr;
        }
        if (key < node->data.first) {
            node->left = removeNode(node->left, key, removed);
        } else if (node->data.first < key) {
            node->right = removeNode(node->right, key, removed);
        } else {
            removed = true;
            Node* leftChild = node->left;
            Node* rightChild = node->right;
            delete node;
            if (!rightChild) {
                return leftChild;
            }
            Node* minNode = findMin(rightChild);
            minNode->right = removeMin(rightChild);
            minNode->left = leftChild;
            return balance(minNode);
        }
        return balance(node);
    }

    const Node* findNode(const Node* node, const K& key) const {
        const Node* current = node;
        while (current) {
            if (key < current->data.first) {
                current = current->left;
            } else if (current->data.first < key) {
                current = current->right;
            } else {
                return current;
            }
        }
        return nullptr;
    }

    Node* findNode(Node* node, const K& key) {
        Node* current = node;
        while (current) {
            if (key < current->data.first) {
                current = current->left;
            } else if (current->data.first < key) {
                current = current->right;
            } else {
                return current;
            }
        }
        return nullptr;
    }

    Node* cloneNode(const Node* node) const {
        if (!node) {
            return nullptr;
        }
        Node* copy = new Node(node->data.first, node->data.second);
        copy->height = node->height;
        copy->left = cloneNode(node->left);
        copy->right = cloneNode(node->right);
        return copy;
    }

    size_t countNodes(const Node* node) const {
        if (!node) {
            return 0;
        }
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    void destroyNode(Node* node) {
        if (!node) {
            return;
        }
        destroyNode(node->left);
        destroyNode(node->right);
        delete node;
    }

    bool areIdentical(const Node* a, const Node* b) const {
        if (!a && !b) {
            return true;
        }
        if (!a || !b) {
            return false;
        }
        return entriesEqual(a->data, b->data) &&
               areIdentical(a->left, b->left) &&
               areIdentical(a->right, b->right);
    }

    bool isSubtree(const Node* mainNode, const Node* subNode) const {
        if (!subNode) {
            return true;
        }
        if (!mainNode) {
            return false;
        }
        if (areIdentical(mainNode, subNode)) {
            return true;
        }
        return isSubtree(mainNode->left, subNode) || isSubtree(mainNode->right, subNode);
    }

public:
    AVLTree() : root(nullptr), count(0) {}

    AVLTree(const AVLTree& other) : root(cloneNode(other.root)), count(other.count) {}

    AVLTree& operator=(const AVLTree& other) {
        if (this != &other) {
            AVLTree temp(other);
            std::swap(root, temp.root);
            std::swap(count, temp.count);
        }
        return *this;
    }

    AVLTree(AVLTree&& other) noexcept : root(other.root), count(other.count) {
        other.root = nullptr;
        other.count = 0;
    }

    AVLTree& operator=(AVLTree&& other) noexcept {
        if (this != &other) {
            destroyNode(root);
            root = other.root;
            count = other.count;
            other.root = nullptr;
            other.count = 0;
        }
        return *this;
    }

    ~AVLTree() override {
        destroyNode(root);
    }

    void insert(const K& key, const V& value) {
        validateKey(key);
        bool inserted = false;
        root = insertNode(root, key, value, inserted);
        if (inserted) {
            ++count;
        }
    }

    bool remove(const K& key) {
        validateKey(key);
        bool removed = false;
        root = removeNode(root, key, removed);
        if (removed) {
            --count;
        }
        return removed;
    }

    bool contains(const K& key) const {
        validateKey(key);
        return findNode(root, key) != nullptr;
    }

    V& get(const K& key) {
        validateKey(key);
        Node* found = findNode(root, key);
        if (!found) {
            throw KeyNotFoundException("Key not found in AVLTree");
        }
        return found->data.second;
    }

    const V& get(const K& key) const {
        validateKey(key);
        const Node* found = findNode(root, key);
        if (!found) {
            throw KeyNotFoundException("Key not found in AVLTree");
        }
        return found->data.second;
    }

    V* tryGet(const K& key) {
        validateKey(key);
        Node* found = findNode(root, key);
        return found ? &found->data.second : nullptr;
    }

    const V* tryGet(const K& key) const {
        validateKey(key);
        const Node* found = findNode(root, key);
        return found ? &found->data.second : nullptr;
    }

    V& operator[](const K& key) {
        validateKey(key);
        Node* found = findNode(root, key);
        if (!found) {
            insert(key, V{});
            found = findNode(root, key);
        }
        return found->data.second;
    }

    size_t getSize() const override {
        return count;
    }

    bool isEmpty() const override {
        return count == 0;
    }

    int getHeight() const {
        return getNodeHeight(root);
    }

    void clear() override {
        destroyNode(root);
        root = nullptr;
        count = 0;
    }

    const ITreeNode<std::pair<const K, V>>* getRootNode() const {
        return root;
    }

    std::unique_ptr<IEnumerator<std::pair<const K, V>>> getEnumerator() const override {
        return std::make_unique<TreeEnumerator<std::pair<const K, V>>>(root, TraversalOrder::LKP);
    }

    std::unique_ptr<IEnumerator<std::pair<const K, V>>> getEnumerator(TraversalOrder order) const {
        return std::make_unique<TreeEnumerator<std::pair<const K, V>>>(root, order);
    }

    AVLTree<K, V> extractSubtree(const K& key) const {
        validateKey(key);
        const Node* found = findNode(root, key);
        if (!found) {
            throw KeyNotFoundException("Subtree root key not found in AVLTree");
        }
        AVLTree<K, V> subtree;
        subtree.root = cloneNode(found);
        subtree.count = countNodes(subtree.root);
        return subtree;
    }

    bool containsSubtree(const AVLTree<K, V>& other) const {
        return isSubtree(root, other.root);
    }

    AVLTree<K, V> merge(const AVLTree<K, V>& other) const {
        AVLTree<K, V> result(*this);
        auto it = other.getEnumerator(TraversalOrder::KLP);
        while (it->moveNext()) {
            const auto& entry = it->getCurrent();
            result.insert(entry.first, entry.second);
        }
        return result;
    }

    bool operator==(const AVLTree<K, V>& other) const {
        if (count != other.count) {
            return false;
        }
        auto itA = getEnumerator(TraversalOrder::LKP);
        auto itB = other.getEnumerator(TraversalOrder::LKP);
        while (itA->moveNext() && itB->moveNext()) {
            if (!entriesEqual(itA->getCurrent(), itB->getCurrent())) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const AVLTree<K, V>& other) const {
        return !(*this == other);
    }
};
