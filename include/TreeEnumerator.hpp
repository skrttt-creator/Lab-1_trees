#pragma once

#include <memory>
#include <utility>
#include "KeyValue.hpp"
#include "IEnumerable.hpp"
#include "Exceptions.hpp"

enum class TraversalOrder {
    KLP,
    KPL,
    LKP,
    PKL,
    LPK,
    PLK
};

template <typename T>
class ITreeNode {
public:
    virtual ~ITreeNode() = default;
    virtual const T& getData() const = 0;
    virtual const ITreeNode<T>* getLeft() const = 0;
    virtual const ITreeNode<T>* getRight() const = 0;
};

template <typename T>
class TreeEnumerator : public IEnumerator<T> {
private:
    struct StackFrame {
        const ITreeNode<T>* node;
        bool visited;
        StackFrame* next;

        StackFrame(const ITreeNode<T>* n, bool v, StackFrame* nxt)
            : node(n), visited(v), next(nxt) {}
    };

    const ITreeNode<T>* root;
    TraversalOrder order;
    StackFrame* stackTop;
    const ITreeNode<T>* current;

    void push(const ITreeNode<T>* node, bool visited) {
        if (!node) {
            return;
        }
        stackTop = new StackFrame(node, visited, stackTop);
    }

    void pop(const ITreeNode<T>*& outNode, bool& outVisited) {
        StackFrame* top = stackTop;
        outNode = top->node;
        outVisited = top->visited;
        stackTop = top->next;
        delete top;
    }

    void clearStack() {
        while (stackTop) {
            StackFrame* next = stackTop->next;
            delete stackTop;
            stackTop = next;
        }
    }

    void expandFrame(const ITreeNode<T>* node) {
        switch (order) {
            case TraversalOrder::KLP:
                push(node->getRight(), false);
                push(node->getLeft(), false);
                push(node, true);
                break;
            case TraversalOrder::KPL:
                push(node->getLeft(), false);
                push(node->getRight(), false);
                push(node, true);
                break;
            case TraversalOrder::LKP:
                push(node->getRight(), false);
                push(node, true);
                push(node->getLeft(), false);
                break;
            case TraversalOrder::PKL:
                push(node->getLeft(), false);
                push(node, true);
                push(node->getRight(), false);
                break;
            case TraversalOrder::LPK:
                push(node, true);
                push(node->getRight(), false);
                push(node->getLeft(), false);
                break;
            case TraversalOrder::PLK:
                push(node, true);
                push(node->getLeft(), false);
                push(node->getRight(), false);
                break;
        }
    }

public:
    TreeEnumerator(const ITreeNode<T>* rootNode, TraversalOrder traversalOrder = TraversalOrder::LKP)
        : root(rootNode), order(traversalOrder), stackTop(nullptr), current(nullptr) {
        reset();
    }

    TreeEnumerator(const TreeEnumerator&) = delete;
    TreeEnumerator& operator=(const TreeEnumerator&) = delete;

    ~TreeEnumerator() override {
        clearStack();
    }

    bool moveNext() override {
        while (stackTop) {
            const ITreeNode<T>* node = nullptr;
            bool visited = false;
            pop(node, visited);
            if (visited) {
                current = node;
                return true;
            }
            expandFrame(node);
        }
        current = nullptr;
        return false;
    }

    const T& getCurrent() const override {
        if (!current) {
            throw InvalidOperationException("Enumerator is not positioned on a valid element");
        }
        return current->getData();
    }

    void reset() override {
        clearStack();
        current = nullptr;
        if (root) {
            push(root, false);
        }
    }
};

template <typename K, typename V>
class KeyEnumerator : public IEnumerator<K> {
private:
    std::unique_ptr<IEnumerator<KeyValue<K, V>>> inner;

public:
    explicit KeyEnumerator(std::unique_ptr<IEnumerator<KeyValue<K, V>>> enumerator)
        : inner(std::move(enumerator)) {}

    bool moveNext() override {
        return inner->moveNext();
    }

    const K& getCurrent() const override {
        return inner->getCurrent().key;
    }

    void reset() override {
        inner->reset();
    }
};
