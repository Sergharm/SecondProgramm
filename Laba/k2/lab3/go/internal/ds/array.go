package ds

import (
	"fmt"
	"slices"
	"strings"

	"oop-lab3/internal/textio"
)

// Array — динамический массив строк.
type Array struct {
	data []string
}

// NewArray создаёт пустой массив.
func NewArray() *Array { return &Array{} }

// PushBack добавляет элемент в конец.
func (a *Array) PushBack(value string) error {
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	a.data = append(a.data, value)
	return nil
}

// At возвращает элемент по индексу.
func (a *Array) At(i int) (string, error) {
	if i < 0 || i >= len(a.data) {
		return "", ErrIndex
	}
	return a.data[i], nil
}

// Insert вставляет значение по индексу. Индекс Size() добавляет в конец.
func (a *Array) Insert(i int, value string) error {
	if i < 0 || i > len(a.data) {
		return ErrIndex
	}
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	a.data = slices.Insert(a.data, i, value)
	return nil
}

// Set заменяет значение по индексу.
func (a *Array) Set(i int, value string) error {
	if i < 0 || i >= len(a.data) {
		return ErrIndex
	}
	if err := textio.ValidateValue(value); err != nil {
		return err
	}
	a.data[i] = value
	return nil
}

// RemoveAt удаляет элемент по индексу.
func (a *Array) RemoveAt(i int) error {
	if i < 0 || i >= len(a.data) {
		return ErrIndex
	}
	a.data = slices.Delete(a.data, i, i+1)
	return nil
}

// Size — число элементов.
func (a *Array) Size() int { return len(a.data) }

// Items возвращает копию элементов.
func (a *Array) Items() []string { return append([]string(nil), a.data...) }

// String — представление вида [a, b].
func (a *Array) String() string { return "[" + strings.Join(a.data, ", ") + "]" }

// Save записывает массив в файл.
func (a *Array) Save(filename string) error { return textio.Save(filename, "array", a.data) }

// Load заменяет содержимое массива данными из файла.
func (a *Array) Load(filename string) error {
	lines, err := textio.Load(filename, "array")
	if err != nil {
		return fmt.Errorf("load array: %w", err)
	}
	loaded := Array{}
	for _, line := range lines {
		if err := loaded.PushBack(line); err != nil {
			return err
		}
	}
	a.data = loaded.data
	return nil
}
