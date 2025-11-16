# Makefile for Admin Class unit tests.
CXX=C:/msys64/mingw64/bin/g++
CXXFLAGS=-Wall -IC:/msys64/mingw64/include
SRCS=main.cpp ../../../src/model/lib/admin.cpp admin_unit_tests.cpp \
	../../../src/model/lib/certification.cpp \
	../../../src/model/lib/user.cpp
OBJS=${SRCS:.cpp=.o}
LDFLAGS=-LC:/msys64/mingw64/lib -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

admin.o: ../../../src/model/lib/admin.cpp ../../../src/model/include/admin.h

clean:
	@rm -f utest ${OBJS}
