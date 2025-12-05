# Makefile for Makerspace Class unit tests.
CXX=C:/msys64/mingw64/bin/g++
CXXFLAGS=-Wall -IC:/msys64/mingw64/include
SRCS=main.cpp ../../../src/view/Makerspace.cpp makerspace_unit_tests.cpp \
	../../../src/view/view/userView.cpp
OBJS=${SRCS:.cpp=.o}
LDFLAGS=-LC:/msys64/mingw64/lib -lwt -lwthttp -lwttest \
	-lboost_thread-mt -lboost_filesystem-mt -lboost_program_options-mt \
	-lws2_32 -lole32 -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

Makerspace.o: ../../../src/view/Makerspace.h ../../../src/view/Makerspace.cpp
userView.o: ../../../src/view/view/userView.h ../../../src/view/view/userView.cpp
makerspace_unit_tests.o: makerspace_unit_tests.h makerspace_unit_tests.cpp

clean: 
	@rm -f utest ${OBJS} *.core
