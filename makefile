CXX = g++
CXXFLAGS = -O4 -Wall -Ilib/pugixml -std=c++23
OBJS = main.o SearchEngine.o Lexer.o lib/pugixml/pugixml.o

debug: CXXFLAGS = -O0 -g3 -Wall -Ilib/pugixml -std=c++23
debug: all 

run: SearchEngine
	./SearchEngine "./data"

all: SearchEngine

SearchEngine: $(OBJS) 
	$(CXX) $(CXXFLAGS) -o SearchEngine $(OBJS) 

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

SearchEngine.o: SearchEngine.h SearchEngine.cpp Lexer.h lib/pugixml/pugixml.hpp
	$(CXX) $(CXXFLAGS) -c SearchEngine.cpp 

Lexer.o: Lexer.h Lexer.cpp
	$(CXX) $(CXXFLAGS) -c Lexer.cpp

# External lib
lib/pugixml/pugixml.o: lib/pugixml/pugixml.hpp lib/pugixml/pugixml.cpp
	$(CXX) $(CXXFLAGS) -c lib/pugixml/pugixml.cpp -o lib/pugixml/pugixml.o

clean:
	rm -f *.o lib/pugixml/*.o SearchEngine
