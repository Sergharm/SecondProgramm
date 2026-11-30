package hashing

import (
	"fmt"
	"math"
	"strings"

	"oop-lab3/internal/textio"
)

type slotState uint8

const (
	empty slotState = iota
	occupied
	deleted
)

type slot struct {
	entry
	state slotState
}

// OpenTable хранит пары ключ-значение с открытой адресацией.
type OpenTable struct {
	slots         []slot
	size          int
	doubleHashing bool
}

// NewOpen округляет ёмкость вверх до степени двойки.
func NewOpen(capacity int, doubleHashing bool) *OpenTable {
	rounded := 2
	for rounded < capacity {
		if rounded > math.MaxInt/2 {
			panic("hash table capacity is too large")
		}
		rounded *= 2
	}
	return &OpenTable{slots: make([]slot, rounded), doubleHashing: doubleHashing}
}

func (t *OpenTable) find(key string) (int, bool) {
	mask := t.Capacity() - 1
	position := HashFunc(key, t.Capacity())
	step := 1
	if t.doubleHashing {
		var hash uint64 = 7
		for i := 0; i < len(key); i++ {
			hash = hash*131 + uint64(key[i])
		}
		step = int((hash<<1 | 1) & uint64(mask))
	}
	firstDeleted := -1
	for range t.slots {
		s := t.slots[position]
		switch {
		case s.state == empty:
			if firstDeleted >= 0 {
				return firstDeleted, false
			}
			return position, false
		case s.state == occupied && s.key == key:
			return position, true
		case s.state == deleted && firstDeleted < 0:
			firstDeleted = position
		}
		position = (position + step) & mask
	}
	return firstDeleted, false
}

func (t *OpenTable) grow() {
	next := NewOpen(t.Capacity()*2, t.doubleHashing)
	for _, s := range t.slots {
		if s.state == occupied {
			position, _ := next.find(s.key)
			next.slots[position] = s
		}
	}
	t.slots = next.slots
}

// Insert добавляет запись или обновляет значение существующего ключа.
func (t *OpenTable) Insert(key, value string) error {
	if key == "" || strings.ContainsAny(key, "\t\r\n") {
		return ErrBadKey
	}
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	position, found := t.find(key)
	if found {
		t.slots[position].value = value
		return nil
	}
	if t.size >= t.Capacity()-t.Capacity()/4 {
		t.grow()
		position, _ = t.find(key)
	}
	t.slots[position] = slot{entry{key, value}, occupied}
	t.size++
	return nil
}

// Get возвращает значение по ключу.
func (t *OpenTable) Get(key string) (string, error) {
	position, found := t.find(key)
	if !found {
		return "", fmt.Errorf("%w: %s", ErrNotFound, key)
	}
	return t.slots[position].value, nil
}

// Contains проверяет наличие ключа.
func (t *OpenTable) Contains(key string) bool {
	_, found := t.find(key)
	return found
}

// Remove удаляет ключ, сохраняя цепочку проб.
func (t *OpenTable) Remove(key string) bool {
	position, found := t.find(key)
	if found {
		t.slots[position] = slot{state: deleted}
		t.size--
	}
	return found
}

// Size — число записей.
func (t *OpenTable) Size() int { return t.size }

// Capacity — число ячеек.
func (t *OpenTable) Capacity() int { return len(t.slots) }

// Items возвращает живые записи в формате ключ<TAB>значение.
func (t *OpenTable) Items() []string {
	items := make([]string, 0, t.size)
	for _, s := range t.slots {
		if s.state == occupied {
			items = append(items, s.key+"\t"+s.value)
		}
	}
	return items
}

func (t *OpenTable) kind() string {
	if t.doubleHashing {
		return "open-double"
	}
	return "open-linear"
}

// Save записывает текущие пары.
func (t *OpenTable) Save(filename string) error { return textio.Save(filename, t.kind(), t.Items()) }

// Load заменяет содержимое после проверки всех записей.
func (t *OpenTable) Load(filename string) error {
	lines, err := textio.Load(filename, t.kind())
	if err != nil {
		return err
	}
	loaded := NewOpen(t.Capacity(), t.doubleHashing)
	for _, line := range lines {
		key, value, ok := strings.Cut(line, "\t")
		if !ok {
			return fmt.Errorf("invalid open hash table record: %q", line)
		}
		if err := loaded.Insert(key, value); err != nil {
			return err
		}
	}
	*t = *loaded
	return nil
}
