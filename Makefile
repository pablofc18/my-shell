CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address -MMD -MP

CAT_OBJ = build/cat/my_cat.o
SH_SRC  = $(wildcard src/shell/*.c)
SH_OBJ  = $(SH_SRC:src/%.c=build/%.o)

all: bin/my_cat bin/my_shell

bin/my_cat: $(CAT_OBJ)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $^ -o $@

bin/my_shell: $(SH_OBJ)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $^ -o $@

build/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build bin

-include $(CAT_OBJ:.o=.d) $(SH_OBJ:.o=.d)

.PHONY: all clean
