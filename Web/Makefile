# A modifié pour pouvoir etre utilisé également sur linux et ajouter des règles de compilation

LIBS = -lssl -lcrypto -lsodium -lsqlite3
ifeq ($(OS),Windows_NT)
    LIBS += -lws2_32 -lcrypt32
endif

all:
	g++ -std=c++17 -pthread main.cpp ../Back/*.cpp -o prog -I../Back -Wall -Wextra -Wno-conversion-null $(LIBS)
