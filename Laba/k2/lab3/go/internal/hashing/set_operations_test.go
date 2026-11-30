package hashing

import (
	"slices"
	"testing"
)

func TestSetOperations(t *testing.T) {
	makeSet := func(values ...string) *HashSet {
		t.Helper()
		set := NewSet()
		for _, value := range values {
			if err := set.Insert(value); err != nil {
				t.Fatal(err)
			}
		}
		return set
	}
	a, b := makeSet("one", "two"), makeSet("two", "three")
	union := a.Union(b)
	if union.Size() != 3 || !union.Contains("one") || !union.Contains("two") || !union.Contains("three") {
		t.Fatalf("unexpected union: %v", union.Items())
	}
	if !slices.Equal(a.Intersection(b).Items(), []string{"two"}) ||
		!slices.Equal(a.Difference(b).Items(), []string{"one"}) ||
		!slices.Equal(b.Difference(a).Items(), []string{"three"}) {
		t.Fatal("incorrect intersection or difference")
	}
	if a.Difference(a).Size() != 0 || a.Intersection(NewSet()).Size() != 0 || a.Size() != 2 || b.Size() != 2 {
		t.Fatal("set operation unexpectedly changed an operand")
	}
}
