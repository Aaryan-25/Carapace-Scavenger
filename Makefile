# Build:    make
# Install:  doas make install   (carapace and carapace-update to /usr/local/bin, carapace.conf to /etc if there isn't one)
# Test:     make test           (task and report against a pretend GitHub on this computer)

CC      ?= cc
CFLAGS  ?= -O2
CFLAGS  += -std=c99 -D_DEFAULT_SOURCE -D_XOPEN_SOURCE=700 -Wall -Wextra -Wno-format-truncation
PREFIX  ?= /usr/local
SRC      = $(wildcard src/*.c)

carapace: $(SRC) src/carapace.h
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

install: carapace
	install -Dm755 carapace $(DESTDIR)$(PREFIX)/bin/carapace
	install -Dm755 scripts/carapace-update $(DESTDIR)$(PREFIX)/bin/carapace-update
	[ -e $(DESTDIR)/etc/carapace.conf ] || install -Dm644 carapace.conf $(DESTDIR)/etc/carapace.conf

test: carapace
	sh tests/test.sh

clean:
	rm -f carapace

.PHONY: install test clean
