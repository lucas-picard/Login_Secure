CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wno-conversion-null
CPPFLAGS = -I../Back
LDLIBS = -lssl -lcrypto -lsodium -lsqlite3

ifeq ($(OS),Windows_NT)
LDLIBS += -lws2_32 -lcrypt32
endif

SOURCES = main.cpp $(wildcard ../Back/*.cpp)

all: prog

prog: $(SOURCES)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@ $(LDLIBS)

clean:
	$(RM) prog
