package ds

import (
	"fmt"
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
