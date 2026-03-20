# 时间管理系统 Makefile

CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = time_management_system.exe
OBJS = file_handler.o user_manager.o task_manager.o analyzer.o menu.o main.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

file_handler.o: file_handler.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c file_handler.cpp

user_manager.o: user_manager.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c user_manager.cpp

task_manager.o: task_manager.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c task_manager.cpp

analyzer.o: analyzer.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c analyzer.cpp

menu.o: menu.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c menu.cpp

main.o: main.cpp functions.h types.h
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	del *.o $(TARGET)

.PHONY: all clean
