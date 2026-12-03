// Package textio сохраняет и загружает структуры данных в текстовом и бинарном форматах.
package textio

import (
	"bufio"
	"bytes"
	"errors"
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

// Save выбирает построчный формат для .txt и формат с кодом типа для остальных файлов.
func Save(filename, kind string, items []string) error {
	if filepath.Ext(filename) == ".txt" {
		return SaveLines(filename, items)
	}
	return SaveTyped(filename, kind, items)
}

// SaveTyped пишет LR3B для .bin и JSON для остальных расширений.
func SaveTyped(filename, kind string, items []string) error {
	if filepath.Ext(filename) == ".bin" {
		return SaveBinary(filename, kind, items)
	}
	return SaveJSON(filename, kind, items)
}

// ReadTyped распознаёт бинарный файл по сигнатуре, а остальные файлы читает как JSON.
func ReadTyped(filename string) (File, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return File{}, err
	}
	if bytes.HasPrefix(data, []byte(binarySignature)) {
		return parseBinary(data)
	}
	return parseJSON(data)
}

// Load читает файл нужного типа или прежний построчный файл.
func Load(filename, kind string) ([]string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, fmt.Errorf("cannot open for reading: %w", err)
	}
	ext := filepath.Ext(filename)
	trimmed := bytes.TrimSpace(data)
	var file File
	switch {
	case bytes.HasPrefix(data, []byte(binarySignature)):
		file, err = parseBinary(data)
		if err != nil && ext != ".bin" {
			return splitLines(data), nil
		}
	case bytes.HasPrefix(trimmed, []byte("{")):
		file, err = parseJSON(data)
		hasKind := bytes.HasPrefix(bytes.TrimSpace(trimmed[1:]), []byte(`"kind"`))
		if err != nil && ext != ".json" && ext != ".bin" && !hasKind {
			return splitLines(data), nil
		}
	case ext == ".bin":
		return nil, errors.New("invalid Lab 3 binary signature")
	default:
		return splitLines(data), nil
	}
	if err != nil {
		return nil, err
	}
	if file.Kind != kind {
		return nil, errors.New("file contains another data structure")
	}
	return file.Items, nil
}

// ErrLineBreak означает, что значение содержит перевод строки.
var ErrLineBreak = errors.New("value must not contain line breaks")

// ValidateValue запрещает переводы строки, иначе файл станет неверным.
func ValidateValue(value string) error {
	if strings.ContainsAny(value, "\r\n") {
		return ErrLineBreak
	}
	return nil
}

// SaveLines записывает строки в файл.
func SaveLines(filename string, lines []string) (err error) {
	f, err := os.Create(filename)
	if err != nil {
		return fmt.Errorf("cannot open for writing: %w", err)
	}
	defer func() {
		if cerr := f.Close(); err == nil && cerr != nil {
			err = fmt.Errorf("close failed: %w", cerr)
		}
	}()
	w := bufio.NewWriter(f)
	for _, line := range lines {
		if _, err := w.WriteString(line + "\n"); err != nil {
			return fmt.Errorf("write failed: %w", err)
		}
	}
	return w.Flush()
}

// LoadLines читает строки из файла.
func LoadLines(filename string) ([]string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, fmt.Errorf("cannot open for reading: %w", err)
	}
	return splitLines(data), nil
}

func splitLines(data []byte) []string {
	if len(data) == 0 {
		return nil
	}
	lines := strings.Split(strings.TrimSuffix(string(data), "\n"), "\n")
	for i, line := range lines {
		lines[i] = strings.TrimSuffix(line, "\r")
	}
	return lines
}
