# Makefile for AdminView unit tests
CXX      = clang++
CXXFLAGS = -Wall -Wextra -g -std=c++17 \
           -I/usr/local/include \
           -I../../../../src/libs/witty/include \
           -I../../../../src/view/view \
           -I../../../../src/model/include
PROG=utest
LDFLAGS  = -L/usr/local/lib -lgtest -pthread \
           -L../../../../src/libs/witty/lib -lwt -lwtdbo -lwtdbosqlite3 -lwttest

# Source files
SRCS_TEST   = main.cpp adminView_unit_tests.cpp
SRCS_APP    = ../../../../src/view/view/adminView.cpp \
              ../../../../src/model/lib/database.cpp \
              ../../../../src/model/lib/user.cpp \
              ../../../../src/model/lib/certification.cpp

OBJS = main.o adminView_unit_tests.o adminView.o database.o user.o certification.o

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

# Compile application sources (from src tree) into local .o files
adminView.o: ../../../../src/view/view/adminView.h ../../../../src/view/view/adminView.cpp

database.o: ../../../../src/model/include/database.h ../../../../src/model/lib/database.cpp

user.o: ../../../../src/model/include/user.h ../../../../src/model/lib/user.cpp

certification.o: ../../../../src/model/include/certification.h ../../../../src/model/lib/certification.cpp

clean:
	@rm -f utest ${OBJS} *.core



