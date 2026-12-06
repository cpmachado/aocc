# makefile for aocc

include config.mk

SRC = aocc.c util.c cmp.c\
	  day01.c day02.c day03.c day04.c
OBJ = ${SRC:.c=.o}

all: options aocc

clean:
	@echo cleaning
	rm -rf $(OBJ) aocc

format:
	astyle --options=.astylerc ${SRC}

lint:
	@cppcheck --check-level=exhaustive $(SRC)
	@cpplint --recursive $(SRC)

options:
	@echo "aocc compilation flags"
	@echo "CC         = $(CC)"
	@echo "CFLAGS     = $(CFLAGS)"
	@echo "CPPFLAGS   = $(CPPFLAGS)"
	@echo "LDFLAGS    = $(LDFLAGS)"
	@echo "SRC        = $(SRC)"
	@echo "OBJ        = $(OBJ)"

config.h:
	cp config.def.h config.h

aocc: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

.c.o:
	$(CC) -c $(CFLAGS) $(CPPFLAGS) $<

$(OBJ): config.h config.mk

.PHONY: all clean options lint format
