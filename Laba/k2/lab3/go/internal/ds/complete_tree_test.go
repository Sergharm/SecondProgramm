package ds

import (
	"errors"
	"os"
	"slices"
	"testing"
)

func TestCompleteTreeTraversals(t *testing.T) {
	var tree CompleteBinaryTree
	if tree.Size() != 0 || len(tree.Keys(InOrder)) != 0 {
		t.Fatal("zero value should be empty")
	}
	for _, key := range []int{7, 3, 7, -1, 4, 5} {
		tree.Insert(key)
	}
	samples := []struct {
		order TreeOrder
		want  []int
	}{
		{LevelOrder, []int{7, 3, 7, -1, 4, 5}},
		{InOrder, []int{-1, 3, 4, 7, 5, 7}},
		{PreOrder, []int{7, 3, -1, 4, 7, 5}},
		{PostOrder, []int{-1, 4, 3, 5, 7, 7}},
	}
	for _, sample := range samples {
		if got := tree.Keys(sample.order); !slices.Equal(got, sample.want) {
			t.Errorf("order %d: got %v, want %v", sample.order, got, sample.want)
		}
	}
	tree.Keys(LevelOrder)[0] = 8
	if tree.Size() != 6 || !tree.Contains(-1) || tree.Contains(8) {
		t.Fatal("invalid tree after editing the returned copy")
	}
}

func TestCompleteTreePersistence(t *testing.T) {
	path := tmp(t, "tree.txt")
	var tree, restored CompleteBinaryTree
	tree.Insert(5)
	tree.Insert(-2)
	tree.Insert(5)
	if err := tree.Save(path); err != nil {
		t.Fatal(err)
	}
	if data, err := os.ReadFile(path); err != nil || string(data) != "5\n-2\n5\n" {
		t.Fatalf("unexpected file: %q, %v", data, err)
	}
	if err := restored.Load(path); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(path, []byte("9\r\ninvalid\r\n"), 0o600); err != nil {
		t.Fatal(err)
	}
	if err := restored.Load(path); !errors.Is(err, ErrBadContent) {
		t.Fatalf("expected an invalid key error, got %v", err)
	}
	if err := restored.Load(tmp(t, "missing.txt")); !errors.Is(err, os.ErrNotExist) {
		t.Fatalf("expected a missing file error, got %v", err)
	}
	if !slices.Equal(restored.Keys(LevelOrder), tree.Keys(LevelOrder)) {
		t.Fatal("failed load changed the tree")
	}
}
