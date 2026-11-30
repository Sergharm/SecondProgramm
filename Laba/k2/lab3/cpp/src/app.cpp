#include "app.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <exception>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "array.h"
#include "avl_tree.h"
#include "complete_binary_tree.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_set.h"
#include "hash_table.h"
#include "open_table.h"
#include "queue.h"
#include "stack.h"

namespace app {
namespace {

// Печатает подменю и читает номер пункта; 0 — назад, -1 — ввод не число или конец входа.
int menu(std::istream& in, std::ostream& out, const std::string& title,
         const std::vector<std::string>& items) {
    out << "\n--- " << title << " ---\n";
    for (std::size_t i = 0; i < items.size(); ++i) {
        out << (i + 1) << ". " << items[i] << '\n';
    }
    out << "0. Назад\nВыбор: ";
    std::string line;
    if (!std::getline(in, line)) {
        return 0;
    }
    try {
        return std::stoi(line);
    } catch (const std::exception&) {
        return -1;
    }
}

std::string ask(std::istream& in, std::ostream& out, const std::string& prompt) {
    out << prompt;
    std::string line;
    std::getline(in, line);
    return line;
}

std::size_t askIndex(std::istream& in, std::ostream& out) {
    const auto text = ask(in, out, "Индекс (с нуля): ");
    std::size_t index = 0;
    const auto end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, index);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw std::invalid_argument("нужен неотрицательный целый индекс");
    }
    return index;
}

void showResult(std::ostream& out, bool success, const char* message) {
    out << (success ? message : "нет") << '\n';
}

void showValue(std::ostream& out, const char* label, const std::string& value) {
    out << label << ": " << value << '\n';
}

// Общий цикл подменю: действие выполняется, ошибки печатаются, а не роняют программу.
void loop(std::istream& in, std::ostream& out, const std::string& title,
          const std::vector<std::string>& items, const std::function<void(int)>& action) {
    for (;;) {
        const int choice = menu(in, out, title, items);
        if (choice == 0) {
            return;
        }
        try {
            if (choice < 1 || choice > static_cast<int>(items.size())) {
                out << "Неверный пункт\n";
            } else {
                action(choice);
            }
        } catch (const std::exception& e) {
            out << "Ошибка: " << e.what() << '\n';
        }
    }
}

void runArray(std::istream& in, std::ostream& out) {
    Array array;
    loop(in, out, "Array",
         {"Добавить в конец", "Вывести", "Сохранить в файл", "Загрузить из файла",
          "Вставить по индексу", "Прочитать по индексу", "Заменить по индексу",
          "Удалить по индексу", "Показать длину"},
         [&](int choice) {
             switch (choice) {
             case 1: array.push_back(ask(in, out, "Введите строку: ")); break;
             case 2: out << array.toString() << '\n'; break;
             case 3: array.save(ask(in, out, "Имя файла: ")); break;
             case 4: array.load(ask(in, out, "Имя файла: ")); break;
             case 5:
             case 7: {
                 const auto index = askIndex(in, out);
                 const auto value = ask(in, out, "Введите строку: ");
                 if (choice == 5) array.insert(index, value);
                 else array.set(index, value);
                 break;
             }
             case 6: showValue(out, "Значение", array.at(askIndex(in, out))); break;
             case 8: array.remove_at(askIndex(in, out)); break;
             case 9: out << "Длина: " << array.size() << '\n'; break;
             }
         });
}

template <typename List>
void runList(std::istream& in, std::ostream& out, const char* title, bool searchBeforeFile) {
    List list;
    std::vector<std::string> items = {
        "Добавить в конец", "Добавить в начало", "Вывести", "Найти индекс по значению",
        "Сохранить в файл", "Загрузить из файла", "Вставить перед значением",
        "Вставить после значения", "Удалить голову", "Удалить хвост", "Удалить перед значением",
        "Удалить после значения", "Удалить по значению", "Прочитать голову", "Прочитать хвост",
        "Прочитать по индексу", "Показать длину",
    };
    if (!searchBeforeFile) {
        // У двусвязного списка сохранение и загрузка уже занимают пункты 4 и 5.
        std::rotate(items.begin() + 3, items.begin() + 4, items.begin() + 6);
    }
    loop(in, out, title, items, [&](int choice) {
        if (!searchBeforeFile && choice >= 4 && choice <= 6) {
            constexpr int order[] = {5, 6, 4};
            choice = order[choice - 4];
        }
        switch (choice) {
        case 1: list.push_back(ask(in, out, "Введите строку: ")); break;
        case 2: list.push_front(ask(in, out, "Введите строку: ")); break;
        case 3: out << list.toString() << '\n'; break;
        case 4: {
            const auto index = list.index_of(ask(in, out, "Что найти: "));
            if (index) out << "найдено, индекс: " << *index << '\n';
            else out << "нет\n";
            break;
        }
        case 5: list.save(ask(in, out, "Имя файла: ")); break;
        case 6: list.load(ask(in, out, "Имя файла: ")); break;
        case 7:
        case 8: {
            const auto target = ask(in, out, "Значение-ориентир: ");
            const auto value = ask(in, out, "Введите строку: ");
            const bool inserted = choice == 7 ? list.insert_before(target, value)
                                               : list.insert_after(target, value);
            showResult(out, inserted, "Добавлено");
            break;
        }
        case 9: showValue(out, "Удалено", list.pop_front()); break;
        case 10: showValue(out, "Удалено", list.pop_back()); break;
        case 11: showResult(out, list.remove_before(ask(in, out, "Значение-ориентир: ")), "Удалено"); break;
        case 12: showResult(out, list.remove_after(ask(in, out, "Значение-ориентир: ")), "Удалено"); break;
        case 13: showResult(out, list.remove(ask(in, out, "Что удалить: ")), "Удалено"); break;
        case 14: showValue(out, "Голова", list.front()); break;
        case 15: showValue(out, "Хвост", list.back()); break;
        case 16: showValue(out, "Значение", list.at(askIndex(in, out))); break;
        case 17: out << "Длина: " << list.size() << '\n'; break;
        }
    });
}

void runForwardList(std::istream& in, std::ostream& out) {
    runList<ForwardList>(in, out, "ForwardList", true);
}

void runDoublyList(std::istream& in, std::ostream& out) {
    runList<DoublyList>(in, out, "DoublyList", false);
}

void runStack(std::istream& in, std::ostream& out) {
    Stack s(4);
    loop(in, out, "Stack (ёмкость 4)",
         {"Положить (push)", "Снять (pop)", "Вывести", "Сохранить в файл", "Загрузить из файла",
          "Посмотреть вершину"},
         [&](int c) {
             if (c == 1) s.push(ask(in, out, "Введите строку: "));
             else if (c == 2) showValue(out, "Снято", s.pop());
             else if (c == 3) out << s.toString() << '\n';
             else if (c == 4) s.save(ask(in, out, "Имя файла: "));
             else if (c == 5) s.load(ask(in, out, "Имя файла: "));
             else showValue(out, "Вершина", s.top());
         });
}

void runQueue(std::istream& in, std::ostream& out) {
    Queue q(4);
    loop(in, out, "Queue (ёмкость 4)",
         {"Добавить (push)", "Извлечь (pop)", "Вывести", "Сохранить в файл", "Загрузить из файла",
          "Посмотреть первый элемент"},
         [&](int c) {
             if (c == 1) q.push(ask(in, out, "Введите строку: "));
             else if (c == 2) showValue(out, "Извлечено", q.pop());
             else if (c == 3) out << q.toString() << '\n';
             else if (c == 4) q.save(ask(in, out, "Имя файла: "));
             else if (c == 5) q.load(ask(in, out, "Имя файла: "));
             else showValue(out, "Первый элемент", q.front());
         });
}

void runHashTable(std::istream& in, std::ostream& out) {
    HashTable h(8);
    loop(in, out, "HashTable",
         {"Вставить (ключ, значение)", "Получить по ключу", "Вывести", "Сохранить в файл",
          "Загрузить из файла", "Удалить ключ", "Проверить наличие ключа", "Показать число записей"},
         [&](int c) {
             if (c == 1) {
                 const std::string key = ask(in, out, "Ключ: ");
                 h.insert(key, ask(in, out, "Значение: "));
             } else if (c == 2) {
                 out << h.get(ask(in, out, "Ключ: ")) << '\n';
             } else if (c == 3) out << h.toString() << '\n';
             else if (c == 4) h.save(ask(in, out, "Имя файла: "));
             else if (c == 5) h.load(ask(in, out, "Имя файла: "));
             else if (c == 6) showResult(out, h.remove(ask(in, out, "Ключ: ")), "Удалено");
             else if (c == 7) showResult(out, h.contains(ask(in, out, "Ключ: ")), "есть");
             else out << "Записей: " << h.size() << '\n';
         });
}

void runAVLTree(std::istream& in, std::ostream& out) {
    AVLTree t;
    loop(in, out, "AVLTree",
         {"Вставить число", "Проверить наличие", "Вывести", "Сохранить в файл",
          "Загрузить из файла", "Удалить ключ", "Проверить баланс", "Показать высоту"},
         [&](int c) {
             if (c == 1) t.insert(std::stoi(ask(in, out, "Число: ")));
             else if (c == 2) out << (t.contains(std::stoi(ask(in, out, "Число: "))) ? "есть\n" : "нет\n");
             else if (c == 3) out << t.toString() << '\n';
             else if (c == 4) t.save(ask(in, out, "Имя файла: "));
             else if (c == 5) t.load(ask(in, out, "Имя файла: "));
             else if (c == 6) showResult(out, t.remove(std::stoi(ask(in, out, "Число: "))), "Удалено");
             else if (c == 7) showResult(out, t.is_balanced(), "Дерево сбалансировано");
             else out << "Высота: " << t.height() << '\n';
         });
}

void runCompleteTree(std::istream& in, std::ostream& out) {
    using Order = CompleteBinaryTree::Order;
    CompleteBinaryTree tree;
    loop(in, out, "CompleteBinaryTree",
         {"Вставить число", "Проверить наличие", "Обход по уровням", "Сохранить в файл",
          "Загрузить из файла", "Обход in-order", "Обход pre-order", "Обход post-order",
          "Проверить полноту дерева"},
         [&](int choice) {
             switch (choice) {
             case 1: tree.insert(std::stoi(ask(in, out, "Число: "))); break;
             case 2:
                 out << (tree.contains(std::stoi(ask(in, out, "Число: "))) ? "есть\n" : "нет\n");
                 break;
             case 3: out << tree.toString() << '\n'; break;
             case 4: tree.save(ask(in, out, "Имя файла: ")); break;
             case 5: tree.load(ask(in, out, "Имя файла: ")); break;
             case 6: out << tree.toString(Order::In) << '\n'; break;
             case 7: out << tree.toString(Order::Pre) << '\n'; break;
             case 8: out << tree.toString(Order::Post) << '\n'; break;
             case 9: showResult(out, tree.is_complete(), "Дерево полное"); break;
             }
         });
}

void showRecords(std::ostream& out, const std::vector<std::string>& records) {
    for (const auto& record : records) {
        out << record << '\n';
    }
}

void runHashSet(std::istream& in, std::ostream& out) {
    HashSet set;
    loop(in, out, "HashSet",
         {"Добавить", "Проверить наличие", "Удалить", "Вывести", "Сохранить в файл", "Загрузить из файла",
          "Объединение с другим множеством", "Пересечение с другим множеством",
          "Разность с другим множеством (A − B)", "Показать число элементов"},
         [&](int choice) {
             switch (choice) {
             case 1: set.insert(ask(in, out, "Элемент: ")); break;
             case 2: out << (set.contains(ask(in, out, "Элемент: ")) ? "есть\n" : "нет\n"); break;
             case 3: out << (set.remove(ask(in, out, "Элемент: ")) ? "Удалено\n" : "нет\n"); break;
             case 4: showRecords(out, set.items()); break;
             case 5: set.save(ask(in, out, "Имя файла: ")); break;
             case 6: set.load(ask(in, out, "Имя файла: ")); break;
             case 7:
             case 8:
             case 9: {
                 constexpr std::array operations = {&HashSet::union_with, &HashSet::intersection,
                                                    &HashSet::difference};
                 HashSet other;
                 other.load(ask(in, out, "Файл второго множества: "));
                 const auto result = (set.*operations[static_cast<std::size_t>(choice - 7)])(other);
                 out << "Элементов в результате: " << result.size() << '\n';
                 showRecords(out, result.items());
                 const auto destination = ask(in, out, "Файл результата (Enter — пропустить): ");
                 if (!destination.empty()) result.save(destination);
                 break;
             }
             case 10: out << "Элементов: " << set.size() << '\n'; break;
             }
         });
}

void runOpenTable(std::istream& in, std::ostream& out, bool doubleHashing) {
    OpenTable table(doubleHashing);
    loop(in, out, doubleHashing ? "OpenTable (двойное хеширование)" : "OpenTable (линейное пробирование)",
         {"Вставить пару", "Найти значение", "Удалить ключ", "Вывести", "Сохранить в файл", "Загрузить из файла",
          "Проверить наличие ключа", "Показать число записей"},
         [&](int choice) {
             switch (choice) {
             case 1: {
                 const auto key = ask(in, out, "Ключ: ");
                 table.insert(key, ask(in, out, "Значение: "));
                 break;
             }
             case 2: out << table.get(ask(in, out, "Ключ: ")) << '\n'; break;
             case 3: out << (table.remove(ask(in, out, "Ключ: ")) ? "Удалено\n" : "нет\n"); break;
             case 4: showRecords(out, table.items()); break;
             case 5: table.save(ask(in, out, "Имя файла: ")); break;
             case 6: table.load(ask(in, out, "Имя файла: ")); break;
             case 7: showResult(out, table.contains(ask(in, out, "Ключ: ")), "есть"); break;
             case 8: out << "Записей: " << table.size() << '\n'; break;
             }
         });
}

}  // namespace

int run(std::istream& in, std::ostream& out) {
    using Runner = void (*)(std::istream&, std::ostream&);
    const std::vector<std::pair<std::string, Runner>> structures = {
        {"Работа с Массивом (Array)", runArray},
        {"Работа с Односвязным списком (ForwardList)", runForwardList},
        {"Работа с Двусвязным списком (DoublyList)", runDoublyList},
        {"Работа со Стеком (Stack)", runStack},
        {"Работа с Очередью (Queue)", runQueue},
        {"Работа с Хеш-таблицей (HashTable)", runHashTable},
        {"Работа с АВЛ-деревом (AVLTree)", runAVLTree},
        {"Работа с полным двоичным деревом (CompleteBinaryTree)", runCompleteTree},
        {"Работа с хеш-множеством (HashSet)", runHashSet},
        {"Открытая адресация с линейным пробированием",
         [](std::istream& input, std::ostream& output) { runOpenTable(input, output, false); }},
        {"Открытая адресация с двойным хешированием",
         [](std::istream& input, std::ostream& output) { runOpenTable(input, output, true); }},
    };
    out << "=== Лабораторная работа №3. ООП и структуры данных ===\n";
    for (std::size_t i = 0; i < structures.size(); ++i) {
        out << (i + 1) << ". " << structures[i].first << '\n';
    }
    out << "0. Выход\n";
    for (;;) {
        out << "Выберите структуру: ";
        std::string line;
        if (!std::getline(in, line)) {
            return 0;
        }
        int choice = -1;
        try {
            choice = std::stoi(line);
        } catch (const std::exception&) {
            choice = -1;
        }
        if (choice == 0) {
            out << "Выход из программы.\n";
            return 0;
        }
        if (choice < 1 || choice > static_cast<int>(structures.size())) {
            out << "Неверный пункт\n";
            continue;
        }
        structures[static_cast<std::size_t>(choice - 1)].second(in, out);
    }
}

}  // namespace app
