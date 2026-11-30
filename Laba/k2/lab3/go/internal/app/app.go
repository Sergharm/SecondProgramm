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
	a := ds.NewArray()
	submenu(in, out, "Array", []string{"Добавить в конец", "Вывести", opFile, opLoad},
		func(c int, ask askFn) error {
			switch c {
			case 1:
				return a.PushBack(ask(opValue))
			case 2:
				_, _ = fmt.Fprintln(out, a.String())
				return nil
			case 3:
				return a.Save(ask(opName))
			default:
				return a.Load(ask(opName))
			}
		})
}

func runForwardList(in *bufio.Reader, out io.Writer) {
	l := ds.NewForwardList()
	submenu(in, out, "ForwardList",
		[]string{"Добавить в конец", "Добавить в начало", "Вывести", "Найти", opFile, opLoad},
		func(c int, ask askFn) error {
			switch c {
			case 1:
				return l.PushBack(ask(opValue))
			case 2:
				return l.PushFront(ask(opValue))
			case 3:
				_, _ = fmt.Fprintln(out, l.String())
			case 4:
				if l.Find(ask("Что найти: ")) {
					_, _ = fmt.Fprintln(out, "найдено")
				} else {
					_, _ = fmt.Fprintln(out, "нет")
				}
			case 5:
				return l.Save(ask(opName))
			default:
				return l.Load(ask(opName))
			}
			return nil
		})
}

func runDoublyList(in *bufio.Reader, out io.Writer) {
	l := ds.NewDoublyList()
	submenu(in, out, "DoublyList",
		[]string{"Добавить в конец", "Добавить в начало", "Вывести", opFile, opLoad},
		func(c int, ask askFn) error {
			switch c {
			case 1:
				return l.PushBack(ask(opValue))
			case 2:
				return l.PushFront(ask(opValue))
			case 3:
				_, _ = fmt.Fprintln(out, l.String())
				return nil
			case 4:
				return l.Save(ask(opName))
			default:
				return l.Load(ask(opName))
			}
		})
}

func runStack(in *bufio.Reader, out io.Writer) {
	s := ds.NewStack(4)
	submenu(in, out, "Stack (ёмкость 4)",
		[]string{"Положить (push)", "Снять (pop)", "Вывести", opFile, opLoad},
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
			default:
				return s.Load(ask(opName))
			}
			return nil
		})
}

func runQueue(in *bufio.Reader, out io.Writer) {
	q := ds.NewQueue(4)
	submenu(in, out, "Queue (ёмкость 4)",
		[]string{"Добавить (push)", "Извлечь (pop)", "Вывести", opFile, opLoad},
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
			default:
				return q.Load(ask(opName))
			}
			return nil
		})
}

func runHashTable(in *bufio.Reader, out io.Writer) {
	h := hashing.New(8)
	submenu(in, out, "HashTable",
		[]string{"Вставить (ключ, значение)", "Получить по ключу", "Вывести", opFile, opLoad},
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
			default:
				return h.Load(ask(opName))
			}
			return nil
		})
}

func runAVLTree(in *bufio.Reader, out io.Writer) {
	t := ds.NewAVLTree()
	submenu(in, out, "AVLTree", []string{"Вставить число", "Проверить наличие", "Вывести", opFile, opLoad},
		func(c int, ask askFn) error {
			readInt := func() (int, error) {
				s := ask("Число: ")
				n, err := strconv.Atoi(strings.TrimSpace(s))
				if err != nil {
					return 0, fmt.Errorf("not a number: %q", s)
				}
				return n, nil
			}
			switch c {
			case 1:
				n, err := readInt()
				if err != nil {
					return err
				}
				t.Insert(n)
			case 2:
				n, err := readInt()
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
			default:
				return t.Load(ask(opName))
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
