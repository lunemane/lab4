CC = gcc
CFLAGS = -Wall
TARGET = task1

all: $(TARGET)

$(TARGET): main.o
  $(CC) $(CFLAGS) main.o -o $(TARGET)

main.o: main.c
  $(CC) $(CFLAGS) -c main.c

clean:
  rm -f *.o $(TARGET)
