CXX = g++
CXXFLAGS = -Wall -std=c++17
SRCS = src/main.cpp src/Account.cpp
TARGET = app 
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)


$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -rf $(TARGET) $(OBJS)


