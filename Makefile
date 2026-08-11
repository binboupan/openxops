# OpenXOPS - Linux port Makefile
# Builds GRAPHIC_ENGINE 8 (OpenGL), SOUND_ENGINE 3 (SDL), INPUT_INTERFACE 3 (SDL)

CXX = g++
CXXFLAGS = -O2 -g -Wall -Wextra -Wno-unused-parameter $(shell pkg-config --cflags sdl2 glu freetype2)
LDLIBS = $(shell pkg-config --libs sdl2 glu freetype2) -lm -lpthread

TARGET = openxops

SRCS = \
	ai.cpp \
	collision.cpp \
	config.cpp \
	d3dgraphics-debugfont.cpp \
	d3dgraphics-opengl.cpp \
	datafile.cpp \
	debug.cpp \
	event.cpp \
	gamemain.cpp \
	gui-object.cpp \
	input.cpp \
	main.cpp \
	object.cpp \
	objectmanager.cpp \
	parameter.cpp \
	resource.cpp \
	scene.cpp \
	soundmanager.cpp \
	sound-sdl.cpp \
	statemachine.cpp \
	window.cpp

OBJS = $(SRCS:.cpp=.o)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: clean
