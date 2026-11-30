package ds

import (
	"errors"
	"slices"
	"testing"
)

func TestArrayIndexedMutations(t *testing.T) {
	array := NewArray()
	for _, value := range []string{"first", "last"} {
		if err := array.PushBack(value); err != nil {
			t.Fatal(err)
		}
	}
	for _, err := range []error{array.Insert(1, "old"), array.Insert(array.Size(), "end"),
		array.Set(1, "middle"), array.RemoveAt(0), array.RemoveAt(2)} {
		if err != nil {
			t.Fatal(err)
		}
	}
	for _, err := range []error{array.Insert(-1, "x"), array.Insert(3, "x"), array.Set(2, "x"), array.RemoveAt(-1)} {
		if !errors.Is(err, ErrIndex) {
			t.Fatalf("expected ErrIndex, got %v", err)
		}
	}
	if array.Insert(1, "broken\n") == nil || array.Set(0, "broken\n") == nil {
		t.Fatal("line breaks must be rejected")
	}
	if got := array.Items(); !slices.Equal(got, []string{"middle", "last"}) {
		t.Fatalf("unexpected array: %v", got)
	}
}

type editableList interface {
	PushBack(string) error
	PushFront(string) error
	InsertBefore(string, string) error
	InsertAfter(string, string) error
	PopFront() (string, error)
	PopBack() (string, error)
	RemoveBefore(string) bool
	RemoveAfter(string) bool
	Remove(string) bool
	Find(string) bool
	IndexOf(string) int
	Front() (string, error)
	Back() (string, error)
	At(int) (string, error)
	Size() int
	Items() []string
}

func TestListOperations(t *testing.T) {
	for _, tc := range []struct {
		name string
		list editableList
	}{{"forward", NewForwardList()}, {"doubly", NewDoublyList()}} {
		t.Run(tc.name, func(t *testing.T) {
			list := tc.list
			check := func(read func() (string, error), want string) {
				t.Helper()
				if value, err := read(); err != nil || value != want {
					t.Fatalf("got (%q, %v), want %q", value, err, want)
				}
			}
			for _, read := range []func() (string, error){list.Front, list.Back, list.PopFront, list.PopBack} {
				if _, err := read(); !errors.Is(err, ErrEmpty) {
					t.Fatalf("expected ErrEmpty, got %v", err)
				}
			}
			if _, err := list.At(-1); !errors.Is(err, ErrIndex) {
				t.Fatalf("expected ErrIndex, got %v", err)
			}
			if !errors.Is(list.InsertBefore("absent", "x"), ErrNotFound) ||
				!errors.Is(list.InsertAfter("absent", "x"), ErrNotFound) ||
				list.RemoveBefore("absent") || list.RemoveAfter("absent") || list.Remove("absent") ||
				list.IndexOf("absent") != -1 {
				t.Fatal("operation on absent value succeeded")
			}

			for _, err := range []error{list.PushBack("target"), list.InsertBefore("target", "left"),
				list.InsertAfter("target", "right"), list.PushBack("target"),
				list.InsertAfter("target", "first neighbor")} {
				if err != nil {
					t.Fatal(err)
				}
			}
			want := []string{"left", "target", "first neighbor", "right", "target"}
			if !slices.Equal(list.Items(), want) || !list.Find("target") || list.IndexOf("target") != 1 {
				t.Fatalf("unexpected positions: %v", list.Items())
			}
			for index, value := range want {
				got, err := list.At(index)
				if err != nil || got != value {
					t.Fatalf("index %d gave (%q, %v), want %q", index, got, err, value)
				}
			}
			check(list.Front, "left")
			check(list.Back, "target")
			if list.InsertBefore("target", "broken\n") == nil ||
				!list.RemoveBefore("target") || list.RemoveBefore("target") ||
				!list.RemoveAfter("target") || !list.Remove("target") {
				t.Fatal("unexpected result for first match")
			}
			if !slices.Equal(list.Items(), []string{"right", "target"}) ||
				!list.RemoveBefore("target") || list.RemoveAfter("target") {
				t.Fatalf("unexpected removal around boundary: %v", list.Items())
			}
			if err := list.InsertAfter("target", "new tail"); err != nil {
				t.Fatal(err)
			}
			check(list.PopBack, "new tail")
			check(list.PopBack, "target")
			if list.Size() != 0 {
				t.Fatal("list should be empty")
			}
			if err := list.PushBack("new head"); err != nil {
				t.Fatal(err)
			}
			check(list.PopFront, "new head")
			if err := list.PushFront("again"); err != nil {
				t.Fatal(err)
			}
			check(list.Front, "again")
			check(list.Back, "again")
			if list.Size() != 1 {
				t.Fatalf("unexpected size: %d", list.Size())
			}
		})
	}
}

func TestPeekLeavesStackAndQueueUnchanged(t *testing.T) {
	type container struct {
		push func(string) error
		peek func() (string, error)
		pop  func() (string, error)
		want string
	}
	stack, queue := NewStack(2), NewQueue(2)
	for _, c := range []container{{stack.Push, stack.Top, stack.Pop, "b"},
		{queue.Push, queue.Front, queue.Pop, "a"}} {
		if _, err := c.peek(); !errors.Is(err, ErrEmpty) {
			t.Fatalf("expected ErrEmpty, got %v", err)
		}
		for _, value := range []string{"a", "b"} {
			if err := c.push(value); err != nil {
				t.Fatal(err)
			}
		}
		for _, read := range []func() (string, error){c.peek, c.peek, c.pop} {
			if got, err := read(); err != nil || got != c.want {
				t.Fatalf("got (%q, %v), want %q", got, err, c.want)
			}
		}
	}
}

func TestAVLRemoveMaintainsBalance(t *testing.T) {
	tree := NewAVLTree()
	if !tree.IsBalanced() {
		t.Fatal("empty tree should be balanced")
	}
	for _, key := range []int{4, 2, 6, 1, 3, 5, 7, 8} {
		tree.Insert(key)
	}
	if !tree.Remove(4) || tree.Remove(4) || !tree.IsBalanced() ||
		!slices.Equal(tree.Keys(), []int{1, 2, 3, 5, 6, 7, 8}) {
		t.Fatalf("unexpected keys after deletion: %v", tree.Keys())
	}
	for _, key := range []int{1, 7, 2, 8, 3, 6, 5} {
		if !tree.Remove(key) || !tree.IsBalanced() || tree.Contains(key) {
			t.Fatalf("invalid state after deleting %d", key)
		}
	}
	if tree.Size() != 0 || tree.Height() != 0 {
		t.Fatal("tree should be empty")
	}
}

func TestCompletenessWithDuplicatesAndPartialLastLevel(t *testing.T) {
	var tree CompleteBinaryTree
	if !tree.IsComplete() {
		t.Fatal("empty tree should be complete")
	}
	for _, key := range []int{2, 2, 9, 1, 0} {
		tree.Insert(key)
		if !tree.IsComplete() {
			t.Fatal("insertion broke completeness")
		}
	}
}
