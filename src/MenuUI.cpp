#include "MenuUI.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>

#include "AVLTree.hpp"
#include "CustomTypes.hpp"
#include "DynamicArray.hpp"
#include "Exceptions.hpp"
#include "Set.hpp"
#include "Tests.hpp"
#include "TreeAlgorithms.hpp"
#include "TreePrinter.hpp"
#include "TreeSerializer.hpp"

namespace MenuUI {

    namespace {

        void clearInputStream() {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        template <typename T>
        bool readValue(const std::string& prompt, T& out) {
            std::cout << prompt;
            if (!(std::cin >> out)) {
                clearInputStream();
                std::cout << "Ошибка ввода.\n";
                return false;
            }
            return true;
        }

        TraversalOrder chooseTraversalOrder() {
            std::cout << "Выберите порядок обхода:\n"
                      << "1. KLP (прямой)\n"
                      << "2. KPL\n"
                      << "3. LKP (симметричный)\n"
                      << "4. PKL\n"
                      << "5. LPK (концевой)\n"
                      << "6. PLK\n";
            int choice = 3;
            readValue("Выбор: ", choice);
            switch (choice) {
                case 1: return TraversalOrder::KLP;
                case 2: return TraversalOrder::KPL;
                case 3: return TraversalOrder::LKP;
                case 4: return TraversalOrder::PKL;
                case 5: return TraversalOrder::LPK;
                case 6: return TraversalOrder::PLK;
                default: return TraversalOrder::LKP;
            }
        }

        void runIntStringTreeMenu() {
            AVLTree<int, std::string> tree;
            while (true) {
                std::cout << "\n=== AVLTree<int, string> (элементов: " << tree.getSize()
                          << ", высота: " << tree.getHeight() << ") ===\n"
                          << "1. Вставить / обновить (key value)\n"
                          << "2. Удалить по ключу\n"
                          << "3. Найти значение по ключу\n"
                          << "4. Показать структуру дерева\n"
                          << "5. Обход дерева (6 порядков)\n"
                          << "6. Сериализация в строку\n"
                          << "7. Десериализация из строки\n"
                          << "8. Извлечь поддерево по ключу\n"
                          << "9. Алгоритмы (map / where / reduce)\n"
                          << "10. Очистить дерево\n"
                          << "0. Назад\n";

                int choice = -1;
                if (!readValue("Пункт: ", choice)) {
                    continue;
                }
                if (choice == 0) {
                    break;
                }

                try {
                    if (choice == 1) {
                        int key = 0;
                        std::string val;
                        if (readValue("Ключ (int): ", key) && readValue("Значение (слово): ", val)) {
                            tree.insert(key, val);
                            std::cout << "Сохранено.\n";
                        }
                    } else if (choice == 2) {
                        int key = 0;
                        if (readValue("Ключ для удаления: ", key)) {
                            std::cout << (tree.remove(key) ? "Удалено.\n" : "Ключ не найден.\n");
                        }
                    } else if (choice == 3) {
                        int key = 0;
                        if (readValue("Ключ для поиска: ", key)) {
                            std::cout << "Значение: " << tree.get(key) << "\n";
                        }
                    } else if (choice == 4) {
                        TreePrinter::print(tree);
                    } else if (choice == 5) {
                        TraversalOrder order = chooseTraversalOrder();
                        auto it = tree.getEnumerator(order);
                        while (it->moveNext()) {
                            const auto& entry = it->getCurrent();
                            std::cout << "[" << entry.key << ": " << entry.value << "] ";
                        }
                        std::cout << "\n";
                    } else if (choice == 6) {
                        TraversalOrder order = chooseTraversalOrder();
                        std::cout << "Строка: " << TreeSerializer::toString(tree, order) << "\n";
                    } else if (choice == 7) {
                        clearInputStream();
                        std::cout << "Введите пары 'key value' через пробел: ";
                        std::string line;
                        std::getline(std::cin, line);
                        tree = TreeSerializer::fromString<int, std::string>(line);
                        std::cout << "Дерево восстановлено.\n";
                        TreePrinter::print(tree);
                    } else if (choice == 8) {
                        int key = 0;
                        if (readValue("Корень поддерева (key): ", key)) {
                            auto sub = tree.extractSubtree(key);
                            std::cout << "Извлечённое поддерево:\n";
                            TreePrinter::print(sub);
                            std::cout << "Содержится в исходном: "
                                      << (tree.containsSubtree(sub) ? "да\n" : "нет\n");
                        }
                    } else if (choice == 9) {
                        std::string suffix;
                        int threshold = 0;
                        if (readValue("Суффикс для map: ", suffix) &&
                            readValue("Минимальный ключ для where: ", threshold)) {
                            auto mapped = TreeAlgorithms::map(
                                tree, [suffix](const std::string& v) { return v + suffix; });
                            std::cout << "После map:\n";
                            TreePrinter::print(mapped);

                            auto filtered = TreeAlgorithms::where(
                                tree, [threshold](const int& k, const std::string&) { return k >= threshold; });
                            std::cout << "После where (key >= " << threshold << "):\n";
                            TreePrinter::print(filtered);

                            int sumKeys = TreeAlgorithms::reduce<int, std::string, int>(
                                tree, [](const int& acc, const int& k, const std::string&) { return acc + k; }, 0);
                            std::cout << "Сумма всех ключей (reduce): " << sumKeys << "\n";
                        }
                    } else if (choice == 10) {
                        tree.clear();
                        std::cout << "Очищено.\n";
                    }
                } catch (const TreeException& ex) {
                    std::cout << "Ошибка: " << ex.what() << "\n";
                }
            }
        }

        void runStudentTreeMenu() {
            AVLTree<PersonID, Student> students;
            while (true) {
                std::cout << "\n=== AVLTree<PersonID, Student> (элементов: " << students.getSize() << ") ===\n"
                          << "1. Добавить студента\n"
                          << "2. Найти по паспорту (PersonID)\n"
                          << "3. Удалить по паспорту (PersonID)\n"
                          << "4. Показать дерево\n"
                          << "5. Вывести список по возрастанию паспорта (LKP)\n"
                          << "0. Назад\n";

                int choice = -1;
                if (!readValue("Пункт: ", choice)) {
                    continue;
                }
                if (choice == 0) {
                    break;
                }

                try {
                    if (choice == 1) {
                        PersonID id;
                        Student s;
                        if (readValue("Серия паспорта: ", id.series) &&
                            readValue("Номер паспорта: ", id.number) &&
                            readValue("Имя: ", s.firstName) &&
                            readValue("Фамилия: ", s.lastName) &&
                            readValue("Группа: ", s.group)) {
                            students.insert(id, s);
                            std::cout << "Студент добавлен.\n";
                        }
                    } else if (choice == 2) {
                        PersonID id;
                        if (readValue("Серия: ", id.series) && readValue("Номер: ", id.number)) {
                            const Student& s = students.get(id);
                            std::cout << "Найден: " << s.firstName << " " << s.lastName
                                      << " (группа " << s.group << ")\n";
                        }
                    } else if (choice == 3) {
                        PersonID id;
                        if (readValue("Серия: ", id.series) && readValue("Номер: ", id.number)) {
                            std::cout << (students.remove(id) ? "Удалено.\n" : "Не найдено.\n");
                        }
                    } else if (choice == 4) {
                        TreePrinter::print(students);
                    } else if (choice == 5) {
                        auto it = students.getEnumerator(TraversalOrder::LKP);
                        while (it->moveNext()) {
                            const auto& entry = it->getCurrent();
                            std::cout << entry.key.series << " " << entry.key.number << " -> "
                                      << entry.value.firstName << " " << entry.value.lastName
                                      << " (" << entry.value.group << ")\n";
                        }
                    }
                } catch (const TreeException& ex) {
                    std::cout << "Ошибка: " << ex.what() << "\n";
                }
            }
        }

        void runSetMenu() {
            Set<int> setA;
            Set<int> setB;
            while (true) {
                std::cout << "\n=== Множества Set<int> ===\n"
                          << "A = { " << TreeSerializer::toString(setA) << " }\n"
                          << "B = { " << TreeSerializer::toString(setB) << " }\n"
                          << "1. Добавить элемент в A\n"
                          << "2. Удалить элемент из A\n"
                          << "3. Добавить элемент в B\n"
                          << "4. Удалить элемент из B\n"
                          << "5. Операции (A+B, A*B, A-B, A<=B, A==B)\n"
                          << "6. Показать дерево множества A\n"
                          << "7. map / where / reduce для A\n"
                          << "0. Назад\n";

                int choice = -1;
                if (!readValue("Пункт: ", choice)) {
                    continue;
                }
                if (choice == 0) {
                    break;
                }

                if (choice == 1) {
                    int val = 0;
                    if (readValue("Значение для A: ", val)) {
                        setA.insert(val);
                    }
                } else if (choice == 2) {
                    int val = 0;
                    if (readValue("Удалить из A: ", val)) {
                        setA.remove(val);
                    }
                } else if (choice == 3) {
                    int val = 0;
                    if (readValue("Значение для B: ", val)) {
                        setB.insert(val);
                    }
                } else if (choice == 4) {
                    int val = 0;
                    if (readValue("Удалить из B: ", val)) {
                        setB.remove(val);
                    }
                } else if (choice == 5) {
                    Set<int> uni = setA + setB;
                    Set<int> inter = setA * setB;
                    Set<int> diff = setA - setB;
                    std::cout << "A + B = { " << TreeSerializer::toString(uni) << " }\n"
                              << "A * B = { " << TreeSerializer::toString(inter) << " }\n"
                              << "A - B = { " << TreeSerializer::toString(diff) << " }\n"
                              << "A <= B: " << (setA <= setB ? "true" : "false") << "\n"
                              << "A == B: " << (setA == setB ? "true" : "false") << "\n";
                } else if (choice == 6) {
                    TreePrinter::print(setA.getRootNode());
                } else if (choice == 7) {
                    Set<int> doubled = setA.map([](const int& x) { return x * 2; });
                    Set<int> evens = setA.where([](const int& x) { return x % 2 == 0; });
                    int sum = setA.reduce<int>([](const int& acc, const int& x) { return acc + x; }, 0);
                    std::cout << "map (x*2): { " << TreeSerializer::toString(doubled) << " }\n"
                              << "where (чётные): { " << TreeSerializer::toString(evens) << " }\n"
                              << "reduce (сумма): " << sum << "\n";
                }
            }
        }

        struct BenchmarkRow {
            int elements = 0;
            double insertNs = 0.0;
            double searchNs = 0.0;
            double removeNs = 0.0;
            int height = 0;
        };

        // Робастная оценка времени одиночной операции: сортируем выборку, отбрасываем
        // нижние 25% и верхние 25% (выбросы планировщика ОС) и усредняем центральную половину.
        double computeTrimmedMean(DynamicArray<double>& samples) {
            std::sort(samples.begin(), samples.end());
            size_t beginIdx = samples.size() / 4;
            size_t endIdx = samples.size() - beginIdx;
            double sum = 0.0;
            for (size_t i = beginIdx; i < endIdx; ++i) {
                sum += samples[i];
            }
            return sum / static_cast<double>(endIdx - beginIdx);
        }

        void printAsciiChart(const DynamicArray<BenchmarkRow>& rows) {
            double maxInsert = 0.0;
            for (const auto& r : rows) {
                maxInsert = std::max(maxInsert, r.insertNs);
            }
            if (maxInsert <= 0.0) {
                maxInsert = 1.0;
            }

            std::cout << "\nASCII-диаграмма времени вставки N-го элемента (ns):\n";
            const int maxBarWidth = 40;
            for (const auto& r : rows) {
                int barLen = static_cast<int>(std::round((r.insertNs / maxInsert) * maxBarWidth));
                std::cout << std::setw(8) << r.elements << " | "
                          << std::string(static_cast<size_t>(std::max(1, barLen)), '#')
                          << " " << std::fixed << std::setprecision(1) << r.insertNs
                          << " ns (h=" << r.height << ")\n";
            }
        }

        void runBenchmarks() {
            const DynamicArray<int> sizes = {1000, 2500, 5000, 10000, 25000, 50000, 100000, 200000};
            const int trials = 500;

            using Clock = std::chrono::steady_clock;
            using Ns = std::chrono::duration<double, std::nano>;

            DynamicArray<BenchmarkRow> results;
            results.reserve(sizes.size());

            std::ofstream csv("benchmark_results.csv");
            if (!csv.is_open()) {
                std::cout << "Не удалось открыть benchmark_results.csv для записи.\n";
                return;
            }
            csv << "Elements,Insert_ns,Search_ns,Remove_ns,Height\n";

            std::cout << "\nЗапуск бенчмарков одиночных операций O(log N):\n"
                      << "(предзаполнение дерева до N-1 элементов -> замер вставки N-го элемента, поиска и удаления)\n";
            std::cout << std::left << std::setw(10) << "N"
                      << std::setw(14) << "Insert(ns)"
                      << std::setw(14) << "Search(ns)"
                      << std::setw(14) << "Remove(ns)"
                      << std::setw(10) << "Height"
                      << "1.44*log2(N+2)\n";
            std::cout << std::string(76, '-') << "\n";

            std::mt19937 rng(42);
            size_t totalFound = 0;

            for (int n : sizes) {
                // 1. Заранее заполняем дерево до N - 1 чётных ключей в перемешанном порядке (вне таймера).
                DynamicArray<int> baseKeys(static_cast<size_t>(n - 1));
                for (int i = 0; i < n - 1; ++i) {
                    baseKeys[static_cast<size_t>(i)] = i * 2;
                }
                std::shuffle(baseKeys.begin(), baseKeys.end(), rng);

                AVLTree<int, int> tree;
                for (int k : baseKeys) {
                    tree.insert(k, k);
                }

                // Подготавливаем наборы ключей для 500 независимых замеров ДО старта таймера:
                // - insertKeys: случайные нечётные ключи (гарантированно отсутствуют в дереве);
                // - searchKeys / removeKeys: случайные чётные ключи (гарантированно есть в дереве).
                std::uniform_int_distribution<int> distIdx(0, n - 2);
                DynamicArray<int> insertKeys(static_cast<size_t>(trials));
                DynamicArray<int> searchKeys(static_cast<size_t>(trials));
                DynamicArray<int> removeKeys(static_cast<size_t>(trials));
                for (int t = 0; t < trials; ++t) {
                    insertKeys[static_cast<size_t>(t)] = distIdx(rng) * 2 + 1;
                    int sIdx = distIdx(rng);
                    int rIdx = distIdx(rng);
                    if (rIdx == sIdx) {
                        rIdx = (rIdx + 1) % (n - 1);
                    }
                    searchKeys[static_cast<size_t>(t)] = sIdx * 2;
                    removeKeys[static_cast<size_t>(t)] = rIdx * 2;
                }

                DynamicArray<double> insertSamples;
                DynamicArray<double> searchSamples;
                DynamicArray<double> removeSamples;
                insertSamples.reserve(static_cast<size_t>(trials));
                searchSamples.reserve(static_cast<size_t>(trials));
                removeSamples.reserve(static_cast<size_t>(trials));

                int heightAtN = 0;

                for (int t = 0; t < trials; ++t) {
                    int insK = insertKeys[static_cast<size_t>(t)];
                    int srchK = searchKeys[static_cast<size_t>(t)];
                    int remK = removeKeys[static_cast<size_t>(t)];

                    // Замер 1: вставка N-го элемента (размер растёт с N-1 до N).
                    auto t1 = Clock::now();
                    tree.insert(insK, insK);
                    auto t2 = Clock::now();
                    insertSamples.pushBack(Ns(t2 - t1).count());

                    if (t == 0) {
                        heightAtN = tree.getHeight();
                    }

                    // Замер 2: одиночный поиск contains в дереве размера N.
                    auto t3 = Clock::now();
                    bool found = tree.contains(srchK);
                    auto t4 = Clock::now();
                    if (found) {
                        ++totalFound;
                    }
                    searchSamples.pushBack(Ns(t4 - t3).count());

                    // Замер 3: одиночное удаление remove из дерева размера N (размер падает до N-1).
                    auto t5 = Clock::now();
                    tree.remove(remK);
                    auto t6 = Clock::now();
                    removeSamples.pushBack(Ns(t6 - t5).count());

                    // Вне таймера возвращаем дерево точно к исходным N-1 чётным ключам.
                    tree.remove(insK);
                    tree.insert(remK, remK);
                }

                double insertNs = computeTrimmedMean(insertSamples);
                double searchNs = computeTrimmedMean(searchSamples);
                double removeNs = computeTrimmedMean(removeSamples);
                double theoreticalBound = 1.44 * std::log2(static_cast<double>(n) + 2.0);

                results.pushBack({n, insertNs, searchNs, removeNs, heightAtN});
                csv << n << "," << std::fixed << std::setprecision(2)
                    << insertNs << "," << searchNs << "," << removeNs << "," << heightAtN << "\n";

                std::cout << std::left << std::setw(10) << n
                          << std::fixed << std::setprecision(1)
                          << std::setw(14) << insertNs
                          << std::setw(14) << searchNs
                          << std::setw(14) << removeNs
                          << std::setw(10) << heightAtN
                          << std::setprecision(2) << theoreticalBound << "\n";
            }

            csv.close();
            printAsciiChart(results);
            std::cout << "\nВерификация поиска: найдено " << totalFound << " / "
                      << (sizes.size() * static_cast<size_t>(trials)) << " элементов.\n";
            std::cout << "Данные сохранены в benchmark_results.csv\n";

            int pyStatus = std::system("python plot_benchmarks.py");
            if (pyStatus != 0) {
                pyStatus = std::system("python3 plot_benchmarks.py");
            }
            if (pyStatus != 0) {
                std::cout << "Автозапуск plot_benchmarks.py не удался. Запустите вручную: python plot_benchmarks.py\n";
            }
        }

    }

    void run() {
        while (true) {
            std::cout << "\n==============================\n"
                      << "  Лабораторная работа: AVLTree\n"
                      << "==============================\n"
                      << "1. Работа с AVLTree<int, string>\n"
                      << "2. Работа с AVLTree<PersonID, Student>\n"
                      << "3. Работа с множеством Set<int>\n"
                      << "4. Запустить модульные тесты\n"
                      << "5. Нагрузочное тестирование и графики\n"
                      << "0. Выход\n";

            int choice = -1;
            if (!readValue("Выберите пункт: ", choice)) {
                continue;
            }

            switch (choice) {
                case 1:
                    runIntStringTreeMenu();
                    break;
                case 2:
                    runStudentTreeMenu();
                    break;
                case 3:
                    runSetMenu();
                    break;
                case 4:
                    runAllTests();
                    break;
                case 5:
                    runBenchmarks();
                    break;
                case 0:
                    return;
                default:
                    std::cout << "Неизвестный пункт меню.\n";
                    break;
            }
        }
    }

}
