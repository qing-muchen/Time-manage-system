# 时间管理系统 Makefile

CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = time_management_system.exe
OBJS = system.o main.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

system.o: system.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c system.cpp

main.o: main.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	del *.o $(TARGET)

.PHONY: all clean
