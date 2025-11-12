# Makefile for User Class unit tests.
CXXFLAGS=-Wall -I/usr/local/include
SRCS=main.cpp ../../../src/model/lib/user.cpp user_unit_tests.cpp
OBJS=${SRCS:S/cpp$/o/g}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

user.o: ../../../src/model/lib/user.cpp ../../../src/model/include/user.h

clean:
	@rm -f utest *.o
