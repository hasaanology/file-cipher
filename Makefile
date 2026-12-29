CXX ?= g++
CXXFLAGS = -std=c++11 -Wall -Wextra

file-cipher: src/main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

test: file-cipher
	sh tests/test.sh

clean:
	rm -f file-cipher

.PHONY: test clean
