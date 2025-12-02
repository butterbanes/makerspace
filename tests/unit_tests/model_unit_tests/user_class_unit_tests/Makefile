# Makefile for User Class unit tests.
CXX=C:/msys64/mingw64/bin/g++
CXXFLAGS=-Wall -IC:/msys64/mingw64/include
SRCS=main.cpp ../../../src/model/lib/user.cpp user_unit_tests.cpp \
	../../../src/model/lib/certification.cpp
OBJS=${SRCS:.cpp=.o}
LDFLAGS=-LC:/msys64/mingw64/lib -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

user.o: ../../../src/model/lib/user.cpp ../../../src/model/include/user.h

clean:
	@rm -f utest ${OBJS}
