package ds

import (
	"errors"
	"os"
	"path/filepath"
	"reflect"
	"testing"
)

func tmp(t *testing.T, name string) string { return filepath.Join(t.TempDir(), name) }

func TestArray(t *testing.T) {
	a := NewArray()
	if err := a.PushBack("A"); err != nil {
		t.Fatal(err)
	}
	_ = a.PushBack("B")
	if a.String() != "[A, B]" || a.Size() != 2 {
		t.Fatalf("got %s", a.String())
	}
	if v, err := a.At(1); err != nil || v != "B" {
		t.Fatalf("At(1) = %q, %v", v, err)
	}
	if _, err := a.At(2); !errors.Is(err, ErrIndex) {
		t.Fatalf("want ErrIndex, got %v", err)
	}
	if a.PushBack("x\ny") == nil {
		t.Fatal("line break must be rejected")
	}
	p := tmp(t, "a.txt")
	if err := a.Save(p); err != nil {
		t.Fatal(err)
	}
	b := NewArray()
	if err := b.Load(p); err != nil || b.String() != "[A, B]" {
		t.Fatalf("load: %v %s", err, b.String())
	}
	if NewArray().Load(tmp(t, "missing")) == nil {
		t.Fatal("missing file must fail")
	}
}

func TestForwardList(t *testing.T) {
	l := NewForwardList()
	if l.String() != "List: empty" {
		t.Fatal(l.String())
	}
	_ = l.PushBack("b")
	_ = l.PushFront("a")
	_ = l.PushBack("c")
	if l.String() != "List: a -> b -> c -> nullptr" {
		t.Fatal(l.String())
	}
	if !l.Find("b") || l.Find("z") {
		t.Fatal("find broken")
	}
	if !l.Remove("c") || !l.Remove("a") || l.Remove("zz") {
		t.Fatal("remove broken")
	}
	_ = l.PushBack("d")
	if !reflect.DeepEqual(l.Items(), []string{"b", "d"}) {
		t.Fatal(l.Items())
	}
	p := tmp(t, "f.txt")
	if err := l.Save(p); err != nil {
		t.Fatal(err)
	}
	m := NewForwardList()
	_ = m.PushBack("old")
	if err := m.Load(p); err != nil || !reflect.DeepEqual(m.Items(), []string{"b", "d"}) {
		t.Fatalf("load: %v %v", err, m.Items())
	}
	if l.PushFront("x\n") == nil {
		t.Fatal("line break must be rejected")
	}
}

func TestDoublyList(t *testing.T) {
	l := NewDoublyList()
	if l.String() != "List: empty" {
		t.Fatal(l.String())
	}
	_ = l.PushBack("2")
	_ = l.PushFront("1")
	_ = l.PushBack("3")
	if l.String() != "List: 1 <-> 2 <-> 3 <-> nullptr" || l.Size() != 3 {
		t.Fatal(l.String())
	}
	p := tmp(t, "d.txt")
	if err := l.Save(p); err != nil {
		t.Fatal(err)
	}
	m := NewDoublyList()
	if err := m.Load(p); err != nil || !reflect.DeepEqual(m.Items(), []string{"1", "2", "3"}) {
		t.Fatalf("load: %v", err)
	}
	if m.Load(tmp(t, "none")) == nil {
		t.Fatal("missing file must fail")
	}
	if m.PushBack("a\nb") == nil || m.PushFront("a\nb") == nil {
		t.Fatal("line breaks must be rejected")
	}
}

func TestStack(t *testing.T) {
	s := NewStack(2)
	if _, err := s.Pop(); !errors.Is(err, ErrEmpty) {
		t.Fatalf("want ErrEmpty, got %v", err)
	}
	_ = s.Push("a")
	_ = s.Push("b")
	if !errors.Is(s.Push("c"), ErrFull) {
		t.Fatal("want ErrFull")
	}
	if v, _ := s.Pop(); v != "b" {
		t.Fatalf("pop = %q", v)
	}
	if s.String() != "Stack (top -> bottom): a" {
		t.Fatal(s.String())
	}
	if NewStack(1).String() != "Stack (top -> bottom): empty" {
		t.Fatal("empty string")
	}
}

func TestStackSaveLoadKeepsOrder(t *testing.T) {
	s := NewStack(5)
	_ = s.Push("low")
	_ = s.Push("high")
	p := tmp(t, "s.txt")
	if err := s.Save(p); err != nil {
		t.Fatal(err)
	}
	m := NewStack(5)
	if err := m.Load(p); err != nil || !reflect.DeepEqual(m.Items(), []string{"high", "low"}) {
		t.Fatalf("load: %v %v", err, m.Items())
	}
	if !errors.Is(NewStack(1).Load(p), ErrFull) {
		t.Fatal("file larger than capacity must fail")
	}
}

func TestQueue(t *testing.T) {
	q := NewQueue(2)
	if _, err := q.Pop(); !errors.Is(err, ErrEmpty) {
		t.Fatal("want ErrEmpty")
	}
	_ = q.Push("1")
	_ = q.Push("2")
	if !errors.Is(q.Push("3"), ErrFull) {
		t.Fatal("want ErrFull")
	}
	if v, _ := q.Pop(); v != "1" {
		t.Fatalf("pop = %q", v)
	}
	if q.String() != "Queue (front -> back): 2" {
		t.Fatal(q.String())
	}
	_, _ = q.Pop()
	if q.String() != "Queue (front -> back): empty" {
		t.Fatal(q.String())
	}
}

func TestQueueSaveLoad(t *testing.T) {
	q := NewQueue(3)
	_ = q.Push("a")
	_ = q.Push("b")
	p := tmp(t, "q.txt")
	if err := q.Save(p); err != nil {
		t.Fatal(err)
	}
	m := NewQueue(3)
	_ = m.Push("stale")
	if err := m.Load(p); err != nil || m.String() != "Queue (front -> back): a b" {
		t.Fatalf("load: %v %s", err, m.String())
	}
	if !errors.Is(NewQueue(1).Load(p), ErrFull) {
		t.Fatal("file larger than capacity must fail")
	}
}

func TestAVLBalanceAndRotations(t *testing.T) {
	seqs := [][]int{{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, {3, 2, 1}, {1, 2, 3}, {3, 1, 2}, {1, 3, 2}}
	for _, seq := range seqs {
		tr := NewAVLTree()
		for _, k := range seq {
			tr.Insert(k)
		}
		tr.Insert(seq[0]) // дубликат
		if tr.Size() != len(seq) || !reflect.DeepEqual(tr.Keys(), sorted(seq)) {
			t.Fatalf("seq %v: keys %v", seq, tr.Keys())
		}
		if tr.Height() > 4 {
			t.Fatalf("seq %v: height %d", seq, tr.Height())
		}
	}
	tr := NewAVLTree()
	tr.Insert(5)
	if !tr.Contains(5) || tr.Contains(42) {
		t.Fatal("contains broken")
	}
}

func sorted(in []int) []int {
	out := append([]int(nil), in...)
	for i := range out {
		for j := i + 1; j < len(out); j++ {
			if out[j] < out[i] {
				out[i], out[j] = out[j], out[i]
			}
		}
	}
	return out
}

func TestAVLSaveLoadClear(t *testing.T) {
	tr := NewAVLTree()
	for _, k := range []int{5, -1, 9} {
		tr.Insert(k)
	}
	if tr.String() != "AVLTree (in-order): -1 5 9" {
		t.Fatal(tr.String())
	}
	p := tmp(t, "avl.txt")
	if err := tr.Save(p); err != nil {
		t.Fatal(err)
	}
	m := NewAVLTree()
	m.Insert(100)
	if err := m.Load(p); err != nil || !reflect.DeepEqual(m.Keys(), []int{-1, 5, 9}) {
		t.Fatalf("load: %v %v", err, m.Keys())
	}
	m.Clear()
	if m.Size() != 0 || m.Height() != 0 {
		t.Fatal("clear broken")
	}
	bad := tmp(t, "bad.txt")
	_ = os.WriteFile(bad, []byte("12x\n"), 0o600)
	if !errors.Is(m.Load(bad), ErrBadContent) {
		t.Fatal("bad key must fail")
	}
}
