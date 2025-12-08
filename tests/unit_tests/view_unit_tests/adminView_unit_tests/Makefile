# Makefile for AdminView unit tests

CXX      = C:/msys64/mingw64/bin/g++
CXXFLAGS = -Wall -IC:/msys64/mingw64/include

# Source files
SRCS  = main.cpp adminView_unit_tests.cpp \
			  ../../../../src/view/view/adminView.cpp \
              ../../../../src/model/lib/database.cpp \
              ../../../../src/model/lib/user.cpp \
              ../../../../src/model/lib/certification.cpp

OBJS = ${SRCS:.cpp=.o}

LDFLAGS  = -LC:/msys64/mingw64/lib -lwt -lwthttp -lwtdbosqlite3 -lwtdbo -lwttest \
	-lboost_thread-mt -lboost_filesystem-mt -lboost_program_options-mt \
	-lboost_date_time-mt -lsqlite3 \
	-lws2_32 -lole32 -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

# Compile application sources (from src tree) into local .o files
adminView.o: ../../../../src/view/view/adminView.h ../../../../src/view/view/adminView.cpp

database.o: ../../../../src/model/lib/database.h ../../../../src/model/lib/database.cpp

user.o: ../../../../src/model/lib/user.h ../../../../src/model/lib/user.cpp

certification.o: ../../../../src/model/lib/certification.h ../../../../src/model/lib/certification.cpp

clean:
	@rm -f utest ${OBJS} *.core



