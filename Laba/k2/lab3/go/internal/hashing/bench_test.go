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
