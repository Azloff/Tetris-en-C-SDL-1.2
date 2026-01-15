CC = gcc
CFLAGS = -IC:/msys64/mingw64/include/SDL -Wall
LIBS = -LC:/msys64/mingw64/lib -lmingw32 -lSDLmain -lSDL -lSDL_ttf -mwindows
SRC_DIR = src
SOURCES = $(wildcard $(SRC_DIR)/*.c)
TARGET = tetris.exe


DLL_PATH = C:/msys64/mingw64/bin
DLLS = $(DLL_PATH)/SDL.dll $(DLL_PATH)/SDL_ttf.dll $(DLL_PATH)/libfreetype-6.dll $(DLL_PATH)/zlib1.dll

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(LIBS)
	@echo "Compilation réussie!"
	@echo "Copie des DLLs..."
	cp $(DLLS) .

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.dll


fresh: clean $(TARGET)

.PHONY: clean run fresh