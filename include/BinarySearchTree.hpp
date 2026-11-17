#ifndef BINARY_SEARCH_TREE_HPP
#define BINARY_SEARCH_TREE_HPP

#include <functional>
#include <sstream>
#include <string>
#include <algorithm>
#include <iostream>
#include "ICollection.hpp"
#include "IEnumerable.hpp"
#include "TreeEnumerator.hpp"
#include "Exceptions.hpp"

template <typename T>
class BinarySearchTree : public ICollection<T>, public IEnumerable<T> {
private:
    TreeNode<T>* root;
    std::size_t size;

    int getHeight(const TreeNode<T>* node) const {
        return node ? node->height : 0;
    }

    int getBalanceFactor(const TreeNode<T>* node) const {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    void updateHeight(TreeNode<T>* node) {
        if (node) {
            node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
        }
    }

    TreeNode<T>* rotateRight(TreeNode<T>* y) {
        TreeNode<T>* x = y->left;
        TreeNode<T>* t2 = x->right;
        x->right = y;
        y->left = t2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    TreeNode<T>* rotateLeft(TreeNode<T>* x) {
        TreeNode<T>* y = x->right;
        TreeNode<T>* t2 = y->left;
        y->left = x;
        x->right = t2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    TreeNode<T>* balanceNode(TreeNode<T>* node) {
        if (!node) return nullptr;
        updateHeight(node);
        int balance = getBalanceFactor(node);

        if (balance > 1) {
            if (getBalanceFactor(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        if (balance < -1) {
            if (getBalanceFactor(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        return node;
    }

    TreeNode<T>* insertNode(TreeNode<T>* node, const T& value, bool& inserted) {
        if (!node) {
            inserted = true;
            return new TreeNode<T>(value);
        }
        if (value < node->data) {
            node->left = insertNode(node->left, value, inserted);
        } else if (node->data < value) {
            node->right = insertNode(node->right, value, inserted);
        } else {
            inserted = false;
            return node;
        }
        return balanceNode(node);
    }

    TreeNode<T>* findMinNode(TreeNode<T>* node) const {
        TreeNode<T>* current = node;
        while (current && current->left) {
            current = current->left;
        }
        return current;
    }

    TreeNode<T>* removeNode(TreeNode<T>* node, const T& value, bool& removed) {
        if (!node) {
            removed = false;
            return nullptr;
        }
        if (value < node->data) {
            node->left = removeNode(node->left, value, removed);
        } else if (node->data < value) {
            node->right = removeNode(node->right, value, removed);
        } else {
            removed = true;
            if (!node->left || !node->right) {
                TreeNode<T>* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            } else {
                TreeNode<T>* temp = findMinNode(node->right);
                node->data = temp->data;
                bool dummy = false;
                node->right = removeNode(node->right, temp->data, dummy);
            }
        }
        return balanceNode(node);
    }

    const TreeNode<T>* findNode(const TreeNode<T>* node, const T& value) const {
        while (node) {
            if (value < node->data) {
                node = node->left;
            } else if (node->data < value) {
                node = node->right;
            } else {
                return node;
            }
        }
        return nullptr;
    }

    void destroyTree(TreeNode<T>* node) {
        if (!node) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    TreeNode<T>* cloneTree(const TreeNode<T>* node, std::size_t& count) const {
        if (!node) return nullptr;
        TreeNode<T>* newNode = new TreeNode<T>(node->data);
        newNode->height = node->height;
        count++;
        newNode->left = cloneTree(node->left, count);
        newNode->right = cloneTree(node->right, count);
        return newNode;
    }

    bool areIdentical(const TreeNode<T>* a, const TreeNode<T>* b) const {
        if (!a && !b) return true;
        if (!a || !b) return false;
        return (a->data == b->data) &&
               areIdentical(a->left, b->left) &&
               areIdentical(a->right, b->right);
    }

    void printTreeHelper(const TreeNode<T>* node, const std::string& prefix, bool isLeft, std::ostream& os) const {
        if (!node) return;
        os << prefix << (isLeft ? "|-- " : "\\-- ") << node->data << "\n";
        printTreeHelper(node->left, prefix + (isLeft ? "|   " : "    "), true, os);
        printTreeHelper(node->right, prefix + (isLeft ? "|   " : "    "), false, os);
    }

public:
    BinarySearchTree() : root(nullptr), size(0) {}

    BinarySearchTree(const BinarySearchTree<T>& other) : root(nullptr), size(0) {
        root = cloneTree(other.root, size);
    }

    BinarySearchTree(BinarySearchTree<T>&& other) noexcept
        : root(other.root), size(other.size) {
        other.root = nullptr;
        other.size = 0;
    }

    BinarySearchTree<T>& operator=(const BinarySearchTree<T>& other) {
        if (this != &other) {
            clear();
            root = cloneTree(other.root, size);
        }
        return *this;
    }

    BinarySearchTree<T>& operator=(BinarySearchTree<T>&& other) noexcept {
        if (this != &other) {
            clear();
            root = other.root;
            size = other.size;
            other.root = nullptr;
            other.size = 0;
        }
        return *this;
    }

    ~BinarySearchTree() override {
        clear();
    }

    bool insert(const T& item) {
        bool inserted = false;
        root = insertNode(root, item, inserted);
        if (inserted) {
            size++;
        }
        return inserted;
    }

    void add(const T& item) override {
        insert(item);
    }

    bool remove(const T& item) override {
        if (!root) {
            throw EmptyContainerException("Cannot remove from an empty tree");
        }
        bool removed = false;
        root = removeNode(root, item, removed);
        if (removed) {
            size--;
        }
        return removed;
    }

    void removeStrict(const T& item) {
        if (!remove(item)) {
            throw ElementNotFoundException("Element to remove not found in tree");
        }
    }

    bool contains(const T& item) const override {
        return findNode(root, item) != nullptr;
    }

    std::size_t getSize() const override {
        return size;
    }

    bool isEmpty() const override {
        return size == 0;
    }

    int getTreeHeight() const {
        return getHeight(root);
    }

    bool isBalanced() const {
        return checkBalanced(root);
    }

    T getFirst() const override {
        if (!root) {
            throw EmptyContainerException("Tree is empty");
        }
        return findMinNode(root)->data;
    }

    T getRootValue() const {
        if (!root) {
            throw EmptyContainerException("Tree is empty");
        }
        return root->data;
    }

    void clear() override {
        destroyTree(root);
        root = nullptr;
        size = 0;
    }

    std::unique_ptr<IEnumerator<T>> getEnumerator() const override {
        return std::make_unique<TreeEnumerator<T>>(root, TraversalOrder::LKP);
    }

    std::unique_ptr<IEnumerator<T>> getEnumerator(TraversalOrder order) const {
        return std::make_unique<TreeEnumerator<T>>(root, order);
    }

    BinarySearchTree<T> map(std::function<T(const T&)> func) const {
        if (!func) {
            throw InvalidArgumentException("Mapping function cannot be null");
        }
        BinarySearchTree<T> result;
        TreeEnumerator<T> it(root, TraversalOrder::KLP);
        while (it.moveNext()) {
            result.insert(func(it.getCurrent()));
        }
        return result;
    }

    BinarySearchTree<T> where(std::function<bool(const T&)> predicate) const {
        if (!predicate) {
            throw InvalidArgumentException("Predicate function cannot be null");
        }
        BinarySearchTree<T> result;
        TreeEnumerator<T> it(root, TraversalOrder::KLP);
        while (it.moveNext()) {
            const T& val = it.getCurrent();
            if (predicate(val)) {
                result.insert(val);
            }
        }
        return result;
    }

    T reduce(std::function<T(const T&, const T&)> func, const T& initial) const {
        if (!func) {
            throw InvalidArgumentException("Reduction function cannot be null");
        }
        T accumulator = initial;
        TreeEnumerator<T> it(root, TraversalOrder::LKP);
        while (it.moveNext()) {
            accumulator = func(it.getCurrent(), accumulator);
        }
        return accumulator;
    }

    BinarySearchTree<T> merge(const BinarySearchTree<T>& other) const {
        BinarySearchTree<T> result(*this);
        TreeEnumerator<T> it(other.root, TraversalOrder::KLP);
        while (it.moveNext()) {
            result.insert(it.getCurrent());
        }
        return result;
    }

    BinarySearchTree<T> extractSubtree(const T& key) const {
        if (!root) {
            throw EmptyContainerException("Cannot extract subtree from an empty tree");
        }
        const TreeNode<T>* target = findNode(root, key);
        if (!target) {
            throw ElementNotFoundException("Subtree root key not found");
        }
        BinarySearchTree<T> sub;
        sub.root = cloneTree(target, sub.size);
        return sub;
    }

    bool containsSubtree(const BinarySearchTree<T>& subtree) const {
        if (subtree.isEmpty()) return true;
        if (isEmpty()) return false;
        const TreeNode<T>* candidate = findNode(root, subtree.root->data);
        if (!candidate) return false;
        return areIdentical(candidate, subtree.root);
    }

    std::string toString(TraversalOrder order = TraversalOrder::KLP) const {
        std::ostringstream oss;
        TreeEnumerator<T> it(root, order);
        bool first = true;
        while (it.moveNext()) {
            if (!first) oss << " ";
            oss << it.getCurrent();
            first = false;
        }
        return oss.str();
    }

    void fromString(const std::string& str, TraversalOrder order = TraversalOrder::KLP) {
        clear();
        if (str.empty()) return;

        std::istringstream iss(str);
        std::size_t capacity = 16;
        std::size_t count = 0;
        T* buffer = new T[capacity];

        T item;
        while (iss >> item) {
            if (count == capacity) {
                capacity *= 2;
                T* newBuf = new T[capacity];
                for (std::size_t i = 0; i < count; ++i) {
                    newBuf[i] = buffer[i];
                }
                delete[] buffer;
                buffer = newBuf;
            }
            buffer[count++] = item;
        }

        if (!iss.eof() && iss.fail()) {
            delete[] buffer;
            clear();
            throw FormatParseException("Failed to parse elements from string");
        }

        if (order == TraversalOrder::LPK || order == TraversalOrder::PLK) {
            for (std::size_t i = count; i > 0; --i) {
                insert(buffer[i - 1]);
            }
        } else {
            for (std::size_t i = 0; i < count; ++i) {
                insert(buffer[i]);
            }
        }

        delete[] buffer;
    }

    bool operator==(const BinarySearchTree<T>& other) const {
        if (size != other.size) return false;
        TreeEnumerator<T> it1(root, TraversalOrder::LKP);
        TreeEnumerator<T> it2(other.root, TraversalOrder::LKP);
        while (it1.moveNext() && it2.moveNext()) {
            if (!(it1.getCurrent() == it2.getCurrent())) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const BinarySearchTree<T>& other) const {
        return !(*this == other);
    }

    BinarySearchTree<T> operator+(const BinarySearchTree<T>& other) const {
        return merge(other);
    }

    void printStructure(std::ostream& os = std::cout) const {
        if (!root) {
            os << "(empty tree)\n";
            return;
        }
        os << root->data << "\n";
        printTreeHelper(root->left, "", true, os);
        printTreeHelper(root->right, "", false, os);
    }

private:
    bool checkBalanced(const TreeNode<T>* node) const {
        if (!node) return true;
        int bf = getBalanceFactor(node);
        if (bf < -1 || bf > 1) return false;
        return checkBalanced(node->left) && checkBalanced(node->right);
    }
};

#endif