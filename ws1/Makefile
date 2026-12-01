NASM = nasm
NASMFLAGS = -f elf -isrc/
CC = gcc
CFLAGS = -m32 -c
LDFLAGS = -m32

SRC = src
DRIVER_OBJ = $(SRC)/driver.o
ASM_IO_OBJ = $(SRC)/asm_io.o

PROGS = \
	$(SRC)/task1 \
	$(SRC)/task1_2 \
	$(SRC)/task2_1 \
	$(SRC)/task2_2 \
	$(SRC)/task2_3

.PHONY: all clean

all: $(PROGS)

$(DRIVER_OBJ): $(SRC)/driver.c
	$(CC) $(CFLAGS) $< -o $@

$(ASM_IO_OBJ): $(SRC)/asm_io.asm $(SRC)/asm_io.inc
	$(NASM) $(NASMFLAGS) $< -o $@

$(SRC)/task1: $(DRIVER_OBJ) $(ASM_IO_OBJ) $(SRC)/task1.o
	$(CC) $(LDFLAGS) $^ -o $@

$(SRC)/task1_2: $(DRIVER_OBJ) $(ASM_IO_OBJ) $(SRC)/task1_2.o
	$(CC) $(LDFLAGS) $^ -o $@

$(SRC)/task2_1: $(DRIVER_OBJ) $(ASM_IO_OBJ) $(SRC)/task2_1.o
	$(CC) $(LDFLAGS) $^ -o $@

$(SRC)/task2_2: $(DRIVER_OBJ) $(ASM_IO_OBJ) $(SRC)/task2_2.o
	$(CC) $(LDFLAGS) $^ -o $@

$(SRC)/task2_3: $(DRIVER_OBJ) $(ASM_IO_OBJ) $(SRC)/task2_3.o
	$(CC) $(LDFLAGS) $^ -o $@

$(SRC)/%.o: $(SRC)/%.asm $(SRC)/asm_io.inc
	$(NASM) $(NASMFLAGS) $< -o $@

clean:
	rm -f $(SRC)/*.o $(PROGS)
