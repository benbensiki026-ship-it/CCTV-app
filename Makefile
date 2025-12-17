CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread
TARGET = cctv_viewer
SOURCES = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) cctv_config.txt

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
