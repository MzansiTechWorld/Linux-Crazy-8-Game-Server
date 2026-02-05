# Define the compiler
CXX = g++

# Define the compiler flags
CXXFLAGS = -std=c++11 -pthread

# Define the target executable
TARGET = GameObj

# Define the source files
SRCS = main.cpp Card.cpp CardFactory.cpp Cards.cpp Deck.cpp GameSystem.cpp Player.cpp Server.cpp Output.cpp

# Define the object files
OBJS = $(SRCS:.cpp=.o)

# Define the header files
HEADERS = Card.h CardFactory.h Cards.h Deck.h GameSystem.h Player.h Server.h Output.h

# Default target
all: $(TARGET)

# Rule to link the object files into the final executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Rule to compile the source files into object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule to clean the build directory
clean:
	rm -f $(OBJS) $(TARGET)

# Rule to run the executable
run: $(TARGET)
	./$(TARGET)
