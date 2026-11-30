package ds

import (
	"fmt"
	"strings"

	"oop-lab3/internal/textio"
)

type fnode struct {
	value string
	next  *fnode
}

// ForwardList — односвязный список строк.
type ForwardList struct {
	head, tail *fnode
	size       int
}

// NewForwardList создаёт пустой список.
func NewForwardList() *ForwardList { return &ForwardList{} }

// PushBack добавляет в конец.
func (l *ForwardList) PushBack(value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	n := &fnode{value: value}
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
func (l *ForwardList) PushFront(value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	l.head = &fnode{value: value, next: l.head}
	if l.tail == nil {
		l.tail = l.head
	}
	l.size++
	return nil
}

// Remove удаляет первое совпадение; false, если его нет.
func (l *ForwardList) Remove(value string) bool {
	var prev *fnode
	for cur := l.head; cur != nil; prev, cur = cur, cur.next {
		if cur.value != value {
			continue
		}
		if prev == nil {
			l.head = cur.next
		} else {
			prev.next = cur.next
		}
		if cur == l.tail {
			l.tail = prev
		}
		l.size--
		return true
	}
	return false
}

// Find проверяет наличие значения.
func (l *ForwardList) Find(value string) bool {
	for cur := l.head; cur != nil; cur = cur.next {
		if cur.value == value {
			return true
		}
	}
	return false
}

// Size — число элементов.
func (l *ForwardList) Size() int { return l.size }

// Items возвращает элементы по порядку.
func (l *ForwardList) Items() []string {
	out := make([]string, 0, l.size)
	for cur := l.head; cur != nil; cur = cur.next {
		out = append(out, cur.value)
	}
	return out
}

// String — представление вида List: a -> b -> nullptr.
func (l *ForwardList) String() string {
	if l.head == nil {
		return "List: empty"
	}
	var b strings.Builder
	b.WriteString("List: ")
	for cur := l.head; cur != nil; cur = cur.next {
		b.WriteString(cur.value + " -> ")
	}
	b.WriteString("nullptr")
	return b.String()
}

// Save записывает список в файл.
func (l *ForwardList) Save(filename string) error {
	return textio.Save(filename, "forward-list", l.Items())
}

// Load заменяет содержимое списка данными из файла.
func (l *ForwardList) Load(filename string) error {
	lines, err := textio.Load(filename, "forward-list")
	if err != nil {
		return fmt.Errorf("load list: %w", err)
	}
	loaded := ForwardList{}
	for _, line := range lines {
		if err := loaded.PushBack(line); err != nil {
			return err
		}
	}
	*l = loaded
	return nil
}
