package textio

import (
	"os"
	"path/filepath"
	"slices"
	"testing"
)

func TestSingleEmptyLineAndCRLF(t *testing.T) {
	path := filepath.Join(t.TempDir(), "lines.txt")
	if err := SaveLines(path, []string{""}); err != nil {
		t.Fatal(err)
	}
	if got, err := LoadLines(path); err != nil || !slices.Equal(got, []string{""}) {
		t.Fatalf("single empty line: got %q, %v", got, err)
	}
	if err := os.WriteFile(path, []byte("one\r\n\r\ntwo\r\n"), 0o600); err != nil {
		t.Fatal(err)
	}
	if got, err := LoadLines(path); err != nil || !slices.Equal(got, []string{"one", "", "two"}) {
		t.Fatalf("CRLF: got %q, %v", got, err)
	}
}

func TestJSONAndLegacyLoading(t *testing.T) {
	path := filepath.Join(t.TempDir(), "records.txt")
	if err := SaveJSON(path, "array", []string{"строка", ""}); err != nil {
		t.Fatal(err)
	}
	if got, err := Load(path, "array"); err != nil || !slices.Equal(got, []string{"строка", ""}) {
		t.Fatalf("JSON round trip: got %q, %v", got, err)
	}
	if _, err := Load(path, "stack"); err == nil {
		t.Fatal("wrong kind was accepted")
	}
	if err := os.WriteFile(path, []byte(`{"items":["value"],"kind":"array"}`), 0o600); err != nil {
		t.Fatal(err)
	}
	if got, err := Load(path, "array"); err != nil || !slices.Equal(got, []string{"value"}) {
		t.Fatalf("reordered JSON: got %q, %v", got, err)
	}
	if err := os.WriteFile(path, []byte(`{"kind":"array","items":`), 0o600); err != nil {
		t.Fatal(err)
	}
	if _, err := Load(path, "array"); err == nil {
		t.Fatal("broken JSON was accepted")
	}
	legacy := filepath.Join(t.TempDir(), "legacy.json")
	if err := SaveLines(legacy, []string{"legacy"}); err != nil {
		t.Fatal(err)
	}
	if got, err := Load(legacy, "array"); err != nil || !slices.Equal(got, []string{"legacy"}) {
		t.Fatalf("legacy extension: got %q, %v", got, err)
	}
	if err := SaveJSON(path, "array", []string{string([]byte{0xff})}); err == nil {
		t.Fatal("non-UTF-8 item was saved")
	}
}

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
