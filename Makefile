CXX = g++
CXXFLAGS = -Wall -O2
LIBS = $(shell sdl2-config --cflags --libs) -lSDL2_image

TARGET = gallery_wall
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET)
