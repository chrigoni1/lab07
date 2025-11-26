CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

lab07Test: lab07Test.cpp WordCount.cpp tddFuncs.cpp
	g++ -std=c++11 -Wall -Wextra lab07Test.cpp WordCount.cpp tddFuncs.cpp -o lab07Test

clean:
	rm -f lab07Test *.o
