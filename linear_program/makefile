SRC_DIR = ./src
OBJ_DIR = ./obj
BIN_DIR = ./bin

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

TARGET = $(BIN_DIR)/program.exe

CC = g++
CFLAGS = -std=c++20 -Wall -Wextra -g -MMD -MP -IC:/vcpkg/installed/x64-mingw-dynamic/include
LDFLAGS = -LC:/vcpkg/installed/x64-mingw-dynamic/lib -lsfml-graphics -lsfml-window -lsfml-system

all: $(TARGET)

$(TARGET): $(OBJS)
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

-include $(OBJS:.o=.d)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)