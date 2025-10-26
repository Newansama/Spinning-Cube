CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -lm
TARGET = spinning-cube

SRCS = spinning-cube.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	$(if $(findstring Windows,$(OS)),del /f $(OBJS) $(TARGET).exe 2>nul,rm -f $(OBJS) $(TARGET))

rebuild: clean all

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean fclean rebuild run
