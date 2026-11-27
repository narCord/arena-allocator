CC = gcc
CC_FLAGS = -Wall -Werror -MMD -MP

EXEC = arena
SOURCES = $(wildcard *.c)
OBJECTS = $(SOURCES:.c=.o)
DEPS = $(OBJECTS:.o=.d)

$(EXEC): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(EXEC)

%.o: %.c
	$(CC) -c $(CC_FLAGS) $< -o $@

-include $(DEPS)

.PHONY: clean
clean:
	rm -f $(EXEC) $(OBJECTS) $(DEPS)
