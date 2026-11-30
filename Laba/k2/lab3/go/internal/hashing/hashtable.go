// Package hashing содержит хеш-таблицы и множество.
package hashing

import (
	"errors"
	"fmt"
	"slices"
	"strings"

	"oop-lab3/internal/textio"
)

// ErrNotFound — ключа нет в таблице.
var ErrNotFound = errors.New("key not found")

// ErrBadKey — пустой ключ или ключ с табуляцией.
var ErrBadKey = errors.New("key must be non-empty and contain no tabs or line breaks")

type entry struct{ key, value string }

// HashTable — таблица с цепочками, корзины — срезы записей.
type HashTable struct {
	buckets [][]entry
	size    int
}

// New создаёт таблицу на capacity корзин (не меньше одной).
func New(capacity int) *HashTable {
	if capacity < 1 {
		capacity = 1
	}
	return &HashTable{buckets: make([][]entry, capacity)}
}

// HashFunc — полиномиальный хеш по основанию 31.
func HashFunc(key string, capacity int) int {
	if capacity < 1 {
		capacity = 1
	}
	var h uint64
	for i := 0; i < len(key); i++ {
		h = h*31 + uint64(key[i])
	}
	return int(h % uint64(capacity))
}

func (h *HashTable) index(key string) int { return HashFunc(key, len(h.buckets)) }

// Insert вставляет или заменяет значение.
func (h *HashTable) Insert(key, value string) error {
	if key == "" || strings.ContainsAny(key, "\t\r\n") {
		return ErrBadKey
	}
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	b := &h.buckets[h.index(key)]
	for i := range *b {
		if (*b)[i].key == key {
			(*b)[i].value = value
			return nil
		}
	}
	*b = append(*b, entry{key, value})
	h.size++
	return nil
}

// Get возвращает значение по ключу.
func (h *HashTable) Get(key string) (string, error) {
	for _, e := range h.buckets[h.index(key)] {
		if e.key == key {
			return e.value, nil
		}
	}
	return "", fmt.Errorf("%w: %s", ErrNotFound, key)
}

// Contains проверяет наличие ключа.
func (h *HashTable) Contains(key string) bool {
	_, err := h.Get(key)
	return err == nil
}

// Remove удаляет запись по ключу.
func (h *HashTable) Remove(key string) bool {
	b := &h.buckets[h.index(key)]
	for i, e := range *b {
		if e.key == key {
			*b = slices.Delete(*b, i, i+1)
			h.size--
			return true
		}
	}
	return false
}

// Size — число записей.
func (h *HashTable) Size() int { return h.size }

// Capacity — число корзин.
func (h *HashTable) Capacity() int { return len(h.buckets) }

// Items возвращает записи в формате "ключ<TAB>значение".
func (h *HashTable) Items() []string {
	out := make([]string, 0, h.size)
	for _, b := range h.buckets {
		for _, e := range b {
			out = append(out, e.key+"\t"+e.value)
		}
	}
	return out
}

// String — многострочное представление таблицы.
func (h *HashTable) String() string {
	if h.size == 0 {
		return "HashTable: empty"
	}
	var sb strings.Builder
	sb.WriteString("HashTable:")
	for _, b := range h.buckets {
		for _, e := range b {
			sb.WriteString("\n  " + e.key + ": " + e.value)
		}
	}
	return sb.String()
}

// Save записывает записи в файл.
func (h *HashTable) Save(filename string) error { return textio.Save(filename, "hash", h.Items()) }

// Load заменяет содержимое таблицы данными из файла.
func (h *HashTable) Load(filename string) error {
	lines, err := textio.Load(filename, "hash")
	if err != nil {
		return fmt.Errorf("load hash table: %w", err)
	}
	loaded := New(len(h.buckets))
	for _, line := range lines {
		k, v, ok := strings.Cut(line, "\t")
		if !ok {
			return fmt.Errorf("bad line in hash table file: %q", line)
		}
		if err := loaded.Insert(k, v); err != nil {
			return err
		}
	}
	*h = *loaded
	return nil
}
