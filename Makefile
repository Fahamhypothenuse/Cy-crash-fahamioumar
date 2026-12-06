
CC = gcc
CFLAGS = -Wall -Wextra
EXEC = crashTech

all: $(EXEC)

$(EXEC): main.o year_data.o age_data.o crash_data.o
	$(CC) $(CFLAGS) main.o year_data.o age_data.o crash_data.o -o $(EXEC)

main.o: main.c year_data.h age_data.h crash_data.h
	$(CC) $(CFLAGS) -c main.c

year_data.o: year_data.c year_data.h
	$(CC) $(CFLAGS) -c year_data.c

age_data.o: age_data.c age_data.h
	$(CC) $(CFLAGS) -c age_data.c

crash_data.o: crash_data.c crash_data.h
	$(CC) $(CFLAGS) -c crash_data.c

clean:
	rm -f *.o $(EXEC)

.PHONY: all clean

