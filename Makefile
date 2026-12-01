CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
PREFIX = /usr/local
BINDIR = $(PREFIX)/bin
MANDIR = $(PREFIX)/share/man/man1

TARGET = ups18650-monitor
SOURCE = ups18650-monitor.c
MANPAGE = ups18650-monitor.1

.PHONY: all clean install uninstall test

all: $(TARGET)

$(TARGET): $(SOURCE) battery.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

install: $(TARGET)
	install -d $(DESTDIR)$(BINDIR)
	install -d $(DESTDIR)$(MANDIR)
	install -m 0755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)
	install -m 0644 $(MANPAGE) $(DESTDIR)$(MANDIR)/$(MANPAGE)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)
	rm -f $(DESTDIR)$(MANDIR)/$(MANPAGE)

test: $(TARGET)
	./$(TARGET) --version
	./$(TARGET) --help
	! ./$(TARGET) --invalid

clean:
	rm -f $(TARGET) $(TEST_TARGET)

TEST_TARGET = tests/test_battery

.PHONY: test-numeric

$(TEST_TARGET): tests/test_battery.c battery.h
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< -lm

test-numeric: $(TEST_TARGET)
	./$(TEST_TARGET)

test: test-numeric
