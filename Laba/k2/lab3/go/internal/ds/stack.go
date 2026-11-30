package ds

import (
	"fmt"
	"strings"

	"oop-lab3/internal/textio"
)

// Stack — стек фиксированной ёмкости на связном списке.
type Stack struct {
	head     *fnode
	size     int
	capacity int
}

// NewStack создаёт стек ёмкости capacity.
func NewStack(capacity int) *Stack { return &Stack{capacity: capacity} }

// Push кладёт значение; ErrFull при переполнении.
func (s *Stack) Push(value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	if s.size >= s.capacity {
		return ErrFull
	}
	s.head = &fnode{value: value, next: s.head}
	s.size++
	return nil
}

// Pop снимает вершину; ErrEmpty, если стек пуст.
func (s *Stack) Pop() (string, error) {
	if s.head == nil {
		return "", ErrEmpty
	}
	v := s.head.value
	s.head = s.head.next
	s.size--
	return v, nil
}

// Top читает вершину стека. Для пустого стека возвращает ErrEmpty.
func (s *Stack) Top() (string, error) {
	if s.head == nil {
		return "", ErrEmpty
	}
	return s.head.value, nil
}

// Size — число элементов.
func (s *Stack) Size() int { return s.size }

// Items возвращает элементы от вершины ко дну.
func (s *Stack) Items() []string {
	out := make([]string, 0, s.size)
	for cur := s.head; cur != nil; cur = cur.next {
		out = append(out, cur.value)
	}
	return out
}

// String — представление вида Stack (top -> bottom): a b.
func (s *Stack) String() string {
	if s.head == nil {
		return "Stack (top -> bottom): empty"
	}
	return "Stack (top -> bottom): " + strings.Join(s.Items(), " ")
}

// Save записывает стек от вершины ко дну.
func (s *Stack) Save(filename string) error { return textio.Save(filename, "stack", s.Items()) }

// Load читает файл; первая строка — вершина.
func (s *Stack) Load(filename string) error {
	lines, err := textio.Load(filename, "stack")
	if err != nil {
		return fmt.Errorf("load stack: %w", err)
	}
	if len(lines) > s.capacity {
		return ErrFull
	}
	loaded := Stack{capacity: s.capacity}
	for i := len(lines) - 1; i >= 0; i-- {
		if err := loaded.Push(lines[i]); err != nil {
			return err
		}
	}
	*s = loaded
	return nil
}
