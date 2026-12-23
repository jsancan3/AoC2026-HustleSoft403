CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -std=c++17 -Iinclude

.PHONY: all clean dia1 dia6 dia7

all: dia1 dia6 dia7

dia1: dia1/dia1.cpp include/ABB.h
	$(CXX) $(CXXFLAGS) -o dia1/dia1 dia1/dia1.cpp

dia6: dia6/dia6.cpp include/Grafo.h
	$(CXX) $(CXXFLAGS) -o dia6/dia6 dia6/dia6.cpp

dia7: dia7/dia7.cpp include/TablaHash.h
	$(CXX) $(CXXFLAGS) -o dia7/dia7 dia7/dia7.cpp

clean:
	rm -f dia1/dia1 dia6/dia6 dia7/dia7
