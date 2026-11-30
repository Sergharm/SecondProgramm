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
	return l.insertAfterNode(l.tail, value)
}

// PushFront добавляет в начало.
func (l *ForwardList) PushFront(value string) error {
	return l.insertAfterNode(nil, value)
}

func (l *ForwardList) insertAfterNode(previous *fnode, value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	link := &l.head
	if previous != nil {
		link = &previous.next
	}
	node := &fnode{value: value, next: *link}
	*link = node
	if node.next == nil {
		l.tail = node
	}
	l.size++
	return nil
}

func (l *ForwardList) eraseAfterNode(previous *fnode) string {
	link := &l.head
	if previous != nil {
		link = &previous.next
	}
	removed := *link
	*link = removed.next
	if removed == l.tail {
		l.tail = previous
	}
	l.size--
	return removed.value
}

func (l *ForwardList) locate(value string) (previous, current *fnode, index int) {
	for current = l.head; current != nil; previous, current = current, current.next {
		if current.value == value {
			return previous, current, index
		}
		index++
	}
	return previous, nil, -1
}

func (l *ForwardList) previousOf(node *fnode) *fnode {
	var previous *fnode
	for current := l.head; current != node; current = current.next {
		previous = current
	}
	return previous
}

// InsertBefore вставляет перед первым совпадением со значением target.
func (l *ForwardList) InsertBefore(target, value string) error {
	previous, node, _ := l.locate(target)
	if node == nil {
		return ErrNotFound
	}
	return l.insertAfterNode(previous, value)
}

// InsertAfter вставляет после первого совпадения со значением target.
func (l *ForwardList) InsertAfter(target, value string) error {
	_, node, _ := l.locate(target)
	if node == nil {
		return ErrNotFound
	}
	return l.insertAfterNode(node, value)
}

// PopFront удаляет и возвращает первый элемент.
func (l *ForwardList) PopFront() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	return l.eraseAfterNode(nil), nil
}

// PopBack удаляет и возвращает последний элемент.
func (l *ForwardList) PopBack() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	return l.eraseAfterNode(l.previousOf(l.tail)), nil
}

// RemoveBefore удаляет элемент перед первым совпадением с target.
func (l *ForwardList) RemoveBefore(target string) bool {
	previous, node, _ := l.locate(target)
	if node == nil || previous == nil {
		return false
	}
	l.eraseAfterNode(l.previousOf(previous))
	return true
}

// RemoveAfter удаляет элемент после первого совпадения с target.
func (l *ForwardList) RemoveAfter(target string) bool {
	_, node, _ := l.locate(target)
	if node == nil || node.next == nil {
		return false
	}
	l.eraseAfterNode(node)
	return true
}

// Remove удаляет первое совпадение; false, если его нет.
func (l *ForwardList) Remove(value string) bool {
	previous, node, _ := l.locate(value)
	if node == nil {
		return false
	}
	l.eraseAfterNode(previous)
	return true
}

// Find проверяет наличие значения.
func (l *ForwardList) Find(value string) bool { return l.IndexOf(value) >= 0 }

// IndexOf возвращает индекс первого совпадения или -1.
func (l *ForwardList) IndexOf(value string) int {
	_, _, index := l.locate(value)
	return index
}

// Front возвращает первый элемент списка.
func (l *ForwardList) Front() (string, error) {
	if l.head == nil {
		return "", ErrEmpty
	}
	return l.head.value, nil
}

// Back возвращает последний элемент списка.
func (l *ForwardList) Back() (string, error) {
	if l.tail == nil {
		return "", ErrEmpty
	}
	return l.tail.value, nil
}

// At возвращает значение по индексу.
func (l *ForwardList) At(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", ErrIndex
	}
	node := l.head
	for i := 0; i < index; i++ {
		node = node.next
	}
	return node.value, nil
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
