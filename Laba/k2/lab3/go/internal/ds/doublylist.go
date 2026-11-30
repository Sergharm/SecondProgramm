package ds

import (
	"fmt"
	"strings"

	"oop-lab3/internal/textio"
)

type dnode struct {
	value      string
	prev, next *dnode
}

// DoublyList — двусвязный список строк.
type DoublyList struct {
	head, tail *dnode
	size       int
}

// NewDoublyList создаёт пустой список.
func NewDoublyList() *DoublyList { return &DoublyList{} }

// PushBack добавляет в конец.
func (l *DoublyList) PushBack(value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	n := &dnode{value: value, prev: l.tail}
	if l.tail == nil {
		l.head = n
	} else {
		l.tail.next = n
	}
	l.tail = n
	l.size++
	return nil
}

// PushFront добавляет в начало.
func (l *DoublyList) PushFront(value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	n := &dnode{value: value, next: l.head}
	if l.head == nil {
		l.tail = n
	} else {
		l.head.prev = n
	}
	l.head = n
	l.size++
	return nil
}

// Size — число элементов.
func (l *DoublyList) Size() int { return l.size }

// Items возвращает элементы по порядку.
func (l *DoublyList) Items() []string {
	out := make([]string, 0, l.size)
	for cur := l.head; cur != nil; cur = cur.next {
		out = append(out, cur.value)
	}
	return out
}

// String — представление вида List: a <-> b <-> nullptr.
func (l *DoublyList) String() string {
	if l.head == nil {
		return "List: empty"
	}
	var b strings.Builder
	b.WriteString("List: ")
	for cur := l.head; cur != nil; cur = cur.next {
		b.WriteString(cur.value + " <-> ")
	}
	b.WriteString("nullptr")
	return b.String()
}

// Save записывает список в файл.
func (l *DoublyList) Save(filename string) error {
	return textio.Save(filename, "doubly-list", l.Items())
}

// Load заменяет содержимое списка данными из файла.
func (l *DoublyList) Load(filename string) error {
	lines, err := textio.Load(filename, "doubly-list")
	if err != nil {
		return fmt.Errorf("load list: %w", err)
	}
	loaded := DoublyList{}
	for _, line := range lines {
		if err := loaded.PushBack(line); err != nil {
			return err
		}
	}
	*l = loaded
	return nil
}
