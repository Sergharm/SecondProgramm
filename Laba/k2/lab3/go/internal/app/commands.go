package app

import (
	"fmt"
	"io"
	"strconv"
	"strings"

	"oop-lab3/internal/ds"
	"oop-lab3/internal/hashing"
	"oop-lab3/internal/textio"
)

func stringsToRecords(values []string, insert func(string) error, items func() []string) ([]string, error) {
	for _, value := range values {
		if err := insert(value); err != nil {
			return nil, err
		}
	}
	return items(), nil
}

func pairsToRecords(values []string, insert func(string, string) error, items func() []string) ([]string, error) {
	if len(values)%2 != 0 {
		return nil, fmt.Errorf("expected key/value pairs")
	}
	for i := 0; i < len(values); i += 2 {
		if err := insert(values[i], values[i+1]); err != nil {
			return nil, err
		}
	}
	return items(), nil
}

func numbersToRecords(values []string, insert func(int), keys func() []int) ([]string, error) {
	for _, value := range values {
		key, err := strconv.Atoi(value)
		if err != nil {
			return nil, err
		}
		insert(key)
	}
	numbers := keys()
	records := make([]string, len(numbers))
	for i, key := range numbers {
		records[i] = strconv.Itoa(key)
	}
	return records, nil
}

func makeRecords(kind string, values []string) ([]string, error) {
	switch kind {
	case "array":
		array := ds.NewArray()
		return stringsToRecords(values, array.PushBack, array.Items)
	case "forward-list":
		list := ds.NewForwardList()
		return stringsToRecords(values, list.PushBack, list.Items)
	case "doubly-list":
		list := ds.NewDoublyList()
		return stringsToRecords(values, list.PushBack, list.Items)
	case "stack":
		stack := ds.NewStack(len(values))
		return stringsToRecords(values, stack.Push, stack.Items)
	case "queue":
		queue := ds.NewQueue(len(values))
		return stringsToRecords(values, queue.Push, queue.Items)
	case "avl":
		tree := ds.NewAVLTree()
		return numbersToRecords(values, tree.Insert, tree.Keys)
	case "tree":
		var tree ds.CompleteBinaryTree
		return numbersToRecords(values, tree.Insert, func() []int { return tree.Keys(ds.LevelOrder) })
	case "hash":
		table := hashing.New(16)
		return pairsToRecords(values, table.Insert, table.Items)
	case "set":
		set := hashing.NewSet()
		return stringsToRecords(values, set.Insert, set.Items)
	case "open-linear", "open-double":
		table := hashing.NewOpen(16, kind == "open-double")
		return pairsToRecords(values, table.Insert, table.Items)
	default:
		return nil, fmt.Errorf("unknown structure type: %s", kind)
	}
}

func runCommand(args []string, out io.Writer) error {
	switch {
	case len(args) >= 3 && args[0] == "write":
		items, err := makeRecords(args[1], args[3:])
		if err != nil {
			return err
		}
		if err := textio.SaveTyped(args[2], args[1], items); err != nil {
			return err
		}
		_, err = fmt.Fprintf(out, "Записано элементов: %d\n", len(items))
		return err
	case len(args) == 2 && args[0] == "read":
		file, err := textio.ReadTyped(args[1])
		if err != nil {
			return err
		}
		if len(file.Items) == 0 {
			_, err = fmt.Fprintf(out, "%s:\n", file.Kind)
		} else {
			_, err = fmt.Fprintf(out, "%s: %s\n", file.Kind, strings.Join(file.Items, " "))
		}
		return err
	default:
		return fmt.Errorf("usage: write TYPE FILE [ITEM...] | read FILE")
	}
}

// RunCommand выполняет команду сериализации и возвращает код завершения.
func RunCommand(args []string, out, errOut io.Writer) int {
	if err := runCommand(args, out); err != nil {
		_, _ = fmt.Fprintf(errOut, "Ошибка: %v\n", err)
		return 1
	}
	return 0
}
