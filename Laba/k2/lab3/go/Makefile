GO       ?= go
GOFMT    ?= gofmt
COVERAGE := build/coverage
PROFILE  := $(COVERAGE)/cover.out

.PHONY: all build test bench lint coverage clean

all: build

build:
	$(GO) build -o build/oop ./cmd/oop

test:
	$(GO) test ./...

bench:
	$(GO) test -run '^$$' -bench . -benchmem ./internal/...

lint:
	@files="$$( $(GOFMT) -l cmd internal )" && test -z "$$files" || { printf '%s\n' "$$files"; exit 1; }
	$(GO) vet ./...

coverage:
	mkdir -p $(COVERAGE)
	$(GO) test -coverpkg=./internal/... -coverprofile=$(PROFILE) ./...
	$(GO) tool cover -html=$(PROFILE) -o $(COVERAGE)/index.html
	$(GO) tool cover -func=$(PROFILE) | awk '/^total:/ { print; found = 1; ok = ($$3 + 0 >= 85) } END { exit !(found && ok) }'

clean:
	rm -rf build
