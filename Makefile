CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -std=c++17

DAYS = dia1 dia2 dia3 dia4 dia5 dia6 dia7 dia8 dia9 dia10 dia11

.PHONY: all clean $(DAYS)

all: $(DAYS)

$(DAYS):
	$(CXX) $(CXXFLAGS) -o $@/$@ $@/*.cpp

clean:
	rm -f dia1/dia1 dia2/dia2 dia3/dia3 dia4/dia4 dia5/dia5 dia6/dia6 dia7/dia7 dia8/dia8 dia9/dia9 dia10/dia10 dia11/dia11
