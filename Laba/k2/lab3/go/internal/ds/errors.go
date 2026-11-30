// Package ds — структуры данных: массив, списки, стек, очередь и деревья.
package ds

import "errors"

var (
	ErrEmpty      = errors.New("container is empty")
	ErrFull       = errors.New("container is full")
	ErrIndex      = errors.New("index out of range")
	ErrNotFound   = errors.New("target value not found")
	ErrBadContent = errors.New("file content is invalid")
)
