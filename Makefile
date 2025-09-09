NAME = 0x41sh
BUILD_DIR = build
SRC_DIR = src
INCLUDE_DIR = include

LIBC_SRCS = $(wildcard $(SRC_DIR)/libc/*.c)
MAIN_SRC = $(SRC_DIR)/main.c
MY_ENV_SRC = $(SRC_DIR)/my_env.c
MY_EXEC_SRC = $(SRC_DIR)/my_exec.c
MY_PIPE_SRC = $(SRC_DIR)/my_pipe.c

LIBC_OBJS = $(LIBC_SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/$(SRC_DIR)/%.o)
MAIN_OBJ = $(BUILD_DIR)/$(SRC_DIR)/main.o
MY_ENV_OBJ = $(BUILD_DIR)/$(SRC_DIR)/my_env.o
MY_EXEC_OBJ = $(BUILD_DIR)/$(SRC_DIR)/my_exec.o
MY_PIPE_OBJ = $(BUILD_DIR)/$(SRC_DIR)/my_pipe.o
ASM_OBJS = $(BUILD_DIR)/crt0.o

MAIN_OBJS = $(ASM_OBJS) $(LIBC_OBJS) $(MAIN_OBJ)
MY_ENV_OBJS = $(ASM_OBJS) $(LIBC_OBJS) $(MY_ENV_OBJ)
MY_EXEC_OBJS = $(ASM_OBJS) $(LIBC_OBJS) $(MY_EXEC_OBJ)
MY_PIPE_OBJS = $(ASM_OBJS) $(LIBC_OBJS) $(MY_PIPE_OBJ)

CC = gcc
NASM = nasm
LD = ld

CFLAGS = -c -fno-stack-protector -I$(INCLUDE_DIR) -nostdlib -fno-builtin
NASMFLAGS = -f elf64
LDFLAGS = -e _start

all: $(NAME) my_env my_exec my_pipe

$(NAME): $(MAIN_OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

my_env: $(MY_ENV_OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

my_exec: $(MY_EXEC_OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

my_pipe: $(MY_PIPE_OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

$(BUILD_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.asm
	@mkdir -p $(dir $@)
	$(NASM) $(NASMFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME) my_env my_exec my_pipe

re: fclean all

.PHONY: clean fclean re all