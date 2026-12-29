CC = gcc
CFLAGS = -Wall -g -fsanitize=address -Iinclude $(shell pkg-config --cflags sdl2 SDL2_image SDL2_mixer SDL2_ttf)
LIBS = $(shell pkg-config --libs sdl2 SDL2_image SDL2_ttf SDL2_mixer) -lm -fsanitize=address
TARGET = build/game

SRCS = $(wildcard src/*.c)
 
$(TARGET): $(SRCS)
	$(CC) $(SRCS) -o $(TARGET) $(CFLAGS) $(LIBS)

run: $(TARGET)
	LSAN_OPTIONS=suppressions=lsan.supp ./$(TARGET)

clean:
	rm -f $(TARGET)
