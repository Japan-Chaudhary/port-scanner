CXX      = g++
CXXFLAGS = -std=c++17 -O2
LDFLAGS  = -lws2_32
TARGET   = portScanner.exe
SRC      = portScanner.cpp

all: $(TARGET)

$(TARGET): $(SRC) headerPS.hpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	del /Q $(TARGET) 2>nul

rebuild: clean all
