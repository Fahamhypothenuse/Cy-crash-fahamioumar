CC = gcc
CFLAGS = -Wall -Wextra
TARGET = crashTech

SRC = main.c \
    year_data.h \
    year_data.c \
    age_data.h \
    age_data.c \
    crash_data.h \
	crash_data.c

OBJ = $(SRC:.c=.o)


all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -rf *.o
	
.PHONY: all clean

