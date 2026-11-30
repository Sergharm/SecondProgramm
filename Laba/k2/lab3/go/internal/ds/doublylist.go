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
	return l.insertBetween(l.tail, nil, value)
}

// PushFront добавляет в начало.
func (l *DoublyList) PushFront(value string) error {
	return l.insertBetween(nil, l.head, value)
}

func (l *DoublyList) insertBetween(previous, next *dnode, value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	node := &dnode{value: value, prev: previous, next: next}
	if previous != nil {
		previous.next = node
	} else {
		l.head = node
	}
	if next != nil {
		next.prev = node
	} else {
		l.tail = node
	}
	l.size++
	return nil
}

func (l *DoublyList) erase(node *dnode) string {
	if node.prev != nil {
		node.prev.next = node.next
	} else {
		l.head = node.next
	}
	if node.next != nil {
		node.next.prev = node.prev
	} else {
		l.tail = node.prev
	}
	l.size--
	return node.value
}

func (l *DoublyList) locate(value string) (*dnode, int) {
	index := 0
	for node := l.head; node != nil; node = node.next {
		if node.value == value {
			return node, index
		}
		index++
	}
	return nil, -1
}

// InsertBefore вставляет перед первым совпадением со значением target.
func (l *DoublyList) InsertBefore(target, value string) error {
	node, _ := l.locate(target)
	if node == nil {
		return ErrNotFound
	}
	return l.insertBetween(node.prev, node, value)
}

// InsertAfter вставляет после первого совпадения со значением target.
func (l *DoublyList) InsertAfter(target, value string) error {
	node, _ := l.locate(target)
	if node == nil {
		return ErrNotFound
	}
	return l.insertBetween(node, node.next, value)
}

// PopFront удаляет и возвращает первый элемент.
func (l *DoublyList) PopFront() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	return l.erase(l.head), nil
}

// PopBack удаляет и возвращает последний элемент.
func (l *DoublyList) PopBack() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	return l.erase(l.tail), nil
}

// RemoveBefore удаляет элемент перед первым совпадением с target.
func (l *DoublyList) RemoveBefore(target string) bool {
	node, _ := l.locate(target)
	if node == nil || node.prev == nil {
		return false
	}
	l.erase(node.prev)
	return true
}

// RemoveAfter удаляет элемент после первого совпадения с target.
func (l *DoublyList) RemoveAfter(target string) bool {
	node, _ := l.locate(target)
	if node == nil || node.next == nil {
		return false
	}
	l.erase(node.next)
	return true
}

// Remove удаляет первое совпадение; false, если его нет.
func (l *DoublyList) Remove(value string) bool {
	node, _ := l.locate(value)
	if node == nil {
		return false
	}
	l.erase(node)
	return true
}

// Find проверяет наличие значения.
func (l *DoublyList) Find(value string) bool { return l.IndexOf(value) >= 0 }

// IndexOf возвращает индекс первого совпадения или -1.
func (l *DoublyList) IndexOf(value string) int {
	_, index := l.locate(value)
	return index
}

// Front возвращает первый элемент списка.
func (l *DoublyList) Front() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	return l.head.value, nil
}

// Back возвращает последний элемент списка.
func (l *DoublyList) Back() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	return l.tail.value, nil
}

// At возвращает значение по индексу.
func (l *DoublyList) At(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", ErrIndex
	}
	if index < l.size/2 {
		node := l.head
		for i := 0; i < index; i++ {
			node = node.next
		}
		return node.value, nil
	}
	node := l.tail
	for i := l.size - 1; i > index; i-- {
		node = node.prev
	}
	return node.value, nil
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
