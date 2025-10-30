CC = gcc
CCFLAGS = -Iinclude -Wall -Wextra -Werror -std=c11 -fsanitize=address -pedantic -g

BUILD = build
NAME=libaether

SRCS    := $(shell find src -name '*.c')
OBJS    := $(patsubst src/%.c, $(BUILD)/%.o, $(SRCS))

EXAMPLES_SRCS := $(wildcard examples/*.c)
EXAMPLES      := $(patsubst examples/%.c, $(BUILD)/%, $(EXAMPLES_SRCS))

WRITER_SRC = examples/write_message.c
READER_SRC = examples/read_message.c
EXECUTABLE_W = $(BUILD)/write_message
EXECUTABLE_R = $(BUILD)/read_message

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: src/%.c | $(BUILD)
	mkdir -p $(dir $@)
	$(CC) $(CCFLAGS) -c $< -o $@


$(BUILD)/$(NAME).a: $(OBJS)
	ar rcs $@ $^

run_writer: clean $(BUILD)/$(NAME).a | $(BUILD)
	$(CC) $(CCFLAGS) $(WRITER_SRC) $(BUILD)/$(NAME).a -o $(EXECUTABLE_W)
	@echo "Збірка успішна: $(EXECUTABLE_W)"
	@echo "***************"
	./$(EXECUTABLE_W)

run_reader: $(BUILD)/$(NAME).a | $(BUILD)
	$(CC) $(CCFLAGS) $(READER_SRC) $(BUILD)/$(NAME).a -o $(EXECUTABLE_R)
	@echo "Збірка успішна: $(EXECUTABLE_R)"
	@echo "***************"
	./$(EXECUTABLE_R)

clean:
	@rm -f output
	@rm -f output.ack
	@rm -rf $(BUILD)
	@echo "Директорію build очищено."

lint:
	@echo "Запуск Cppcheck для статичного аналізу..."
	# Перевіряємо всі .c файли в директорії src
	$(CPPCHECK) $(LINT_FLAGS) $(SRC_DIR)
	@echo "Статичний аналіз завершено."
