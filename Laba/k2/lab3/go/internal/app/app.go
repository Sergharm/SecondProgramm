// Package app — консольное меню лабораторной работы.
package app

import (
	"bufio"
	"fmt"
	"io"
	"strconv"
	"strings"

	"oop-lab3/internal/ds"
	"oop-lab3/internal/hashing"
)

// readLine читает строку без перевода строки; ok=false при конце ввода.
func readLine(r *bufio.Reader) (string, bool) {
	line, err := r.ReadString('\n')
	if err != nil && line == "" {
		return "", false
	}
	return strings.TrimRight(line, "\r\n"), true
}

// askFn выводит приглашение и читает ответ.
type askFn func(prompt string) string

func askNumber(ask askFn, prompt string) (int, error) {
	s := ask(prompt)
	n, err := strconv.Atoi(strings.TrimSpace(s))
	if err != nil {
		return 0, fmt.Errorf("not a number: %q", s)
	}
	return n, nil
}

// submenu печатает пункты и выполняет действия до выбора 0 или конца ввода.
func submenu(in *bufio.Reader, out io.Writer, title string, items []string,
	action func(choice int, ask askFn) error) {
	ask := func(prompt string) string {
		_, _ = fmt.Fprint(out, prompt)
		line, _ := readLine(in)
		return line
	}
	for {
		_, _ = fmt.Fprintf(out, "\n--- %s ---\n", title)
		for i, item := range items {
			_, _ = fmt.Fprintf(out, "%d. %s\n", i+1, item)
		}
		_, _ = fmt.Fprint(out, "0. Назад\nВыбор: ")
		line, ok := readLine(in)
		if !ok {
			return
		}
		choice, err := strconv.Atoi(strings.TrimSpace(line))
		if err != nil {
			_, _ = fmt.Fprintln(out, "Неверный пункт")
			continue
		}
		if choice == 0 {
			return
		}
		if choice < 0 || choice > len(items) {
			_, _ = fmt.Fprintln(out, "Неверный пункт")
			continue
		}
		if err := action(choice, ask); err != nil {
			_, _ = fmt.Fprintf(out, "Ошибка: %v\n", err)
		}
	}
}

const (
	opFile  = "Сохранить в файл"
	opLoad  = "Загрузить из файла"
	opValue = "Введите строку: "
	opName  = "Имя файла: "
)

func runArray(in *bufio.Reader, out io.Writer) {
	array := ds.NewArray()
	submenu(in, out, "Array",
		[]string{"Добавить в конец", "Вывести", opFile, opLoad,
			"Вставить по индексу", "Прочитать по индексу", "Заменить по индексу",
			"Удалить по индексу", "Показать длину"},
		func(choice int, ask askFn) error {
			switch choice {
			case 1:
				return array.PushBack(ask(opValue))
			case 2:
				_, _ = fmt.Fprintln(out, array.String())
			case 3:
				return array.Save(ask(opName))
			case 4:
				return array.Load(ask(opName))
			case 5, 6, 7, 8:
				index, err := askNumber(ask, "Индекс (с нуля): ")
				if err != nil {
					return err
				}
				switch choice {
				case 5:
					return array.Insert(index, ask(opValue))
				case 6:
					value, err := array.At(index)
					if err != nil {
						return err
					}
					_, _ = fmt.Fprintln(out, "Значение:", value)
				case 7:
					return array.Set(index, ask(opValue))
				case 8:
					return array.RemoveAt(index)
				}
			case 9:
				_, _ = fmt.Fprintln(out, "Длина:", array.Size())
			}
			return nil
		})
}

type stringList interface {
	PushBack(string) error
	PushFront(string) error
	IndexOf(string) int
	InsertBefore(string, string) error
	InsertAfter(string, string) error
	PopFront() (string, error)
	PopBack() (string, error)
	RemoveBefore(string) bool
	RemoveAfter(string) bool
	Remove(string) bool
	Front() (string, error)
	Back() (string, error)
	At(int) (string, error)
	Size() int
	String() string
	Save(string) error
	Load(string) error
}

func runList(in *bufio.Reader, out io.Writer, title string, list stringList, searchBeforeFile bool) {
	items := []string{
		"Добавить в конец", "Добавить в начало", "Вывести", "Найти индекс по значению", opFile, opLoad,
		"Вставить перед значением", "Вставить после значения", "Удалить голову", "Удалить хвост",
		"Удалить перед значением", "Удалить после значения", "Удалить по значению",
		"Прочитать голову", "Прочитать хвост", "Прочитать по индексу", "Показать длину",
	}
	if !searchBeforeFile {
		// У двусвязного списка сохранение и загрузка уже занимают пункты 4 и 5.
		items[3], items[4], items[5] = items[4], items[5], items[3]
	}
	printValue := func(label string, read func() (string, error)) error {
		value, err := read()
		if err != nil {
			return err
		}
		_, _ = fmt.Fprintln(out, label, value)
		return nil
	}
	submenu(in, out, title, items, func(choice int, ask askFn) error {
		if !searchBeforeFile && choice >= 4 && choice <= 6 {
			order := [...]int{5, 6, 4}
			choice = order[choice-4]
		}
		switch choice {
		case 1:
			return list.PushBack(ask(opValue))
		case 2:
			return list.PushFront(ask(opValue))
		case 3:
			_, _ = fmt.Fprintln(out, list.String())
		case 4:
			if index := list.IndexOf(ask("Что найти: ")); index >= 0 {
				_, _ = fmt.Fprintln(out, "найдено, индекс:", index)
			} else {
				_, _ = fmt.Fprintln(out, "нет")
			}
		case 5:
			return list.Save(ask(opName))
		case 6:
			return list.Load(ask(opName))
		case 7:
			return list.InsertBefore(ask("Значение-ориентир: "), ask(opValue))
		case 8:
			return list.InsertAfter(ask("Значение-ориентир: "), ask(opValue))
		case 9:
			return printValue("Удалено:", list.PopFront)
		case 10:
			return printValue("Удалено:", list.PopBack)
		case 11:
			reportFound(out, list.RemoveBefore(ask("Значение-ориентир: ")), "Удалено")
		case 12:
			reportFound(out, list.RemoveAfter(ask("Значение-ориентир: ")), "Удалено")
		case 13:
			reportFound(out, list.Remove(ask("Что удалить: ")), "Удалено")
		case 14:
			return printValue("Голова:", list.Front)
		case 15:
			return printValue("Хвост:", list.Back)
		case 16:
			index, err := askNumber(ask, "Индекс (с нуля): ")
			if err != nil {
				return err
			}
			value, err := list.At(index)
			if err != nil {
				return err
			}
			_, _ = fmt.Fprintln(out, "Значение:", value)
		case 17:
			_, _ = fmt.Fprintln(out, "Длина:", list.Size())
		}
		return nil
	})
}

func runForwardList(in *bufio.Reader, out io.Writer) {
	runList(in, out, "ForwardList", ds.NewForwardList(), true)
}

func runDoublyList(in *bufio.Reader, out io.Writer) {
	runList(in, out, "DoublyList", ds.NewDoublyList(), false)
}

func runStack(in *bufio.Reader, out io.Writer) {
	s := ds.NewStack(4)
	submenu(in, out, "Stack (ёмкость 4)",
		[]string{"Положить (push)", "Снять (pop)", "Вывести", opFile, opLoad, "Посмотреть вершину"},
		func(c int, ask askFn) error {
			switch c {
			case 1:
				return s.Push(ask(opValue))
			case 2:
				v, err := s.Pop()
				if err != nil {
					return err
				}
				_, _ = fmt.Fprintf(out, "Снято: %s\n", v)
			case 3:
				_, _ = fmt.Fprintln(out, s.String())
			case 4:
				return s.Save(ask(opName))
			case 5:
				return s.Load(ask(opName))
			case 6:
				value, err := s.Top()
				if err != nil {
					return err
				}
				_, _ = fmt.Fprintln(out, "Вершина:", value)
			}
			return nil
		})
}

func runQueue(in *bufio.Reader, out io.Writer) {
	q := ds.NewQueue(4)
	submenu(in, out, "Queue (ёмкость 4)",
		[]string{"Добавить (push)", "Извлечь (pop)", "Вывести", opFile, opLoad, "Посмотреть первый элемент"},
		func(c int, ask askFn) error {
			switch c {
			case 1:
				return q.Push(ask(opValue))
			case 2:
				v, err := q.Pop()
				if err != nil {
					return err
				}
				_, _ = fmt.Fprintf(out, "Извлечено: %s\n", v)
			case 3:
				_, _ = fmt.Fprintln(out, q.String())
			case 4:
				return q.Save(ask(opName))
			case 5:
				return q.Load(ask(opName))
			case 6:
				value, err := q.Front()
				if err != nil {
					return err
				}
				_, _ = fmt.Fprintln(out, "Первый элемент:", value)
			}
			return nil
		})
}

func runHashTable(in *bufio.Reader, out io.Writer) {
	h := hashing.New(8)
	submenu(in, out, "HashTable",
		[]string{"Вставить (ключ, значение)", "Получить по ключу", "Вывести", opFile, opLoad,
			"Удалить ключ", "Проверить наличие ключа", "Показать число записей"},
		func(c int, ask askFn) error {
			switch c {
			case 1:
				key := ask("Ключ: ")
				return h.Insert(key, ask("Значение: "))
			case 2:
				v, err := h.Get(ask("Ключ: "))
				if err != nil {
					return err
				}
				_, _ = fmt.Fprintln(out, v)
			case 3:
				_, _ = fmt.Fprintln(out, h.String())
			case 4:
				return h.Save(ask(opName))
			case 5:
				return h.Load(ask(opName))
			case 6:
				reportFound(out, h.Remove(ask("Ключ: ")), "Удалено")
			case 7:
				reportFound(out, h.Contains(ask("Ключ: ")), "есть")
			case 8:
				_, _ = fmt.Fprintln(out, "Записей:", h.Size())
			}
			return nil
		})
}

func runAVLTree(in *bufio.Reader, out io.Writer) {
	t := ds.NewAVLTree()
	submenu(in, out, "AVLTree",
		[]string{"Вставить число", "Проверить наличие", "Вывести", opFile, opLoad,
			"Удалить ключ", "Проверить баланс", "Показать высоту"},
		func(c int, ask askFn) error {
			switch c {
			case 1:
				n, err := askNumber(ask, "Число: ")
				if err != nil {
					return err
				}
				t.Insert(n)
			case 2:
				n, err := askNumber(ask, "Число: ")
				if err != nil {
					return err
				}
				if t.Contains(n) {
					_, _ = fmt.Fprintln(out, "есть")
				} else {
					_, _ = fmt.Fprintln(out, "нет")
				}
			case 3:
				_, _ = fmt.Fprintln(out, t.String())
			case 4:
				return t.Save(ask(opName))
			case 5:
				return t.Load(ask(opName))
			case 6:
				key, err := askNumber(ask, "Число: ")
				if err != nil {
					return err
				}
				reportFound(out, t.Remove(key), "Удалено")
			case 7:
				reportFound(out, t.IsBalanced(), "Дерево сбалансировано")
			case 8:
				_, _ = fmt.Fprintln(out, "Высота:", t.Height())
			}
			return nil
		})
}

func runCompleteTree(in *bufio.Reader, out io.Writer) {
	var tree ds.CompleteBinaryTree
	printKeys := func(order ds.TreeOrder) {
		_, _ = fmt.Fprintf(out, "CompleteBinaryTree: %v\n", tree.Keys(order))
	}
	submenu(in, out, "CompleteBinaryTree",
		[]string{"Вставить число", "Проверить наличие", "Обход по уровням", opFile, opLoad,
			"Обход in-order", "Обход pre-order", "Обход post-order", "Проверить полноту дерева"},
		func(choice int, ask askFn) error {
			switch choice {
			case 1:
				n, err := askNumber(ask, "Число: ")
				if err != nil {
					return err
				}
				tree.Insert(n)
			case 2:
				n, err := askNumber(ask, "Число: ")
				if err != nil {
					return err
				}
				if tree.Contains(n) {
					_, _ = fmt.Fprintln(out, "есть")
				} else {
					_, _ = fmt.Fprintln(out, "нет")
				}
			case 3:
				printKeys(ds.LevelOrder)
			case 4:
				return tree.Save(ask(opName))
			case 5:
				return tree.Load(ask(opName))
			case 6:
				printKeys(ds.InOrder)
			case 7:
				printKeys(ds.PreOrder)
			case 8:
				printKeys(ds.PostOrder)
			case 9:
				reportFound(out, tree.IsComplete(), "Дерево полное")
			}
			return nil
		})
}

func reportFound(out io.Writer, found bool, success string) {
	if found {
		_, _ = fmt.Fprintln(out, success)
	} else {
		_, _ = fmt.Fprintln(out, "нет")
	}
}

func runHashSet(in *bufio.Reader, out io.Writer) {
	set := hashing.NewSet()
	submenu(in, out, "HashSet",
		[]string{"Добавить", "Проверить наличие", "Удалить", "Вывести", opFile, opLoad,
			"Объединение с другим множеством", "Пересечение с другим множеством",
			"Разность с другим множеством (A − B)", "Показать число элементов"},
		func(choice int, ask askFn) error {
			switch choice {
			case 1:
				return set.Insert(ask("Элемент: "))
			case 2:
				reportFound(out, set.Contains(ask("Элемент: ")), "есть")
			case 3:
				reportFound(out, set.Remove(ask("Элемент: ")), "Удалено")
			case 4:
				_, _ = fmt.Fprintln(out, strings.Join(set.Items(), "\n"))
			case 5:
				return set.Save(ask(opName))
			case 6:
				return set.Load(ask(opName))
			case 7, 8, 9:
				other := hashing.NewSet()
				if err := other.Load(ask("Файл второго множества: ")); err != nil {
					return err
				}
				operations := [...]func(*hashing.HashSet) *hashing.HashSet{set.Union, set.Intersection, set.Difference}
				result := operations[choice-7](other)
				_, _ = fmt.Fprintln(out, "Элементов в результате:", result.Size())
				_, _ = fmt.Fprintln(out, strings.Join(result.Items(), "\n"))
				if destination := ask("Файл результата (Enter — пропустить): "); destination != "" {
					return result.Save(destination)
				}
			case 10:
				_, _ = fmt.Fprintln(out, "Элементов:", set.Size())
			}
			return nil
		})
}

func runOpenTable(in *bufio.Reader, out io.Writer, doubleHashing bool) {
	table := hashing.NewOpen(16, doubleHashing)
	title := "OpenTable (линейное пробирование)"
	if doubleHashing {
		title = "OpenTable (двойное хеширование)"
	}
	submenu(in, out, title,
		[]string{"Вставить пару", "Найти значение", "Удалить ключ", "Вывести", opFile, opLoad,
			"Проверить наличие ключа", "Показать число записей"},
		func(choice int, ask askFn) error {
			switch choice {
			case 1:
				return table.Insert(ask("Ключ: "), ask("Значение: "))
			case 2:
				value, err := table.Get(ask("Ключ: "))
				if err != nil {
					return err
				}
				_, _ = fmt.Fprintln(out, value)
			case 3:
				reportFound(out, table.Remove(ask("Ключ: ")), "Удалено")
			case 4:
				_, _ = fmt.Fprintln(out, strings.Join(table.Items(), "\n"))
			case 5:
				return table.Save(ask(opName))
			case 6:
				return table.Load(ask(opName))
			case 7:
				reportFound(out, table.Contains(ask("Ключ: ")), "есть")
			case 8:
				_, _ = fmt.Fprintln(out, "Записей:", table.Size())
			}
			return nil
		})
}

// Run запускает главное меню; возвращается при выборе 0 или конце ввода.
func Run(in io.Reader, out io.Writer) {
	reader := bufio.NewReader(in)
	structures := []struct {
		name string
		run  func(*bufio.Reader, io.Writer)
	}{
		{"Работа с Массивом (Array)", runArray},
		{"Работа с Односвязным списком (ForwardList)", runForwardList},
		{"Работа с Двусвязным списком (DoublyList)", runDoublyList},
		{"Работа со Стеком (Stack)", runStack},
		{"Работа с Очередью (Queue)", runQueue},
		{"Работа с Хеш-таблицей (HashTable)", runHashTable},
		{"Работа с АВЛ-деревом (AVLTree)", runAVLTree},
		{"Работа с полным двоичным деревом (CompleteBinaryTree)", runCompleteTree},
		{"Работа с хеш-множеством (HashSet)", runHashSet},
		{"Открытая адресация с линейным пробированием", func(in *bufio.Reader, out io.Writer) { runOpenTable(in, out, false) }},
		{"Открытая адресация с двойным хешированием", func(in *bufio.Reader, out io.Writer) { runOpenTable(in, out, true) }},
	}
	_, _ = fmt.Fprintln(out, "=== Лабораторная работа №3. ООП и структуры данных ===")
	for i, s := range structures {
		_, _ = fmt.Fprintf(out, "%d. %s\n", i+1, s.name)
	}
	_, _ = fmt.Fprintln(out, "0. Выход")
	for {
		_, _ = fmt.Fprint(out, "Выберите структуру: ")
		line, ok := readLine(reader)
		if !ok {
			return
		}
		n, err := strconv.Atoi(strings.TrimSpace(line))
		switch {
		case err == nil && n == 0:
			_, _ = fmt.Fprintln(out, "Выход из программы.")
			return
		case err == nil && n >= 1 && n <= len(structures):
			structures[n-1].run(reader, out)
		default:
			_, _ = fmt.Fprintln(out, "Неверный пункт")
		}
	}
}
