package hashing

import (
	"strconv"
	"testing"
)

func BenchmarkHashInsert(b *testing.B) {
	const n = 10000
	keys := make([]string, n)
	for i := range keys {
		keys[i] = "k" + strconv.Itoa(i)
	}
	for i := 0; i < b.N; i++ {
		h := New(n)
		for _, k := range keys {
			_ = h.Insert(k, "v")
		}
	}
}

func BenchmarkHashSetInsert(b *testing.B) {
	const n = 10000
	for i := 0; i < b.N; i++ {
		set := NewSet()
		for j := 0; j < n; j++ {
			_ = set.Insert("k" + strconv.Itoa(j%1000))
		}
	}
}

func BenchmarkOpenTableInsert(b *testing.B) {
	const n = 10000
	for _, strategy := range []struct {
		name   string
		double bool
	}{{"linear", false}, {"double", true}} {
		b.Run(strategy.name, func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				table := NewOpen(n, strategy.double)
				for j := 0; j < n; j++ {
					_ = table.Insert("k"+strconv.Itoa(j), "v")
				}
			}
		})
	}
}
