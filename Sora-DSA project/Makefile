CXX      = g++
CXXFLAGS = -std=c++17 -Wall -O2 -Iinclude
TARGET   = sora

all: $(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.cpp

clean:
	rm -f $(TARGET)

.PHONY: all clean
