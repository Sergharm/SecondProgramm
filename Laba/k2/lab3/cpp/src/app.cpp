#include "app.h"

#include <exception>
#include <functional>
#include <iostream>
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
    Array a;
    loop(in, out, "Array",
         {"Добавить в конец", "Вывести", "Сохранить в файл", "Загрузить из файла"},
         [&](int c) {
             if (c == 1) a.push_back(ask(in, out, "Введите строку: "));
             else if (c == 2) out << a.toString() << '\n';
             else if (c == 3) a.save(ask(in, out, "Имя файла: "));
             else a.load(ask(in, out, "Имя файла: "));
         });
}

void runForwardList(std::istream& in, std::ostream& out) {
    ForwardList l;
    loop(in, out, "ForwardList",
         {"Добавить в конец", "Добавить в начало", "Вывести", "Найти", "Сохранить в файл",
          "Загрузить из файла"},
         [&](int c) {
             if (c == 1) l.push_back(ask(in, out, "Введите строку: "));
             else if (c == 2) l.push_front(ask(in, out, "Введите строку: "));
             else if (c == 3) out << l.toString() << '\n';
             else if (c == 4) out << (l.find(ask(in, out, "Что найти: ")) ? "найдено\n" : "нет\n");
             else if (c == 5) l.save(ask(in, out, "Имя файла: "));
             else l.load(ask(in, out, "Имя файла: "));
         });
}

void runDoublyList(std::istream& in, std::ostream& out) {
    DoublyList l;
    loop(in, out, "DoublyList",
         {"Добавить в конец", "Добавить в начало", "Вывести", "Сохранить в файл",
          "Загрузить из файла"},
         [&](int c) {
             if (c == 1) l.push_back(ask(in, out, "Введите строку: "));
             else if (c == 2) l.push_front(ask(in, out, "Введите строку: "));
             else if (c == 3) out << l.toString() << '\n';
             else if (c == 4) l.save(ask(in, out, "Имя файла: "));
             else l.load(ask(in, out, "Имя файла: "));
         });
}

void runStack(std::istream& in, std::ostream& out) {
    Stack s(4);
    loop(in, out, "Stack (ёмкость 4)",
         {"Положить (push)", "Снять (pop)", "Вывести", "Сохранить в файл", "Загрузить из файла"},
         [&](int c) {
             if (c == 1) s.push(ask(in, out, "Введите строку: "));
             else if (c == 2) out << "Снято: " << s.pop() << '\n';
             else if (c == 3) out << s.toString() << '\n';
             else if (c == 4) s.save(ask(in, out, "Имя файла: "));
             else s.load(ask(in, out, "Имя файла: "));
         });
}

void runQueue(std::istream& in, std::ostream& out) {
    Queue q(4);
    loop(in, out, "Queue (ёмкость 4)",
         {"Добавить (push)", "Извлечь (pop)", "Вывести", "Сохранить в файл", "Загрузить из файла"},
         [&](int c) {
             if (c == 1) q.push(ask(in, out, "Введите строку: "));
             else if (c == 2) out << "Извлечено: " << q.pop() << '\n';
             else if (c == 3) out << q.toString() << '\n';
             else if (c == 4) q.save(ask(in, out, "Имя файла: "));
             else q.load(ask(in, out, "Имя файла: "));
         });
}

void runHashTable(std::istream& in, std::ostream& out) {
    HashTable h(8);
    loop(in, out, "HashTable",
         {"Вставить (ключ, значение)", "Получить по ключу", "Вывести", "Сохранить в файл",
          "Загрузить из файла"},
         [&](int c) {
             if (c == 1) {
                 const std::string key = ask(in, out, "Ключ: ");
                 h.insert(key, ask(in, out, "Значение: "));
             } else if (c == 2) {
                 out << h.get(ask(in, out, "Ключ: ")) << '\n';
             } else if (c == 3) out << h.toString() << '\n';
             else if (c == 4) h.save(ask(in, out, "Имя файла: "));
             else h.load(ask(in, out, "Имя файла: "));
         });
}

void runAVLTree(std::istream& in, std::ostream& out) {
    AVLTree t;
    loop(in, out, "AVLTree",
         {"Вставить число", "Проверить наличие", "Вывести", "Сохранить в файл",
          "Загрузить из файла"},
         [&](int c) {
             if (c == 1) t.insert(std::stoi(ask(in, out, "Число: ")));
             else if (c == 2) out << (t.contains(std::stoi(ask(in, out, "Число: "))) ? "есть\n" : "нет\n");
             else if (c == 3) out << t.toString() << '\n';
             else if (c == 4) t.save(ask(in, out, "Имя файла: "));
             else t.load(ask(in, out, "Имя файла: "));
         });
}

void runCompleteTree(std::istream& in, std::ostream& out) {
    using Order = CompleteBinaryTree::Order;
    CompleteBinaryTree tree;
    loop(in, out, "CompleteBinaryTree",
         {"Вставить число", "Проверить наличие", "Обход по уровням", "Сохранить в файл",
          "Загрузить из файла", "Обход in-order", "Обход pre-order", "Обход post-order"},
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
         {"Добавить", "Проверить наличие", "Удалить", "Вывести", "Сохранить в файл", "Загрузить из файла"},
         [&](int choice) {
             switch (choice) {
             case 1: set.insert(ask(in, out, "Элемент: ")); break;
             case 2: out << (set.contains(ask(in, out, "Элемент: ")) ? "есть\n" : "нет\n"); break;
             case 3: out << (set.remove(ask(in, out, "Элемент: ")) ? "Удалено\n" : "нет\n"); break;
             case 4: showRecords(out, set.items()); break;
             case 5: set.save(ask(in, out, "Имя файла: ")); break;
             case 6: set.load(ask(in, out, "Имя файла: ")); break;
             }
         });
}

void runOpenTable(std::istream& in, std::ostream& out, bool doubleHashing) {
    OpenTable table(doubleHashing);
    loop(in, out, doubleHashing ? "OpenTable (двойное хеширование)" : "OpenTable (линейное пробирование)",
         {"Вставить пару", "Найти значение", "Удалить ключ", "Вывести", "Сохранить в файл", "Загрузить из файла"},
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
