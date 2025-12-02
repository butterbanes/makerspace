# Makefile for Certification Class unit tests.
CXX=C:/msys64/mingw64/bin/g++
CXXFLAGS=-Wall -IC:/msys64/mingw64/include
SRCS=main.cpp ../../../src/model/lib/certification.cpp cert_unit_tests.cpp
OBJS=${SRCS:.cpp=.o}
LDFLAGS=-LC:/msys64/mingw64/lib -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

certification.o: ../../../src/model/lib/certification.cpp ../../../src/model/include/certification.h

clean:
	@rm -f utest ${OBJS}
