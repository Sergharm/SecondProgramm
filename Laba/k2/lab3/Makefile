.PHONY: all build test bench lint coverage clean
.NOTPARALLEL:

all: build

build test bench lint coverage clean:
	$(MAKE) -C cpp $@
	$(MAKE) -C go $@
