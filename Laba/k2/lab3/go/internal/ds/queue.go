package ds

import (
	"fmt"
	"strings"

	"oop-lab3/internal/textio"
)

// Queue — очередь фиксированной ёмкости на связном списке.
type Queue struct {
	head, tail *fnode
	size       int
	capacity   int
}

// NewQueue создаёт очередь ёмкости capacity.
func NewQueue(capacity int) *Queue { return &Queue{capacity: capacity} }

// Push добавляет в конец; ErrFull при переполнении.
func (q *Queue) Push(value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	if q.size >= q.capacity {
		return ErrFull
	}
	n := &fnode{value: value}
	if q.tail == nil {
		q.head = n
	} else {
		q.tail.next = n
	}
	q.tail = n
	q.size++
	return nil
}

// Pop извлекает голову; ErrEmpty, если очередь пуста.
func (q *Queue) Pop() (string, error) {
	if q.head == nil {
		return "", ErrEmpty
	}
	v := q.head.value
	q.head = q.head.next
	if q.head == nil {
		q.tail = nil
	}
	q.size--
	return v, nil
}

// Front читает голову очереди. Для пустой очереди возвращает ErrEmpty.
func (q *Queue) Front() (string, error) {
	if q.head == nil {
		return "", ErrEmpty
	}
	return q.head.value, nil
}

// Size — число элементов.
func (q *Queue) Size() int { return q.size }

// Items возвращает элементы от головы к хвосту.
func (q *Queue) Items() []string {
	out := make([]string, 0, q.size)
	for cur := q.head; cur != nil; cur = cur.next {
		out = append(out, cur.value)
	}
	return out
}

// String — представление вида Queue (front -> back): a b.
func (q *Queue) String() string {
	if q.head == nil {
		return "Queue (front -> back): empty"
	}
	return "Queue (front -> back): " + strings.Join(q.Items(), " ")
}

// Save записывает очередь от головы к хвосту.
func (q *Queue) Save(filename string) error { return textio.Save(filename, "queue", q.Items()) }

// Load заменяет содержимое очереди данными из файла.
func (q *Queue) Load(filename string) error {
	lines, err := textio.Load(filename, "queue")
	if err != nil {
		return fmt.Errorf("load queue: %w", err)
	}
	if len(lines) > q.capacity {
		return ErrFull
	}
	loaded := Queue{capacity: q.capacity}
	for _, line := range lines {
		if err := loaded.Push(line); err != nil {
			return err
		}
	}
	*q = loaded
	return nil
}
