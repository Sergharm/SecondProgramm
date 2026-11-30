#include "app.h"

#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "array.h"
#include "avl_tree.h"
#include "doubly_list.h"
#include "forward_list.h"
#include "hash_table.h"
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

const std::vector<std::string> kFileOps = {"Сохранить в файл", "Загрузить из файла"};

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
