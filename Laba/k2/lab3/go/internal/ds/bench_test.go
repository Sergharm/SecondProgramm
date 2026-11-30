package ds

import (
	"testing"
)

const benchN = 10000

func BenchmarkArrayPushBack(b *testing.B) {
	for i := 0; i < b.N; i++ {
		a := NewArray()
		for j := 0; j < benchN; j++ {
			_ = a.PushBack("v")
		}
	}
}

func BenchmarkForwardListPushBack(b *testing.B) {
	for i := 0; i < b.N; i++ {
		l := NewForwardList()
		for j := 0; j < benchN; j++ {
			_ = l.PushBack("v")
		}
	}
}

func BenchmarkDoublyListPushBack(b *testing.B) {
	for i := 0; i < b.N; i++ {
		l := NewDoublyList()
		for j := 0; j < benchN; j++ {
			_ = l.PushBack("v")
		}
	}
}

func BenchmarkStackPush(b *testing.B) {
	for i := 0; i < b.N; i++ {
		s := NewStack(benchN)
		for j := 0; j < benchN; j++ {
			_ = s.Push("v")
		}
	}
}

func BenchmarkQueuePush(b *testing.B) {
	for i := 0; i < b.N; i++ {
		q := NewQueue(benchN)
		for j := 0; j < benchN; j++ {
			_ = q.Push("v")
		}
	}
}

func BenchmarkAVLInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		t := NewAVLTree()
		for j := 0; j < benchN; j++ {
			t.Insert(j)
		}
	}
}

func BenchmarkCompleteTreeInsert(b *testing.B) {
	for i := 0; i < b.N; i++ {
		var tree CompleteBinaryTree
		for j := 0; j < benchN; j++ {
			tree.Insert(j)
		}
	}
}
