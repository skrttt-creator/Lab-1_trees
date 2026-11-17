#include "MenuUI.hpp"
#include <iostream>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include "../include/BinarySearchTree.hpp"
#include "../include/Set.hpp"
#include "../include/CustomTypes.hpp"

static TraversalOrder promptTraversalOrder() {
    std::cout << "Выберите обход (1-КЛП, 2-КПЛ, 3-ЛПК, 4-ЛКП, 5-ПЛК, 6-ПКЛ): ";
    int choice = 4;
    std::cin >> choice;
    switch (choice) {
        case 1: return TraversalOrder::KLP;
        case 2: return TraversalOrder::KPL;
        case 3: return TraversalOrder::LPK;
        case 4: return TraversalOrder::LKP;
        case 5: return TraversalOrder::PLK;
        case 6: return TraversalOrder::PKL;
        default: return TraversalOrder::LKP;
    }
}

static void menuBSTInt() {
    BinarySearchTree<int> tree;
    int cmd = -1;
    while (cmd != 0) {
        std::cout << "\n--- Бинарное дерево поиска (int) [Размер: " << tree.getSize()
                  << ", Высота: " << tree.getTreeHeight() << "] ---\n"
                  << "1. Вставить элемент\n"
                  << "2. Сгенерировать случайные элементы\n"
                  << "3. Удалить элемент\n"
                  << "4. Найти элемент\n"
                  << "5. Вывести структуру дерева\n"
                  << "6. Сохранить в строку (по выбранному обходу)\n"
                  << "7. Прочитать из строки\n"
                  << "8. Применить map (умножить на 2)\n"
                  << "9. Применить where (оставить четные)\n"
                  << "10. Применить reduce (сумма элементов)\n"
                  << "11. Извлечь поддерево по корню\n"
                  << "12. Проверить вхождение поддерева\n"
                  << "0. Назад\n"
                  << "Выбор: ";
        if (!(std::cin >> cmd)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        try {
            if (cmd == 1) {
                int v;
                std::cout << "Введите число: ";
                std::cin >> v;
                tree.insert(v);
            } else if (cmd == 2) {
                int count, minV, maxV;
                std::cout << "Количество, мин, макс: ";
                std::cin >> count >> minV >> maxV;
                std::mt19937 rng(std::random_device{}());
                std::uniform_int_distribution<int> dist(minV, maxV);
                for (int i = 0; i < count; ++i) tree.insert(dist(rng));
            } else if (cmd == 3) {
                int v;
                std::cout << "Введите число для удаления: ";
                std::cin >> v;
                if (tree.remove(v)) std::cout << "Удалено.\n";
                else std::cout << "Элемент не найден.\n";
            } else if (cmd == 4) {
                int v;
                std::cout << "Введите число для поиска: ";
                std::cin >> v;
                std::cout << (tree.contains(v) ? "Найдено!\n" : "Не найдено.\n");
            } else if (cmd == 5) {
                tree.printStructure();
            } else if (cmd == 6) {
                TraversalOrder ord = promptTraversalOrder();
                std::cout << "Результат: " << tree.toString(ord) << "\n";
            } else if (cmd == 7) {
                std::cin.ignore(10000, '\n');
                std::string line;
                std::cout << "Введите элементы через пробел: ";
                std::getline(std::cin, line);
                tree.fromString(line, TraversalOrder::KLP);
                std::cout << "Дерево загружено.\n";
            } else if (cmd == 8) {
                tree = tree.map([](const int& x) { return x * 2; });
                std::cout << "Преобразование выполнено.\n";
            } else if (cmd == 9) {
                tree = tree.where([](const int& x) { return x % 2 == 0; });
                std::cout << "Фильтрация выполнена.\n";
            } else if (cmd == 10) {
                int sum = tree.reduce([](const int& x, const int& acc) { return x + acc; }, 0);
                std::cout << "Сумма элементов (reduce): " << sum << "\n";
            } else if (cmd == 11) {
                int v;
                std::cout << "Введите корень поддерева: ";
                std::cin >> v;
                auto sub = tree.extractSubtree(v);
                std::cout << "Извлеченное поддерево:\n";
                sub.printStructure();
            } else if (cmd == 12) {
                int v;
                std::cout << "Введите корень для проверки вхождения его поддерева: ";
                std::cin >> v;
                auto sub = tree.extractSubtree(v);
                std::cout << (tree.containsSubtree(sub) ? "Поддерево входит!\n" : "Не входит.\n");
            }
        } catch (const TreeException& ex) {
            std::cout << "[Исключение]: " << ex.what() << "\n";
        }
    }
}

static void menuSetInt() {
    Set<int> setA, setB;
    int cmd = -1;
    while (cmd != 0) {
        std::cout << "\n--- АТД Множество (int) ---\n"
                  << "Множество A (" << setA.getSize() << "): { " << setA.toString() << " }\n"
                  << "Множество B (" << setB.getSize() << "): { " << setB.toString() << " }\n"
                  << "1. Задать множество A из строки\n"
                  << "2. Задать множество B из строки\n"
                  << "3. Добавить элемент в A\n"
                  << "4. Удалить элемент из A\n"
                  << "5. Объединение (A + B)\n"
                  << "6. Пересечение (A * B)\n"
                  << "7. Вычитание (A - B)\n"
                  << "8. Проверка включения (A <= B) и равенства (A == B)\n"
                  << "0. Назад\n"
                  << "Выбор: ";
        if (!(std::cin >> cmd)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        try {
            if (cmd == 1) {
                std::cin.ignore(10000, '\n');
                std::string s;
                std::cout << "Введите элементы A через пробел: ";
                std::getline(std::cin, s);
                setA.fromString(s);
            } else if (cmd == 2) {
                std::cin.ignore(10000, '\n');
                std::string s;
                std::cout << "Введите элементы B через пробел: ";
                std::getline(std::cin, s);
                setB.fromString(s);
            } else if (cmd == 3) {
                int v;
                std::cout << "Значение: ";
                std::cin >> v;
                setA.insert(v);
            } else if (cmd == 4) {
                int v;
                std::cout << "Значение: ";
                std::cin >> v;
                setA.remove(v);
            } else if (cmd == 5) {
                Set<int> res = setA + setB;
                std::cout << "A + B = { " << res.toString() << " }\n";
            } else if (cmd == 6) {
                Set<int> res = setA * setB;
                std::cout << "A * B = { " << res.toString() << " }\n";
            } else if (cmd == 7) {
                Set<int> res = setA - setB;
                std::cout << "A - B = { " << res.toString() << " }\n";
            } else if (cmd == 8) {
                std::cout << "A подмножество B: " << (setA <= setB ? "Да" : "Нет") << "\n";
                std::cout << "A равно B: " << (setA == setB ? "Да" : "Нет") << "\n";
            }
        } catch (const TreeException& ex) {
            std::cout << "[Исключение]: " << ex.what() << "\n";
        }
    }
}

static void demoCustomTypes() {
    std::cout << "\n--- Демонстрация работы с различными типами данных ---\n";

    BinarySearchTree<double> dTree;
    for (double d : {3.14, 1.41, 2.71, 0.57}) dTree.insert(d);
    std::cout << "Вещественные числа (ЛКП): " << dTree.toString(TraversalOrder::LKP) << "\n";

    BinarySearchTree<std::string> strTree;
    for (const char* w : {"mephi", "algorithm", "tree", "avl", "set"}) strTree.insert(w);
    std::cout << "Строки (ЛКП): " << strTree.toString(TraversalOrder::LKP) << "\n";

    BinarySearchTree<Complex> cTree;
    cTree.insert(Complex(3, 4));
    cTree.insert(Complex(1, -1));
    cTree.insert(Complex(0, 2));
    std::cout << "Комплексные числа (ЛКП): " << cTree.toString(TraversalOrder::LKP) << "\n";

    BinarySearchTree<Student> stTree;
    stTree.insert(Student(4501, 102, "Alexey", "Kamyshev", "B25-517"));
    stTree.insert(Student(4501, 101, "Artem", "Sulaev", "B25-517"));
    stTree.insert(Student(4501, 103, "Maxim", "Malakhov", "B25-517"));
    std::cout << "Студенты (ЛКП): " << stTree.toString(TraversalOrder::LKP) << "\n";

    BinarySearchTree<Teacher> tchTree;
    tchTree.insert(Teacher(7700, 501, "Roman", "Viktorovich", "DeptCS"));
    std::cout << "Преподаватели (ЛКП): " << tchTree.toString(TraversalOrder::LKP) << "\n";

    BinarySearchTree<FuncWrapper> fnTree;
    fnTree.insert(FuncWrapper(&funcSquare, 2));
    fnTree.insert(FuncWrapper(&funcInc1, 1));
    fnTree.insert(FuncWrapper(&funcCube, 3));
    std::cout << "Указатели на функции (ЛКП): " << fnTree.toString(TraversalOrder::LKP) << "\n";
}

void runBenchmarks() {
    std::cout << "\n--- Нагрузочное тестирование (Бенчмарки) ---\n";
    std::cout << "Выберите верхний предел (1 - до 10^5 элементов, 2 - до 10^6 элементов): ";
    int mode = 1;
    std::cin >> mode;

    const std::size_t sizes[] = {
        10000, 25000, 50000, 100000,
        250000, 500000, 1000000
    };
    std::size_t count = (mode == 2) ? 7 : 4;

    std::ofstream csv("benchmark_results.csv");
    csv << "Elements,Insert_ms,Search_ms,Remove_ms,Height\n";

    std::cout << std::left << std::setw(12) << "N"
              << std::setw(15) << "Insert (ms)"
              << std::setw(15) << "Search (ms)"
              << std::setw(15) << "Remove (ms)"
              << std::setw(10) << "Height" << "\n";

    for (std::size_t idx = 0; idx < count; ++idx) {
        std::size_t n = sizes[idx];
        BinarySearchTree<int> tree;

        auto t1 = std::chrono::high_resolution_clock::now();
        for (std::size_t i = 0; i < n; ++i) {
            tree.insert(static_cast<int>(i));
        }
        auto t2 = std::chrono::high_resolution_clock::now();
        double insertMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
        int h = tree.getTreeHeight();

        auto t3 = std::chrono::high_resolution_clock::now();
        for (std::size_t i = 0; i < n; ++i) {
            tree.contains(static_cast<int>(i));
        }
        auto t4 = std::chrono::high_resolution_clock::now();
        double searchMs = std::chrono::duration<double, std::milli>(t4 - t3).count();

        auto t5 = std::chrono::high_resolution_clock::now();
        for (std::size_t i = 0; i < n; ++i) {
            tree.remove(static_cast<int>(i));
        }
        auto t6 = std::chrono::high_resolution_clock::now();
        double removeMs = std::chrono::duration<double, std::milli>(t6 - t5).count();

        std::cout << std::left << std::setw(12) << n
                  << std::setw(15) << std::fixed << std::setprecision(2) << insertMs
                  << std::setw(15) << searchMs
                  << std::setw(15) << removeMs
                  << std::setw(10) << h << "\n";

        csv << n << "," << insertMs << "," << searchMs << "," << removeMs << "," << h << "\n";
    }

    csv.close();
    std::cout << "Результаты сохранены в файл benchmark_results.csv\n";
}

void runInteractiveMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n================ ЛАБОРАТОРНАЯ РАБОТА №1 ================\n"
                  << "1. Работа с Бинарным деревом поиска (АВЛ)\n"
                  << "2. Работа с АТД Множество (Set)\n"
                  << "3. Демонстрация всех поддерживаемых типов данных\n"
                  << "4. Запустить модульные тесты (Unit Tests)\n"
                  << "5. Запустить нагрузочное тестирование (Benchmarks)\n"
                  << "0. Выход\n"
                  << "Выберите пункт: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        switch (choice) {
            case 1: menuBSTInt(); break;
            case 2: menuSetInt(); break;
            case 3: demoCustomTypes(); break;
            case 4: runAllUnitTests(); break;
            case 5: runBenchmarks(); break;
            case 0: break;
            default: std::cout << "Неверный пункт меню.\n"; break;
        }
    }
}