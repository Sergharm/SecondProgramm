package textio

import (
	"os"
	"path/filepath"
	"slices"
	"testing"
)

const binaryArrayFixture = "LR3BA\x02\x00\x00\x00\x00\x00\x00\x00" +
	"\x03\x00\x00\x00a\x00b\x02\x00\x00\x00я"

func TestBinaryFileRoundTrip(t *testing.T) {
	path := filepath.Join(t.TempDir(), "array.bin")
	want := []string{"a\x00b", "я"}
	if err := Save(path, "array", want); err != nil {
		t.Fatal(err)
	}
	data, err := os.ReadFile(path)
	if err != nil || string(data) != binaryArrayFixture {
		t.Fatalf("got % x, %v; want % x", data, err, []byte(binaryArrayFixture))
	}
	if file, err := ReadTyped(path); err != nil || file.Kind != "array" || !slices.Equal(file.Items, want) {
		t.Fatalf("read: got %+v, %v", file, err)
	}
	if got, err := Load(path, "array"); err != nil || !slices.Equal(got, want) {
		t.Fatalf("load: got %q, %v", got, err)
	}
	if _, err := Load(path, "stack"); err == nil {
		t.Fatal("binary array was loaded as a stack")
	}
	if err := SaveTyped(path, "array", nil); err != nil {
		t.Fatal(err)
	}
	if file, err := ReadTyped(path); err != nil || file.Kind != "array" || len(file.Items) != 0 {
		t.Fatalf("empty array: got %+v, %v", file, err)
	}
}

func TestCorruptBinaryFiles(t *testing.T) {
	path := filepath.Join(t.TempDir(), "corrupt.bin")
	for name, data := range map[string]string{
		"bad signature":         "XXXX" + binaryArrayFixture[4:],
		"short header":          "LR3BA",
		"unknown type":          "LR3B?" + binaryArrayFixture[5:],
		"impossible count":      "LR3BA\xff\xff\xff\xff\xff\xff\xff\xff",
		"missing record length": binaryArrayFixture[:13] + "\x04\x00\x00\x00only",
		"invalid record length": binaryArrayFixture[:13] + "\xff\xff\xff\xff" + binaryArrayFixture[17:],
		"extra byte":            binaryArrayFixture + "!",
	} {
		t.Run(name, func(t *testing.T) {
			if err := os.WriteFile(path, []byte(data), 0o600); err != nil {
				t.Fatal(err)
			}
			if _, err := ReadTyped(path); err == nil {
				t.Fatal("read accepted corrupt file")
			}
			if _, err := Load(path, "array"); err == nil {
				t.Fatal("load accepted corrupt file")
			}
		})
	}
}

func TestLegacyFilesAfterBinarySupport(t *testing.T) {
	dir := t.TempDir()
	jsonPath := filepath.Join(dir, "old.bin")
	if err := SaveJSON(jsonPath, "array", []string{"old JSON"}); err != nil {
		t.Fatal(err)
	}
	if file, err := ReadTyped(jsonPath); err != nil || !slices.Equal(file.Items, []string{"old JSON"}) {
		t.Fatalf("old JSON read: got %+v, %v", file, err)
	}
	if got, err := Load(jsonPath, "array"); err != nil || !slices.Equal(got, []string{"old JSON"}) {
		t.Fatalf("old JSON load: got %q, %v", got, err)
	}
	textPath := filepath.Join(dir, "old.txt")
	if err := SaveLines(textPath, []string{"LR3B"}); err != nil {
		t.Fatal(err)
	}
	if got, err := Load(textPath, "array"); err != nil || !slices.Equal(got, []string{"LR3B"}) {
		t.Fatalf("old text load: got %q, %v", got, err)
	}
}
