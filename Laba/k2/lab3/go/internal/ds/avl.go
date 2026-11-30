package ds

import (
	"fmt"
	"strconv"
	"strings"

	"oop-lab3/internal/textio"
)

type avlNode struct {
	key, height int
	left, right *avlNode
}

// AVLTree — АВЛ-дерево целых ключей; дубликаты игнорируются.
type AVLTree struct {
	root *avlNode
	size int
}

// NewAVLTree создаёт пустое дерево.
func NewAVLTree() *AVLTree { return &AVLTree{} }

func nodeHeight(n *avlNode) int {
	if n == nil {
		return 0
	}
	return n.height
}

func updateHeight(n *avlNode) {
	n.height = 1 + max(nodeHeight(n.left), nodeHeight(n.right))
}

func balanceFactor(n *avlNode) int {
	return nodeHeight(n.left) - nodeHeight(n.right)
}

func rotateRight(y *avlNode) *avlNode {
	x := y.left
	y.left = x.right
	x.right = y
	updateHeight(y)
	updateHeight(x)
	return x
}

func rotateLeft(x *avlNode) *avlNode {
	y := x.right
	x.right = y.left
	y.left = x
	updateHeight(x)
	updateHeight(y)
	return y
}

func rebalance(n *avlNode) *avlNode {
	bf := balanceFactor(n)
	if bf > 1 {
		if balanceFactor(n.left) < 0 {
			n.left = rotateLeft(n.left)
		}
		return rotateRight(n)
	}
	if bf < -1 {
		if balanceFactor(n.right) > 0 {
			n.right = rotateRight(n.right)
		}
		return rotateLeft(n)
	}
	return n
}

func insertNode(n *avlNode, key int, inserted *bool) *avlNode {
	if n == nil {
		*inserted = true
		return &avlNode{key: key, height: 1}
	}
	switch {
	case key < n.key:
		n.left = insertNode(n.left, key, inserted)
	case key > n.key:
		n.right = insertNode(n.right, key, inserted)
	default:
		return n
	}
	updateHeight(n)
	return rebalance(n)
}

// Insert добавляет ключ.
func (t *AVLTree) Insert(key int) {
	inserted := false
	t.root = insertNode(t.root, key, &inserted)
	if inserted {
		t.size++
	}
}

// Contains проверяет наличие ключа.
func (t *AVLTree) Contains(key int) bool {
	for cur := t.root; cur != nil; {
		switch {
		case key == cur.key:
			return true
		case key < cur.key:
			cur = cur.left
		default:
			cur = cur.right
		}
	}
	return false
}

// Height — высота дерева.
func (t *AVLTree) Height() int { return nodeHeight(t.root) }

// Size — число ключей.
func (t *AVLTree) Size() int { return t.size }

// Clear очищает дерево.
func (t *AVLTree) Clear() { *t = AVLTree{} }

// Keys возвращает ключи in-order.
func (t *AVLTree) Keys() []int {
	out := make([]int, 0, t.size)
	var walk func(*avlNode)
	walk = func(n *avlNode) {
		if n == nil {
			return
		}
		walk(n.left)
		out = append(out, n.key)
		walk(n.right)
	}
	walk(t.root)
	return out
}

// String — представление вида AVLTree (in-order): 1 2 3.
func (t *AVLTree) String() string {
	parts := make([]string, 0, t.size)
	for _, k := range t.Keys() {
		parts = append(parts, strconv.Itoa(k))
	}
	return "AVLTree (in-order): " + strings.Join(parts, " ")
}

// Save записывает ключи in-order по одному в строке.
func (t *AVLTree) Save(filename string) error {
	keys := t.Keys()
	lines := make([]string, len(keys))
	for i, k := range keys {
		lines[i] = strconv.Itoa(k)
	}
	return textio.Save(filename, "avl", lines)
}

// Load очищает дерево и вставляет ключи из файла.
func (t *AVLTree) Load(filename string) error {
	lines, err := textio.Load(filename, "avl")
	if err != nil {
		return fmt.Errorf("load avl: %w", err)
	}
	loaded := AVLTree{}
	for _, line := range lines {
		k, err := strconv.Atoi(line)
		if err != nil {
			return fmt.Errorf("%w: bad key %q", ErrBadContent, line)
		}
		loaded.Insert(k)
	}
	*t = loaded
	return nil
}
