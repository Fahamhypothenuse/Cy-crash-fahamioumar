
CC = gcc
CFLAGS = -Wall -Wextra
TARGET = crashTech

SRC = main.c \
      year_data.c \
      age_data.c \
      crash_data.c

OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: year_data.h age_data.h crash_data.h
year_data.o: year_data.h
age_data.o: age_data.h
crash_data.o: crash_data.h

clean:
	rm -f *.o $(TARGET)

.PHONY: all clean
