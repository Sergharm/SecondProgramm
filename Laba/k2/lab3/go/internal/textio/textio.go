// Package textio — текстовая сериализация: один элемент на строку.
package textio

import (
	"bufio"
	"errors"
	"fmt"
	"os"
	"strings"
)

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
	text := strings.TrimSuffix(string(data), "\n")
	if text == "" {
		return nil, nil
	}
	return strings.Split(text, "\n"), nil
}
