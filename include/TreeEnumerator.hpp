#ifndef TREE_ENUMERATOR_HPP
#define TREE_ENUMERATOR_HPP

#include "IEnumerable.hpp"
#include "Exceptions.hpp"

enum class TraversalOrder {
    KLP,
    KPL,
    LPK,
    LKP,
    PLK,
    PKL
};

template <typename T>
struct TreeNode {
    T data;
    TreeNode<T>* left;
    TreeNode<T>* right;
    int height;

    explicit TreeNode(const T& value)
        : data(value), left(nullptr), right(nullptr), height(1) {}
};

template <typename T>
class TreeEnumerator : public IEnumerator<T> {
private:
    struct StackFrame {
        const TreeNode<T>* node;
        bool visited;
        StackFrame* next;
        StackFrame(const TreeNode<T>* n, bool v, StackFrame* nxt)
            : node(n), visited(v), next(nxt) {}
    };

    const TreeNode<T>* root;
    TraversalOrder order;
    StackFrame* stackTop;
    const TreeNode<T>* current;

    void push(const TreeNode<T>* node, bool visited = false) {
        if (!node) return;
        stackTop = new StackFrame(node, visited, stackTop);
    }

    StackFrame pop() {
        StackFrame top = *stackTop;
        StackFrame* old = stackTop;
        stackTop = stackTop->next;
        delete old;
        return top;
    }

    void clearStack() {
        while (stackTop) {
            StackFrame* old = stackTop;
            stackTop = stackTop->next;
            delete old;
        }
    }

    void expandFrame(const TreeNode<T>* node) {
        if (!node) return;
        switch (order) {
            case TraversalOrder::KLP:
                push(node->right, false);
                push(node->left, false);
                push(node, true);
                break;
            case TraversalOrder::KPL:
                push(node->left, false);
                push(node->right, false);
                push(node, true);
                break;
            case TraversalOrder::LPK:
                push(node, true);
                push(node->right, false);
                push(node->left, false);
                break;
            case TraversalOrder::LKP:
                push(node->right, false);
                push(node, true);
                push(node->left, false);
                break;
            case TraversalOrder::PLK:
                push(node, true);
                push(node->left, false);
                push(node->right, false);
                break;
            case TraversalOrder::PKL:
                push(node->left, false);
                push(node, true);
                push(node->right, false);
                break;
        }
    }

public:
    TreeEnumerator(const TreeNode<T>* rootNode, TraversalOrder traversalOrder = TraversalOrder::LKP)
        : root(rootNode), order(traversalOrder), stackTop(nullptr), current(nullptr) {
        reset();
    }

    ~TreeEnumerator() override {
        clearStack();
    }

    bool moveNext() override {
        while (stackTop) {
            StackFrame frame = pop();
            if (frame.visited) {
                current = frame.node;
                return true;
            }
            expandFrame(frame.node);
        }
        current = nullptr;
        return false;
    }

    const T& getCurrent() const override {
        if (!current) {
            throw EmptyContainerException("Enumerator does not point to a valid element");
        }
        return current->data;
    }

    void reset() override {
        clearStack();
        current = nullptr;
        if (root) {
            push(root, false);
        }
    }
};

#endif