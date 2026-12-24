CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = obs_mini
SRCS = src/main.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o src/*.o
