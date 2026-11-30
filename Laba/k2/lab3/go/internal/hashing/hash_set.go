package hashing

import (
	"strings"

	"oop-lab3/internal/textio"
)

// HashSet хранит уникальные строки в таблице с цепочками.
type HashSet struct {
	table *HashTable
}

// NewSet возвращает пустое хеш-множество.
func NewSet() *HashSet { return &HashSet{table: New(16)} }

// Insert добавляет элемент. Повторная вставка сохраняет прежний размер.
func (s *HashSet) Insert(value string) error { return s.table.Insert(value, "") }

// Contains проверяет наличие элемента.
func (s *HashSet) Contains(value string) bool { return s.table.Contains(value) }

// Remove удаляет элемент и сообщает, был ли он в множестве.
func (s *HashSet) Remove(value string) bool { return s.table.Remove(value) }

// Size — число уникальных элементов.
func (s *HashSet) Size() int { return s.table.Size() }

// Items возвращает копию элементов без учёта порядка вставки.
func (s *HashSet) Items() []string {
	items := s.table.Items()
	for i, item := range items {
		items[i] = strings.TrimSuffix(item, "\t")
	}
	return items
}

// Save записывает элементы множества.
func (s *HashSet) Save(filename string) error { return textio.Save(filename, "set", s.Items()) }

// Load заменяет содержимое множества данными из файла.
func (s *HashSet) Load(filename string) error {
	items, err := textio.Load(filename, "set")
	if err != nil {
		return err
	}
	loaded := NewSet()
	for _, item := range items {
		if err := loaded.Insert(item); err != nil {
			return err
		}
	}
	*s = *loaded
	return nil
}
