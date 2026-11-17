#include <cassert>
#include <iostream>
#include <string>
#include "../include/BinarySearchTree.hpp"
#include "../include/Set.hpp"
#include "../include/CustomTypes.hpp"

void testBSTBasicAndBalancing() {
    BinarySearchTree<int> tree;
    assert(tree.isEmpty());
    assert(tree.getSize() == 0);

    for (int i = 1; i <= 100; ++i) {
        assert(tree.insert(i));
    }
    assert(!tree.insert(50));
    assert(tree.getSize() == 100);
    assert(tree.isBalanced());
    assert(tree.getTreeHeight() <= 8);

    for (int i = 1; i <= 100; ++i) {
        assert(tree.contains(i));
    }
    assert(!tree.contains(101));

    assert(tree.remove(1));
    assert(tree.remove(50));
    assert(tree.remove(100));
    assert(!tree.remove(999));
    assert(tree.getSize() == 97);
    assert(tree.isBalanced());
}

void testBSTTraversalsAndSerialization() {
    BinarySearchTree<int> tree;
    tree.insert(20);
    tree.insert(10);
    tree.insert(30);
    tree.insert(5);
    tree.insert(15);

    assert(tree.toString(TraversalOrder::LKP) == "5 10 15 20 30");
    assert(tree.toString(TraversalOrder::KLP) == "20 10 5 15 30");
    assert(tree.toString(TraversalOrder::LPK) == "5 15 10 30 20");
    assert(tree.toString(TraversalOrder::PKL) == "30 20 15 10 5");

    std::string serialized = tree.toString(TraversalOrder::KLP);
    BinarySearchTree<int> restored;
    restored.fromString(serialized, TraversalOrder::KLP);
    assert(tree == restored);
}

void testBSTMapWhereReduce() {
    BinarySearchTree<int> tree;
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    tree.insert(4);
    tree.insert(5);

    auto mapped = tree.map([](const int& x) { return x * 10; });
    assert(mapped.toString(TraversalOrder::LKP) == "10 20 30 40 50");

    auto filtered = tree.where([](const int& x) { return x % 2 == 0; });
    assert(filtered.getSize() == 2);
    assert(filtered.contains(2) && filtered.contains(4));

    int sum = tree.reduce([](const int& x, const int& acc) { return x + acc; }, 0);
    assert(sum == 15);
}

void testBSTSubtreesAndMerge() {
    BinarySearchTree<int> tree;
    for (int v : {40, 20, 60, 10, 30, 50, 70}) {
        tree.insert(v);
    }

    BinarySearchTree<int> sub = tree.extractSubtree(20);
    assert(sub.getSize() == 3);
    assert(sub.contains(20) && sub.contains(10) && sub.contains(30));
    assert(tree.containsSubtree(sub));

    BinarySearchTree<int> other;
    other.insert(100);
    other.insert(20);
    assert(!tree.containsSubtree(other));

    BinarySearchTree<int> merged = tree + other;
    assert(merged.getSize() == 8);
    assert(merged.contains(100));
}

void testSetOperations() {
    Set<int> s1;
    Set<int> s2;

    for (int v : {1, 2, 3, 4}) s1.insert(v);
    for (int v : {3, 4, 5, 6}) s2.insert(v);

    Set<int> u = s1 + s2;
    assert(u.getSize() == 6);
    assert(u.toString() == "1 2 3 4 5 6");

    Set<int> inter = s1 * s2;
    assert(inter.getSize() == 2);
    assert(inter.toString() == "3 4");

    Set<int> diff = s1 - s2;
    assert(diff.getSize() == 2);
    assert(diff.toString() == "1 2");

    assert(inter <= s1);
    assert(inter <= s2);
    assert(!(s1 <= s2));

    Set<int> restored;
    restored.fromString(u.toString());
    assert(restored == u);
}

void testCustomTypes() {
    BinarySearchTree<Complex> cTree;
    cTree.insert(Complex(1.0, 2.0));
    cTree.insert(Complex(3.0, -4.0));
    cTree.insert(Complex(0.0, 1.0));
    assert(cTree.getSize() == 3);
    assert(cTree.contains(Complex(1.0, 2.0)));

    BinarySearchTree<Student> sTree;
    sTree.insert(Student(4510, 100200, "Alexandr", "Kamyshev", "B25-517"));
    sTree.insert(Student(4510, 100100, "Ivan", "Petrov", "B25-517"));
    assert(sTree.getSize() == 2);
    assert(sTree.getFirst().getFirstName() == "Ivan");

    BinarySearchTree<Teacher> tTree;
    tTree.insert(Teacher(5000, 111222, "Roman", "Viktorovich", "Info"));
    assert(tTree.contains(Teacher(5000, 111222, "", "", "")));

    BinarySearchTree<FuncWrapper> fTree;
    fTree.insert(FuncWrapper(&funcSquare, 2));
    fTree.insert(FuncWrapper(&funcInc1, 1));
    fTree.insert(FuncWrapper(&funcCube, 3));
    assert(fTree.getSize() == 3);
    assert(fTree.getFirst().evaluate(5) == 6);
}

void testExceptions() {
    BinarySearchTree<int> emptyTree;
    bool caught = false;
    try {
        emptyTree.remove(10);
    } catch (const EmptyContainerException&) {
        caught = true;
    }
    assert(caught);

    caught = false;
    try {
        emptyTree.getFirst();
    } catch (const EmptyContainerException&) {
        caught = true;
    }
    assert(caught);

    emptyTree.insert(5);
    caught = false;
    try {
        emptyTree.extractSubtree(99);
    } catch (const ElementNotFoundException&) {
        caught = true;
    }
    assert(caught);

    caught = false;
    try {
        emptyTree.fromString("10 20 invalid_number 30");
    } catch (const FormatParseException&) {
        caught = true;
    }
    assert(caught);
}

void runAllUnitTests() {
    testBSTBasicAndBalancing();
    testBSTTraversalsAndSerialization();
    testBSTMapWhereReduce();
    testBSTSubtreesAndMerge();
    testSetOperations();
    testCustomTypes();
    testExceptions();
    std::cout << "[OK] Все модульные тесты успешно пройдены!\n";
}