package app

import (
	"path/filepath"
	"strings"
	"testing"
)

func session(input string) string {
	var out strings.Builder
	Run(strings.NewReader(input), &out)
	return out.String()
}

func TestExitAndBadInput(t *testing.T) {
	if !strings.Contains(session("0\n"), "Выход из программы.") {
		t.Fatal("exit message missing")
	}
	if !strings.Contains(session("abc\n99\n0\n"), "Неверный пункт") {
		t.Fatal("bad choice not reported")
	}
}

func TestArrayAndErrors(t *testing.T) {
	if !strings.Contains(session("1\n1\nhello\n2\n0\n0\n"), "[hello]") {
		t.Fatal("array output missing")
	}
	if !strings.Contains(session("4\n2\n0\n0\n"), "Ошибка: container is empty") {
		t.Fatal("empty stack error missing")
	}
}

func TestHashAndAVL(t *testing.T) {
	out := session("6\n1\nkey\nvalue\n2\nkey\n0\n7\n1\n5\n3\n0\n0\n")
	if !strings.Contains(out, "value") || !strings.Contains(out, "AVLTree (in-order): 5") {
		t.Fatal(out)
	}
}

func TestListsQueueSearch(t *testing.T) {
	if !strings.Contains(session("5\n1\nx\n3\n0\n0\n"), "Queue (front -> back): x") {
		t.Fatal("queue output")
	}
	if !strings.Contains(session("2\n1\na\n2\nb\n3\n0\n0\n"), "List: b -> a -> nullptr") {
		t.Fatal("forward list output")
	}
	if !strings.Contains(session("3\n1\na\n2\nb\n3\n0\n0\n"), "List: b <-> a <-> nullptr") {
		t.Fatal("doubly list output")
	}
	if !strings.Contains(session("2\n4\nzz\n0\n0\n"), "нет") {
		t.Fatal("search output")
	}
	if !strings.Contains(session("7\n1\nxyz\n0\n0\n"), "Ошибка") {
		t.Fatal("bad number not reported")
	}
}

func TestEOFStopsMenu(t *testing.T) {
	if out := session("2\n"); !strings.Contains(out, "Выберите структуру") {
		t.Fatal("menu not shown")
	}
}

func TestCompleteTreeMenu(t *testing.T) {
	path := filepath.Join(t.TempDir(), "tree.txt")
	first := "8\n1\n9\n1\n2\n1\n7\n4\n" + path + "\n0\n"
	second := "8\n5\n" + path + "\n2\n2\n2\n8\n3\n6\n7\n8\n1\nbad\n2\nbad\n0\n0\n"
	out := session(first + second)
	for _, want := range []string{
		"есть\n", "нет\n", "CompleteBinaryTree: [9 2 7]", "CompleteBinaryTree: [2 9 7]",
		"CompleteBinaryTree: [2 7 9]", "Ошибка: not a number",
	} {
		if !strings.Contains(out, want) {
			t.Errorf("missing %q in %s", want, out)
		}
	}
}
