CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

SOURCES = s21_grep.c
HEADERS = s21_grep.h

TARGET = s21_grep

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)
