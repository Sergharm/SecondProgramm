package textio

import (
	"path/filepath"
	"testing"
)

func TestRoundTrip(t *testing.T) {
	path := filepath.Join(t.TempDir(), "lines.txt")
	if err := SaveLines(path, []string{"a", "b"}); err != nil {
		t.Fatal(err)
	}
	got, err := LoadLines(path)
	if err != nil || len(got) != 2 || got[0] != "a" || got[1] != "b" {
		t.Fatalf("got %v, %v", got, err)
	}
}

func TestEmptyFileAndMissingFile(t *testing.T) {
	path := filepath.Join(t.TempDir(), "empty.txt")
	if err := SaveLines(path, nil); err != nil {
		t.Fatal(err)
	}
	got, err := LoadLines(path)
	if err != nil || len(got) != 0 {
		t.Fatalf("empty: got %v, %v", got, err)
	}
	if _, err := LoadLines(filepath.Join(t.TempDir(), "missing.txt")); err == nil {
		t.Fatal("missing file must fail")
	}
	if err := SaveLines(filepath.Join(t.TempDir(), "no-dir", "x.txt"), nil); err == nil {
		t.Fatal("bad path must fail")
	}
}

func TestValidateValue(t *testing.T) {
	if ValidateValue("a\nb") == nil || ValidateValue("a\rb") == nil {
		t.Fatal("line breaks must be rejected")
	}
	if ValidateValue("ab") != nil {
		t.Fatal("plain value must pass")
	}
}
