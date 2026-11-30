#include "app.h"

#include <iostream>
#include <iterator>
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
#include "storage.h"

namespace app {
namespace {

struct Type {
    const char* name;
    char id;
};

constexpr Type kTypes[] = {
    {"array", 'A'}, {"forward-list", 'F'}, {"doubly-list", 'L'}, {"stack", 'K'}, {"queue", 'Q'},
    {"hash", 'H'}, {"avl", 'V'}, {"tree", 'T'}, {"set", 'S'}, {"open-linear", 'O'}, {"open-double", 'P'},
};

template <typename Container, typename Insert>
std::vector<std::string> strings(Container& container, const std::vector<std::string>& args,
                                 Insert insert) {
    for (const auto& value : args) {
        (container.*insert)(value);
    }
    return container.items();
}

template <typename Table>
std::vector<std::string> pairs(Table& table, const std::vector<std::string>& args) {
    if (args.size() % 2 != 0) {
        throw std::invalid_argument("expected key/value pairs");
    }
    for (std::size_t i = 0; i < args.size(); i += 2) {
        table.insert(args[i], args[i + 1]);
    }
    return table.items();
}

template <typename Tree>
std::vector<std::string> numbers(Tree& tree, const std::vector<std::string>& args) {
    for (const auto& value : args) {
        std::size_t used = 0;
        const int key = std::stoi(value, &used);
        if (used != value.size()) {
            throw std::invalid_argument("expected an integer: " + value);
        }
        tree.insert(key);
    }
    std::vector<std::string> items;
    for (int key : tree.keys()) {
        items.push_back(std::to_string(key));
    }
    return items;
}

std::vector<std::string> makeRecords(char kind, const std::vector<std::string>& args) {
    switch (kind) {
    case 'A': {
        Array array;
        return strings(array, args, &Array::push_back);
    }
    case 'F': {
        ForwardList list;
        return strings(list, args, &ForwardList::push_back);
    }
    case 'L': {
        DoublyList list;
        return strings(list, args, &DoublyList::push_back);
    }
    case 'K': {
        Stack stack(args.size());
        return strings(stack, args, &Stack::push);
    }
    case 'Q': {
        Queue queue(args.size());
        return strings(queue, args, &Queue::push);
    }
    case 'H': {
        HashTable table;
        return pairs(table, args);
    }
    case 'V': {
        AVLTree tree;
        return numbers(tree, args);
    }
    case 'T': {
        CompleteBinaryTree tree;
        return numbers(tree, args);
    }
    case 'S': {
        HashSet set;
        return strings(set, args, &HashSet::insert);
    }
    case 'O':
    case 'P': {
        OpenTable table(kind == 'P');
        return pairs(table, args);
    }
    }
    throw std::invalid_argument("unknown structure type");
}

}  // namespace

int runCommand(const std::vector<std::string>& args, std::ostream& out, std::ostream& err) {
    try {
        if (args.size() >= 3 && args[0] == "write") {
            for (const auto& type : kTypes) {
                if (args[1] == type.name) {
                    const auto records = makeRecords(type.id, {args.begin() + 3, args.end()});
                    storage::saveBinary(args[2], records, type.id);
                    out << "Записано элементов: " << records.size() << '\n';
                    return 0;
                }
            }
            throw std::invalid_argument("unknown structure type: " + args[1]);
        }
        if (args.size() == 2 && args[0] == "read") {
            const auto file = storage::read(args[1]);
            for (const auto& type : kTypes) {
                if (file.kind == type.id) {
                    out << type.name << ':';
                    for (const auto& record : file.records) {
                        out << ' ' << record;
                    }
                    out << '\n';
                    return 0;
                }
            }
            throw std::invalid_argument("read requires a Lab 3 binary file with a type");
        }
        throw std::invalid_argument("usage: write TYPE FILE [ITEM...] | read FILE");
    } catch (const std::exception& error) {
        err << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}

}  // namespace app
