package textio

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"unicode/utf8"
)

// File представляет тип структуры и её записи.
type File struct {
	Kind  string   `json:"kind"`
	Items []string `json:"items"`
}

var errBadDocument = errors.New("invalid Lab 3 JSON document")

func validKind(kind string) bool {
	_, ok := binaryKindIDs[kind]
	return ok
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
