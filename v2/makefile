ifeq ($(OS),Windows_NT)
    CC = clang
    RM = del /Q
    EXE_EXT = .exe
    LIBS =
else
    CC = gcc
    RM = rm -rf
    EXE_EXT = 
    LIBS = -lm
endif

CFLAGS = -O3 \
         -Wall -Wextra -Wpedantic \
         -Werror \
         -Wshadow \
         -Wformat=2 \
         -Wconversion \
         -Wunused \
         -Wstrict-prototypes \
         -Wmissing-prototypes \
         -Wmissing-declarations \
         -fstack-protector-strong

SRC = parser.c eval.c brackets.c p.c
TARGET = cmain$(EXE_EXT)

all: $(TARGET)
	@./$(TARGET)
	@$(RM) $(TARGET)

$(TARGET): $(SRC)
	@$(CC) $(CFLAGS) $(SRC) $(LIBS) -o $(TARGET)

build: $(TARGET)

run: $(TARGET)
	@./$(TARGET)

clean:
	$(RM) $(TARGET) test$(EXE_EXT) *.s

# Phony targets
.PHONY: all build run clean test rtest