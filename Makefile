CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -std=c++17

DAYS = dia1 dia3 dia5 dia6 dia8

.PHONY: all clean $(DAYS)

all: $(DAYS)

$(DAYS):
	$(CXX) $(CXXFLAGS) -o $@/$@ $@/*.cpp

clean:
	rm -f dia1/dia1 dia3/dia3 dia5/dia5 dia6/dia6 dia8/dia8
