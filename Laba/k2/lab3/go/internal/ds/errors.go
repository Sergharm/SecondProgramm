// Package ds — структуры данных: массив, списки, стек, очередь, АВЛ-дерево.
package ds

import "errors"

var (
	ErrEmpty      = errors.New("container is empty")
	ErrFull       = errors.New("container is full")
	ErrIndex      = errors.New("index out of range")
	ErrBadContent = errors.New("file content is invalid")
)
