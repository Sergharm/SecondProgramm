package hashing

import (
	"errors"
	"os"
	"path/filepath"
	"testing"
)

func TestInsertReplaceGet(t *testing.T) {
	h := New(4)
	_ = h.Insert("one", "1")
	_ = h.Insert("one", "uno")
	if h.Size() != 1 {
		t.Fatalf("size = %d", h.Size())
	}
	if v, err := h.Get("one"); err != nil || v != "uno" {
		t.Fatalf("get = %q, %v", v, err)
	}
	if _, err := h.Get("none"); !errors.Is(err, ErrNotFound) {
		t.Fatalf("want ErrNotFound, got %v", err)
	}
	if !errors.Is(h.Insert("a\tb", "x"), ErrBadKey) || !errors.Is(h.Insert("", "x"), ErrBadKey) {
		t.Fatal("bad keys must be rejected")
	}
	if h.Insert("k", "a\nb") == nil {
		t.Fatal("line break in value must be rejected")
	}
}

func TestHashFuncRange(t *testing.T) {
	if HashFunc("abc", 7) >= 7 || HashFunc("abc", 0) != 0 {
		t.Fatal("hash out of range")
	}
	a, b := HashFunc("abc", 16), HashFunc("abc", 16)
	if a != b {
		t.Fatal("hash must be deterministic")
	}
}

func TestCollisions(t *testing.T) {
	h := New(1)
	_ = h.Insert("k1", "v1")
	_ = h.Insert("k2", "v2")
	_ = h.Insert("k3", "v3")
	if !h.Contains("k1") || !h.Contains("k3") || h.Contains("k9") {
		t.Fatal("contains broken")
	}
	if h.Capacity() != 1 || len(h.Items()) != 3 {
		t.Fatal("collision chain broken")
	}
}

func TestSaveLoad(t *testing.T) {
	dir := t.TempDir()
	h := New(8)
	_ = h.Insert("name", "Ivan\tTab")
	p := filepath.Join(dir, "h.txt")
	if err := h.Save(p); err != nil {
		t.Fatal(err)
	}
	m := New(8)
	if err := m.Load(p); err != nil {
		t.Fatal(err)
	}
	if v, _ := m.Get("name"); v != "Ivan\tTab" || m.Size() != 1 {
		t.Fatalf("loaded %q size %d", v, m.Size())
	}
	bad := filepath.Join(dir, "bad.txt")
	_ = os.WriteFile(bad, []byte("no-separator\n"), 0o600)
	if m.Load(bad) == nil {
		t.Fatal("bad line must fail")
	}
	if m.Load(filepath.Join(dir, "missing")) == nil {
		t.Fatal("missing file must fail")
	}
}

func TestString(t *testing.T) {
	h := New(2)
	if h.String() != "HashTable: empty" {
		t.Fatal(h.String())
	}
	_ = h.Insert("k", "v")
	if h.String() != "HashTable:\n  k: v" {
		t.Fatal(h.String())
	}
}
