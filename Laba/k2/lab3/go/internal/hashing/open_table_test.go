package hashing

import (
	"errors"
	"os"
	"path/filepath"
	"strconv"
	"testing"
)

func TestOpenTable(t *testing.T) {
	for _, double := range []bool{false, true} {
		t.Run(strconv.FormatBool(double), func(t *testing.T) {
			table := NewOpen(3, double)
			add := func(key, value string) {
				t.Helper()
				if err := table.Insert(key, value); err != nil {
					t.Fatal(err)
				}
			}
			add("a", "first")
			add("e", "second")
			add("i", "third")
			if !table.Remove("a") || table.Remove("missing") {
				t.Fatal("incorrect removal result")
			}
			add("i", "updated")
			add("m", "fourth")
			for i := 0; i < 25; i++ {
				add("k"+strconv.Itoa(i), "value")
			}
			if table.Size() != 28 || table.Capacity() <= 4 {
				t.Fatal("incorrect size or growth")
			}
			if _, err := table.Get("a"); !errors.Is(err, ErrNotFound) {
				t.Fatalf("expected missing key: %v", err)
			}
			if err := table.Insert("", "value"); !errors.Is(err, ErrBadKey) {
				t.Fatalf("expected invalid key: %v", err)
			}
			if err := table.Insert("key", "line\nbreak"); err == nil {
				t.Fatal("invalid value was accepted")
			}

			path := filepath.Join(t.TempDir(), "table.json")
			if err := table.Save(path); err != nil {
				t.Fatal(err)
			}
			restored := NewOpen(4, double)
			if err := restored.Load(path); err != nil {
				t.Fatal(err)
			}
			if restored.Size() != table.Size() {
				t.Fatal("round trip changed the size")
			}
			if err := NewOpen(4, !double).Load(path); err == nil {
				t.Fatal("wrong file kind was accepted")
			}

			bad := filepath.Join(t.TempDir(), "bad.txt")
			if err := os.WriteFile(bad, []byte("valid\tvalue\ninvalid\n"), 0o600); err != nil {
				t.Fatal(err)
			}
			if err := restored.Load(bad); err == nil {
				t.Fatal("invalid data was accepted")
			}
			if got, err := restored.Get("i"); err != nil || got != "updated" {
				t.Fatalf("incorrect value after reload: %q, %v", got, err)
			}
		})
	}
}

func TestHashSet(t *testing.T) {
	set := NewSet()
	for _, value := range []string{"one", "one", "two"} {
		if err := set.Insert(value); err != nil {
			t.Fatal(err)
		}
	}
	if set.Size() != 2 || !set.Contains("one") || !set.Remove("one") || set.Remove("one") {
		t.Fatal("incorrect membership or size")
	}
	path := filepath.Join(t.TempDir(), "set.json")
	if err := set.Save(path); err != nil {
		t.Fatal(err)
	}
	restored := NewSet()
	if err := restored.Load(path); err != nil {
		t.Fatal(err)
	}
	if restored.Size() != 1 || !restored.Contains("two") {
		t.Fatal("round trip lost the set")
	}
}
