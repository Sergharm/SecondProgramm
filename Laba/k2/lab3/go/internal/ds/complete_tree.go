package ds

import (
	"fmt"
	"slices"
	"strconv"

	"oop-lab3/internal/textio"
)

// TreeOrder задаёт порядок обхода полного двоичного дерева.
type TreeOrder int

const (
	LevelOrder TreeOrder = iota
	InOrder
	PreOrder
	PostOrder
)

// CompleteBinaryTree хранит ключи по уровням, слева направо.
// Нулевое значение представляет пустое дерево.
type CompleteBinaryTree struct {
	keys []int
}

// Insert занимает первое свободное место. Повторяющиеся ключи допустимы.
func (t *CompleteBinaryTree) Insert(key int) { t.keys = append(t.keys, key) }

// Contains проверяет наличие ключа.
func (t *CompleteBinaryTree) Contains(key int) bool { return slices.Contains(t.keys, key) }

// IsComplete сообщает, что в плотном массиве ключей отсутствуют пропуски.
func (t *CompleteBinaryTree) IsComplete() bool { return true }

// Size возвращает количество узлов.
func (t *CompleteBinaryTree) Size() int { return len(t.keys) }

// Keys возвращает копию ключей в заданном порядке.
func (t *CompleteBinaryTree) Keys(order TreeOrder) []int {
	if order == LevelOrder {
		return slices.Clone(t.keys)
	}
	keys := make([]int, 0, t.Size())
	t.traverse(0, order, &keys)
	return keys
}

func (t *CompleteBinaryTree) traverse(index int, order TreeOrder, keys *[]int) {
	if index >= t.Size() {
		return
	}
	if order == PreOrder {
		*keys = append(*keys, t.keys[index])
	}
	t.traverse(2*index+1, order, keys)
	if order == InOrder {
		*keys = append(*keys, t.keys[index])
	}
	t.traverse(2*index+2, order, keys)
	if order == PostOrder {
		*keys = append(*keys, t.keys[index])
	}
}

// Save записывает ключи в порядке обхода по уровням.
func (t *CompleteBinaryTree) Save(filename string) error {
	lines := make([]string, t.Size())
	for i, key := range t.keys {
		lines[i] = strconv.Itoa(key)
	}
	return textio.Save(filename, "tree", lines)
}

// Load восстанавливает ключи и исходную форму дерева.
func (t *CompleteBinaryTree) Load(filename string) error {
	lines, err := textio.Load(filename, "tree")
	if err != nil {
		return fmt.Errorf("load complete binary tree: %w", err)
	}
	keys := make([]int, len(lines))
	for i, line := range lines {
		key, err := strconv.Atoi(line)
		if err != nil {
			return fmt.Errorf("%w: bad key %q", ErrBadContent, line)
		}
		keys[i] = key
	}
	t.keys = keys
	return nil
}
