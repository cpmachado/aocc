# configuration of system
CC = gcc
INCS = -I. -I/usr/include
CFLAGS = -W -Wall -Werror -std=c99 -pedantic -Wno-unused-result $(INCS)
CPPFLAGS = -D_POSIX_C_SOURCE=200809L
LDFLAGS = -lc
