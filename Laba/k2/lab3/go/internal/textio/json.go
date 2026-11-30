package textio

import (
	"bytes"
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"path/filepath"
	"unicode/utf8"
)

// File представляет тип и записи, которые сохраняются в JSON.
type File struct {
	Kind  string   `json:"kind"`
	Items []string `json:"items"`
}

var errBadDocument = errors.New("invalid Lab 3 JSON document")

func validKind(kind string) bool {
	switch kind {
	case "array", "forward-list", "doubly-list", "stack", "queue", "hash", "avl", "tree", "set",
		"open-linear", "open-double":
		return true
	default:
		return false
	}
}

// Save пишет JSON, а расширение .txt выбирает прежний построчный формат.
func Save(filename, kind string, items []string) error {
	if filepath.Ext(filename) == ".txt" {
		return SaveLines(filename, items)
	}
	return SaveJSON(filename, kind, items)
}

// SaveJSON пишет файл с типом структуры.
func SaveJSON(filename, kind string, items []string) error {
	if !validKind(kind) {
		return errBadDocument
	}
	for _, item := range items {
		if !utf8.ValidString(item) {
			return errors.New("JSON requires UTF-8 records")
		}
	}
	if items == nil {
		items = []string{}
	}
	data, err := json.MarshalIndent(File{Kind: kind, Items: items}, "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(filename, append(data, '\n'), 0o666)
}

func parseJSON(data []byte) (File, error) {
	var file File
	if err := json.Unmarshal(data, &file); err != nil {
		return File{}, fmt.Errorf("%w: %v", errBadDocument, err)
	}
	if !validKind(file.Kind) || file.Items == nil {
		return File{}, errBadDocument
	}
	return file, nil
}

// ReadJSON читает JSON с обязательными полями kind и items.
func ReadJSON(filename string) (File, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return File{}, err
	}
	return parseJSON(data)
}

// Load читает JSON нужного типа или прежний построчный файл.
func Load(filename, kind string) ([]string, error) {
	data, err := os.ReadFile(filename)
	if err != nil {
		return nil, fmt.Errorf("cannot open for reading: %w", err)
	}
	trimmed := bytes.TrimSpace(data)
	if bytes.HasPrefix(trimmed, []byte("{")) {
		file, err := parseJSON(data)
		if err != nil {
			hasKind := bytes.HasPrefix(bytes.TrimSpace(trimmed[1:]), []byte(`"kind"`))
			if filepath.Ext(filename) == ".json" || hasKind {
				return nil, err
			}
			return splitLines(data), nil
		}
		if file.Kind != kind {
			return nil, errors.New("file contains another data structure")
		}
		return file.Items, nil
	}
	return splitLines(data), nil
}
