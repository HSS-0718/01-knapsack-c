CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
TARGET = knapsack
SRC = knapsack.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

# 默认运行：容量 50，2D DP 带回溯
run: $(TARGET)
	./$(TARGET) 50 1

# 1D DP 空间优化版
run-1d: $(TARGET)
	./$(TARGET) 50 2

# 自定义容量运行，例如：make run-cap CAP=30
run-cap: $(TARGET)
	./$(TARGET) $(CAP) 1

clean:
	rm -f $(TARGET)

.PHONY: all run run-1d run-cap clean
