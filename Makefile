CC      ?= cc
TARGET  = wayshell-blanker
SRC     = wayshell-blanker.c

PKGS    = gtk4 $(shell pkg-config --exists gtk4-layer-shell 2>/dev/null && echo gtk4-layer-shell || echo gtk4-layer-shell-0)
CFLAGS  += $(shell pkg-config --cflags $(PKGS))
LDFLAGS += $(shell pkg-config --libs   $(PKGS))

PREFIX  ?= /usr/local
BINDIR  ?= $(PREFIX)/bin

.PHONY: all clean install uninstall check-deps

all: check-deps $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

check-deps:
	@for pkg in $(PKGS); do \
		pkg-config --exists "$$pkg" || \
		{ echo "Missing dependency: $$pkg"; exit 1; }; \
	done

install: $(TARGET)
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)

clean:
	rm -f $(TARGET)
