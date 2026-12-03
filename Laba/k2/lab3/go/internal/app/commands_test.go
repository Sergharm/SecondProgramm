package app

import (
	"path/filepath"
	"strings"
	"testing"
)

func TestCommands(t *testing.T) {
	path := filepath.Join(t.TempDir(), "data.json")
	cases := [][]string{
		{"array", "b", "a"}, {"forward-list", "b", "a"}, {"doubly-list", "b", "a"},
		{"stack", "a", "b"}, {"queue", "b", "a"}, {"hash", "k", "v"},
		{"avl", "7", "2"}, {"tree", "2", "7"}, {"set", "same", "same"},
		{"open-linear", "k", "v"}, {"open-double", "k", "v"},
	}
	for _, sample := range cases {
		t.Run(sample[0], func(t *testing.T) {
			var out, errOut strings.Builder
			args := append([]string{"write", sample[0], path}, sample[1:]...)
			if RunCommand(args, &out, &errOut) != 0 || RunCommand([]string{"read", path}, &out, &errOut) != 0 {
				t.Fatal(errOut.String())
			}
			if !strings.Contains(out.String(), sample[0]+":") {
				t.Fatal(out.String())
			}
			if sample[0] == "stack" && !strings.Contains(out.String(), "stack: b a\n") {
				t.Fatal(out.String())
			}
			if sample[0] == "set" && !strings.Contains(out.String(), "set: same\n") {
				t.Fatal(out.String())
			}
		})
	}
	for _, args := range [][]string{
		{"write", "hash", path, "key"}, {"write", "tree", path, "1x"}, {"write", "unknown", path},
		{"write", "set", path, ""}, {"read"}, {"read", path + ".missing"},
	} {
		var out, errOut strings.Builder
		if RunCommand(args, &out, &errOut) == 0 || !strings.Contains(errOut.String(), "Ошибка") {
			t.Errorf("expected error for %v", args)
		}
	}
}

func TestBinaryHashCommandsAndMenu(t *testing.T) {
	path := filepath.Join(t.TempDir(), "table.bin")
	var out, errOut strings.Builder
	if RunCommand([]string{"write", "hash", path, "apple", "120"}, &out, &errOut) != 0 ||
		RunCommand([]string{"read", path}, &out, &errOut) != 0 {
		t.Fatal(errOut.String())
	}
	if !strings.Contains(out.String(), "hash: apple\t120\n") {
		t.Fatal(out.String())
	}
	menu := session("6\n5\n" + path + "\n2\napple\n0\n0\n")
	if !strings.Contains(menu, "Ключ: 120") || strings.Contains(menu, "Ошибка") {
		t.Fatal(menu)
	}
}

func TestHashMenus(t *testing.T) {
	path := filepath.Join(t.TempDir(), "data.json")
	input := "9\n1\nx\n2\nx\n4\n5\n" + path + "\n3\nx\n6\n" + path + "\n0\n" +
		"10\n1\nk\nv\n2\nk\n4\n5\n" + path + "\n3\nk\n6\n" + path + "\n0\n11\n0\n0\n"
	out := session(input)
	for _, want := range []string{"Удалено", "k\tv", "двойное хеширование"} {
		if !strings.Contains(out, want) {
			t.Fatalf("output missing %q: %s", want, out)
		}
	}
	if strings.Contains(out, "Ошибка") {
		t.Fatal(out)
	}
}
