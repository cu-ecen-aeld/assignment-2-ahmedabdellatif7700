# Use gcc normally, or a cross compiler if CROSS_COMPILE is set
CC := $(CROSS_COMPILE)gcc
CFLAGS := -Wall -Werror
TARGET := writer
OBJS := writer.o

# Build writer by default
all: $(TARGET)

# Link
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile
writer.o: writer.c
	$(CC) $(CFLAGS) -c writer.c

# Remove build files
clean:
	rm -f $(TARGET) $(OBJS)