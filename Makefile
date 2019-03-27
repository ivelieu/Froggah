# Frogger!

SOURCE = main.c drawing.c collision.c \
 cars.c frog.c osd.c object.c controls.c \

CC=gcc
CFLAGS= -lm -lglut -lGLU -lGL -Wall -g
OBJECTS=$(SOURCE:.c=.o)
EXECUTABLE=frogger

all: $(SOURCE) $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(EXECUTABLE)


clean:
	rm -f *.o
	rm -f frogger