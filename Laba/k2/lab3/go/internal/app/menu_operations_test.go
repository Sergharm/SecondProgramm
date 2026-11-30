package app

import (
	"path/filepath"
	"strconv"
	"strings"
	"testing"

	"oop-lab3/internal/hashing"
)

func checkMenuOutput(t *testing.T, out string, expected ...string) {
	t.Helper()
	if strings.Contains(out, "Ошибка") {
		t.Fatal(out)
	}
	for _, part := range expected {
		if !strings.Contains(out, part) {
			t.Errorf("missing %q in %s", part, out)
		}
	}
}

func TestArrayAndListMenus(t *testing.T) {
	checkMenuOutput(t, session("1\n5\n0\none\n1\ntwo\n5\n1\nmiddle\n6\n1\n7\n1\nchanged\n8\n0\n9\n2\n0\n0\n"),
		"Значение: middle", "Длина: 2", "[changed, two]")
	for _, list := range []int{2, 3} {
		find := "4\n"
		if list == 3 {
			find = "6\n"
		}
		commands := strconv.Itoa(list) + "\n1\nx\n7\nx\nleft\n8\nx\nright\n14\n15\n16\n1\n" +
			find + "right\n11\nx\n12\nx\n2\nhead\n1\ntail\n9\n10\n13\nx\n17\n0\n0\n"
		checkMenuOutput(t, session(commands), "Голова: left", "Хвост: right", "Значение: x",
			"найдено, индекс: 2", "Удалено: head", "Удалено: tail", "Длина: 0")
	}
	if out := session("1\n6\nbad\n0\n0\n"); !strings.Contains(out, "Ошибка") {
		t.Fatal("index error not reported")
	}
}

func TestLookupAndTreeMenus(t *testing.T) {
	checkMenuOutput(t, session("4\n1\na\n1\nb\n6\n2\n0\n5\n1\na\n1\nb\n6\n2\n0\n0\n"),
		"Вершина: b", "Снято: b", "Первый элемент: a", "Извлечено: a")
	checkMenuOutput(t, session("6\n1\nk\nv\n7\nk\n6\nk\n8\n0\n10\n1\nk\nv\n7\nk\n8\n0\n11\n1\nk\nv\n7\nk\n8\n0\n0\n"),
		"есть\n", "Удалено\n", "Записей: 0", "Записей: 1")
	checkMenuOutput(t, session("7\n1\n5\n1\n2\n6\n5\n7\n8\n3\n0\n8\n1\n7\n9\n0\n0\n"),
		"Дерево сбалансировано", "Высота: 1", "AVLTree (in-order): 2", "Дерево полное")
}

func TestSetMenuSavesResult(t *testing.T) {
	dir := t.TempDir()
	otherPath := filepath.Join(dir, "other.json")
	resultPath := filepath.Join(dir, "result.json")
	other := hashing.NewSet()
	for _, value := range []string{"shared", "other"} {
		if err := other.Insert(value); err != nil {
			t.Fatal(err)
		}
	}
	if err := other.Save(otherPath); err != nil {
		t.Fatal(err)
	}
	commands := "9\n1\none\n1\nshared\n7\n" + otherPath + "\n\n8\n" + otherPath +
		"\n\n9\n" + otherPath + "\n" + resultPath + "\n10\n0\n0\n"
	checkMenuOutput(t, session(commands), "Элементов в результате: 3", "Элементов в результате: 1", "Элементов: 2")
	result := hashing.NewSet()
	if err := result.Load(resultPath); err != nil || result.Size() != 1 || !result.Contains("one") {
		t.Fatalf("unexpected result: %v, %v", result.Items(), err)
	}
}
