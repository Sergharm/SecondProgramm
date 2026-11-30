# Лабораторная работа №3 — ООП и структуры данных (C++ и Rust)

Структуры: Array, ForwardList (односвязный), DoublyList (двусвязный), Stack, Queue, HashTable, AVLTree.
Значения — строки (кроме AVLTree — целые числа). Сохранение и загрузка — текстовый формат: один элемент на строку.

## C++ (`cpp/`)

Требования: g++ (C++17), make, Catch2 (уже в `tests/`), для линта — clang-tidy, для покрытия — gcov.

| Команда | Что делает |
|---|---|
| `make` или `make build` | сборка `build/app` с `-Wall -Wextra -Wpedantic -Werror` |
| `make test` | модульные тесты (Catch2), без бенчмарков |
| `make bench` | бенчмарки на N = 10000 (Catch2 `BENCHMARK`) |
| `make lint` | проверка g++ и clang-tidy |
| `make coverage` | тесты с `--coverage`, HTML-отчёт в `coverage/index.html`, порог 85 % |
| `make clean` | очистка |

Запуск приложения: `./build/app` (меню, пункты 1–7 и 0).

Покрытие и HTML-отчёт строит `tests/coverage_html.py` (gcov, без gcovr/lcov).

## Rust (`rust/`)

Требования: cargo (Rust 2021).

| Команда | Что делает |
|---|---|
| `cargo build` | сборка |
| `cargo test` | модульные тесты (в файлах `src/*.rs`) |
| `cargo clippy --all-targets` | линт |
| `cargo run --release --bin bench` | замер времени вставки, N = 10000 |
| `cargo run` | запуск приложения (меню) |

Rust-версия использует только стандартную библиотеку; для покрытия рекомендуется `cargo tarpaulin` (в этой сборке не запускался).

## Формат сохранения

- Все структуры, кроме HashTable и AVLTree: одна строка — один элемент. Стек сохраняется от вершины ко дну.
- HashTable: строки `ключ<TAB>значение`.
- AVLTree: ключи в порядке обхода in-order, по одному числу в строке.
