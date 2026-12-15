#include "Tests.hpp"

#include <cmath>
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

#include "AVLTree.hpp"
#include "CustomTypes.hpp"
#include "DynamicArray.hpp"
#include "Exceptions.hpp"
#include "Set.hpp"
#include "TreeAlgorithms.hpp"
#include "TreeSerializer.hpp"

namespace {

    template <typename K, typename V>
    concept CanInstantiateAVLTree = requires { typename AVLTree<K, V>; };

    template <typename T>
    concept CanInstantiateSet = requires { typename Set<T>; };

    void assertTrue(bool condition, const std::string& message) {
        if (!condition) {
            throw std::runtime_error("Test failed: " + message);
        }
    }

    double squareFunc(double x) {
        return x * x;
    }

    double doubleFunc(double x) {
        return x * 2.0;
    }

    void testAVLCoreAndBalance() {
        AVLTree<int, std::string> tree;
        assertTrue(tree.isEmpty(), "new tree should be empty");

        tree.insert(10, "ten");
        tree.insert(20, "twenty");
        tree.insert(30, "thirty");
        assertTrue(tree.getSize() == 3, "size after 3 inserts");
        assertTrue(tree.getHeight() == 2, "AVL rotation keeps height 2 for 3 nodes");
        assertTrue(tree.get(20) == "twenty", "get existing key");

        tree.insert(20, "TWENTY");
        assertTrue(tree.getSize() == 3, "duplicate key updates value without increasing size");
        assertTrue(tree.get(20) == "TWENTY", "value updated on duplicate key");

        tree[40] = "forty";
        assertTrue(tree.contains(40) && tree.get(40) == "forty", "operator[] inserts new key");
        assertTrue(tree.tryGet(999) == nullptr, "tryGet returns nullptr for missing key");

        bool caughtNotFound = false;
        try {
            tree.get(999);
        } catch (const KeyNotFoundException&) {
            caughtNotFound = true;
        }
        assertTrue(caughtNotFound, "get throws KeyNotFoundException for missing key");

        assertTrue(tree.remove(20), "remove existing key");
        assertTrue(!tree.contains(20), "removed key not present");
        assertTrue(!tree.remove(20), "removing absent key returns false");

        AVLTree<int, int> bigTree;
        const int n = 1000;
        for (int i = 0; i < n; ++i) {
            bigTree.insert(i, i * 10);
        }
        assertTrue(bigTree.getSize() == static_cast<size_t>(n), "size after 1000 sorted inserts");
        double maxAllowedHeight = 1.44 * std::log2(static_cast<double>(n) + 2.0);
        assertTrue(bigTree.getHeight() <= static_cast<int>(std::ceil(maxAllowedHeight)),
                   "AVL height within theoretical bound");

        for (int i = 0; i < n; i += 2) {
            assertTrue(bigTree.remove(i), "remove even keys");
        }
        assertTrue(bigTree.getSize() == 500, "size after removing half");
        for (int i = 1; i < n; i += 2) {
            assertTrue(bigTree.get(i) == i * 10, "odd keys remain intact");
        }
    }

    void testKeyValidation() {
        // 1. Проверка концепта ValidTreeKey и ограничений на инстанцирование шаблонов (C++20 concepts):
        static_assert(!ValidTreeKey<std::function<double(double)>>,
                      "std::function must be rejected as key");
        static_assert(!ValidTreeKey<MathFunc>,
                      "Raw function pointer must be rejected as key");
        static_assert(!ValidTreeKey<Student>,
                      "Student (no operator<) must be rejected as key");
        static_assert(!ValidTreeKey<Teacher>,
                      "Teacher (no operator<) must be rejected as key");

        static_assert(!CanInstantiateAVLTree<std::function<double(double)>, int>,
                      "AVLTree with std::function key must fail concept constraint");
        static_assert(!CanInstantiateAVLTree<MathFunc, int>,
                      "AVLTree with raw function pointer key must fail concept constraint");
        static_assert(!CanInstantiateSet<std::function<double(double)>>,
                      "Set with std::function must fail concept constraint");
        static_assert(CanInstantiateAVLTree<std::string, std::function<double(double)>>,
                      "AVLTree with std::function value must satisfy concept constraint");

        static_assert(ValidTreeKey<int>, "int must be valid key");
        static_assert(ValidTreeKey<double>, "double must be valid key");
        static_assert(ValidTreeKey<std::string>, "std::string must be valid key");
        static_assert(ValidTreeKey<PersonID>, "PersonID must be valid key");
        static_assert(ValidTreeKey<Complex>, "Complex must be valid key");

        // 2. std::function свободно хранится как ЗНАЧЕНИЕ V в KeyValue<K, V>:
        AVLTree<std::string, std::function<double(double)>> fnTree;
        fnTree.insert("square", [](double x) { return x * x; });
        fnTree.insert("cube", [](double x) { return x * x * x; });
        assertTrue(std::fabs(fnTree.get("square")(5.0) - 25.0) < 1e-9, "std::function as value works");
        assertTrue(std::fabs(fnTree.get("cube")(3.0) - 27.0) < 1e-9, "std::function cube value works");

        // 3. Рантайм-защита: NaN в качестве ключа double бросает InvalidArgumentException:
        AVLTree<double, int> dTree;
        dTree.insert(1.5, 10);
        double nanKey = std::numeric_limits<double>::quiet_NaN();

        bool caughtInsertNaN = false;
        try {
            dTree.insert(nanKey, 20);
        } catch (const InvalidArgumentException&) {
            caughtInsertNaN = true;
        }
        assertTrue(caughtInsertNaN, "AVLTree::insert(NaN) throws InvalidArgumentException");
        assertTrue(dTree.getSize() == 1 && dTree.get(1.5) == 10, "tree remains intact after NaN rejection");

        bool caughtContainsNaN = false;
        try {
            (void)dTree.contains(nanKey);
        } catch (const InvalidArgumentException&) {
            caughtContainsNaN = true;
        }
        assertTrue(caughtContainsNaN, "AVLTree::contains(NaN) throws InvalidArgumentException");

        Set<double> dSet;
        dSet.insert(3.14);
        bool caughtSetNaN = false;
        try {
            dSet.insert(nanKey);
        } catch (const InvalidArgumentException&) {
            caughtSetNaN = true;
        }
        assertTrue(caughtSetNaN, "Set::insert(NaN) throws InvalidArgumentException");
        assertTrue(dSet.getSize() == 1, "Set remains intact after NaN rejection");
    }

    void testRuleOfFive() {
        AVLTree<int, std::string> a;
        a.insert(1, "one");
        a.insert(2, "two");
        a.insert(3, "three");

        AVLTree<int, std::string> b(a);
        assertTrue(a == b, "copy constructor produces equal tree");
        b.insert(4, "four");
        assertTrue(a != b && !a.contains(4), "deep copy independence");

        AVLTree<int, std::string> c;
        c = a;
        assertTrue(c == a, "copy assignment produces equal tree");

        AVLTree<int, std::string> d(std::move(b));
        assertTrue(d.getSize() == 4 && b.isEmpty(), "move constructor transfers ownership");

        AVLTree<int, std::string> e;
        e = std::move(d);
        assertTrue(e.getSize() == 4 && d.isEmpty(), "move assignment transfers ownership");
    }

    void testTraversalsAndEnumerator() {
        AVLTree<int, int> tree;
        tree.insert(20, 20);
        tree.insert(10, 10);
        tree.insert(30, 30);
        tree.insert(5, 5);

        auto collect = [&tree](TraversalOrder order) {
            DynamicArray<int> out;
            auto it = tree.getEnumerator(order);
            while (it->moveNext()) {
                out.pushBack(it->getCurrent().key);
            }
            return out;
        };

        assertTrue(collect(TraversalOrder::KLP) == DynamicArray<int>({20, 10, 5, 30}), "KLP order");
        assertTrue(collect(TraversalOrder::KPL) == DynamicArray<int>({20, 30, 10, 5}), "KPL order");
        assertTrue(collect(TraversalOrder::LKP) == DynamicArray<int>({5, 10, 20, 30}), "LKP order");
        assertTrue(collect(TraversalOrder::PKL) == DynamicArray<int>({30, 20, 10, 5}), "PKL order");
        assertTrue(collect(TraversalOrder::LPK) == DynamicArray<int>({5, 10, 30, 20}), "LPK order");
        assertTrue(collect(TraversalOrder::PLK) == DynamicArray<int>({30, 5, 10, 20}), "PLK order");

        auto it = tree.getEnumerator(TraversalOrder::LKP);
        bool caughtInvalid = false;
        try {
            (void)it->getCurrent();
        } catch (const InvalidOperationException&) {
            caughtInvalid = true;
        }
        assertTrue(caughtInvalid, "getCurrent before moveNext throws");

        assertTrue(it->moveNext() && it->getCurrent().key == 5, "first moveNext");
        it->reset();
        assertTrue(it->moveNext() && it->getCurrent().key == 5, "reset restarts iteration");
    }

    void testSubtreeAndMerge() {
        AVLTree<int, std::string> tree;
        tree.insert(20, "a");
        tree.insert(10, "b");
        tree.insert(30, "c");
        tree.insert(5, "d");
        tree.insert(15, "e");

        AVLTree<int, std::string> sub = tree.extractSubtree(10);
        assertTrue(sub.getSize() == 3, "extracted subtree size");
        assertTrue(tree.containsSubtree(sub), "containsSubtree true for extracted");

        AVLTree<int, std::string> other;
        other.insert(30, "C_NEW");
        other.insert(40, "f");

        AVLTree<int, std::string> merged = tree.merge(other);
        assertTrue(merged.getSize() == 6, "merged size");
        assertTrue(merged.get(30) == "C_NEW" && merged.get(40) == "f", "merged values");
    }

    void testAlgorithms() {
        AVLTree<int, int> tree;
        tree.insert(1, 10);
        tree.insert(2, 20);
        tree.insert(3, 30);

        auto mapped = TreeAlgorithms::map(tree, [](const int& v) { return v + 5; });
        assertTrue(mapped.get(1) == 15 && mapped.get(3) == 35, "map transforms values");

        auto lengths = TreeAlgorithms::mapValues<std::string>(
            tree, [](const int& k, const int& v) { return std::to_string(k) + ":" + std::to_string(v); });
        assertTrue(lengths.get(2) == "2:20", "mapValues transforms value type");

        auto filtered = TreeAlgorithms::where(tree, [](const int& k, const int&) { return k >= 2; });
        assertTrue(filtered.getSize() == 2 && !filtered.contains(1), "where filters entries");

        int total = TreeAlgorithms::reduce<int, int, int>(
            tree, [](const int& acc, const int&, const int& v) { return acc + v; }, 0);
        assertTrue(total == 60, "reduce accumulates values");
    }

    void testSerializer() {
        AVLTree<int, std::string> tree;
        tree.insert(10, "alpha");
        tree.insert(5, "beta");
        tree.insert(15, "gamma");

        std::string serialized = TreeSerializer::toString(tree, TraversalOrder::KLP);
        AVLTree<int, std::string> restored = TreeSerializer::fromString<int, std::string>(serialized);
        assertTrue(tree == restored, "serialize and deserialize roundtrip");

        bool caughtParse = false;
        try {
            (void)TreeSerializer::fromString<int, int>("10 20 invalid_key 40");
        } catch (const FormatParseException&) {
            caughtParse = true;
        }
        assertTrue(caughtParse, "fromString throws FormatParseException on bad input");
    }

    void testCustomTypes() {
        AVLTree<PersonID, Student> students;
        PersonID id1(4500, 111111);
        PersonID id2(4500, 222222);
        students.insert(id1, Student("Ivan", "Ivanov", "B25-517"));
        students.insert(id2, Student("Petr", "Petrov", "B25-517"));
        assertTrue(students.get(id1).lastName == "Ivanov", "lookup Student by PersonID");
        assertTrue(students.remove(id2) && students.getSize() == 1, "remove Student by PersonID");

        AVLTree<PersonID, Teacher> teachers;
        PersonID tid(5001, 333333);
        teachers.insert(tid, Teacher("Roman", "Smirnov", "CS"));
        assertTrue(teachers.get(tid).department == "CS", "lookup Teacher by PersonID");

        AVLTree<int, MathFunc> funcs;
        funcs.insert(1, &squareFunc);
        funcs.insert(2, &doubleFunc);
        assertTrue(std::fabs(funcs.get(1)(4.0) - 16.0) < 1e-9, "function pointer call 1");
        assertTrue(std::fabs(funcs.get(2)(4.0) - 8.0) < 1e-9, "function pointer call 2");

        AVLTree<Complex, std::string> complexTree;
        complexTree.insert(Complex(3.0, 4.0), "3+4i");
        complexTree.insert(Complex(4.0, 3.0), "4+3i");
        complexTree.insert(Complex(3.0, -4.0), "3-4i");
        assertTrue(complexTree.getSize() == 3, "same-modulus complex numbers are distinct keys");
        assertTrue(complexTree.get(Complex(3.0, -4.0)) == "3-4i", "lookup complex key");
    }

    void testSet() {
        Set<int> a;
        a.insert(1);
        a.insert(2);
        a.insert(2);
        a.insert(3);
        assertTrue(a.getSize() == 3, "set deduplicates elements");

        Set<int> b;
        b.insert(2);
        b.insert(3);
        b.insert(4);

        Set<int> uni = a + b;
        Set<int> inter = a * b;
        Set<int> diff = a - b;

        assertTrue(TreeSerializer::toString(uni) == "1 2 3 4", "set union");
        assertTrue(TreeSerializer::toString(inter) == "2 3", "set intersection");
        assertTrue(TreeSerializer::toString(diff) == "1", "set difference");
        assertTrue(inter <= a && inter <= b, "set subset check");
        assertTrue(!(a <= b), "non-subset check");

        Set<int> doubled = a.map([](const int& x) { return x * 2; });
        assertTrue(TreeSerializer::toString(doubled) == "2 4 6", "set map");

        Set<int> filtered = uni.where([](const int& x) { return x % 2 == 0; });
        assertTrue(TreeSerializer::toString(filtered) == "2 4", "set where");

        int sum = a.reduce<int>([](const int& acc, const int& x) { return acc + x; }, 0);
        assertTrue(sum == 6, "set reduce");
    }

}

void runAllTests() {
    std::cout << "\nЗапуск модульных тестов...\n";
    testAVLCoreAndBalance();
    std::cout << "[OK] AVLTree: базовые операции и баланс\n";
    testKeyValidation();
    std::cout << "[OK] Key validation: C++20 concepts (std::function / MathFunc) + NaN исключение\n";
    testRuleOfFive();
    std::cout << "[OK] AVLTree: правило пяти (копирование и перемещение)\n";
    testTraversalsAndEnumerator();
    std::cout << "[OK] TreeEnumerator: 6 обходов, reset и исключения\n";
    testSubtreeAndMerge();
    std::cout << "[OK] AVLTree: extractSubtree, containsSubtree и merge\n";
    testAlgorithms();
    std::cout << "[OK] TreeAlgorithms: map, mapValues, where, reduce\n";
    testSerializer();
    std::cout << "[OK] TreeSerializer: toString, fromString и ошибки парсинга\n";
    testCustomTypes();
    std::cout << "[OK] CustomTypes: PersonID->Student/Teacher, MathFunc, Complex\n";
    testSet();
    std::cout << "[OK] Set: композиция на AVLTree<T, monostate> и операции\n";
    std::cout << "Все тесты успешно пройдены!\n";
}
