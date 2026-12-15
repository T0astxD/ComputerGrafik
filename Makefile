CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I. -Iglad/include
LDFLAGS  = -lglfw -lGL -ldl
TARGET   = main
SRCS     = main.cpp shader.cpp mesh.cpp glad/src/glad.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean