# Лабораторная работа №3 — ООП и структуры данных (Go)

Модуль `oop-lab3`, без внешних зависимостей (Go 1.24+).

Структуры: Array, ForwardList, DoublyList, Stack, Queue, HashTable, AVLTree.
Сохранение — текст: один элемент на строку (HashTable: `ключ<TAB>значение`, AVLTree: числа in-order).

## Структура

- `cmd/oop/main.go` — точка входа
- `internal/textio` — чтение и запись строк
- `internal/ds` — Array, ForwardList, DoublyList, Stack, Queue, AVLTree (+ `bench_test.go`)
- `internal/hashing` — HashTable с цепочками (+ `bench_test.go`)
- `internal/app` — консольное меню (тестируется через `strings.Reader`)

## Команды

| Действие | Команда |
|---|---|
| Сборка | `go build -o build/oop ./cmd/oop` |
| Запуск | `go run ./cmd/oop` |
| Тесты | `go test ./...` |
| Покрытие (с внутренними пакетами) | `go test -coverpkg=./internal/... -coverprofile=coverage/cover.out ./...` |
| HTML-отчёт о покрытии | `go tool cover -html=coverage/cover.out -o coverage/index.html` |
| Сводка покрытия | `go tool cover -func=coverage/cover.out` |
| Бенчмарки (N = 10000) | `go test -run xxx -bench . ./internal/...` |
| Vet | `go vet ./...` |
| Линт | `golangci-lint run ./...` |

В PowerShell команды те же; каталоги `build` и `coverage` создаются командой `mkdir build, coverage`.

Покрытие по внутренним пакетам — 87.8 % (порог 85 %). Отчёт `coverage/index.html` открывается в браузере.
