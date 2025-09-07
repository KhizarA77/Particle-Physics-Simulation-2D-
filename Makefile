CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -Iinclude -IC:/SFML-3.0.0/include

LDFLAGS = -LC:/SFML-3.0.0/lib -lsfml-graphics -lsfml-window -lsfml-system

SRC_DIR = src
OBJ_DIR = build
BIN = sim

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ \
	    -LC:/SFML-3.0.0/lib \
	    -lsfml-graphics -lsfml-window -lsfml-system

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: $(BIN)
	./$(BIN)

clean:
	rm -rf $(OBJ_DIR) $(BIN)
