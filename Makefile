# sätter vilken kompilator jag vill använda (basically gcc eller clang då)
CC = gcc
# sätter flaggor för kompileringsregler, tvingar fram c99 standard, wall för vanliga varningar, Wextra mer nyans till wall, och "-g" inkluderar debuginfo i binary för GDB ska funka ordentligt
CFLAGS = -std=c99 -Wall -Wextra -g
# "TARGET = " - basically namnet på .exe filen vi bygger
TARGET = prototypeC99.exe

#hitta de färdigkompilerade Raylib mapparna med alla libraries:
RAYLIB_INC = C:/raylib/w64devkit/include
RAYLIB_LIB = C:/raylib/w64devkit/lib

#lägg till (addendera) Raylib include i compilation flags + leta efter include .h(eader) filer i mappen "include"
CFLAGS += -idirafter $(RAYLIB_INC) -Iinclude
#CFLAGS += -I$(RAYLIB_INC) -Iinclude
LDFLAGS = -L$(RAYLIB_LIB) -lraylib -lopengl32 -lgdi32 -lwinmm


# Automatiska fil-hittar kommandon
#wildcard är makefile feature, plockar alla .c typ filer i projektets root-folder (men nu har jag lagt till att den letar bara i 'src' foldern och MAX EN sub-folder till inuti i 'src')
SRCS = $(wildcard src/*.c src/**/*.c)
# "substitution reference" tar alla .c filers namn och lägger i minnet vad för .o filer den ska skapa som har samma namn...
OBJS = $(SRCS:.c=.o)

#Standardmålet, så när man skriver "make" är det vad man satt som target som ...blir dess target
all: $(TARGET)

#länkar mina object files med raylib (och annat mög om jag specifierat det)
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Generera .o från .c | "mönsterregel/pattern rule" | "%" är ett wildcard som matchar vad som helst
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# WEB BUILD SETUP "make web":
WEB_CC = emcc
WEB_DIR = web_build
WEB_TARGET = $(WEB_DIR)/index.html
WEB_RAYLIB_LIB = C:/raylib/web/libraylib.web.a

# typ samma compiler guardrails som för desktop app:
WEB_CFLAGS = -std=c99 -Wall -Wextra -Os -DPLATFORM_WEB -idirafter $(RAYLIB_INC) -Iinclude

# Länkar web-biblioteket och sätter upp WebGL/GLFW + raylibs HTML-mall (fattar inte detaljer men men...)
WEB_LDFLAGS = $(WEB_RAYLIB_LIB) -sUSE_GLFW=3 -sASYNCIFY --shell-file web_shell.html --preload-file assets

#typ pathing macros för vad som ska involveras vid respektive kommando
.PHONY: clean run build web

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

build:
	$(MAKE) clean
	$(MAKE) $(TARGET)
	$(MAKE) run

# compile as webassembly through emscripten addon (requires certain source code structure to work)
web: $(SRCS)
	mkdir -p $(WEB_DIR)
	$(WEB_CC) $(WEB_CFLAGS) $(SRCS) -o $(WEB_TARGET) $(WEB_LDFLAGS)

# Runs a fresh build in MS Edge (includes booting up a local serverhost through emscripten, can be hosted through Python as well)
build-web: clean web
	emrun --browser "C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe" --port 8080 $(WEB_TARGET)