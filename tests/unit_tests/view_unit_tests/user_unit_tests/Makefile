# Makefile for UserView Class unit tests.
CXX=C:/msys64/mingw64/bin/g++
CXXFLAGS=-Wall -IC:/msys64/mingw64/include
SRCS=main.cpp ../../../src/view/view/userView.cpp user_unit_tests.cpp
OBJS=${SRCS:.cpp=.o}
LDFLAGS=-LC:/msys64/mingw64/lib -lwt -lwthttp -lwttest \
	-lboost_thread-mt -lboost_filesystem-mt -lboost_program_options-mt \
	-lws2_32 -lole32 -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

user_unit_tests.o: user_unit_tests.h user_unit_tests.cpp
userView.o: ../../../src/view/view/userView.h ../../../src/view/view/userView.cpp

clean: 
	@rm -f utest ${OBJS} *.core
