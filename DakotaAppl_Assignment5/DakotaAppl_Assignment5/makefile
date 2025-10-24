CC = gcc
CFLAGS = -Wall -g -std=c11

NAME = Assignment5

all: Assignment5

Assignment5: $(NAME).o
	@$(CC) $(CFLAGS) -o $(NAME) $(NAME).o

Assignment5.o: $(NAME).c
	@$(CC) $(CFLAGS) -c $(NAME).c

clean:
	@rm -f *.o $(NAME)

run: clean all
	@./$(NAME)

.PHONY: all clean