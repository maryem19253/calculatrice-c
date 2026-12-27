CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = calculatrice
TEST_TARGET = test_calculatrice
SRCS = main.c operations.c avancees.c historique.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c calculatrice.h historique.h
	$(CC) $(CFLAGS) -c $< -o $@

test: operations.c avancees.c historique.c test_calculatrice.c calculatrice.h historique.h
	$(CC) $(CFLAGS) operations.c avancees.c historique.c test_calculatrice.c -o $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe $(TEST_TARGET) $(TEST_TARGET).exe historique.txt

.PHONY: all test clean